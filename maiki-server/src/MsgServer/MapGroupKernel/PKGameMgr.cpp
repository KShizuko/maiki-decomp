#include "PKGameMgr.h"
#include "AllMsg.h"
#include "MapGroup.h"
#include "User.h"
#include "UserManager.h"
#include "GameMap.h"
#include "GameConfig.h"
#include "LevExp.h"
#include "Eudemon.h"
#include "UserEudPackage.h"
#include "GameAction.h"
#include "T_StlSort.h"
const int	PKGAME_CONFIG_MONTH		= 2002;
const int	PKGAME_CONFIG_WEEK		= 2003;
const int	PKGAME_TYPE_WEEK		= 1;
const int	PKGAME_TYPE_MONTH		= 2;
const int	PKGAME_STATE_NONE = 0, PKGAME_STATE_ENTER = 1, PKGAME_STATE_GAME = 2, PKGAME_STATE_END = 3;
const int	PKGAME_ENTER_MS			= 240000;
const int	PKGAME_GAME_MS			= 10080000;
const int	PKGAME_GROUP_AMOUNT		= 4;
const int	PKGAME_TOP_AMOUNT		= 10;
const int	PKGAME_TOPFIVE			= 5;
const int	STATUS_PKGAME_ENTER		= 160;
const int	STATUS_PKGAME_BONUS		= 162;
const int	PKGAME_BONUS_SECS		= 300000;
const int	UPLEVTIME_TO_POINT		= 10;
const OBJID	PKGAME_ACTION_RANK2		= 1000190;
CPKGameMgr::CPKGameMgr()
{
	m_nState	= PKGAME_STATE_NONE;
	m_nType		= 0;
	m_bTopFiveLogged	= false;
}

CPKGameMgr::~CPKGameMgr()
{
	m_nState	= PKGAME_STATE_NONE;
	m_nType		= 0;
	ClearScoreList();
}

bool CPKGameMgr::Create(PROCESS_ID idProcess)
{
	int nDay = 0, nHour = 0, nMin = 0;
	CConfigData* pData = ConfigSet()->QueryConfig(PKGAME_CONFIG_MONTH);
	if(pData && IsValidTime(PKGAME_TYPE_MONTH, pData->GetInt(CONFIGDATA_DATA1), 21, 0))
	{
		m_nMonthDay		= pData->GetInt(CONFIGDATA_DATA1);
		m_nMonthHour	= 21;
		m_nMonthMin		= 0;
	}
	else
	{
		if(3 != sscanf("1 21:00", "%d %d:%d", &nDay, &nHour, &nMin))
			return false;
		m_nMonthDay		= nDay;
		m_nMonthHour	= nHour;
		m_nMonthMin		= nMin;
	}

	pData = ConfigSet()->QueryConfig(PKGAME_CONFIG_WEEK);
	if(pData && IsValidTime(PKGAME_TYPE_WEEK, pData->GetInt(CONFIGDATA_DATA1), 21, 0))
	{
		m_nWeekDay		= pData->GetInt(CONFIGDATA_DATA1);
		m_nWeekHour		= 21;
		m_nWeekMin		= 0;
	}
	else
	{
		if(3 != sscanf("6 21:00", "%d %d:%d", &nDay, &nHour, &nMin))
			return false;
		m_nWeekDay		= nDay;
		m_nWeekHour		= nHour;
		m_nWeekMin		= nMin;
	}
	return true;
}

bool CPKGameMgr::IsValidTime(int nType, int nDay, int nHour, int nMin)
{
	if(nType == PKGAME_TYPE_WEEK)
		return nDay > 0 && nDay <= 7 && nHour >= 0 && nHour <= 23 && nMin >= 0 && nMin <= 59;
	else if(nType == PKGAME_TYPE_MONTH)
		return nDay > 0 && nDay <= 31 && nHour >= 0 && nHour <= 23 && nMin >= 0 && nMin <= 59;
	return true;
}

void CPKGameMgr::ClearScoreList()
{
	SCORE_SET::iterator it = m_setScore.begin();
	for(; it != m_setScore.end(); it++)
		it->second.clear();
	m_setScore.clear();
}

#include "MsgPKGame.h"
bool CPKGameMgr::EnterMap(CUser* pUser, bool bNoRecord)
{
	CHECKF(pUser);
	if(!pUser->IsAlive())
		return false;
	if(m_nState != PKGAME_STATE_ENTER)
		return false;
	CGameMap* pMap = pUser->GetMap();
	CHECKF(pMap);
	if(pMap->IsPrisonMap())
		return false;
	if(pMap->IsInRegionType(0x8000, pUser->GetPosX(), pUser->GetPosY()))
		return false;
	if(pMap->GetID() == 8710)
		return false;
	if(pMap->IsSynMap())
		return false;
	if(!bNoRecord && !pMap->IsRecordDisable() && !pMap->IsInRegionType(0x100, pUser->GetPosX(), pUser->GetPosY()))
		pUser->SetRecordPos(pUser->GetMapID(), pUser->GetPosX(), pUser->GetPosY(), false);
	if(!JoinGame(pUser))
		return false;
	pUser->m_nPkGameKill	= 0;
	CMsgPKGame msg;
	IF_OK(msg.Create(MSGPKGAME_ENTERMAP))
		pUser->SendMsg(&msg);
	return true;
}

bool CPKGameMgr::UpdateScore(OBJID idUser, int nGroup, LPCTSTR szName, int nValue)
{
	if(!idUser || nValue <= 0 || nGroup < 1 || nGroup > PKGAME_GROUP_AMOUNT)
		return false;

	SCORE_SET::iterator it = m_setScore.find(nGroup);
	if(it == m_setScore.end())
	{
		SCORE_VEC setNew;
		setNew.push_back(PKGAME_SCORE(idUser, nValue, szName));
		m_setScore.insert(SCORE_SET::value_type(nGroup, setNew));
		return true;
	}

	SCORE_VEC& setScore = it->second;
	int nAmount = setScore.size();
	for(int i = 0; i < nAmount; i++)
	{
		if(setScore[i].id == idUser)
		{
			setScore[i].nValue	= nValue;
			StlSort(setScore.begin(), setScore.end());
			return true;
		}
	}
	setScore.push_back(PKGAME_SCORE(idUser, nValue, szName));
	StlSort(setScore.begin(), setScore.end());
	if(setScore.size() > PKGAME_TOP_AMOUNT)
		setScore.pop_back();
	return true;
}

int CPKGameMgr::GetRank(CUser* pUser)
{
	CHECKF(pUser);
	SCORE_SET::iterator it = m_setScore.find(pUser->m_nPkGameGroup);
	if(it == m_setScore.end())
		return 0;
	int nAmount = it->second.size();
	for(int i = 0; i < nAmount; i++)
	{
		if(it->second[i].id == pUser->GetID())
			return i + 1;
	}
	return 0;
}

void CPKGameMgr::OnTimer(time_t tCurr)
{
	switch(m_nState)
	{
	case PKGAME_STATE_NONE:
		if(IsTime(&m_nType))
		{
			ClearScoreList();
			m_setTopGroup.clear();
			m_bTopFiveLogged	= false;
			CMsgPKGame msg;
			if(msg.Create(MSGPKGAME_START, m_nType))	RoleManager()->BroadcastMsg(&msg);
			m_nState	= PKGAME_STATE_ENTER;
			m_tmEnter.Clear();
			m_tmEnter.Startup(PKGAME_ENTER_MS);
		}
		break;
	case PKGAME_STATE_ENTER:
		if(m_tmEnter.IsActive() && !m_tmEnter.TimeOver())
			return;
		m_nState	= PKGAME_STATE_GAME;
		m_tmGame.Clear();
		m_tmGame.Startup(PKGAME_GAME_MS);
		break;
	case PKGAME_STATE_GAME:
		if(m_tmGame.IsActive() && !m_tmGame.TimeOver())
			return;
		End();
		m_nState	= PKGAME_STATE_END;
		break;
	case PKGAME_STATE_END:
		m_nState	= PKGAME_STATE_NONE;
		m_nType		= 0;
		break;
	}
}

bool CPKGameMgr::IsTime(int* pType)
{
	time_t tNow;
	time(&tNow);
	tm* pTm = localtime(&tNow);
	if(pTm->tm_mday == m_nMonthDay && pTm->tm_hour == m_nMonthHour && pTm->tm_min == m_nMonthMin)
	{
		*pType = PKGAME_TYPE_MONTH;
		return true;
	}
	if(pTm->tm_wday == m_nWeekDay && pTm->tm_hour == m_nWeekHour && pTm->tm_min == m_nWeekMin)
	{
		*pType = PKGAME_TYPE_WEEK;
		return true;
	}
	return false;
}

static const int	s_setPkGameLev[9]		= { 60, 80, 100, 124, 125, 126, 127, 128, 129 };
static const OBJID	s_setPkGameMapA[4]		= { 8761, 8762, 8763, 8764 };
static const OBJID	s_setPkGameMapB[4]		= { 8781, 8782, 8783, 8784 };
static const int	s_setPkGameUserPoint[9]	= { 100, 500, 1500, 3000, 1000, 1000, 1400, 6000, 5000 };
static const int	s_setPkGameEudPoint[9]	= { 50, 125, 375, 750, 250, 250, 350, 1500, 1250 };
static const int	s_setPkGameGroup[4]		= { 1, 2, 3, 4 };

bool CPKGameMgr::GetLevInfo(int nLev, OBJID* pidMap, int* pnUserPoint, int* pnEudPoint, int* pnGroup)
{
	*pidMap			= ID_NONE;
	*pnUserPoint	= 0;
	*pnEudPoint		= 0;
	int nRand = ::RandGet(2);

	int nIdx = -1;
	if(nLev <= s_setPkGameLev[0])
		nIdx = 0;
	else if(nLev <= s_setPkGameLev[1])
		nIdx = 1;
	else if(nLev <= s_setPkGameLev[2] && nLev > s_setPkGameLev[1])
		nIdx = 2;
	else if(nLev <= s_setPkGameLev[3] && nLev > s_setPkGameLev[2])
		nIdx = 3;
	else if(nLev <= s_setPkGameLev[4] && nLev > s_setPkGameLev[3])
		nIdx = 4;
	else if(nLev <= s_setPkGameLev[5] && nLev > s_setPkGameLev[4])
		nIdx = 5;
	else if(nLev <= s_setPkGameLev[6] && nLev > s_setPkGameLev[5])
		nIdx = 6;
	else if(nLev <= s_setPkGameLev[7] && nLev > s_setPkGameLev[6])
		nIdx = 7;
	else if(nLev >= s_setPkGameLev[8])
		nIdx = 8;
	if(nIdx < 0)
		return false;

	int nMapIdx = (nIdx < 3) ? nIdx : 3;
	*pidMap			= nRand ? s_setPkGameMapB[nMapIdx] : s_setPkGameMapA[nMapIdx];
	*pnUserPoint	= s_setPkGameUserPoint[nIdx];
	*pnEudPoint		= s_setPkGameEudPoint[nIdx];
	*pnGroup		= s_setPkGameGroup[nMapIdx];
	return true;
}

bool CPKGameMgr::JoinGame(CUser* pUser)
{
	CHECKF(pUser);
	OBJID idMap = ID_NONE;
	int nUserPoint = 0, nEudemonPoint = 0, nGroup = 0;
	if(!GetLevInfo(pUser->GetLev(), &idMap, &nUserPoint, &nEudemonPoint, &nGroup))
		return false;
	int nSecs = 0;
	if(!GetGameSecs(&nSecs))
		return false;
	if(nSecs*1000 < PKGAME_ENTER_MS)
		pUser->AttachStatus(STATUS_PKGAME_ENTER, 0, (PKGAME_ENTER_MS - nSecs*1000)/1000, 0, 0, 0, 0);
	if(!pUser->FlyToRandomPos(idMap))
	{
		pUser->DetachStatus(STATUS_PKGAME_ENTER);
		return false;
	}
	if(nGroup == PKGAME_GROUP_AMOUNT)
		AddTopGroupUser(pUser->GetID());
	pUser->m_nPkGameGroup	= nGroup;
	pUser->m_i64PkGameExp	= pUser->GetExp();
	pUser->m_nPkGameLev		= pUser->GetLev();
	if(!pUser->QueryStatus(STATUS_PKGAME_BONUS))
	{
		MK_UPLEV_INFO stUserAdjust;
		IF_OK(pUser->CalcExpPointAdjust(nUserPoint*UPLEVTIME_TO_POINT, &stUserAdjust))
			pUser->ApplyUplevInfo(&stUserAdjust);
		for(int i = 0; i < pUser->QueryEudemonPackage()->Size(); i++)
		{
			CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByIndex(i);
			if(pEudemon && pEudemon->IsAlive() && pEudemon->GetLev() < pUser->GetLev() + 9)
			{
				MK_UPLEV_INFO stEudAdjust;
				IF_OK(pEudemon->CalcExpPointAdjust(nEudemonPoint*UPLEVTIME_TO_POINT, &stEudAdjust))
					pEudemon->FillExpByAdjust(&stEudAdjust, 0);
			}
		}
		pUser->AttachStatus(STATUS_PKGAME_BONUS, 0, PKGAME_BONUS_SECS, 0, 0, 0, 0);
	}
	return true;
}
__int64 CPKGameMgr::GetGainedExp(CUser* pUser)
{
	CHECKF(pUser);
	int nLev = pUser->GetLev();
	__int64 i64Exp = pUser->GetExp();
	__int64 i64Start = pUser->m_i64PkGameExp;
	for(int i = pUser->m_nPkGameLev; i < nLev; i++)
	{
		CLevExpData* pData = LevExpSet()->QueryLevExp(pUser->GetEudemonQueryA(), i);
		IF_NOT(pData)
			return 0;
		i64Exp += pData->GetInt64(LEVEXPDATA_USRUPLEVEXP);
	}
	i64Exp -= i64Start;
	if(i64Exp > 0)
		return i64Exp;
	return 0;
}

bool CPKGameMgr::GetGameSecs(int* pnSecs)
{
	int nDay = 0, nHour = 0, nMin = 0;
	*pnSecs = 0;
	if(m_nType == PKGAME_TYPE_MONTH)
	{
		if(3 != sscanf("1 21:00", "%d %d:%d", &nDay, &nHour, &nMin))
			return false;
	}
	else if(m_nType == PKGAME_TYPE_WEEK)
	{
		if(3 != sscanf("6 21:00", "%d %d:%d", &nDay, &nHour, &nMin))
			return false;
	}
	else
		return false;

	time_t tNow;
	time(&tNow);
	tm* pNow = localtime(&tNow);
	tm tmStart;
	memset(&tmStart, 0, sizeof(tmStart));
	tmStart.tm_year		= pNow->tm_year;
	tmStart.tm_mon		= pNow->tm_mon;
	tmStart.tm_mday		= pNow->tm_mday;
	tmStart.tm_hour		= nHour;
	tmStart.tm_min		= nMin;
	tmStart.tm_isdst	= pNow->tm_isdst;
	time_t tStart = mktime(&tmStart);
	*pnSecs = 0;
	if(tNow < tStart)
		return false;
	*pnSecs = tNow - tStart;
	return true;
}

bool CPKGameMgr::OnMapTimer(CGameMap* pMap)
{
	if(!pMap)
		return false;
	if(!pMap->IsPkGameMap())
		return false;
	if(m_nState != PKGAME_STATE_GAME)
		return false;
	int nAmount = pMap->GetUserAmount(false);
	if(nAmount == 0)
		return false;

	CUser* pUser = NULL;
	CGameMap::USER_SET::iterator it = pMap->m_setUser.begin();
	for(; it != pMap->m_setUser.end(); it++)
	{
		pUser = UserManager()->GetUser(it->first);
		if(pUser)
			break;
	}
	if(!pUser)
		return false;

	int nGroup = pUser->m_nPkGameGroup;
	int usAlive = pMap->GetUserAmount(true);
	int usDead = nAmount - usAlive;
	if(nGroup >= 1 && nGroup <= PKGAME_GROUP_AMOUNT)
	{
		CMsgPKGame msg;
		IF_OK(msg.Create(MSGPKGAME_MAP_FLASH, usAlive, usDead))
		{
			SCORE_SET::iterator itScore = m_setScore.find(nGroup);
			if(itScore != m_setScore.end())
			{
				int nTop = itScore->second.size();
				if(nTop >= 3)
					nTop = 3;
				for(int i = 0; i < nTop; i++)
					msg.Append(itScore->second[i].nValue, itScore->second[i].szName);
				UserManager()->BroadcastMapMsg(pMap->GetID(), &msg);
			}
		}
	}
	return true;
}

bool CPKGameMgr::IsInTopGroup(OBJID idUser)
{
	return m_setTopGroup.find(idUser) != m_setTopGroup.end();
}

struct PKGAME_RANK
{
	OBJID	id;
	int		nSecs;
	int		nLevTotal;
};
bool CPKGameMgr::RankTopGroup(OBJID idWinner)
{
	std::vector<PKGAME_RANK>	setRank;
	TOPGROUP_SET::iterator it = m_setTopGroup.begin();
	for(; it != m_setTopGroup.end(); it++)
	{
		CUser* pUser = UserManager()->GetUser(it->first);
		if(!pUser || pUser->GetID() == idWinner || pUser->IsAlive())
			continue;
		PKGAME_RANK info;
		info.id			= pUser->GetID();
		info.nSecs		= TimeGet(TIME_SECOND) - pUser->m_dwPkGameDieTime;
		info.nLevTotal	= pUser->GetLevTotal(0);
		if(setRank.size() == 0)
			setRank.push_back(info);
		else
		{
			std::vector<PKGAME_RANK>::iterator itRank = setRank.begin();
			for(; itRank != setRank.end(); itRank++)
			{
				if(info.nSecs < itRank->nSecs || (info.nSecs == itRank->nSecs && info.nLevTotal > itRank->nLevTotal))
					break;
			}
			setRank.insert(itRank, info);
		}
	}
	m_setTopGroup.clear();

	int nRank = 1;
	int nAmount = setRank.size();
	for(int i = 0; i < nAmount; i++)
	{
		if(setRank[i].id == idWinner)
			continue;
		nRank++;
		CUser* pUser = UserManager()->GetUser(setRank[i].id);
		if(pUser)
			RewardRank(pUser, nRank);
	}
	return true;
}

bool CPKGameMgr::RewardRank(CUser* pUser, int nRank)
{
	if(!pUser)
		return false;
	switch(nRank)
	{
	case 2:
	case 3:
	case 4:
	case 5:
		GameAction()->ProcessAction(PKGAME_ACTION_RANK2 + nRank - 2, pUser, NULL, NULL, NULL, 0);
		break;
	}
	return true;
}

bool CPKGameMgr::End()
{
	int nCount = 0;
	CUserManager::Iterator pUser = UserManager()->NewEnum();
	while(pUser.Next())
	{
		DEAD_LOOP_BREAK(nCount, 10000)
		CGameMap* pMap = pUser->GetMap();
		if(pUser && pMap && pMap->IsPkGameMap())
		{
			CMsgPKGame msg;
			IF_OK(msg.Create(MSGPKGAME_END))
				pUser->SendMsg(&msg);
			pUser->SetVipRebornInPkGame(false);
		}
	}
	return true;
}

void CPKGameMgr::AddTopGroupUser(OBJID idUser)
{
	if(!idUser)
		return;
	if(m_setTopGroup.find(idUser) == m_setTopGroup.end())
		m_setTopGroup.insert(TOPGROUP_SET::value_type(idUser, idUser));
}

void CPKGameMgr::RemoveTopGroupUser(OBJID idUser)
{
	if(!idUser)
		return;
	if((int)m_setTopGroup.size() <= PKGAME_TOPFIVE && !m_bTopFiveLogged)
	{
		m_bTopFiveLogged	= true;
		TOPGROUP_SET::iterator it = m_setTopGroup.begin();
		for(; it != m_setTopGroup.end(); it++)
			::MyLogSave("gmlog/pkgametopfive", "User Id:[%u]", it->first);
	}
	TOPGROUP_SET::iterator it = m_setTopGroup.find(idUser);
	if(it != m_setTopGroup.end())
		m_setTopGroup.erase(it);
}
