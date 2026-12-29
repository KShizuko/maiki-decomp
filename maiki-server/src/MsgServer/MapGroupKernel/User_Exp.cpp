#include "User.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "GameMap.h"
#include "LevExp.h"
#include "SynWarMgr.h"
#include "EudemonOfficial.h"
#include "AllMsg.h"
#include "MsgDataArray.h"
#include <vector>
using std::vector;
const int	UPLEVTIME_TO_POINT	= 10;
void CUser::ShareXpExpToFriend()	{ ShareExpToFriend(QueryExpShareInfo(), 0); }
void CUser::ShareExpToFriend(EXPSHARE_INFO* pExpInfo, int nType)
{
	CHECK(pExpInfo);

	if((int)pExpInfo->dwPoint <= 0 && pExpInfo->i64Exp <= 0)
		return;

	int nPoint = CalcSharePoint(GetLev(), GetEudemonQueryA(), pExpInfo);
	pExpInfo->i64Exp	= 0;
	pExpInfo->dwPoint	= 0;
	int nShare = nPoint * 5 / 100;
	if(nShare <= 0)
		return;

	vector<CUser*>	setUser;
	int nLoop = 0;
	for(int i = 0; i < m_setFriend.size(); i++)
	{
		DEAD_LOOP_BREAK(nLoop, 100)
		CFriend* pFriend = m_setFriend[i];
		if(pFriend)
		{
			CUser* pUser = UserManager()->GetUser(pFriend->GetFriendID());
			if(pUser && pUser->AddFriendShareExp(GetID(), nShare))
				setUser.push_back(pUser);
		}
	}

	if(setUser.size() == 0)
		return;

	char szMsg[1024];
	if(nType == 1)
		sprintf(szMsg, "Your friend %s used an Exp Ball and shared with you Exp worth %.2f percent of an Exp Ball.", GetName(), nShare * 0.016666666666666666);
	else if(nType == 2)
		sprintf(szMsg, "Your friend %s finished eco training and shared with you Exp worth %.2f percent of an Exp Ball.", GetName(), nShare * 0.016666666666666666);
	else
		sprintf(szMsg, "Your friend %s shared with you Exp worth %.2f percent of an Exp Ball.", GetName(), nShare * 0.016666666666666666);
	CMsgTalk	msg;
	IF_OK(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xff0000, _TXTATR_FRIEND))
	{
		for(int j = 0; j < setUser.size(); j++)
		{
			CUser* pUser = setUser[j];
			if(!pUser)
				continue;
			pUser->SendMsg(&msg);
			int nFatigue = pUser->GetFatigueState();
			if(nFatigue == 1)
				pUser->SendSysMsg("Anti-addiction: you have been online 3 to 5 hours. Exp shared by friends is halved.");
			else if(nFatigue == 2)
				pUser->SendSysMsg("Anti-addiction: you have been online over 5 hours and cannot receive Exp shared by friends.");
		}
	}
}

bool CUser::AddFriendShareExp(OBJID idFriend, int nShare)
{
	CFriend* pFriend = GetFriend(idFriend);
	if(!pFriend)
		return false;
	if(nShare <= 0)
		return false;
	if(!IsAlive())
		return false;
	if(QueryStatus(154))
		return false;

	pFriend->m_dwShareExp		+= nShare;
	pFriend->m_dwShareExpTotal	+= nShare;
	return true;
}

int CUser::CalcSharePoint(int nLev, int nLevExpType, EXPSHARE_INFO* pInfo)
{
	CHECKF(pInfo);

	__int64 i64Exp = pInfo->i64Exp;
	if(i64Exp <= 0)
		return pInfo->dwPoint;

	CLevExpData* pData = LevExpSet()->QueryLevExp(nLevExpType, nLev);
	IF_NOT(pData)
		return pInfo->dwPoint;

	__int64 i64LevExp	= pData->GetInt64(LEVEXPDATA_USRUPLEVEXP);
	__int64 i64Time		= pData->GetInt(LEVEXPDATA_UPLEVTIME) * UPLEVTIME_TO_POINT;
	__int64 i64Point	= ::MulDivInt64(i64Exp, i64Time, i64LevExp);
	int nPoint = 0;
	if(i64Point >= 0x7FFFFFFF)
		nPoint = 0x7FFFFFFF;
	else
		nPoint = (int)i64Point;
	return pInfo->dwPoint + nPoint;
}

void CUser::SendFriendShareExp()
{
	DWORD dwShareExp = m_data.GetFriendShare();
	CMsgDataArray	msgData;
	IF_NOT(msgData.CreateHead(_DATAARRAY_QUERY_FRIEND_SHARE_EXP))
		return;

	int nLoop = 0;
	for(int i = 0; i < m_setFriend.size(); i++)
	{
		DEAD_LOOP_BREAK(nLoop, 100)
		CFriend* pFriend = m_setFriend[i];
		if(pFriend && pFriend->m_dwShareExpTotal > 0)
		{
			long lData[2];
			lData[0] = pFriend->GetFriendID();
			lData[1] = pFriend->m_dwShareExpTotal;
			dwShareExp += pFriend->m_dwShareExp;
			IF_NOT(msgData.AppendData(2, lData))
				break;
		}
	}

	if(dwShareExp >= 4200000000)
		dwShareExp = 4200000000;
	long lData[1];
	lData[0] = dwShareExp;
	IF_OK(msgData.AppendData(1, lData))
		SendMsg(&msgData);
}
#include "GameConfig.h"
void CUser::AwardFriendShareExp()
{
	if(!IsAlive())
		return;
	if(GetLev() >= ConfigSet()->GetType2001())
		return;
	if(QueryStatus(154))
		return;
	DWORD dwExpPoint = m_data.GetFriendShare() + CollectFriendShareExp(true);
	m_data.SetFriendShare(0, true);
	if(dwExpPoint == 0)
		return;
	CEudemonOfficial* pOfficial = QueryEudemonOfficial();
	if(pOfficial && pOfficial->GetPart46() == 1)
		dwExpPoint += ::MulDiv(dwExpPoint, pOfficial->GetPart33(), 1000);
	if(dwExpPoint >= 4200000000)
		dwExpPoint = 4200000000;
	MK_UPLEV_INFO	info;
	if(CalcExpPointAdjust(dwExpPoint, &info, true))
		ApplyUplevInfo(&info);
	CMsgName	msg;
	IF_OK(msg.CreateHead(NAMEACT_AWARD_FRIEND_SHARE_EXP, dwExpPoint))
		SendMsg(&msg);
}
void CUser::SaveFriendShareExp()
{
	DWORD dwShareExp = m_data.GetFriendShare() + CollectFriendShareExp(true);
	if(dwShareExp >= 4200000000)
		dwShareExp = 4200000000;
	m_data.SetFriendShare(dwShareExp, true);
}

int CUser::CollectFriendShareExp(bool bClear)
{
	int nShareExp = 0;
	int nLoop = 0;
	for(int i = 0; i < m_setFriend.size(); i++)
	{
		DEAD_LOOP_BREAK(nLoop, 100)
		CFriend* pFriend = m_setFriend[i];
		if(pFriend)
		{
			nShareExp += pFriend->m_dwShareExp;
			if(bClear)
				pFriend->m_dwShareExp = 0;
		}
	}
	return nShareExp;
}

void CUser::AwardBiteExp(CUser* pTarget)
{
	CHECK(pTarget);

	if(!MapGroup(PID)->GetSynWarMgr()->IsWarTime())
		return;

	CGameMap* pMap = GetMap();
	CHECK(pMap);
	if(!pMap->IsSynMap())
		return;

	int nTargetLev = pTarget->GetLevTotal(0);
	if(nTargetLev < 300)
		return;
	int nPercent = 100;
	if(nTargetLev >= 500)
		nPercent = 200;
	else if(nTargetLev >= 400)
		nPercent = 150;

	int		nUpLevTime	= 0;
	DWORD	dwMoney		= 0;
	GetBitePrize(GetLev(), &nUpLevTime, &dwMoney);
	nUpLevTime	= nUpLevTime * nPercent / 100;
	dwMoney		= dwMoney * nPercent / 100;

	MK_UPLEV_INFO	stAdjust;
	IF_OK(this->CalcExpPointAdjust(nUpLevTime*UPLEVTIME_TO_POINT, &stAdjust))
		ApplyUplevInfo(&stAdjust);
	GainMoney(dwMoney, true);

	long lData[2];
	lData[0]	= (long)stAdjust.i64Exp;
	lData[1]	= dwMoney;
	CMsgDataArray	msg;
	IF_OK(msg.Create(_DATAARRAY_GAIN_BITE_PRIZE, 2, lData))
		SendMsg(&msg);
}

void CUser::GetBitePrize(int nLev, int* pUpLevTime, DWORD* pMoney)
{
	*pUpLevTime	= 50;
	*pMoney		= 5000;
	if(nLev <= 60)
	{
		*pUpLevTime	= 10;
		*pMoney		= 1000;
	}
	else if(nLev <= 80)
	{
		*pUpLevTime	= 15;
		*pMoney		= 1000;
	}
	else if(nLev <= 100)
	{
		*pUpLevTime	= 20;
		*pMoney		= 1000;
	}
	else
	{
		*pUpLevTime	= 25;
		*pMoney		= 1000;
	}
}
