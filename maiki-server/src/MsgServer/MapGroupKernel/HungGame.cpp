#include "HungGame.h"
#include "AllMsg.h"
#include "MsgDataArray.h"
#include "MapGroup.h"
#include "User.h"
#include "UserData.h"
#include "Eudemon.h"
#include "EudemonOfficial.h"
#include "BroodPackage.h"
#include "Talent.h"
#include "GameAction.h"
#include "GameConfig.h"
#include "Merge.h"
#include <vector>
using std::vector;
const int ARRAY_INFO_SIZE = 40;
const OBJID HUNG_MAP_ID = 601;	const OBJID HUNG_ACTION_LOGIN = 1000104;	const int STATUS_HUNG_BLESS = 152;	const double HUNG_EXP_FACTOR = 85.0 / 3;
const OBJID FORCE_RENAME_MAP_ID = 8707;	const int FORCE_RENAME_POSX = 53;	const int FORCE_RENAME_POSY = 55;
static void CalcHungAdjust(CUser* pUser, int nGodTime, HUNG_ADJUST* pUserAdjust, vector<HUNG_ADJUST>* pSetAdjust, __int64* pExp)
{
	CHECK(pUser);
	CHECK(pUserAdjust);

	int nPoint = (int)(nGodTime * HUNG_EXP_FACTOR);
	int nRate = 100;
	if(pUser->QueryStatus(STATUS_HUNG_BLESS))
		nRate = 120;
	int nOfficialAdd = 0;
	CEudemonOfficial* pOfficial = pUser->QueryEudemonOfficial();
	if(pOfficial && pOfficial->GetPart16() == 1)
		nOfficialAdd = ::MulDiv(nPoint, pOfficial->GetPart33(), 1000);
	nRate += pUser->GetGemExpEffect();
	int nUserPoint		= ::MulDiv(nPoint, nRate, 100);
	int nEudemonPoint	= ::MulDiv(nPoint, nRate, 100);
	if(nEudemonPoint < 0)
		nEudemonPoint = 0;
	if(nUserPoint < 0)
		nUserPoint = 0;
	nUserPoint += nOfficialAdd;
	int nLimitLevel		= pUser->GetLev() + 9;
	if(pUser->CalcExpPointAdjust(nUserPoint, &pUserAdjust->info, false))
	{
		nLimitLevel += pUserAdjust->info.sUpLev;
		pUserAdjust->bAward = true;
		*pExp = pUserAdjust->info.i64Exp;
	}
	int nCount = 0;
	for(int i = 0; i < pUser->GetEudemonAmount(); i++)
	{
		CEudemon* pEudemon = pUser->QueryEudemonByIndex(i);
		if(pEudemon && pEudemon->IsAlive() && pEudemon->GetLev() < (DWORD)nLimitLevel)
		{
			HUNG_ADJUST	adjust;
			MK_UPLEV_INFO* pAdjust = &adjust.info;
			IF_OK(pEudemon->CalcExpPointAdjust(nEudemonPoint, pAdjust, nLimitLevel, false))
			{
				int nLev = pEudemon->GetLev() + pAdjust->sUpLev;
				if(!pAdjust->bMete
						&& nLev > nLimitLevel)
					ASSERT(!"Error data when hung.");
				nCount++;
				adjust.idEudemon	= pEudemon->GetID();
				pSetAdjust->push_back(adjust);
			}
			if(nCount >= _MAX_EUDEMONSIZE)
				return;
		}
	}
}

CHungGame::CHungGame()
{
	m_nHungMode			= 0;
	m_dwBeginOnline		= 0;
}

CHungGame::~CHungGame()
{
	m_dwBeginOnline		= 0;
}

bool CHungGame::Create(PROCESS_ID idProcess, CUser* pUser)
{
	CHECKF(pUser);

	m_pOwner	= pUser;
	m_idProcess	= idProcess;
	CUserData* pUserData = pUser->QueryUserData();
	if(!pUserData || pUserData->GetAutoExercise() == 0)
		ResetBeginOnline();
	return true;
}

bool CHungGame::IsAutoExercise()
{
	CHECKF(m_pOwner);

	CUserData* pUserData = static_cast<CUser*>(m_pOwner)->QueryUserData();
	if(!pUserData)
		return false;
	return pUserData->GetAutoExercise() == 1;
}

bool CHungGame::CheckHungMap()
{
	CHECKF(m_pOwner);

	if(m_pOwner->GetMapID() != HUNG_MAP_ID)
		return true;

	CMsgAction	msg;
	IF_OK(msg.Create(m_pOwner->GetID(), 0,0,0,actionOpenHungGameDlg))
		m_pOwner->SendMsg(&msg);
	GameAction()->ProcessAction(HUNG_ACTION_LOGIN, m_pOwner, NULL, NULL, NULL, 0);
	return true;
}

bool CHungGame::SaveHungTime()
{
	CHECKF(m_pOwner);

	CUserData* pUserData = static_cast<CUser*>(m_pOwner)->QueryUserData();
	if(!pUserData)
		return true;

	if(pUserData->GetAutoExercise() == 0)
	{
		DWORD dwNow = ::TimeGet(TIME_SECOND) / 60;
		CHECKF(m_dwBeginOnline > 0);

		DWORD dwOnlineTime = pUserData->GetOnlineTime() - m_dwBeginOnline + dwNow;
		if(dwOnlineTime >= 90)
			dwOnlineTime = 90;
		pUserData->SetOnlineTime(dwOnlineTime, false);
		pUserData->SetHungLastLogout(dwNow, false);
	}
	if(IsAutoHung())
		pUserData->SetAutoExercise(1, false);
	return true;
}

void CHungGame::ResetBeginOnline()
{
	m_dwBeginOnline = ::TimeGet(TIME_SECOND) / 60;
}

int CHungGame::GetHungTimeLimit()
{
	CHECKF(m_pOwner);

	CUserData* pUserData = static_cast<CUser*>(m_pOwner)->QueryUserData();
	if(!pUserData)
		return 0;

	int nTime = 0;
	if(m_pOwner->GetMapID() != HUNG_MAP_ID)
		nTime = ::TimeGet(TIME_SECOND) / 60 - m_dwBeginOnline;
	nTime += pUserData->GetOnlineTime();
	if(nTime >= 90)
		nTime = 90;
	return nTime * 10;
}

void CHungGame::GetHungInfo(HUNG_INFO* pInfo)
{
	CHECK(m_pOwner);
	CUserData* pUserData = static_cast<CUser*>(m_pOwner)->QueryUserData();
	CHECK(pUserData);

	DWORD dwLastLogout = pUserData->GetHungLastLogout();
	int nTime = ::TimeGet(TIME_SECOND) / 60 - dwLastLogout;
	if(nTime < 0)
		nTime = 0;
	if(nTime >= 900)
		nTime = 900;
	int nMaxTime = pUserData->GetOnlineTime() * 10;
	if(nTime >= nMaxTime)
		nTime = nMaxTime;
	nTime -= nTime % 15;

	int nGodTime = nTime;
	if(!m_pOwner->QueryStatus(STATUS_HUNG_BLESS))
	{
		nGodTime = GodStatusToMinutes(pUserData->GetGodStatus()) - dwLastLogout;
		if(nGodTime < 0)
			nGodTime = 0;
		if(nGodTime >= nTime)
			nGodTime = nTime;
	}
	pInfo->nGodTime		= nGodTime;
	pInfo->nEffectTime	= nTime;
	pInfo->nRemainTime	= (nMaxTime - nTime) / 10;
}

void CHungGame::SetHungMode(int nMode)
{
	m_nHungMode = nMode;
}

bool CHungGame::IsAutoHung()
{
	return m_nHungMode == 1;
}

bool CHungGame::BalanceHungGame(DWORD dwData)
{
	CHECKF(m_pOwner);
	CUserData* pUserData = m_pOwner->QueryUserData();
	CHECKF(pUserData);

	HUNG_INFO info = { 0, 0, 0 };
	GetHungInfo(&info);
	if(info.nEffectTime < 0)
		return false;

	int nGodTime = info.nGodTime;
	__int64 i64Exp = 0;
	vector<HUNG_ADJUST>	setAdjust;
	HUNG_ADJUST	adjust;
	CalcHungAdjust(m_pOwner, nGodTime, &adjust, &setAdjust, &i64Exp);
	if(adjust.bAward)
	{
		m_pOwner->ApplyUplevInfo(&adjust.info);
		if((int)adjust.info.dwPart3 > 0)
		{
			EXPSHARE_INFO infoShare = { 0, adjust.info.dwPart3 };
			m_pOwner->ShareExpToFriend(&infoShare, 2);
		}
	}
	for(int i = 0; i < setAdjust.size(); i++)
	{
		CEudemon* pEudemon = m_pOwner->QueryEudemonByID(setAdjust[i].idEudemon);
		IF_OK(pEudemon)
			pEudemon->FillExpByAdjust(&setAdjust[i].info, 0);
	}

	int nOnlineTime = pUserData->GetOnlineTime() - nGodTime / 10;
	if(nOnlineTime < 0)
		nOnlineTime = 0;
	if(nOnlineTime >= 90)
		nOnlineTime = 90;
	pUserData->SetOnlineTime(nOnlineTime, false);
	pUserData->SetAutoExercise(0, false);
	pUserData->SetHungLastLogout(::TimeGet(TIME_SECOND) / 60, false);
	ResetBeginOnline();

	if(i64Exp > 0)
	{
		m_pOwner->AddTutorShareExp(i64Exp);
		m_pOwner->AwardToTutorProfit();
	}
	m_pOwner->QueryEudBroodPack()->SendInfo(nGodTime);

	OBJID idMap;	int nPosX, nPosY;
	if(CMerge::IsForceRenameName(m_pOwner->GetName()))
	{
		idMap	= FORCE_RENAME_MAP_ID;
		nPosX	= FORCE_RENAME_POSX;
		nPosY	= FORCE_RENAME_POSY;
	}
	else
	{
		idMap	= m_pOwner->GetRecordMapID();
		nPosX	= m_pOwner->GetRecordPosX();
		nPosY	= m_pOwner->GetRecordPosY();
	}
	m_pOwner->FlyMap(idMap, nPosX, nPosY);
	return true;
}

bool CHungGame::SendHungInfo()
{
	CHECKF(m_pOwner);

	HUNG_INFO info = { 0, 0, 0 };
	GetHungInfo(&info);

	CMsgAction	msg;
	IF_OK(msg.Create(m_pOwner->GetID(), info.nGodTime, info.nRemainTime, 0, actionBalanceHungGame, info.nEffectTime))
		return m_pOwner->SendMsg(&msg);
	return false;
}
bool CHungGame::SendBalanceList(DWORD dwData)
{
	CHECKF(m_pOwner);

	HUNG_INFO info = { 0, 0, 0 };
	GetHungInfo(&info);
	if(info.nEffectTime < 0)
		return false;

	int nGodTime = info.nGodTime;
	__int64 i64Exp = 0;
	vector<HUNG_ADJUST>	setAdjust;
	HUNG_ADJUST	adjust;
	CalcHungAdjust(m_pOwner, nGodTime, &adjust, &setAdjust, &i64Exp);

	int nLev = m_pOwner->GetLev();	int nUserLev = nLev * 1000;
	if(adjust.bAward)
		nUserLev = (int)((nLev + adjust.info.sUpLev) * 1000 + adjust.info.dExpRate * 0.01);

	CMyArray<int, ARRAY_INFO_SIZE>	setArrayInfo;
	setArrayInfo[0]	= nGodTime;
	setArrayInfo[1]	= m_pOwner->GetID();
	setArrayInfo[2]	= 0;
	setArrayInfo[3]	= nUserLev;
	int nMaxLev = ConfigSet()->GetType2001();
	int nSize = setAdjust.size();
	CHECKF(nSize <= _MAX_EUDEMONSIZE);

	for(int i = 0; i < nSize; i++)
	{
		CEudemon* pEudemon = m_pOwner->QueryEudemonByID(setAdjust[i].idEudemon);
		IF_OK(pEudemon)
		{
			int nLev = pEudemon->GetLev() + setAdjust[i].info.sUpLev;
			int nLevCode;
			if(nLev >= nMaxLev)
				nLevCode = nMaxLev * 1000;
			else
				nLevCode = (int)(nLev * 1000 + setAdjust[i].info.dExpRate * 0.01);
			setArrayInfo[i*3+4]	= pEudemon->GetItemID();
			setArrayInfo[i*3+5]	= 0;
			setArrayInfo[i*3+6]	= nLevCode;
		}
	}
	int nArraySize = nSize * 3 + 4;
	CHECKF(nArraySize <= ARRAY_INFO_SIZE);

	CMsgDataArray	msg;	long* arrayInfo = (long*)(char*)setArrayInfo;
	IF_OK(msg.Create(_DATAARRAY_HUNGGAME_BALANCE, nArraySize, arrayInfo))
		m_pOwner->SendMsg(&msg);
	return true;
}

int CHungGame::GetHungAddRate()
{
	CHECKF(m_pOwner);
	return 0;
}

int CHungGame::GodStatusToMinutes(DWORD dwStatus)
{
	if(dwStatus < 100000000)
		return 0;

	DWORD dwTime = dwStatus % 100000000;
	int nYear	= dwTime / 1000000;
	int nMonth	= (dwTime - nYear * 1000000) / 10000;
	int nDay	= (dwTime - nMonth * 10000 - nYear * 1000000) / 100;
	int nHour	= dwTime % 100;
	if(nYear < 0 || nMonth < 0 || nDay < 0 || nHour < 0)
		return 0;

	tm	tmTime;
	memset(&tmTime, 0, sizeof(tmTime));
	tmTime.tm_year	= nYear + 100;
	tmTime.tm_mon	= nMonth - 1;
	tmTime.tm_mday	= nDay;
	tmTime.tm_hour	= nHour;
	return mktime(&tmTime) / 60;
}

bool CHungGame::AwardHungTime(int nMinutes)
{
	CHECKF(m_pOwner);

	MK_UPLEV_INFO	info;
	int nPoint = (int)(nMinutes * HUNG_EXP_FACTOR);
	int nOfficialAdd = 0;
	CEudemonOfficial* pOfficial = m_pOwner->QueryEudemonOfficial();
	if(pOfficial && pOfficial->GetPart16() == 1)
		nOfficialAdd = ::MulDiv(nPoint, pOfficial->GetPart33(), 1000);
	int nGemRate = m_pOwner->GetGemExpEffect();
	int nAddRate = GetHungAddRate();
	int nRate = nGemRate + nAddRate;
	int nUserPoint;
	if(nRate > 0)
	{
		nUserPoint = ::MulDiv(nPoint, nRate + 100, 100);
		if(nUserPoint < 0)
			nUserPoint = 0;
	}
	else
		nUserPoint = nPoint;
	nUserPoint += nOfficialAdd;
	int nEudemonRate = nRate - nAddRate;

	m_pOwner->GetLev();
	if(m_pOwner->CalcExpPointAdjust(nUserPoint, &info, true))
	{
		m_pOwner->ApplyUplevInfo(&info);
		if((int)info.dwPart3 > 0)
		{
			EXPSHARE_INFO* pShare = m_pOwner->QueryExpShareInfo();
			if(pShare)
				pShare->dwPoint += info.dwPart3;
			m_pOwner->AddTutorSharePoint(info.dwPart3);
		}
	}

	int nLimitLevel = m_pOwner->GetLev() + 9;
	int nCount = 0;
	for(int i = 0; i < m_pOwner->GetEudemonAmount(); i++)
	{
		CEudemon* pEudemon = m_pOwner->QueryEudemonByIndex(i);
		if(pEudemon && pEudemon->IsAlive() && pEudemon->GetLev() < (DWORD)nLimitLevel)
		{
			int nEudemonPoint = nPoint;
			if(nEudemonRate > 0)
			{
				nEudemonPoint = ::MulDiv(nPoint, nEudemonRate + 100, 100);
				if(nEudemonPoint < 0)
					nEudemonPoint = 0;
			}
			StatusInfoStruct	infoStatus;
			int nTalentRate = 0;
			if(pEudemon->QueryTalent()->GetTalentStatusInfo(138, &infoStatus) && infoStatus.nPower > 0)
				nTalentRate = infoStatus.nPower;
			nEudemonPoint = ::MulDiv(nEudemonPoint, nTalentRate + 100, 100);
			if(nEudemonPoint < 0)
				nEudemonPoint = 0;
			MK_UPLEV_INFO	infoEudemon;
			if(pEudemon->CalcExpPointAdjust(nEudemonPoint, &infoEudemon, nLimitLevel, true))
			{
				pEudemon->FillExpByAdjust(&infoEudemon, 0);
				nCount++;
			}
			if(nCount >= _MAX_EUDEMONSIZE)
				break;
		}
	}
	return true;
}
