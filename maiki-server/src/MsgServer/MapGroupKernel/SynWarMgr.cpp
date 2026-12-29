#include "MsgDataInfo.h"
#include "AllMsg.h"
#include "SynWarMgr.h"
#include "MapGroup.h"
#include "User.h"
#include "UserManager.h"
#include "RoleManager.h"
#include "MapManager.h"
#include "GameMap.h"
#include "Npc.h"
#include "Syndicate.h"
#include "SynManager.h"
#include "GameConfig.h"
#include "LevExp.h"
#include "Eudemon.h"
#include "T_StlSort.h"
#include "MsgSynWar.h"
struct MK_SYNWAR_SORT_GREATER
{
	bool operator() (const MK_SYNWAR_SORT& a, const MK_SYNWAR_SORT& b) const	{ return a.nNum > b.nNum; }
};
#include "MsgPos.h"
CSynWarMgr::CSynWarMgr()
{
	m_dwEndTime		= 0;
	m_dwStartTime	= 0;
	m_nStatus		= 0;
	m_bStarted		= false;
	m_idFlagNpc		= ID_NONE;
	m_idWarMap		= ID_NONE;
	m_idOwnerSyn	= ID_NONE;
	memset(m_nOwnerRect, 0, sizeof(m_nOwnerRect));
	memset(m_nEntryRect, 0, sizeof(m_nEntryRect));
	m_idReadyMap	= ID_NONE;
	m_nPart81			= 0;
	m_nPart82			= 0;
	m_btPart83		= 0;
	m_btPart84		= 0;
	m_nOtherAmount	= 0;
	m_nOwnerAmount	= 0;
	m_vecBattleLev.clear();
	m_idBroodNpc	= ID_NONE;
	m_dwPart47		= 0;
	m_dwWarSecs		= 0;
	m_idProcess		= ID_NONE;
}
#include "GameAction.h"
CSynWarMgr::~CSynWarMgr()
{
}

bool CSynWarMgr::Create(PROCESS_ID idProcess)
{
	m_idProcess	= idProcess;

	CConfigData* pData = ConfigSet()->QueryConfig(7000);
	if(!pData)
		return true;
	m_dwStartTime	= pData->GetInt(CONFIGDATA_DATA1);
	m_dwEndTime		= pData->GetInt(CONFIGDATA_DATA2);
	m_idFlagNpc		= pData->GetInt(CONFIGDATA_DATA3);

	pData = ConfigSet()->QueryConfig(7001);
	if(pData)
	{
		m_idWarMap		= pData->GetInt(CONFIGDATA_DATA5);
		m_nOwnerRect[0]	= pData->GetInt(CONFIGDATA_DATA1);
		m_nOwnerRect[1]	= pData->GetInt(CONFIGDATA_DATA2);
		m_nOwnerRect[2]	= pData->GetInt(CONFIGDATA_DATA3);
		m_nOwnerRect[3]	= pData->GetInt(CONFIGDATA_DATA4);
		LPCTSTR szDesc = pData->GetStr(CONFIGDATA_DESC);
		if(!szDesc || sscanf(szDesc, "%d %d %d %d %d %d %d %d", &m_nEntryRect[0], &m_nEntryRect[1], &m_nEntryRect[2], &m_nEntryRect[3],
								&m_nEntryRect[4], &m_nEntryRect[5], &m_nEntryRect[6], &m_nEntryRect[7]) != 8)
			LOGERROR("SynWar config error [%u].", 7001);
	}

	pData = ConfigSet()->QueryConfig(7002);
	if(pData)
	{
		m_idReadyMap	= pData->GetInt(CONFIGDATA_DATA5);
		m_nPart81			= pData->GetInt(CONFIGDATA_DATA1);
		m_nPart82			= pData->GetInt(CONFIGDATA_DATA2);
	}

	m_dwWarSecs	= 0;
	if(m_dwEndTime > m_dwStartTime)
	{
		DWORD dwStart	= (((m_dwStartTime/1000000)*24 + (m_dwStartTime/10000)%100)*60 + (m_dwStartTime%10000)/100)*60 + m_dwStartTime%100;
		DWORD dwEnd		= (((m_dwEndTime/1000000)*24 + (m_dwEndTime/10000)%100)*60 + (m_dwEndTime%10000)/100)*60 + m_dwEndTime%100;
		m_dwWarSecs	= dwEnd - dwStart;
		DWORD dwNow	= GetWeekTime();
		if(dwEnd > dwNow && dwNow > dwStart)
			m_dwWarSecs	= dwEnd - dwNow;
	}
	m_nStatus	= 0;
	m_btPart83	= 0;
	return true;
}

bool CSynWarMgr::FinishByFlag()
{
	if(!IsWarTime())
		return false;

	CNpc* pNpc = NULL;
	IRole* pRole = RoleManager()->QuerySet()->GetObj(m_idFlagNpc);
	if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		return false;

	pNpc->BroadcastScore();
	for(int i = 0; i < SynManager()->QuerySynSet()->GetAmount(); i++)
	{
		CSyndicate* pSyn = SynManager()->QuerySynSet()->GetObjByIndex(i);
		if(pSyn)
		{
			pSyn->GetSynWarScore(pNpc->GetID());
			pSyn->ClearSynWarScore(pNpc->GetID());
		}
	}

	OBJID idWinSyn = pNpc->GetSynID();
	if(idWinSyn)
	{
		pNpc->SetInt(NPCDATA_OWNERTYPE, OWNER_SYN);
		pNpc->SetSynOwnerID(idWinSyn, false);
		pNpc->GetMap()->SetSynID(idWinSyn, true);
		CSyndicate* pWinSyn = SynManager()->QuerySyndicate(idWinSyn);
		if(pWinSyn)
		{
			CMsgSynWar msgMasterName;
			IF_OK(msgMasterName.Create(MSGSYNWAR_MAPANDFLAGMASTER, idWinSyn, pWinSyn->GetStr(SYNDATA_NAME)))
			{
				IF_OK(msgMasterName.Append(idWinSyn, pWinSyn->GetStr(SYNDATA_NAME)))
					UserManager()->BroadcastMapMsg(pNpc->GetMap()->GetID(), &msgMasterName, NULL);
			}

			CMsgName msgOwner;
			IF_OK(msgOwner.CreateHead(NAMEACT_SYNWAR_IS_MAPOWNERSYNMEMBER, idWinSyn))
				UserManager()->BroadcastMsg(&msgOwner, NULL);
		}
	}

	pNpc->AddAttrib(_USERATTRIB_LIFE, pNpc->GetMaxLife(1) - pNpc->GetLife(), SYNCHRO_BROADCAST);
	if(!EndWar())
		return false;
	pNpc->SendSelfToBlock();
	m_nStatus	= 3;
	return true;
}

bool CSynWarMgr::OnFlagNpcDie()
{
	CNpc* pNpc = NULL;
	IRole* pRole = RoleManager()->QuerySet()->GetObj(m_idFlagNpc);
	if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		return false;

	int nMaxScore = 0;
	CSyndicate* pMaxSyn = NULL;
	for(int i = 0; i < SynManager()->QuerySynSet()->GetAmount(); i++)
	{
		CSyndicate* pSyn = SynManager()->QuerySynSet()->GetObjByIndex(i);
		if(pSyn)
		{
			int nScore = pSyn->GetSynWarScore(pNpc->GetID());
			pSyn->ClearSynWarScore(pNpc->GetID());
			if(nMaxScore < nScore)
			{
				nMaxScore	= nScore;
				pMaxSyn		= pSyn;
			}
		}
	}

	pNpc->SetInt(NPCDATA_OWNERTYPE, OWNER_SYN);
	pNpc->AddAttrib(_USERATTRIB_LIFE, pNpc->GetMaxLife(1) - pNpc->GetLife(), SYNCHRO_BROADCAST);
	if(pMaxSyn)
	{
		pNpc->SetInt(NPCDATA_OWNERID, pMaxSyn->GetID());
		OBJID idMap = pNpc->GetMap()->GetID();
		OBJID idMapSyn = pNpc->GetMap()->GetSynID();
		CSyndicate* pMapSyn = SynManager()->QuerySyndicate(idMapSyn);
		LPCTSTR pszMapSynName = NULL;
		if(pMapSyn)
			pszMapSynName = pMapSyn->GetStr(SYNDATA_NAME);
		CMsgSynWar msgMasterName;
		IF_OK(msgMasterName.Create(MSGSYNWAR_MAPANDFLAGMASTER, idMapSyn, pszMapSynName))
		{
			IF_OK(msgMasterName.Append(pMaxSyn->GetID(), pMaxSyn->GetStr(SYNDATA_NAME)))
				UserManager()->BroadcastMapMsg(idMap, &msgMasterName, NULL);
		}
	}
	pNpc->SendSelfToBlock();
	return true;
}

bool CSynWarMgr::EnterWar(CUser* pUser, bool bByReadyMap)
{
	if(!pUser)
		return false;
	CGameMap* pMap = pUser->GetMap();
	if(!pMap)
		return false;
	if(pMap->GetID() != m_idReadyMap)
	{
		if(pMap->IsPrisonMap() || pMap->IsInRegionType(0x8000, pUser->GetPosX(), pUser->GetPosY()) || pMap->GetID() == 8710
				|| pMap->IsSynMap() || pMap->IsPkGameMap())
			return false;
	}
	else if(bByReadyMap)
		return false;

	OBJID idOldMap = pUser->GetMapID();
	int nOldX = pUser->GetPosX();
	int nOldY = pUser->GetPosY();
	int nSide = ::RandGet(2);

	CNpc* pNpc = NULL;
	OBJID idMapSyn = ID_NONE;
	IRole* pRole = RoleManager()->QuerySet()->GetObj(m_idFlagNpc);
	if(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		idMapSyn	= pNpc->GetMap()->GetSynID();

	CSyndicate* pSyn = pUser->GetSyndicate();
	if(pSyn && idMapSyn && pSyn->GetID() == idMapSyn)
	{
		if(!pUser->FlyMapRect(m_idWarMap, m_nOwnerRect[0], m_nOwnerRect[1], m_nOwnerRect[2], m_nOwnerRect[3]))
			return false;
		if(IsWarTime())
			m_nOwnerAmount++;
	}
	else
	{
		bool bFly;
		if(nSide == 0)
			bFly	= pUser->FlyMapRect(m_idWarMap, m_nEntryRect[0], m_nEntryRect[1], m_nEntryRect[2], m_nEntryRect[3]);
		else
			bFly	= pUser->FlyMapRect(m_idWarMap, m_nEntryRect[4], m_nEntryRect[5], m_nEntryRect[6], m_nEntryRect[7]);
		if(!bFly)
			return false;
		if(IsWarTime())
			m_nOtherAmount++;
		if(pSyn)
			AddWarSyn(pSyn->GetID(), pSyn->GetStr(SYNDATA_NAME));
	}

	int nEnterType = MSGSYNWAR_ENTER_OTHER;
	if(m_idWarMap == pUser->GetMapID())
	{
		pUser->SetWarReturnPos(idOldMap, nOldX, nOldY);
		nEnterType	= MSGSYNWAR_ENTER_WARMAP;
	}
	DWORD dwEnd = (((m_dwEndTime/1000000)*24 + (m_dwEndTime/10000)%100)*60 + (m_dwEndTime%10000)/100)*60 + m_dwEndTime%100;
	DWORD dwDisSec = 0;
	DWORD dwNow = GetWeekTime();
	if(dwNow <= dwEnd)
		dwDisSec	= dwEnd - dwNow;
	char szBufferStart[1024];
	sprintf(szBufferStart, "%d", IsWarTime() ? 1 : 0);
	CMsgSynWar msgEnter;
	IF_OK(msgEnter.Create(nEnterType, dwDisSec, szBufferStart))
		pUser->SendMsg(&msgEnter);
	SendMapMaster(pUser);

	if(!IsUserAwarded(pUser->GetID()) && IsWarTime())
	{
		int nUserUplevtime = ConfigSet()->GetLevBandValue1(pUser->GetLev());
		IF_OK(nUserUplevtime > 0)
		{
			int nOldLev = pUser->GetLev();
			__int64 i64OldExp = pUser->GetExp();
			SetUserAwarded(pUser->GetID(), true);

			MK_UPLEV_INFO info;
			if(pUser->CalcExpPointAdjust(nUserUplevtime*10, &info, true))
			{
				pUser->ApplyUplevInfo(&info);
				__int64 i64Award = GetExpAward(pUser->GetEudemonQueryA(), nOldLev, i64OldExp, pUser->GetLev(), pUser->GetExp());
				pUser->SendSysMsg(_TXTATR_SYN_WAR, "You gained an Exp reward of %I64u.", i64Award);
			}

			int nAmount = pUser->GetEudemonAmount();
			for(int i = 0; i < nAmount; i++)
			{
				CEudemon* pEudemon = pUser->GetEudemonByIndex(i);
				if(pEudemon && pEudemon->IsAlive())
				{
					int nEudUplevtime = ConfigSet()->GetLevBandValue2(pEudemon->GetLev());
					if(nEudUplevtime > 0)
					{
						MK_UPLEV_INFO infoEud;
						if(pEudemon->FillExp(nEudUplevtime*10, &infoEud, 0, true))
							pEudemon->FillExpByAdjust(&infoEud, 0);
					}
				}
			}
		}
	}

	pUser->SetPkMode(PKMODE_SYNDICATE);
	pUser->SendSysMsg("To beat the bandits, catch their king! The characters with a special war mark are the 5 strongest enemies on the battlefield; suppress them with DragonMorph for Exp and gold rewards.");
	if(IsWarTime())
	{
		LPCTSTR szSynName = NULL;
		CSyndicate* pUserSyn = pUser->GetSyndicate();
		if(pUserSyn)
			szSynName	= pUserSyn->GetStr(SYNDATA_NAME);
		::MyLogSave("gmlog/synwarenter", "synwarenter [userid:%u] [synname:%s] [level:%d] [profession:%d]",
					pUser->GetID(), szSynName, pUser->GetLev(), pUser->GetProfession());
	}
	return true;
}

__int64 CSynWarMgr::GetExpAward(int nExpType, int nOldLev, __int64 i64OldExp, int nNewLev, __int64 i64NewExp)
{
	__int64 i64Exp = i64NewExp;
	for(int i = nOldLev; i < nNewLev; i++)
	{
		CLevExpData* pData = LevExpSet()->QueryLevExp(nExpType, i);
		IF_NOT(pData)
			return 0;
		i64Exp	+= pData->GetInt64(LEVEXPDATA_USRUPLEVEXP);
	}

	__int64 i64Award = i64Exp - i64OldExp;
	if(i64Award > 0)
		return i64Award;
	return 0;
}

bool CSynWarMgr::ReviveOther(CUser* pUser, CEudemon* pTarget, bool bSecond)
{
	if(!pTarget || !pUser)
		return false;
	if(pTarget->IsAlive())
		return false;
	if(!bSecond)
		GameAction()->ProcessAction(1000105, pUser, pTarget->QueryRole(), NULL, NULL, 0);
	else
		GameAction()->ProcessAction(1000107, pUser, pTarget->QueryRole(), NULL, NULL, 0);
	return true;
}

bool CSynWarMgr::ReviveSelf(CUser* pUser, bool bSecond)
{
	if(!pUser)
		return false;
	if(pUser->IsAlive())
		return false;
	if(!bSecond)
		GameAction()->ProcessAction(1000106, pUser, NULL, NULL, NULL, 0);
	else
		GameAction()->ProcessAction(1000108, pUser, NULL, NULL, NULL, 0);
	return true;
}

bool CSynWarMgr::IsWarTime()
{
	return m_nStatus == 2 || m_nStatus == 1;
}

bool CSynWarMgr::LeaveWar(CUser* pUser)
{
	if(!pUser)
		return false;
	if(!pUser->IsAlive())
		return false;
	CGameMap* pMap = pUser->GetMap();
	if(!pMap)
		return false;
	if(!pMap->IsSynMap())
		return false;
	OBJID	idMap	= pUser->GetRecordMapID();
	int		nPosX	= pUser->GetRecordPosX();
	int		nPosY	= pUser->GetRecordPosY();
	if(idMap == ID_NONE)
		return false;
	pUser->FlyMap(idMap, nPosX, nPosY);
	return true;
}

void CSynWarMgr::CountMapUser(int* pOwnerAmount, int* pOtherAmount)
{
	CGameMap* pMap = MapManager()->QueryMap(m_idWarMap, true);
	if(!pMap)
		return;
	for(CGameMap::USER_SET::iterator it = pMap->m_setUser.begin(); it != pMap->m_setUser.end(); it++)
	{
		CUser* pUser = UserManager()->GetUser(it->first);
		if(pUser)
		{
			OBJID idSyn = pUser->GetSynID();
			if(idSyn && idSyn == m_idOwnerSyn)
				(*pOwnerAmount)++;
			else
				(*pOtherAmount)++;
		}
	}
}

void CSynWarMgr::OnTimer(time_t tCurr)
{
	if(!m_bStarted)
	{
		if(!IsInWeekTime(m_dwStartTime, m_dwEndTime))
			return;
		m_bStarted	= true;
		m_nStatus	= 1;
	}

	if(m_tmScore.ToNextTime(30))
	{
		if(m_nStatus == 2)
		{
			CNpc* pNpc = NULL;
			IRole* pRole = RoleManager()->QuerySet()->GetObj(m_idFlagNpc);
			if(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				pNpc->BroadcastScore();
			if(IsKillSortChanged())
				SendKillSort();
		}
	}

	if(m_tmCount.ToNextTime(180))
	{
		if(IsWarTime())
		{
			int nOwnerAmount = 0, nOtherAmount = 0;
			CountMapUser(&nOwnerAmount, &nOtherAmount);
			m_nOwnerAmount	= nOwnerAmount;
			m_nOtherAmount	= nOtherAmount;
		}
	}

	if(m_tmBattleLev.ToNextTime(60))
	{
		if(m_nStatus == 2)
		{
			RebuildBattleLev();
			SendBattleLev();
			SendUserPos();
		}
	}

	if(m_tmUserPos.ToNextTime(8))
	{
		if(m_nStatus == 2)
			SendUserPos();
	}

	if(m_tmKillSort.ToNextTime(120))
	{
		if(m_nStatus == 2)
			SendKillSort();
	}

	switch(m_nStatus)
	{
	case 1:
		BroadcastStart();
		m_tmWar.Clear();
		m_tmWar.Startup(m_dwWarSecs);
		m_nStatus	= 2;
		break;
	case 2:
		if(!m_tmWar.IsActive() || m_tmWar.TimeOver())
		{
			FinishByTime();
			m_nStatus	= 3;
		}
		break;
	case 3:
		{
			CMsgTalk msg;
			IF_OK(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, STR_SYN_WAR_END_A, NULL, _COLOR_WHITE, _TXTATR_SYN_WAR))
				UserManager()->BroadcastMsg(&msg, NULL);
			::MyLogSave("gmlog/synwarend", "synwarend [time(YYMMDDHHMM):%u]", ::TimeGet(TIME_MINUTE));
			m_nStatus	= 0;
		}
		break;
	}
}

DWORD CSynWarMgr::GetWeekTime()
{
	time_t tNow = time(NULL);
	tm* pTm = localtime(&tNow);
	CHECKF(pTm);

	int nDay = pTm->tm_wday;
	if(nDay == 0)
		nDay	= 7;
	return ((nDay*24 + pTm->tm_hour)*60 + pTm->tm_min)*60 + pTm->tm_sec;
}

bool CSynWarMgr::IsInWeekTime(DWORD dwStart, DWORD dwEnd)
{
	time_t tNow = time(NULL);
	tm* pTm = localtime(&tNow);
	CHECKF(pTm);

	int nDay = pTm->tm_wday;
	if(nDay == 0)
		nDay	= 7;
	DWORD dwTime = ((nDay*100 + pTm->tm_hour)*100 + pTm->tm_min)*100 + pTm->tm_sec;
	return dwTime >= dwStart && dwTime < dwEnd;
}

bool CSynWarMgr::SendStart(CUser* pUser)
{
	if(!pUser)
		return false;
	SendMapMaster(pUser);
	if(!IsWarTime())
		return false;
	CGameMap* pMap = pUser->GetMap();
	if(!pMap)
		return false;
	if(pMap->IsPrisonMap() || pMap->IsInRegionType(0x8000, pUser->GetPosX(), pUser->GetPosY()) || pMap->GetID() == 8710
			|| pMap->GetID() == m_idReadyMap || pMap->IsPkGameMap())
		return false;

	CMsgSynWar msgStart;
	SYN_WAR_SCORE_INFO info[1];
	memset(info, 0, sizeof(info));
	CNpc* pNpc = NULL;
	OBJID idMapSyn = ID_NONE;
	IRole* pRole = RoleManager()->QuerySet()->GetObj(m_idFlagNpc);
	if(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		idMapSyn	= pNpc->GetMap()->GetSynID();
	CSyndicate* pSyn = SynManager()->QuerySyndicate(idMapSyn);
	if(pSyn)
	{
		info[0].dwData	= idMapSyn;
		SafeCopy(info[0].szName, pSyn->GetStr(SYNDATA_NAME), _MAX_NAMESIZE);
	}
	IF_OK(msgStart.Create(MSGSYNWAR_START, info[0].dwData, info[0].szName))
		pUser->SendMsg(&msgStart);
	SendMapMaster(pUser);
	return true;
}

bool CSynWarMgr::BroadcastStart()
{
	CNpc* pNpc = NULL;
	OBJID idMapSyn = ID_NONE;
	IRole* pRole = RoleManager()->QuerySet()->GetObj(m_idFlagNpc);
	if(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		idMapSyn	= pNpc->GetMap()->GetSynID();
	CMsgSynWar msgStart;
	SYN_WAR_SCORE_INFO info[1];
	memset(info, 0, sizeof(info));
	CSyndicate* pSyn = SynManager()->QuerySyndicate(idMapSyn);
	if(pSyn)
	{
		info[0].dwData	= idMapSyn;
		SafeCopy(info[0].szName, pSyn->GetStr(SYNDATA_NAME), _MAX_NAMESIZE);
	}
	IF_OK(msgStart.Create(MSGSYNWAR_START, info[0].dwData, info[0].szName))
		UserManager()->BroadcastMsg(&msgStart, NULL);
	return true;
}

bool CSynWarMgr::FinishByTime()
{
	CNpc* pNpc = NULL;
	IRole* pRole = RoleManager()->QuerySet()->GetObj(m_idFlagNpc);
	if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		return false;
	CGameMap* pMap = pNpc->GetMap();
	if(!pMap)
		return false;

	pNpc->AddAttrib(_USERATTRIB_LIFE, pNpc->GetMaxLife(1) - pNpc->GetLife(), SYNCHRO_BROADCAST);
	OBJID idMapSyn = pMap->GetSynID();
	if(idMapSyn)
	{
		pNpc->SetInt(NPCDATA_OWNERTYPE, OWNER_SYN);
		pNpc->SetSynOwnerID(idMapSyn, false);
	}
	return EndWar();
}

bool CSynWarMgr::EndWar()
{
	CNpc* pNpc = NULL;
	IRole* pRole = RoleManager()->QuerySet()->GetObj(m_idFlagNpc);
	if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		return false;
	pNpc->BroadcastScore();
	if(!pNpc->GetMap())
		return false;

	char szMsg[1024];
	OBJID idSyn = pNpc->GetSynID();
	CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
	if(pSyn)
		sprintf(szMsg, "%s /rank9999 is the winner of this /rank9999 war, above all rivals! Invincible!", pSyn->GetStr(SYNDATA_NAME));
	else
		strcpy(szMsg, "The Legion war is over. No Legion has won the Legion war this week.");
	CMsgTalk msg;
	IF_OK(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, _COLOR_WHITE, _TXTATR_GM))
		UserManager()->BroadcastMsg(&msg, NULL);

	CMsgSynWar msgEnd;
	IF_NOT(msgEnd.Create(MSGSYNWAR_END))
		return false;
	for(CRoleSet::Iterator pTarget = RoleManager()->QuerySet()->NewEnum(); pTarget.Next(); )
	{
		if(pTarget && pTarget->GetMap()->GetID() == pNpc->GetMapID())
		{
			pTarget->ClrAttackTarget();
			CUser* pUser = NULL;
			if(pTarget->QueryObj(OBJ_USER, IPP_OF(pUser)))
			{
				pUser->SendMsg(&msgEnd);
				pUser->LogSynWarKill();
				pUser->LogSynWarBeKill();
			}
		}
	}
	return true;
}

bool CSynWarMgr::SendMapMaster(CUser* pUser)
{
	if(!pUser)
		return false;
	CGameMap* pMap = pUser->GetMap();
	if(!pMap || !pMap->IsSynMap())
		return false;
	CNpc* pNpc = NULL;
	IRole* pRole = RoleManager()->QuerySet()->GetObj(m_idFlagNpc);
	if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		return false;

	char szMapSynName[_MAX_NAMESIZE];
	char szFlagSynName[_MAX_NAMESIZE];
	strcpy(szMapSynName, "");
	strcpy(szFlagSynName, "");
	OBJID idFlagSyn = pNpc->GetInt(NPCDATA_OWNERID);
	CSyndicate* pFlagSyn = SynManager()->QuerySyndicate(idFlagSyn);
	if(pFlagSyn)
		SafeCopy(szFlagSynName, pFlagSyn->GetStr(SYNDATA_NAME), _MAX_NAMESIZE);
	OBJID idMapSyn = pMap->GetOwnerID();
	CSyndicate* pMapSyn = SynManager()->QuerySyndicate(idMapSyn);
	if(pMapSyn)
		SafeCopy(szMapSynName, pMapSyn->GetStr(SYNDATA_NAME), _MAX_NAMESIZE);
	CMsgSynWar msgMasterName;
	IF_OK(msgMasterName.Create(MSGSYNWAR_MAPANDFLAGMASTER, idMapSyn, szMapSynName))
	{
		IF_OK(msgMasterName.Append(idFlagSyn, szFlagSynName))
			pUser->SendMsg(&msgMasterName);
	}
	return true;
}

bool CSynWarMgr::UpdateKillSort(CUser* pUser)
{
	if(!pUser)
		return false;

	int nAmount = m_vecSort.size();
	for(int i = 0; i < nAmount; i++)
	{
		if(m_vecSort[i].idUser == pUser->GetID())
		{
			m_vecSort[i].nNum	= pUser->GetSynWarKill();
			StlSort(m_vecSort.begin(), m_vecSort.end(), MK_SYNWAR_SORT_GREATER());
			return true;
		}
	}

	MK_SYNWAR_SORT info;
	LPCTSTR szName	= pUser->GetName();
	info.nNum		= pUser->GetSynWarKill();
	info.idUser		= pUser->GetID();
	memset(info.szName, 0, sizeof(info.szName));
	if(szName)
		SafeCopy(info.szName, szName, _MAX_NAMESIZE);
	m_vecSort.push_back(info);
	StlSort(m_vecSort.begin(), m_vecSort.end(), MK_SYNWAR_SORT_GREATER());
	if(m_vecSort.size() > 5)
		m_vecSort.pop_back();
	return true;
}

void CSynWarMgr::SendKillSort()
{
	bool bSend = false;
	CMsgSynWar msg;
	m_setSortSent.clear();
	for(int i = 0; i < m_vecSort.size(); i++)
	{
		m_setSortSent.push_back(m_vecSort[i].idUser);
		if(i == 0)
		{
			IF_NOT(msg.Create(MSGSYNWAR_KILL_SORT, m_vecSort[i].nNum, m_vecSort[i].szName))
				return;
			bSend	= true;
		}
		else
		{
			IF_NOT(msg.Append(m_vecSort[i].nNum, m_vecSort[i].szName))
				return;
		}
	}
	if(bSend)
	{
		CNpc* pNpc = NULL;
		IRole* pRole = RoleManager()->QuerySet()->GetObj(m_idFlagNpc);
		if(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
			UserManager()->BroadcastMapMsg(pNpc->GetMap()->GetID(), &msg, NULL);
	}
}

bool CSynWarMgr::IsKillSortChanged()
{
	int nAmount = m_vecSort.size();
	if(nAmount == 0)
		return false;
	if(m_setSortSent.size() != nAmount)
		return true;
	for(int i = 0; i < nAmount; i++)
	{
		if(m_vecSort[i].idUser != m_setSortSent[i])
			return true;
	}
	return false;
}

void CSynWarMgr::AddWarSyn(OBJID idSyn, LPCTSTR szName)
{
	if(!idSyn || !szName)
		return;
	int nAmount = m_setWarSyn.size();
	for(int i = 0; i < nAmount; i++)
	{
		MK_SYNWAR_SYN* pInfo = GetWarSynByIndex(i);
		if(pInfo && pInfo->idSyn == idSyn)
			return;
	}

	MK_SYNWAR_SYN info;
	info.idSyn	= idSyn;
	SafeCopy(info.szName, szName, _MAX_NAMESIZE);
	m_setWarSyn.push_back(info);
}

MK_SYNWAR_SYN* CSynWarMgr::GetWarSynByIndex(int nIndex)
{
	if(nIndex < m_setWarSyn.size())
		return &m_setWarSyn[nIndex];
	return NULL;
}

bool CSynWarMgr::SendAllyName(CUser* pUser)
{
	if(!pUser || !IsWarTime())
		return false;

	CNpc* pNpc = NULL;
	IRole* pRole = RoleManager()->QuerySet()->GetObj(m_idFlagNpc);
	if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		return false;
	OBJID idMapSyn = pNpc->GetMap()->GetSynID();
	if(!idMapSyn)
		return false;
	CSyndicate* pSyn = SynManager()->QuerySyndicate(idMapSyn);
	if(!pSyn)
		return false;

	CMsgName msgAlly;
	IF_NOT(msgAlly.Create(NAMEACT_SYNWAR_ALLY_SYNNAME, pSyn->GetStr(SYNDATA_NAME)))
		return false;
	pUser->SendMsg(&msgAlly);
	return true;
}

bool CSynWarMgr::SendEnemyNames(CUser* pUser, int nPage)
{
	if(!pUser || !IsWarTime())
		return false;
	int nAmount = m_setWarSyn.size();
	if(!nAmount)
		return false;

	int nFrom = nPage*5;
	if(nFrom >= nAmount)
		nFrom	= nAmount;
	int nTo = nPage*5 + 5;
	if(nTo >= nAmount)
		nTo		= nAmount;

	bool bSend = false;
	CMsgName msg;
	IF_NOT(msg.CreateHead(NAMEACT_SYNWAR_ENEMY_SYNNAME, nAmount))
		return false;
	for(int i = nFrom; i < nTo; i++)
	{
		MK_SYNWAR_SYN* pInfo = GetWarSynByIndex(i);
		if(pInfo)
		{
			IF_NOT(msg.AppendStr(pInfo->szName))
				return false;
			bSend	= true;
		}
	}
	if(bSend)
		pUser->SendMsg(&msg);
	return true;
}

bool CSynWarMgr::IsUserAwarded(OBJID idUser)
{
	std::map<OBJID, DWORD>::iterator it = m_mapAward.find(idUser);
	if(it != m_mapAward.end())
		return it->second != 0;
	return false;
}

void CSynWarMgr::SetUserAwarded(OBJID idUser, DWORD dwFlag)
{
	std::map<OBJID, DWORD>::iterator it = m_mapAward.find(idUser);
	if(it != m_mapAward.end())
		it->second	= dwFlag;
	else
		m_mapAward.insert(std::map<OBJID, DWORD>::value_type(idUser, dwFlag));
}

OBJID CSynWarMgr::GetSynMapOccupySynID()
{
	if(!m_idWarMap)
		return ID_NONE;
	CGameMap* pMap = MapManager()->QueryMap(m_idWarMap, true);
	if(!pMap)
		return ID_NONE;
	return pMap->GetSynID();
}

void CSynWarMgr::SetWarNpc(OBJID idNpc, OBJID idOwnerSyn)
{
	m_idFlagNpc		= idNpc;
	m_idOwnerSyn	= idOwnerSyn;
}

bool CSynWarMgr::QuerySynWarScore(CUser* pUser)
{
	if(!pUser)
		return false;
	CSyndicate* pSyn = pUser->GetSyndicate();
	if(!pSyn)
		return false;
	DWORD dwScore = pSyn->GetSynWarScore(m_idFlagNpc);
	CMsgSynWar msg;
	IF_OK(msg.Create(MSGSYNWAR_QUERY_SYNWAR_SCORE, dwScore, NULL))
		pUser->SendMsg(&msg);
	return true;
}
void CSynWarMgr::RebuildBattleLev()
{
	if(!IsWarTime())
		return;

	m_vecBattleLev.clear();
	for(CRoleSet::Iterator pRole = RoleManager()->QuerySet()->NewEnum(); pRole.Next(); )
	{
		CUser* pUser = NULL;
		if(pRole && pRole->GetMap()->GetID() == m_idWarMap && pRole->QueryObj(OBJ_USER, IPP_OF(pUser)))
			AddBattleLev(pUser->GetID(), pUser->GetSynID(), pUser->GetLevTotal(0));
	}
}

void CSynWarMgr::SendBattleLev()
{
	CMsgDataInfo msg;
	IF_NOT(msg.Create(MSGDATAINFO_SYNWAR_USER_BATTLEV))
		return;
	int nAmount = m_vecBattleLev.size();
	if(nAmount == 0)
		return;
	for(int i = 0; i < nAmount; i++)
	{
		IF_NOT(msg.Append(m_vecBattleLev[i].idUser, m_vecBattleLev[i].idSyn, m_vecBattleLev[i].nBattleLev))
			return;
	}
	UserManager()->BroadcastMapMsg(m_idWarMap, &msg, NULL);
}

void CSynWarMgr::SendUserPos()
{
	CMsgPos msg;
	IF_NOT(msg.Create(MSGPOS_SYNWAR_USER_POS))
		return;
	int nAmount = m_vecBattleLev.size();
	if(nAmount == 0)
		return;
	for(int i = 0; i < nAmount; i++)
	{
		CUser* pUser = UserManager()->GetUser(m_vecBattleLev[i].idUser);
		if(!pUser)
			continue;
		IF_NOT(msg.Append(pUser->GetID(), pUser->GetPosX(), pUser->GetPosY()))
			return;
	}
	UserManager()->BroadcastMapMsg(m_idWarMap, &msg, NULL);
}

void CSynWarMgr::AddBattleLev(OBJID idUser, OBJID idSyn, int nBattleLev)
{
	MK_SYNWAR_BATTLELEV info;
	info.idUser		= idUser;
	info.idSyn		= idSyn;
	info.nBattleLev	= nBattleLev;

	int nAmount = m_vecBattleLev.size();
	if(nAmount == 0)
	{
		m_vecBattleLev.push_back(info);
		return;
	}

	int nPos = -1;
	for(int i = nAmount-1; i >= 0; i--)
	{
		if(m_vecBattleLev[i].nBattleLev >= nBattleLev)
			break;
		nPos	= i;
	}
	if(nPos >= 0)
	{
		m_vecBattleLev.insert(m_vecBattleLev.begin() + nPos, info);
		if(nAmount >= 10)
			m_vecBattleLev.pop_back();
	}
	else if(nAmount < 10)
		m_vecBattleLev.push_back(info);
}

bool CSynWarMgr::SendLeaderBattleLev(CUser* pUser)
{
	if(!pUser)
		return false;
	CGameMap* pMap = MapManager()->QueryMap(m_idWarMap, true);
	if(!pMap)
		return false;
	OBJID idMapSyn = pMap->GetSynID();
	if(!idMapSyn)
		return false;
	CSyndicate* pSyn = SynManager()->QuerySyndicate(idMapSyn);
	if(!pSyn)
		return false;

	char szLeaderName[_MAX_NAMESIZE];
	strcpy(szLeaderName, "");
	int nBattleLev = 0;
	OBJID idLeader = pSyn->GetLeaderID();
	CUser* pLeader = UserManager()->GetUser(idLeader);
	if(pLeader)
	{
		SafeCopy(szLeaderName, pLeader->GetName(), _MAX_NAMESIZE);
		nBattleLev	= pLeader->GetLevTotal(0);
	}
	else
	{
		SYNMEMBER_INFO* pInfo = pSyn->QueryMemberSet()->GetById(idLeader);
		if(pInfo)
			SafeCopy(szLeaderName, pInfo->szName, _MAX_NAMESIZE);
	}

	CMsgName msg;
	IF_OK(msg.Create(NAMEACT_QUERY_SYNLEADER_BATTLELEV, szLeaderName, nBattleLev))
	{
		pUser->SendMsg(&msg);
		return true;
	}
	return false;
}

void CSynWarMgr::SendNpcBrood(CUser* pUser)
{
	if(!pUser || !m_idFlagNpc || !m_idBroodNpc)
		return;
	CNpc* pFlagNpc = NULL;
	IRole* pRole = RoleManager()->QuerySet()->GetObj(m_idFlagNpc);
	if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pFlagNpc)))
		return;
	CNpc* pBroodNpc = NULL;
	pRole = RoleManager()->QuerySet()->GetObj(m_idBroodNpc);
	if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pBroodNpc)))
		return;

	char szBuf[1024];
	sprintf(szBuf, "%d", pBroodNpc->GetLife());
	CMsgName msg;
	IF_OK(msg.Create(NAMEACT_SYNWAR_NPC_BROOD, szBuf, pFlagNpc->GetLife()))
		pUser->SendMsg(&msg);
}
