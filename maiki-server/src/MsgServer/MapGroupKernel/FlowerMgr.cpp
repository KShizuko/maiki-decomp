#include "windows.h"
#include "define.h"
#include "FlowerMgr.h"
#include "User.h"
#include "UserManager.h"
#include "RoleManager.h"
#include "MapGroup.h"
#include "CharmSort.h"
#include "ItemType.h"
#include "Network/MsgTalk.h"
#include "Network/MsgDataArray.h"
MYHEAP_IMPLEMENTATION(CFlowerMgr,s_heap)
CFlowerMgr::CFlowerMgr()	{}
CFlowerMgr::~CFlowerMgr()	{}
#include "Network/MsgEffect.h"
bool CFlowerMgr::Create(PROCESS_ID idProcess, CUser* pUser)
{
	CHECKF(pUser);
	m_pOwner	= pUser;
	m_idProcess	= idProcess;
	return true;
}
#include "Network/MsgSynProfferAttrib.h"
bool CFlowerMgr::SendFlowerInfo()
{
	CHECKF(m_pOwner);
	CUserData* pData = m_pOwner->QueryUserData();
	if(!pData)
		return false;
	DWORD	dwFlower	= pData->GetInfo().dwFlower;
	DWORD	dwFlowerW	= pData->GetInfo().dwFlower_w;
	DWORD	dwFlower2	= 0;
	DWORD	dwFlowerW2	= 0;
	if(m_pOwner->GetSex() == SEX_MAN)
	{
		long	setFlower[1];
		setFlower[0]	= (dwFlower >= (DWORD)GetToday());
		CMsgDataArray	msg;
		IF_OK(msg.Create(_DATAARRAY_SENDFLOWER_INFO, 1, setFlower))
			m_pOwner->SendMsg(&msg);
		return true;
	}
	else if(m_pOwner->GetSex() == SEX_WOMAN)
	{
		QueryFlower(m_pOwner->GetID(), &dwFlower2, &dwFlowerW2);
		m_pOwner->SetFlowerRank(CharmSortMgr()->GetRank(m_pOwner->GetID(), CHARMSORT_TYPE_RED), CHARMSORT_TYPE_RED);
		m_pOwner->SetFlowerRank2(CharmSortMgr()->GetRank2(m_pOwner->GetID(), CHARMSORT_TYPE_RED), CHARMSORT_TYPE_RED);
		m_pOwner->SetFlowerRank(CharmSortMgr()->GetRank(m_pOwner->GetID(), CHARMSORT_TYPE_WHITE), CHARMSORT_TYPE_WHITE);
		m_pOwner->SetFlowerRank2(CharmSortMgr()->GetRank2(m_pOwner->GetID(), CHARMSORT_TYPE_WHITE), CHARMSORT_TYPE_WHITE);
		long	setFlower[4]	= { dwFlower, dwFlower2, dwFlowerW, dwFlowerW2 };
		CMsgDataArray	msg;
		IF_OK(msg.Create(_DATAARRAY_SENDFLOWER_INFO, 4, setFlower))
			m_pOwner->SendMsg(&msg);
		return true;
	}
	return false;
}

bool CFlowerMgr::IsCanSendFlower(CUser* pTarget, bool bCheckDay)
{
	CHECKF(m_pOwner);
	CHECKF(pTarget);

	if(bCheckDay)
	{
		CUserData* pData = m_pOwner->QueryUserData();
		if(!pData)
			return false;
		if(m_pOwner->GetLev() < 50)
			return false;
		if(!((DWORD)GetToday() > pData->GetInfo().dwFlower))
			return false;
	}

	if(m_pOwner->GetSex() != SEX_MAN)
		return false;
	if(!m_pOwner->IsAlive())
		return false;
	return pTarget->GetSex() == SEX_WOMAN;
}

bool CFlowerMgr::SendFlowerEx(CUser* pTarget, DWORD dwFlowerNumber, int nType, int nItemType, int nEffect, int nChannel, int nRange, LPCTSTR pszBroadcastContent, int nStatus, int nStatusSecs)
{
	CHECKF(m_pOwner && pTarget && dwFlowerNumber>0);
	CSynAttr* pSynAttr = pTarget->QuerySynAttr();
	bool bCheckDay = (nItemType == 0);
	if(!IsCanSendFlower(pTarget, bCheckDay))
		return false;
	CUserData* pTargetData = pTarget->QueryUserData();
	CHECKF(pTargetData);
	if(bCheckDay)
	{
		CUserData* pData = m_pOwner->QueryUserData();
		if(!pData)
			return false;
		pData->SetFlower(GetToday(), true);
	}

	int		nMsgType	= 0;
	DWORD	dwFlowerNew	= 0;
	if(nType == 0)
	{
		if(nEffect == 1)
			nMsgType	= 11;
		else if(nEffect == 2)
			nMsgType	= 8;
		dwFlowerNew		= pTargetData->GetInfo().dwFlower + dwFlowerNumber;
		pTargetData->SetFlower(dwFlowerNew, true);
		if(pSynAttr)
		{
			pSynAttr->SetRedFlower(dwFlowerNew);
			CMsgSynProfferAttrib msgSynRed;
			IF_OK(msgSynRed.Create(pTarget->GetID(), SYN_PROFFER_REDFLOWER, pSynAttr->GetRedFlower()))
				pTarget->SendMsg(&msgSynRed);
		}
	}
	else
	{
		if(nEffect == 1)
			nMsgType	= 10;
		else if(nEffect == 2)
			nMsgType	= 9;
		dwFlowerNew		= pTargetData->GetInfo().dwFlower_w + dwFlowerNumber;
		pTargetData->SetFlowerW(dwFlowerNew, true);
		if(pSynAttr)
		{
			pSynAttr->SetWhiteFlower(dwFlowerNew);
			CMsgSynProfferAttrib msgSynWhite;
			IF_OK(msgSynWhite.Create(pTarget->GetID(), SYN_PROFFER_WHITEFLOWER, pSynAttr->GetWhiteFlower()))
				pTarget->SendMsg(&msgSynWhite);
		}
	}

	DWORD	dwFlowerNew2	= AddFlower(pTarget->GetID(), dwFlowerNumber, nType);
	long	setFlower[6]	= { m_pOwner->GetID(), pTarget->GetID(), (DWORD)nType, dwFlowerNew, dwFlowerNew2, (DWORD)nItemType };
	CMsgDataArray	msgFlower;
	IF_OK(msgFlower.Create(_DATAARRAY_RECEIVEFLOWER_INFO, 6, setFlower))
		pTarget->BroadcastRoomMsg(&msgFlower, true);

	CharmSortMgr()->UpdateCharm(pTarget->GetID(), pTarget->GetLev(), pTarget->GetName(), nType, dwFlowerNew);
	CharmSortMgr()->UpdateCharm2(pTarget->GetID(), pTarget->GetLev(), pTarget->GetName(), nType, dwFlowerNew2);
	int		nRank	= CharmSortMgr()->GetRank(pTarget->GetID(), nType);
	int		nRank2	= CharmSortMgr()->GetRank2(pTarget->GetID(), nType);
	pTarget->SetFlowerRank(nRank, nType);
	pTarget->SetFlowerRank2(nRank2, nType);
	long	setSort[4]	= { pTarget->GetID(), (DWORD)nType, (DWORD)nRank, (DWORD)nRank2 };
	CMsgDataArray	msgSort;
	IF_OK(msgSort.Create(_DATAARRAY_FLOWER_SORT, 4, setSort))
		pTarget->BroadcastRoomMsg(&msgSort, true);

	if(pszBroadcastContent)
	{
		if(nChannel == _TXTATR_SYSTEM)
		{
			CMsgTalk	msg;
			if(nRange == 0)
			{
				IF_OK(msg.Create(SYSTEM_NAME, m_pOwner->GetName(), pszBroadcastContent, NULL, 0xff0000, _TXTATR_SYSTEM))
					m_pOwner->SendMsg(&msg);
				IF_OK(msg.Create(SYSTEM_NAME, pTarget->GetName(), pszBroadcastContent, NULL, 0xff0000, _TXTATR_SYSTEM))
					pTarget->SendMsg(&msg);
			}
			else if(nRange == 1)
			{
				IF_OK(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, pszBroadcastContent, NULL, 0xff0000, _TXTATR_SYSTEM))
					RoleManager()->BroadcastMsg(&msg);
			}
		}
		else if(nChannel == _TXTATR_GM)
		{
			CMsgTalk	msg;
			if(nRange == 0)
			{
				IF_OK(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, pszBroadcastContent, NULL, _FLOWER_GM_COLOR, _TXTATR_GM))
				{
					m_pOwner->SendMsg(&msg);
					pTarget->SendMsg(&msg);
				}
			}
			else if(nRange == 1)
			{
				IF_OK(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, pszBroadcastContent, NULL, _FLOWER_GM_COLOR, _TXTATR_GM))
					RoleManager()->BroadcastMsg(&msg);
			}
		}
	}
	if(nMsgType)
	{
		CMsgEffect msgEffect;
		IF_OK(msgEffect.Create(nMsgType, pTarget->GetID()))
			RoleManager()->BroadcastMsg(&msgEffect);
	}

	if(nStatus > 0)
		pTarget->AttachSpecialStatus(nStatus, nStatusSecs, 0, 0);
	return true;
}

bool CFlowerMgr::SendFlower(OBJID idTarget, DWORD dwFlowerNumber, int nType, int nItemType)
{
	CHECKF(m_pOwner);
	if(dwFlowerNumber <= 0)
		return false;
	CUser* pTarget = UserManager()->GetUser(idTarget);
	CHECKF(pTarget);
	CSynAttr* pSynAttr = pTarget->QuerySynAttr();
	bool bCheckDay = true;
	if(nItemType != 0)
		bCheckDay = false;
	if(!IsCanSendFlower(pTarget, bCheckDay))
		return false;
	CUserData* pTargetData = pTarget->QueryUserData();
	if(!pTargetData)
		return false;
	if(bCheckDay)
	{
		CUserData* pData = m_pOwner->QueryUserData();
		if(!pData)
			return false;
		pData->SetFlower(GetToday(), true);
	}

	int		nMsgType999	= 8;
	int		nMsgType;
	char	szBuf[1024]	= "";
	DWORD	dwFlowerNew;
	if(nType == 0)
	{
		dwFlowerNew		= pTargetData->GetInfo().dwFlower + dwFlowerNumber;
		pTargetData->SetFlower(dwFlowerNew, true);
		if(pSynAttr)
		{
			pSynAttr->SetRedFlower(dwFlowerNew);
			CMsgSynProfferAttrib msgSynRed;
			IF_OK(msgSynRed.Create(pTarget->GetID(), SYN_PROFFER_REDFLOWER, pSynAttr->GetRedFlower()))
				pTarget->SendMsg(&msgSynRed);
		}
		if(dwFlowerNumber == 99)
			wsprintf(szBuf, "%s tenderly presented 99 red roses to %s. May their days ahead be as colorful and bright as flowers.", m_pOwner->GetName(), pTarget->GetName());
		else if(dwFlowerNumber == 999)
		{
			wsprintf(szBuf, "999 red roses, what a meaning they carry! The ocean-deep love of %s for %s needs no words; sweet happiness is everywhere.", m_pOwner->GetName(), pTarget->GetName());
			nMsgType999	= 8;
		}
		nMsgType	= 11;
	}
	else if(nType == 1)
	{
		dwFlowerNew		= pTargetData->GetInfo().dwFlower_w + dwFlowerNumber;
		pTargetData->SetFlowerW(dwFlowerNew, true);
		if(pSynAttr)
		{
			pSynAttr->SetWhiteFlower(dwFlowerNew);
			CMsgSynProfferAttrib msgSynWhite;
			IF_OK(msgSynWhite.Create(pTarget->GetID(), SYN_PROFFER_WHITEFLOWER, pSynAttr->GetWhiteFlower()))
				pTarget->SendMsg(&msgSynWhite);
		}
		if(dwFlowerNumber == 99)
			wsprintf(szBuf, "%s shyly accepted 99 white roses from %s. May heaven grant their wish and their happiness never end.", pTarget->GetName(), m_pOwner->GetName());
		else if(dwFlowerNumber == 999)
		{
			wsprintf(szBuf, "No one knows how far forever is, but 999 white roses carry every blessing and wish: the devotion of %s to %s.", m_pOwner->GetName(), pTarget->GetName());
			nMsgType999	= 9;
		}
		nMsgType	= 10;
	}
	else
		return false;

	DWORD	dwFlowerNew2	= AddFlower(pTarget->GetID(), dwFlowerNumber, nType);
	long	setFlower[6]	= { m_pOwner->GetID(), idTarget, (DWORD)nType, dwFlowerNew, dwFlowerNew2, (DWORD)nItemType };
	CMsgDataArray	msgFlower;
	IF_OK(msgFlower.Create(_DATAARRAY_RECEIVEFLOWER_INFO, 6, setFlower))
		pTarget->BroadcastRoomMsg(&msgFlower, true);
	CharmSortMgr()->UpdateCharm(pTarget->GetID(), pTarget->GetLev(), pTarget->GetName(), nType, dwFlowerNew);
	CharmSortMgr()->UpdateCharm2(pTarget->GetID(), pTarget->GetLev(), pTarget->GetName(), nType, dwFlowerNew2);
	int		nRank	= CharmSortMgr()->GetRank(pTarget->GetID(), nType);
	int		nRank2	= CharmSortMgr()->GetRank2(pTarget->GetID(), nType);
	pTarget->SetFlowerRank(nRank, nType);
	pTarget->SetFlowerRank2(nRank2, nType);
	long	setSort[4]	= { idTarget, (DWORD)nType, (DWORD)nRank, (DWORD)nRank2 };
	CMsgDataArray	msgSort;
	IF_OK(msgSort.Create(_DATAARRAY_FLOWER_SORT, 4, setSort))
		pTarget->BroadcastRoomMsg(&msgSort, true);

	if(dwFlowerNumber == 999)
	{
		CMsgEffect msgEffect999;
		IF_OK(msgEffect999.Create(nMsgType999, idTarget))
			RoleManager()->BroadcastMsg(&msgEffect999);
		CItemTypeData* pType = ItemType()->QueryItemType(nItemType);
		if(pType)
		{
			CMsgTalk	msg;
			char	szWords[1024];
			wsprintf(szWords, "%s gave %s %s; petals fill the skies of the world as witness to their love.", m_pOwner->GetName(), pTarget->GetName(), pType->GetStr(ITEMTYPEDATA_NAME));
			if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szWords, NULL, 0xff0000, _TXTATR_NORMAL))
				RoleManager()->BroadcastMsg(&msg);
		}
	}
	if(dwFlowerNumber >= 99)
	{
		CMsgEffect msgEffect;
		IF_OK(msgEffect.Create(nMsgType, idTarget))
			RoleManager()->BroadcastMsg(&msgEffect);
		CMsgTalk	msg;
		if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szBuf, NULL, _FLOWER_GM_COLOR, _TXTATR_GM))
			RoleManager()->BroadcastMsg(&msg);
	}
	return true;
}

bool CFlowerMgr::QueryFlower(OBJID idPlayer, DWORD* pFlower, DWORD* pFlowerW)
{
	if(!idPlayer)
		return false;

	*pFlower	= 0;
	*pFlowerW	= 0;
	char szSQL[1024];
	sprintf(szSQL, "SELECT flower,flower_w FROM %s WHERE player_id=%u", "cq_flower", idPlayer);
	CAutoPtr<IRecordset> pRes = MapGroup(m_idProcess)->GetDatabase()->CreateNewRecordset(szSQL);
	if(!pRes)
		return false;
	*pFlower	= pRes->GetInt(0);
	*pFlowerW	= pRes->GetInt(1);
	return true;
}

DWORD CFlowerMgr::AddFlower(OBJID idPlayer, DWORD dwAdd, int nType)
{
	if(dwAdd <= 0 || !idPlayer)
		return 0;

	DWORD	dwFlower	= 0;
	DWORD	dwFlowerW	= 0;
	bool	bFound		= QueryFlower(idPlayer, &dwFlower, &dwFlowerW);
	DWORD	dwResult;
	if(nType == 0)
		dwResult	= (dwFlower += dwAdd);
	else if(nType == 1)
		dwResult	= (dwFlowerW += dwAdd);
	else
		return 0;

	char szSQL[1024];
	if(bFound)
		sprintf(szSQL, "UPDATE %s SET flower=%u, flower_w=%u WHERE player_id=%u LIMIT 1", "cq_flower", dwFlower, dwFlowerW, idPlayer);
	else
		sprintf(szSQL, "INSERT INTO %s SET player_id=%u, flower=%u, flower_w=%u", "cq_flower", idPlayer, dwFlower, dwFlowerW);
	Database()->ExecuteSQL(szSQL);
	return dwResult;
}

int CFlowerMgr::GetToday()
{
	time_t	tCurr;
	time(&tCurr);
	tm*	pTm	= localtime(&tCurr);
	return pTm->tm_mday + 100 * (pTm->tm_mon + 1 + 100 * pTm->tm_year);
}
