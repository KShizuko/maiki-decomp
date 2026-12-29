#include "Item.h"
#include "windows.h"
#include <algorithm>
#include "FamilyFightMgr.h"
#include "MapGroup.h"
#include "MapManager.h"
#include "GameMap.h"
#include "User.h"
#include "UserManager.h"
#include "RoleManager.h"
#include "Npc.h"
#include "Family.h"
#include "FamilyAttr.h"
#include "FamilyMgr.h"
#include "MsgTalk.h"
#define	FAMILY_ID_OF(pUser)		((pUser)->QueryFamilyAttr() ? (pUser)->QueryFamilyAttr()->GetFamilyID() : ID_NONE)
const int	FAMILYMAP_OWNERTYPE		= 3;
#include "MsgFamily.h"
MYHEAP_IMPLEMENTATION(CFightMap,s_heap)
CFightMap::CFightMap(OBJID idMap, int nMapLev, OBJID idNpc, OBJID idFamily)
{
	m_idMap			= idMap;
	m_nMapLev		= nMapLev;
	m_idNpc			= idNpc;
	m_idOwnerFamily	= idFamily;
	m_idVictor		= ID_NONE;
}
#include "LevExp.h"
CFightMap::~CFightMap()
{
	ClearChallenger();
}
#include "GameConfig.h"
bool CFightMap::AddChallenger(OBJID idFamily)
{
	if(IsChallenger(idFamily))
		return false;
	m_setChallenger.push_back(idFamily);
	return true;
}

bool CFightMap::DelChallenger(OBJID idFamily)
{
	CHALLENGER_SET::iterator it = std::find(m_setChallenger.begin(), m_setChallenger.end(), idFamily);
	if(it == m_setChallenger.end())
		return false;
	m_setChallenger.erase(it);
	return true;
}

void CFightMap::SendStartNotice()
{
	int nAmount = m_setChallenger.size();
	if(nAmount == 0)
		return;

	CGameMap* pMap = MapManager()->GetGameMap(m_idMap, true);
	CHECK(pMap);

	char szMsg[1024];
	LPCTSTR pszMapName = pMap->GetName();
	sprintf(szMsg, "The family war for %s will begin at 20:30. Challengers and occupants, get ready for battle!", pszMapName ? pszMapName : "");
	for(int i = 0; i < nAmount; i++)
	{
		CFamily* pFamily = FamilyMgr()->QueryFamily(m_setChallenger[i]);
		if(pFamily)
			pFamily->BroadcastFamilyMsg(szMsg, NULL);
	}

	CFamily* pFamily = FamilyMgr()->QueryFamily(m_idOwnerFamily);
	if(pFamily)
		pFamily->BroadcastFamilyMsg(szMsg, NULL);
}

void CFightMap::SendJoinChallenge()
{
	int nAmount = m_setChallenger.size();
	if(nAmount <= 0 || IsSystemTruce())
		return;

	CGameMap* pMap = MapManager()->GetGameMap(m_idMap, true);
	CHECK(pMap);
	CMsgFamily msg;
	CHECK(msg.Create(actionFamilyJoinMapChallenge, this->GetMapID(), 0));
	for(int i = 0; i < nAmount; i++)
	{
		CFamily* pFamily = FamilyMgr()->QueryFamily(m_setChallenger[i]);
		if(pFamily)
			pFamily->BroadcastMsg(&msg, NULL);
	}
	CFamily* pOwner = FamilyMgr()->QueryFamily(m_idOwnerFamily);
	if(pOwner && pOwner->GetMapID(1) == ID_NONE)
		pOwner->BroadcastMsg(&msg, NULL);
}

bool CFightMap::IsChallenger(OBJID idFamily)
{
	return std::find(m_setChallenger.begin(), m_setChallenger.end(), idFamily) != m_setChallenger.end();
}

bool CFightMap::HasOtherChallengerInMap(CGameMap* pMap, CUser* pUser)
{
	CHECKF(pUser);
	CHECKF(pMap);

	for(CGameMap::USER_SET::iterator it = pMap->m_setUser.begin(); it != pMap->m_setUser.end(); it++)
	{
		OBJID idUser = it->first;
		if(idUser == pUser->GetID())
			continue;
		CUser* pTarget = UserManager()->GetUser(idUser);
		if(!pTarget || !pTarget->IsAlive())
			continue;
		if(!pTarget->QueryFamilyAttr() || pTarget->QueryFamilyAttr()->GetFamilyID() == ID_NONE)
			continue;
		if(FAMILY_ID_OF(pTarget) == FAMILY_ID_OF(pUser))
			continue;
		if(pTarget->QueryFamilyAttr())
		{
			CFamily* pFamily = pTarget->QueryFamilyAttr()->QueryFamily();
			if(pFamily && pFamily->GetMapID(0) == ID_NONE && m_idMap == pFamily->GetMapID(1))
				return true;
		}
	}
	return false;
}

bool CFightMap::HasFamilyMemberInMap(CGameMap* pMap, OBJID idFamily)
{
	CHECKF(pMap);
	if(idFamily == ID_NONE)
		return false;

	for(CGameMap::USER_SET::iterator it = pMap->m_setUser.begin(); it != pMap->m_setUser.end(); it++)
	{
		CUser* pTarget = UserManager()->GetUser(it->first);
		if(pTarget && pTarget->IsAlive() && FAMILY_ID_OF(pTarget) == idFamily)
			return true;
	}
	return false;
}

OBJID CFightMap::SelectVictor(CGameMap* pMap)
{
	CHECKF(pMap);

	typedef std::map<OBJID, int>	FAMILY_COUNT;
	FAMILY_COUNT	setFamily;
	CUser*	pBestUser = NULL;
	CGameMap::USER_SET::iterator it;
	for(it = pMap->m_setUser.begin(); it != pMap->m_setUser.end(); it++)
	{
		CUser* pUser = UserManager()->GetUser(it->first);
		CFamily* pFamily = pUser->QueryFamilyAttr() ? pUser->QueryFamilyAttr()->QueryFamily() : NULL;
		if(!pUser || !pUser->IsAlive() || !pFamily || pFamily->GetMapID(0) != ID_NONE || m_idMap != pFamily->GetMapID(1))
			continue;

		if(pBestUser == NULL)
		{
			pBestUser = pUser;
			setFamily[FAMILY_ID_OF(pUser)] = 0;
		}
		else
		{
			if(pUser->GetLevTotal(0) < pBestUser->GetLevTotal(0))
				continue;
			if(pUser->GetLevTotal(0) > pBestUser->GetLevTotal(0))
			{
				pBestUser = pUser;
				setFamily.clear();
			}
			setFamily[FAMILY_ID_OF(pUser)] = 0;
		}
	}

	OBJID idVictor = ID_NONE;
	if(setFamily.size() > 1)
	{
		for(it = pMap->m_setUser.begin(); it != pMap->m_setUser.end(); it++)
		{
			CUser* pUser = UserManager()->GetUser(it->first);
			if(pUser && pUser->IsAlive() && pUser->QueryFamilyAttr() && pUser->QueryFamilyAttr()->GetFamilyID() != ID_NONE
					&& setFamily.find(FAMILY_ID_OF(pUser)) != setFamily.end())
				setFamily[FAMILY_ID_OF(pUser)]++;
		}

		int nMax = 0;
		for(FAMILY_COUNT::iterator iter = setFamily.begin(); iter != setFamily.end(); iter++)
		{
			if(idVictor == ID_NONE || iter->second > nMax || (iter->second == nMax && ::RandGet(100, false) > 50))
			{
				idVictor	= iter->first;
				nMax		= iter->second;
			}
		}
	}
	else if(pBestUser)
	{
		idVictor = FAMILY_ID_OF(pBestUser);
	}
	return idVictor;
}

bool CFightMap::JudgeVictor(CGameMap* pMap, CUser* pUser, bool bTimeUp)
{
	CHECKF(pUser);
	CHECKF(pMap);
	CHECKF(pMap->GetID() == this->m_idMap);
	CHECKF(pMap->IsFamilyMap());

	if(!pUser->IsAlive())
		return false;
	if(m_idVictor != ID_NONE)
		return true;

	OBJID idUserFamily = FAMILY_ID_OF(pUser);
	DEBUG_TRY
	bool bOwner = (idUserFamily == m_idOwnerFamily);
	bool bOwnerIn = bOwner || HasFamilyMemberInMap(pMap, m_idOwnerFamily);
	OBJID idWinner = ID_NONE;
	if(!bTimeUp)
	{
		if(bOwnerIn)
		{
			if(!bOwner)
				return false;
			if(HasOtherChallengerInMap(pMap, pUser))
				return false;
			idWinner = m_idOwnerFamily;
		}
		else
		{
			if(HasOtherChallengerInMap(pMap, pUser))
				return false;
			CFamily* pFamily = pUser->QueryFamilyAttr() ? pUser->QueryFamilyAttr()->QueryFamily() : NULL;
			if(pFamily && pFamily->GetMapID(0) == ID_NONE && m_idMap == pFamily->GetMapID(1))
				idWinner = idUserFamily;
			else
				idWinner = m_idOwnerFamily;
		}
	}
	else
	{
		if(bOwnerIn)
			idWinner = m_idOwnerFamily;
		else
		{
			idWinner = SelectVictor(pMap);
			if(idWinner == ID_NONE)
				idWinner = m_idOwnerFamily;
			else
			{
				CFamily* pFamily = FamilyMgr()->QueryFamily(idWinner);
				if(pFamily && pFamily->GetMapID(0) != ID_NONE)
					idWinner = m_idOwnerFamily;
			}
		}
	}

	if(idWinner == ID_NONE)
		return false;
	EndFight(pMap, idWinner);
	return true;
	DEBUG_CATCH2("CFightMap::JudgeVictor() mapid[%u]", m_idMap)
	return false;
}

void CFightMap::EndFight(CGameMap* pMap, OBJID idWinner)
{
	CHECK(pMap);
	if(m_idVictor != ID_NONE)
		return;

	CNpc* pNpc = NULL;
	DEBUG_TRY
	IRole* pRole = RoleManager()->QueryDynNpcByRecordID(m_idNpc);
	IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		return;

	m_idVictor = idWinner;
	bool bDefended = (idWinner == m_idOwnerFamily);
	CFamily* pOldFamily = FamilyMgr()->QueryFamily(m_idOwnerFamily);
	char szName[_MAX_NAMESIZE] = "";
	char szMsg[1024] = "";
	if(bDefended)
	{
		if(pOldFamily)
		{
			SafeCopy(szName, pOldFamily->GetStr(FAMILYDATA_family_name), _MAX_NAMESIZE);
			sprintf(szMsg, "The %s family has defended its occupation of %s.", pOldFamily->GetStr(FAMILYDATA_family_name), pMap->GetName());
		}
	}
	else
	{
		if(pOldFamily)
		{
			pOldFamily->SetInt(FAMILYDATA_FAMILY_MAP, 0, false, false);
			pOldFamily->SetInt(FAMILYDATA_CHALLENGE_MAP, 0, false, false);
		}
		CFamily* pNewFamily = FamilyMgr()->QueryFamily(idWinner);
		if(pNewFamily)
		{
			SafeCopy(szName, pNewFamily->GetStr(FAMILYDATA_family_name), _MAX_NAMESIZE);
			pNewFamily->SetInt(FAMILYDATA_TRUCE, 0, false, false);
			pNewFamily->SetMapID(m_idMap, 0, true, true);
			sprintf(szMsg, "The %s family has won the occupation of %s.", pNewFamily->GetStr(FAMILYDATA_family_name), pMap->GetName());
		}
	}

	__int64 nIncome = 0;
	if(m_idOwnerFamily != ID_NONE)
		nIncome = pNpc->GetFamilyIncome(m_idOwnerFamily);
	::MyLogSave("gmlog/family", "Challenged map[id=%u, name=%s], winning family[id=%u, name=%s], former owner family[id=%u, name=%s], win time[%u], LogType=%d ",
			m_idMap, GetMapName(), m_idVictor, szName, m_idOwnerFamily, GetOwnerName(), ::TimeGet(TIME_MINUTE), 2);

	if(!bDefended)
	{
		OBJID idOldOwner = pNpc->GetInt(NPCDATA_OWNERID);
		CFamily* pOldOwner = FamilyMgr()->QueryFamily(idOldOwner);
		if((pOldOwner && pOldOwner->GetMapID(0) != ID_NONE) || nIncome <= 0)
		{
			::MyLogSave("syslog/FamilyMap", "map[id=%u, name=%s], old[id=%u, name=%s, income=%I64d, family_map=%u], new[id=%u, name=%s], time[%u], %s",
					m_idMap, GetMapName(), idOldOwner, pNpc->GetStr(NPCDATA_OWNER_NAME), nIncome, pOldOwner ? pOldOwner->GetMapID(0) : ID_NONE,
					idWinner, szName, ::TimeGet(TIME_MINUTE), "CFightMap::EndFight()");
			if(pOldOwner)
			{
				pOldOwner->SetInt(FAMILYDATA_TRUCE, 0, false, false);
				pOldOwner->SetMapID(ID_NONE, 0, true, true);
			}
		}

		pNpc->SetInt(NPCDATA_TASK7, ::TimeGet(TIME_MINUTE));
		pNpc->SetStr(NPCDATA_OWNER_NAME, szName, _MAX_NAMESIZE);
		pNpc->SetInt(NPCDATA_OWNERID, idWinner);
		pNpc->SetInt(NPCDATA_OWNERTYPE, FAMILYMAP_OWNERTYPE, true);
	}

	if(m_idOwnerFamily != ID_NONE && nIncome > 0)
		pNpc->AddFamilyIncome(m_idOwnerFamily, -nIncome);

	if(strlen(szMsg) > 0)
		RoleManager()->BroadcastMsg(szMsg, NULL);

	if(pOldFamily && nIncome > 0)
	{
		pOldFamily->AddMoney(nIncome, true, true);
		char szBuf[1024];
		sprintf(szBuf, bDefended ? "The family war is over. The family fund gained %I64d as a reward from the challenge fees." : "The family war is over. The family fund gained %I64d as compensation from the challenge fees.", nIncome);
		pOldFamily->BroadcastFamilyMsg(szBuf, NULL);
	}
	DEBUG_CATCH2("CFightMap::EndFight() mapid[%u]", m_idMap)

	ClearChallengeMap();
	Reset();
}

void CFightMap::ClearChallenger()
{
	m_setChallenger.clear();
}

void CFightMap::ClearChallengeMap()
{
	int nAmount = m_setChallenger.size();
	for(int i = 0; i < nAmount; i++)
	{
		CFamily* pFamily = FamilyMgr()->QueryFamily(m_setChallenger[i]);
		if(pFamily && pFamily->GetMapID(1) != ID_NONE)
			pFamily->SetMapID(ID_NONE, 1, true, true);
	}
}

void CFightMap::Reset()
{
	ClearChallenger();
	if(m_idVictor != ID_NONE)
	{
		SetOccupyFamily(m_idVictor);
		m_idVictor = ID_NONE;
	}
}

bool CFightMap::EnterMap(CUser* pUser)
{
	CHECKF(pUser);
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
	if(!pMap->IsRecordDisable() && !pMap->IsInRegionType(0x100, pUser->GetPosX(), pUser->GetPosY()))
		pUser->SetRecordPos(pUser->GetMapID(), pUser->GetPosX(), pUser->GetPosY(), false);
	return pUser->FlyToRandomPos(m_idMap);
}

bool CFightMap::OccupyDirect(CFamily* pFamily)
{
	CHECKF(pFamily);
	if(m_idOwnerFamily != ID_NONE)
		return false;

	CNpc* pNpc = NULL;
	DEBUG_TRY
	IRole* pRole = RoleManager()->QueryDynNpcByRecordID(m_idNpc);
	IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		return false;

	pNpc->SetInt(NPCDATA_TASK7, ::TimeGet(TIME_MINUTE));
	pNpc->SetStr(NPCDATA_OWNER_NAME, pFamily->GetStr(FAMILYDATA_family_name), _MAX_NAMESIZE);
	pNpc->SetInt(NPCDATA_OWNERID, pFamily->GetID());
	pNpc->SetInt(NPCDATA_OWNERTYPE, FAMILYMAP_OWNERTYPE, true);
	SetOccupyFamily(pFamily->GetID());
	pFamily->SetInt(FAMILYDATA_TRUCE, 0, false, false);
	pFamily->SetMapID(m_idMap, 0, true, true);

	char szMsg[1024];
	LPCTSTR pszMapName = GetMapName();
	sprintf(szMsg, "The family leader has occupied %s.", pszMapName ? pszMapName : "");
	pFamily->BroadcastFamilyMsg(szMsg, NULL);
	DEBUG_CATCH2("CFightMap::OccupyDirect() mapid[%u]", m_idMap)
	return true;
}

bool CFightMap::CancleOccupy(CUser* pUser)
{
	CHECKF(pUser);
	CFamily* pFamily = pUser->QueryFamilyAttr() ? pUser->QueryFamilyAttr()->QueryFamily() : NULL;
	if(!pFamily)
		return false;
	if(pFamily->GetMapID(0) != m_idMap)
		return false;
	if(m_idOwnerFamily == ID_NONE)
		return false;

	CNpc* pNpc = NULL;
	DEBUG_TRY
	IRole* pRole = RoleManager()->QueryDynNpcByRecordID(m_idNpc);
	IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		return false;

	pNpc->SetInt(NPCDATA_TASK6, ::TimeGet(TIME_MINUTE));
	pNpc->SetInt(NPCDATA_TASK7, 0);
	pNpc->SetStr(NPCDATA_OWNER_NAME, "", _MAX_NAMESIZE);
	pNpc->SetInt(NPCDATA_OWNERID, ID_NONE);
	pNpc->SetInt(NPCDATA_OWNERTYPE, OWNER_NONE, true);
	m_idOwnerFamily = ID_NONE;
	pFamily->SetInt(FAMILYDATA_TRUCE, 0, false, false);
	pFamily->SetMapID(ID_NONE, 0, true, true);

	LPCTSTR pszMapName = GetMapName();
	char szMsg[1024];
	memset(szMsg, 0, sizeof(szMsg));
	sprintf(szMsg, "Family leader %s has abandoned the family's occupation of %s.", pUser->GetName(), pszMapName);
	pFamily->BroadcastFamilyMsg(szMsg, NULL);

	memset(szMsg, 0, sizeof(szMsg));
	sprintf(szMsg, "The %s family has abandoned its occupation of %s. %s now has no occupant.", pFamily->GetStr(FAMILYDATA_family_name), pszMapName, pszMapName);
	RoleManager()->BroadcastMsg(szMsg, NULL);

	memset(szMsg, 0, sizeof(szMsg));
	sprintf(szMsg, "You have abandoned the family's occupation of %s. May you soon find a better place to prove your family's strength.", pszMapName);
	CMsgTalk msg;
	IF_OK(msg.Create( _TXTATR_MESSAGEBOX, szMsg ))
		pUser->SendMsg(&msg);
	DEBUG_CATCH2("CFightMap::CancleOccupy() mapid[%u]", m_idMap)

	::MyLogSave("gmlog/family", "Abandoned map[id=%u, name=%s], family[id=%u, name=%s], abandoned by[id=%u, name=%s], time[%u], LogType=%d ",
			m_idMap, GetMapName(), pFamily->GetID(), pFamily->GetStr(FAMILYDATA_family_name), pUser->GetID(), pUser->GetName(), ::TimeGet(TIME_MINUTE), 5);
	return true;
}

int CFightMap::GetChallengeCost()
{
	CNpc* pNpc = NULL;
	IRole* pRole = RoleManager()->QueryDynNpcByRecordID(m_idNpc);
	IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		return 0;
	return pNpc->GetInt(NPCDATA_DATA2);
}

LPCTSTR CFightMap::GetOwnerName()
{
	CNpc* pNpc = NULL;
	IRole* pRole = RoleManager()->QueryDynNpcByRecordID(m_idNpc);
	IF_OK(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
	{
		if(pNpc->GetInt(NPCDATA_OWNERTYPE) == OWNER_NONE)
			return pNpc->GetStr(NPCDATA_DEFAULT_OWNER_NAME);
		return pNpc->GetStr(NPCDATA_OWNER_NAME);
	}
	return "";
}

LPCTSTR CFightMap::GetMapName()
{
	CGameMap* pMap = MapManager()->GetGameMap(m_idMap, true);
	if(pMap)
		return pMap->GetName();
	return "";
}

bool CFightMap::AwardOccupyPrize(CUser* pUser, int nFamilyLev)
{
	CHECKF(pUser);
	CHECKF(nFamilyLev >= FAMILY_LEV_MIN && nFamilyLev <= FAMILY_LEV_MAX);
	CNpc* pNpc = NULL;
	IRole* pRole = RoleManager()->QueryDynNpcByRecordID(m_idNpc);
	IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		return false;
	OBJID nItemType = GetOccupyPrize(m_nMapLev, nFamilyLev);
	CHECKF(nItemType != ID_NONE);
	int nDays = GetOccupyDays();
	OBJID idDayPrize = GetDayPrize(nDays, m_nMapLev, nFamilyLev, false);
	if(idDayPrize != ID_NONE && !pUser->IsBackPackSpare(2, ITEMPOSITION_BACKPACK, 0))
	{
		char szMsg[1024];
		sprintf(szMsg, "Today is day %d of the family's continuous occupation. Please free 2 inventory slots to receive the continuous occupation prize.", nDays);
		CMsgTalk msg;
		IF_OK(msg.Create( _TXTATR_MESSAGEBOX, szMsg ))
			pUser->SendMsg(&msg);
		return false;
	}
	CItem* pItem = pUser->AwardItem(nItemType, true, false, false, 0);
	CItem* pItemEx = NULL;
	if(idDayPrize != ID_NONE)
		pItemEx = pUser->AwardItem(idDayPrize, true, false, false, 0);
	if(!pItem && !pItemEx)
		return false;
	DWORD dwHarvestDate = ::TimeGet(TIME_MINUTE);
	if(dwHarvestDate%10000 >= 2100)
		dwHarvestDate = ::TimeAddHour(dwHarvestDate/100, 24)*100 + dwHarvestDate%100;
	pNpc->SetInt(NPCDATA_HARVEST_DATE, dwHarvestDate, true);
	CMsgFamily msg;
	IF_OK(msg.Create(actionFamilyAwardSucc, m_idMap, pUser->GetID(), (pItemEx ? 3:1) ))
		pUser->BroadcastRoomMsg(&msg, true);
	if(pItemEx)
	{
		CFamily* pFamily = pUser->QueryFamily();
		char szBuf[1024];
		memset(szBuf, 0, sizeof(szBuf));
		LPCTSTR pszFamily = pFamily ? pFamily->GetStr(FAMILYDATA_family_name) : "";
		if(nFamilyLev >= FAMILY_LEV_MAX)
			sprintf(szBuf, "The level %d %s family has occupied %s for %d days. Family leader %s claimed the continuous occupation prize %s. %s contains %s.",
					nFamilyLev+1, pszFamily, GetMapName(), nDays, pUser->GetName(), pItemEx->GetStr(ITEMDATA_NAME), pItemEx->GetStr(ITEMDATA_NAME), GetPrizeName(idDayPrize));
		else
			sprintf(szBuf, "The level %d %s family has occupied %s for %d days. Family leader %s claimed the continuous occupation prize for the family's level: %s.",
					nFamilyLev+1, pszFamily, GetMapName(), nDays, pUser->GetName(), pItemEx->GetStr(ITEMDATA_NAME));
		CMsgTalk msgTalk;
		IF_OK(msgTalk.Create(SYSTEM_NAME, ALLUSERS_NAME, szBuf, NULL, 0xff0000, _TXTATR_GM))
			pUser->BroadcastMapMsg(&msgTalk, true);
	}
	return true;
}

bool CFightMap::AwardOccupyExp(CUser* pUser)
{
	CHECKF(pUser);
	if(pUser->GetLev() >= ConfigSet()->GetType2001())
		return false;
	CFamilyAttr* pAttr = pUser->QueryFamilyAttr();
	CHECKF(pAttr);
	if(!pAttr->QueryFamily())
		return false;
	int nLev = pUser->GetLev();
	int nExpPoint = 0;
	if(nLev > 90)
	{
		CLevExpData* pExpData = LevExpSet()->QueryLevExp(pUser->GetEudemonQueryA(), nLev);
		CHECKF(pExpData);
		nExpPoint = (DWORD)pExpData->GetInt(LEVEXPDATA_UPLEVTIME)/100;
		if((DWORD)nExpPoint <= 1500)
			nExpPoint = 1500;
	}
	else
		nExpPoint = (nLev <= 60) ? 600 : 1000;
	int nDays = GetOccupyDays();
	int nExpRate = GetExpPrizeRate(nDays);
	nExpPoint += (DWORD)(nExpRate*nExpPoint)/100;
	MK_UPLEV_INFO info;
	if(!pUser->CalcExpPointAdjust(nExpPoint*10, &info, true))
		return false;
	__int64 i64OldExp = pUser->GetExp();
	int nOldLev = pUser->GetLev();
	pUser->ApplyUplevInfo(&info);
	CMsgFamily msg;
	IF_OK(msg.Create(actionFamilyAwardSucc, m_idMap, pUser->GetID(), (nExpRate>0 ? 3:1) ))
		pUser->BroadcastRoomMsg(&msg, true);
	__int64 i64Exp = pUser->GetExp() - i64OldExp;
	if(i64Exp > 0)
	{
		int nExpRateNow = pUser->CalcLevExpRate(i64Exp, nOldLev);
		CLevExpData* pData = LevExpSet()->QueryLevExp(pUser->GetEudemonQueryA(), pUser->GetLev());
		IF_OK(pData)
		{
			char szBuf[1024];
			memset(szBuf, 0, sizeof(szBuf));
			if(nExpRate > 0)
				sprintf(szBuf, "%s claimed the exp prize for occupying %s. Occupied for %d days in a row: occupation exp +%d%%. At level %d you gained %d%% exp, and are now level %d at %d.%d%%.",
						pUser->GetName(), GetMapName(), nDays, nExpRate, nOldLev, nExpRateNow/1000, pUser->GetLev(), (int)info.dExpRate/1000, (int)info.dExpRate%1000);
			else
				sprintf(szBuf, "%s claimed the exp prize for occupying %s. At level %d you gained %d%% exp, and are now level %d at %d.%d%%.",
						pUser->GetName(), GetMapName(), nOldLev, nExpRateNow/1000, pUser->GetLev(), (int)info.dExpRate/1000, (int)info.dExpRate%1000);
			CMsgTalk msgTalk;
			IF_OK(msgTalk.Create(SYSTEM_NAME, ALLUSERS_NAME, szBuf, NULL, 0xff0000, _TXTATR_GM))
				pUser->BroadcastMapMsg(&msgTalk, true);
		}
	}
	DWORD dwExpDate = ::TimeGet(TIME_MINUTE);
	if(dwExpDate%10000 >= 2100)
		dwExpDate = ::TimeAddHour(dwExpDate/100, 24)*100 + dwExpDate%100;
	pAttr->SetInt(FAMILYATTRDATA_exp_date, dwExpDate, true, true);
	return true;
}

int CFightMap::GetHarvestDate()
{
	CNpc* pNpc = NULL;
	IRole* pRole = RoleManager()->QueryDynNpcByRecordID(m_idNpc);
	IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		return -1;
	return pNpc->GetInt(NPCDATA_HARVEST_DATE);
}

int CFightMap::GetOccupyDays()
{
	CNpc* pNpc = NULL;
	IRole* pRole = RoleManager()->QueryDynNpcByRecordID(m_idNpc);
	IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		return 0;
	if(pNpc->GetInt(NPCDATA_OWNERTYPE) != FAMILYMAP_OWNERTYPE)
		return 0;

	DWORD dwCurYYMMDDhhmm	= ::TimeGet(TIME_MINUTE);
	DWORD dwDbYYMMDDhhmm	= pNpc->GetInt(NPCDATA_TASK7);
	CHECKF(dwDbYYMMDDhhmm <= dwCurYYMMDDhhmm);
	int nDays = ::DateStampDiff(dwCurYYMMDDhhmm/10000, dwDbYYMMDDhhmm/10000);
	if(dwCurYYMMDDhhmm%10000 >= 2030)
		nDays++;
	return nDays;
}

static const OBJID	s_idOccupyPrize[FAMILY_LEV_MAX-FAMILY_LEV_MIN+1][MAP_LEV_MAX-MAP_LEV_MIN+1] = {
	{ 729256, 729257, 729258, 729259, 729260 },
	{ 729251, 729252, 729253, 729254, 729255 },
	{ 729246, 729247, 729248, 729249, 729250 },
	{ 729241, 729242, 729243, 729244, 729245 },
	{ 729065, 729066, 729067, 729068, 729069 },
};

OBJID CFightMap::GetOccupyPrize(int nMapLev, int nFamilyLev)
{
	CHECKF(nFamilyLev >= FAMILY_LEV_MIN && nFamilyLev <= FAMILY_LEV_MAX);
	CHECKF(nMapLev >= MAP_LEV_MIN && nMapLev <= MAP_LEV_MAX);
	return s_idOccupyPrize[nFamilyLev][nMapLev-MAP_LEV_MIN];
}

static const OBJID	s_idDayPrize[MAP_LEV_MAX-MAP_LEV_MIN+1][FAMILY_LEV_MAX-FAMILY_LEV_MIN+1][4] = {
	{ { 729261, 729262, 729263, 729093 }, { 729262, 729263, 729093, 729095 }, { 729262, 729263, 729093, 729094 }, { 729263, 729093, 729094, 729096 }, { 729093, 729094, 729096, 729097 } },
	{ { 729261, 729262, 729263, 729093 }, { 729262, 729263, 729093, 729095 }, { 729262, 729263, 729093, 729094 }, { 729263, 729093, 729094, 729096 }, { 729093, 729094, 729096, 729097 } },
	{ { 729264, 729265, 729266, 729092 }, { 729265, 729266, 729092, 729093 }, { 729265, 729266, 729092, 729095 }, { 729266, 729092, 729095, 729096 }, { 729092, 729095, 729096, 729097 } },
	{ { 729264, 729265, 729266, 729092 }, { 729265, 729266, 729092, 729093 }, { 729265, 729266, 729092, 729095 }, { 729266, 729092, 729095, 729096 }, { 729092, 729095, 729096, 729097 } },
	{ { 729264, 729265, 729266, 729092 }, { 729265, 729266, 729092, 729093 }, { 729265, 729266, 729092, 729095 }, { 729266, 729092, 729095, 729096 }, { 729092, 729095, 729096, 729097 } },
};

OBJID CFightMap::GetDayPrize(int nDays, int nMapLev, int nFamilyLev, bool bFlag)
{
	CHECKF(nMapLev >= MAP_LEV_MIN && nMapLev <= MAP_LEV_MAX);
	CHECKF(nFamilyLev >= FAMILY_LEV_MIN && nFamilyLev <= FAMILY_LEV_MAX);
	int n = 0;
	if(nDays > 0)
	{
		int nRemain = nDays % 28;
		if(nRemain > 0 && nRemain <= 7)
			n = 1;
		else if(nRemain > 7 && nRemain <= 14)
			n = 2;
		else if(nRemain > 14 && nRemain <= 21)
			n = 3;
		else if(nRemain > 21 || nRemain == 0)
			n = 4;
		switch(nRemain)
		{
		case 0:	case 7:	case 14:	case 21:
			break;
		default:
			if(!bFlag)
				return 0;
			break;
		}
	}
	else
		n = bFlag ? 1 : 0;
	if(n < 1 || n > 4)
		return 0;
	return s_idDayPrize[nMapLev-MAP_LEV_MIN][nFamilyLev][n-1];
}

LPCTSTR CFightMap::GetPrizeName(OBJID idItemType)
{
	switch(idItemType)
	{
	case 729092:	return "a Super +9 equipment with 1 socket";
	case 729093:	return "an Elite +9 equipment with 1 socket";
	case 729094:	return "a ChainChop book";
	case 729095:	return "a Flyingchop book";
	case 729096:	return "a GodEudemonStone";
	case 729097:	return "a ThunderJuice";
	}
	return "";
}

int CFightMap::GetExpPrizeRate(int nDays)
{
	if(nDays <= 0)
		return 0;
	int nRate = 0;
	switch(nDays % 28)
	{
	case 7:		nRate = 50;		break;
	case 14:	nRate = 100;	break;
	case 21:	nRate = 200;	break;
	case 0:		nRate = 300;	break;
	}
	return nRate;
}

void CFightMap::SetOccupyFamily(OBJID idVictor)
{
	if(idVictor == ID_NONE)
		return;
	CFamily* pVictor = FamilyMgr()->QueryFamily(idVictor);
	CHECK(pVictor);
	if(idVictor == m_idOwnerFamily)
		return;

	CFamily* pOld = FamilyMgr()->QueryFamily(m_idOwnerFamily);
	if(pOld && pOld->GetMapID(0) != ID_NONE)
	{
		::MyLogSave("syslog/FamilyMap", "map[id=%u, name=%s], old[id=%u, name=%s], new[id=%u, name=%s], time[%u], %s",
				m_idMap, GetMapName(), pOld->GetID(), pOld->GetStr(FAMILYDATA_family_name), pVictor->GetID(), pVictor->GetStr(FAMILYDATA_family_name), ::TimeGet(TIME_MINUTE), "CFightMap::SetOccupyFamily()");
		pOld->SetInt(FAMILYDATA_TRUCE, 0, false, false);
		pOld->SetMapID(ID_NONE, 0, true, true);
	}
	m_idOwnerFamily = idVictor;
}

bool CFightMap::IsFightTime()
{
	DWORD dwHHMM = CFamilyFightMgr::GetLocalHHMM();
	return dwHHMM >= 2000 && dwHHMM < 2100;
}

bool CFightMap::IsSystemTruce()
{
	time_t tCur;
	time(&tCur);
	tm* pTime = localtime(&tCur);
	CHECKF(pTime);
	if((pTime->tm_wday == 4 && pTime->tm_hour >= 21) || pTime->tm_wday == 5 || (pTime->tm_wday == 6 && pTime->tm_hour < 21))
		return true;
	return false;
}

int CFightMap::GetTruce()
{
	if(m_idOwnerFamily == ID_NONE)
		return 0;
	if(IsSystemTruce())
		return 5;
	CFamily* pFamily = FamilyMgr()->QueryFamily(m_idOwnerFamily);
	if(!pFamily)
		return 0;
	return pFamily->GetInt(FAMILYDATA_TRUCE);
}

bool CFightMap::IsTruce(int nTruce)
{
	return nTruce == 1 || nTruce == 3 || nTruce == 5;
}

void CFightMap::OnDayTimer()
{
	if(m_idOwnerFamily == ID_NONE)
		return;
	CFamily* pFamily = FamilyMgr()->QueryFamily(m_idOwnerFamily);
	CHECK(pFamily);

	int nTruce = pFamily->GetInt(FAMILYDATA_TRUCE);
	time_t tCur;
	time(&tCur);
	tm* pTime = localtime(&tCur);
	if(pTime && pTime->tm_wday == 0)
	{
		if(nTruce != 0)
			pFamily->SetInt(FAMILYDATA_TRUCE, 0, true, false);
	}
	else
	{
		switch(nTruce)
		{
		case 1:
			pFamily->SetInt(FAMILYDATA_TRUCE, 2, true, false);
			break;
		case 3:
			pFamily->SetInt(FAMILYDATA_TRUCE, 4, true, false);
			break;
		}
	}
}

CFamilyFightMgr::CFamilyFightMgr()
{
	m_nPhase = GetPhase(GetLocalHHMM());
}

CFamilyFightMgr::~CFamilyFightMgr()
{
	ReleaseAll();
}

bool CFamilyFightMgr::Create()
{
	FAMILYMAP_SET	setMap;
	char szSQL[1024];
	sprintf(szSQL, "SELECT id AS NpcID, ownerid AS FamilyID, data1 AS MapID, data3 AS MapLev FROM %s WHERE type = %d LIMIT %d", _TBL_DYNANPC, 111, 500);
	IRecordset* pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			OBJID	idNpc		= pRes->GetInt(0);
			OBJID	idFamily	= pRes->GetInt(1);
			OBJID	idMap		= pRes->GetInt(2);
			int		nMapLev		= pRes->GetInt(3);
			CGameMap* pMap = MapManager()->GetGameMap(idMap, true);
			if(pMap && pMap->IsFamilyMap())
			{
				AddFightMap(idMap, nMapLev, idNpc, idFamily);
				setMap.insert(FAMILYMAP_SET::value_type(idMap, idFamily));
			}
			pRes->MoveNext();
		}
		pRes->Release();
	}

	sprintf(szSQL, "SELECT id,challenge_map FROM %s AS f WHERE f.del_flag=0 AND f.challenge_map<>0", "cq_family");
	pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			OBJID	idFamily	= pRes->GetInt(0);
			OBJID	idMap		= pRes->GetInt(1);
			AddChallenger(idMap, idFamily);
			pRes->MoveNext();
		}
		pRes->Release();
	}

	FamilyMgr()->ClearInvalidFamilyMap(&setMap, false);
	setMap.clear();
	return true;
}

void CFamilyFightMgr::OnTimer(int* pTimerState)
{
	if(!m_tPhase.IsActive())
		m_tPhase.Startup(60);
	else if(m_tPhase.ToNextTime())
	{
		int nPhase = GetPhase(GetLocalHHMM());
		if(nPhase != m_nPhase)
			SetPhase(nPhase);
	}

	if(pTimerState && pTimerState[2] && pTimerState[0] == 21 && pTimerState[1] == 0)
		OnDayTimer();
}

DWORD CFamilyFightMgr::GetLocalHHMM()
{
	time_t tCur;
	time(&tCur);
	tm* pTime = localtime(&tCur);
	return pTime->tm_hour * 100 + pTime->tm_min;
}

int CFamilyFightMgr::GetPhase(DWORD dwHHMM)
{
	if(dwHHMM >= 2000 && dwHHMM < 2030)
		return 1;
	if(dwHHMM >= 2030 && dwHHMM < 2035)
		return 2;
	if(dwHHMM >= 2035 && dwHHMM < 2045)
		return 3;
	if(dwHHMM >= 2045 && dwHHMM < 2056)
		return 4;
	if(dwHHMM >= 2056 && dwHHMM < 2100)
		return 5;
	return 0;
}

bool CFamilyFightMgr::IsChallengeTime()
{
	return m_nPhase == 0 || m_nPhase == 1;
}

bool CFamilyFightMgr::IsAllowEnterMap()
{
	return m_nPhase == 2;
}

bool CFamilyFightMgr::IsBeforeFight()
{
	return m_nPhase == 0 || m_nPhase == 1;
}

bool CFamilyFightMgr::IsBeforeFightDay(DWORD dwYYMMDDhhmm)
{
	DWORD dwCurYYMMDDhhmm = ::TimeGet(TIME_MINUTE);
	DWORD dwFightDay = 0;
	if(dwCurYYMMDDhhmm%10000 < 2100)
		dwFightDay = dwCurYYMMDDhhmm/10000;
	else
		dwFightDay = ::TimeAddHour(dwCurYYMMDDhhmm/100, 24)/100;
	return dwYYMMDDhhmm/10000 < dwFightDay;
}

bool CFamilyFightMgr::CheckMemberExpDate(CUser* pUser)
{
	CHECKF(pUser);
	CFamilyAttr* pAttr = pUser->QueryFamilyAttr();
	CHECKF(pAttr);
	CFamily* pFamily = pAttr->QueryFamily();
	if(!pFamily)
		return false;
	if(pFamily->GetMapID(0) == ID_NONE)
		return false;
	DWORD dwExpDate = pAttr->GetInt(FAMILYATTRDATA_exp_date);
	if(dwExpDate != 0 && !IsBeforeFightDay(dwExpDate))
		return false;
	return true;
}

bool CFamilyFightMgr::CheckMemberJoinDate(CUser* pUser)
{
	CHECKF(pUser);
	if(!IsBeforeFight())
		return false;
	CFamilyAttr* pAttr = pUser->QueryFamilyAttr();
	CHECKF(pAttr);
	CFamily* pFamily = pAttr->QueryFamily();
	if(!pFamily)
		return false;
	if(pFamily->GetMapID(0) == ID_NONE)
		return false;
	DWORD dwCurYYMMDDhhmm	= ::TimeGet(TIME_MINUTE);
	DWORD dwJoinYYMMDDhhmm	= pAttr->GetInt(FAMILYATTRDATA_join_date);
	CHECKF(dwJoinYYMMDDhhmm/10000 <= dwCurYYMMDDhhmm/10000);
	if(dwJoinYYMMDDhhmm/10000 != dwCurYYMMDDhhmm/10000)
		return true;
	if(dwCurYYMMDDhhmm%10000 < 2100)
		return false;
	if(dwJoinYYMMDDhhmm%10000 < 2100)
		return true;
	return false;
}

bool CFamilyFightMgr::IsSameFightDay(DWORD dwCancleYYMMDDhhmm)
{
	if(dwCancleYYMMDDhhmm == 0)
		return false;
	DWORD dwCurYYMMDDhhmm = ::TimeGet(TIME_MINUTE);
	CHECKF(dwCurYYMMDDhhmm/10000 >= dwCancleYYMMDDhhmm/10000);
	if(dwCurYYMMDDhhmm/10000 > dwCancleYYMMDDhhmm/10000)
		return false;
	if(dwCurYYMMDDhhmm/10000 != dwCancleYYMMDDhhmm/10000)
		return false;
	if(dwCurYYMMDDhhmm%10000 < 2100)
		return true;
	if(dwCancleYYMMDDhhmm%10000 < 2100)
		return false;
	return true;
}

void CFamilyFightMgr::SetPhase(int nPhase)
{
	if(m_nPhase == nPhase)
		return;
	m_nPhase = nPhase;
	switch(nPhase)
	{
	case 0:
		ResetAll();
		break;
	case 1:
		SendStartNotice();
		SendChallengeExist(NULL);
		break;
	case 2:
		SendJoinChallenge();
		break;
	case 3:
	case 4:
		break;
	case 5:
		ClearChallengeAll();
		::MyLogSave("gmlog/family", "Clear challenge data: Time[%u]", ::TimeGet(TIME_MINUTE));
		break;
	}
}

void CFamilyFightMgr::SendStartNotice()
{
	for(FIGHTMAP_SET::iterator it = m_setFightMap.begin(); it != m_setFightMap.end(); it++)
	{
		CFightMap* pFight = *it;
		if(pFight)
			pFight->SendStartNotice();
	}
}

void CFamilyFightMgr::SendChallengeExist(CUser* pUser)
{
	for(FIGHTMAP_SET::iterator it = m_setFightMap.begin(); it != m_setFightMap.end(); it++)
	{
		CFightMap* pFight = *it;
		if(pFight && pFight->GetChallengerAmount() > 0)
		{
			CMsgFamily	msg;
			IF_OK(msg.Create(actionFamilyMapChallengeExist, ID_NONE, 0))
				{ if(pUser) pUser->SendMsg(&msg); else RoleManager()->BroadcastMsg(&msg, NULL); }
			return;
		}
	}
}

void CFamilyFightMgr::SendJoinChallenge()
{
	for(FIGHTMAP_SET::iterator it = m_setFightMap.begin(); it != m_setFightMap.end(); it++)
	{
		CFightMap* pFight = *it;
		if(pFight)
			pFight->SendJoinChallenge();
	}
}

void CFamilyFightMgr::ClearChallengeAll()
{
	for(FIGHTMAP_SET::iterator it = m_setFightMap.begin(); it != m_setFightMap.end(); it++)
	{
		CFightMap* pFight = *it;
		if(pFight)
		{
			pFight->ClearChallengeMap();
			pFight->ClearChallenger();
		}
	}
}

bool CFamilyFightMgr::JudgeVictor(CUser* pUser)
{
	CHECKF(pUser);
	if(m_nPhase != 3 && m_nPhase != 4)
		return false;
	if(!pUser->IsAlive())
		return false;
	CGameMap* pMap = pUser->GetMap();
	CHECKF(pMap);
	CHECKF(pMap->IsFamilyMap());
	CFightMap* pFight = QueryFightMap(pMap->GetID());
	if(!pFight)
		return false;
	return pFight->JudgeVictor(pMap, pUser, m_nPhase == 4);
}
bool CFamilyFightMgr::QueryMapChallenge(CUser* pUser, OBJID idNpc)
{
	CHECKF(pUser);
	CFightMap* pFight = QueryFightMapByNpc(idNpc);
	CHECKF(pFight);
	QueryPrizeInfo(pUser, pFight->GetMapID());
	OBJID	idMap		= pFight->GetMapID();
	bool	bVictor		= pFight->m_idVictor != ID_NONE;
	DWORD	dwCostMoney	= pFight->GetChallengeCost();
	int		nAmount		= pFight->GetChallengerAmount();
	OBJID	idOwner		= bVictor ? pFight->m_idVictor : pFight->m_idOwnerFamily;
	LPCTSTR	pszOwner	= pFight->GetOwnerName();
	bool	bEnterTime	= IsAllowEnterMap();
	int		nTruce		= pFight->GetTruce();
	bool	bFightTime	= pFight->IsFightTime();
	CMsgFamily msg;
	IF_OK(msg.Create( actionFamilyQueryMapChallenge, idMap, dwCostMoney, nAmount ))
	{
		char szOwner[16];
		sprintf(szOwner, "%u", idOwner);
		char szTruce[16];
		sprintf(szTruce, "%d", nTruce);
		msg.AppendString(szOwner);
		msg.AppendString(pszOwner ? pszOwner : "");
		msg.AppendString(bEnterTime ? "1" : "0");
		msg.AppendString(szTruce);
		msg.AppendString(bFightTime ? "1" : "0");
		pUser->SendMsg(&msg);
		return true;
	}
	return false;
}

bool CFamilyFightMgr::Challenge(CUser* pUser, OBJID idMap)
{
	CHECKF(pUser);
	if(m_nPhase != 0)
	{
		pUser->SendSysMsg("Challenges for today's family war are closed. Challenges for the next round open after 21:00.");
		return false;
	}
	if(!pUser->QueryFamilyAttr() || pUser->QueryFamilyAttr()->GetInt(FAMILYATTRDATA_rank) != FAMILY_MBRANK_LEADER)
		return false;
	CFamily* pFamily = pUser->QueryFamilyAttr() ? pUser->QueryFamilyAttr()->QueryFamily() : NULL;
	if(!pFamily)
		return false;
	if(idMap == pFamily->GetMapID(0) || idMap == pFamily->GetMapID(1))
		return false;

	CFightMap* pFight = QueryFightMap(idMap);
	CHECKF(pFight);
	CGameMap* pMap = MapManager()->GetGameMap(pFight->GetMapID(), true);
	CHECKF(pMap);
	if(!pMap->IsFamilyMap())
		return false;
	if(pFight->IsTruce(pFight->GetTruce()))
	{
		pUser->SendSysMsg("This map is protected by the Kingdom of Casano. Unable to challenge it today.");
		return false;
	}

	OBJID idOldMap = pFamily->GetMapID(1);
	if(idOldMap != ID_NONE)
	{
		CFightMap* pOld = QueryFightMap(idOldMap);
		if(pOld)
			pOld->DelChallenger(pFamily->GetID());
	}

	if(pFight->GetOwnerFamily() == ID_NONE)
	{
		if(pFamily->GetMapID(0) != ID_NONE)
		{
			CFightMap* pHeld = QueryFightMap(pFamily->GetMapID(0));
			if(!pHeld)
				return false;
			pUser->SendSysMsg("This area is protected by the St. Os Chamber of Commerce. Your family already holds the %s area. By the kingdom's law, a family cannot hold two areas at once.", pHeld->GetMapName());
			return false;
		}
		bool bRet = pFight->OccupyDirect(pFamily);
		if(bRet)
			::MyLogSave("gmlog/family", "Map occupied directly[id=%u, name=%s], family[id=%u, name=%s], occupied by[id=%u, name=%s], time[%u], LogType=%d ",
					pFight->GetMapID(), pFight->GetMapName(), pFamily->GetID(), pFamily->GetStr(FAMILYDATA_family_name), pUser->GetID(), pUser->GetName(), ::TimeGet(TIME_MINUTE), 6);
		return bRet;
	}

	CNpc* pNpc = NULL;
	IRole* pRole = RoleManager()->QueryDynNpcByRecordID(pFight->GetNpcID());
	CHECKF(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)));
	__int64 nCost = pNpc->GetInt(NPCDATA_DATA2);
	if((unsigned __int64)pFamily->GetMoney() < (unsigned __int64)nCost)
	{
		pUser->SendSysMsg("Your family fund is too low. Unable to send a challenge.");
		return false;
	}
	pFight->AddChallenger(pFamily->GetID());
	pFamily->SetMapID(pFight->GetMapID(), 1, false, false);
	pFamily->AddMoney(-nCost, true, true);
	pNpc->AddFamilyIncome(pFight->GetOwnerFamily(), nCost / 2);

	char szMsg[1024];
	LPCTSTR pszMapName = pMap->GetName();
	sprintf(szMsg, "The family leader has challenged %s. Everyone, get ready for the family war!", pszMapName ? pszMapName : "");
	pFamily->BroadcastFamilyMsg(szMsg, NULL);
	CFamily* pOwner = FamilyMgr()->QueryFamily(pFight->GetOwnerFamily());
	if(pOwner)
	{
		sprintf(szMsg, "%s, occupied by our family, has been challenged by another family. Everyone, get ready to defend the family map!", pszMapName ? pszMapName : "");
		pOwner->BroadcastFamilyMsg(szMsg, NULL);
	}
	::MyLogSave("gmlog/family", "Map to challenge[id=%u, name=%s], applying family[id=%u, name=%s], owner family[id=%u, name=%s], fee paid[%I64d], application time[%u], LogType=%d",
			pFight->GetMapID(), pszMapName ? pszMapName : "", pFamily->GetID(), pFamily->GetStr(FAMILYDATA_family_name), pFight->GetOwnerFamily(), pFight->GetOwnerName(),
			nCost, ::TimeGet(TIME_MINUTE), 1);
	return true;
}

bool CFamilyFightMgr::CancleChallenge(CUser* pUser, OBJID idMap)
{
	CHECKF(pUser);
	if(!pUser->QueryFamilyAttr() || pUser->QueryFamilyAttr()->GetInt(FAMILYATTRDATA_rank) != FAMILY_MBRANK_LEADER)
		return false;
	CFamily* pFamily = pUser->QueryFamilyAttr() ? pUser->QueryFamilyAttr()->QueryFamily() : NULL;
	if(!pFamily)
		return false;
	CFightMap* pFight = QueryFightMap(idMap);
	if(!pFight)
		return false;
	if(pFamily->GetMapID(1) != pFight->m_idMap)
		return false;
	if(!IsChallengeTime())
	{
		pUser->SendSysMsg("The family war has begun. Unable to cancel challenge.");
		return false;
	}
	pFight->DelChallenger(pFamily->GetID());
	pFamily->SetMapID(ID_NONE, 1, true, true);

	char szMsg[1024];
	LPCTSTR pszMapName = pFight->GetMapName();
	sprintf(szMsg, "The family leader has cancelled the challenge for %s.", pszMapName ? pszMapName : "");
	pFamily->BroadcastFamilyMsg(szMsg, NULL);
	return true;
}

bool CFamilyFightMgr::CancleOccupy(CUser* pUser, OBJID idMap)
{
	CHECKF(pUser);
	if(!pUser->QueryFamilyAttr() || pUser->QueryFamilyAttr()->GetInt(FAMILYATTRDATA_rank) != FAMILY_MBRANK_LEADER)
		return false;
	CFightMap* pFight = QueryFightMap(idMap);
	if(!pFight)
		return false;
	return pFight->CancleOccupy(pUser);
}

bool CFamilyFightMgr::EnterFight(CUser* pUser, OBJID idMap)
{
	CHECKF(pUser);
	CHECKF(idMap);
	if(pUser->GetMapID() == idMap)
		return false;
	if(pUser->GetMap()->IsPkGameMap())
		return false;
	if(!IsAllowEnterMap())
	{
		pUser->SendSysMsg("The entry time for the family war is over.");
		return false;
	}
	if(!pUser->IsAlive())
		return false;
	if(pUser->QueryStatus(157))
		return false;
	CFightMap* pFight = QueryFightMap(idMap);
	if(!pFight)
		return false;
	int nTruce = pFight->GetTruce();
	if(pFight->IsTruce(nTruce))
	{
		::MyLogSave("gmlog/family", "Truce state teleports a player[id=%u, name=%s], truce state value[%d], teleported player[id=%u, name=%s], time[%u], LogType=%d ",
				pFight->GetMapID(), pFight->GetMapName(), nTruce, pUser->GetID(), pUser->GetName(), ::TimeGet(TIME_MINUTE), 0);
		return false;
	}
	return pFight->EnterMap(pUser);
}

void CFamilyFightMgr::SendFightInfo(CUser* pUser)
{
	CHECK(pUser);
	if(m_nPhase == 1)
		SendChallengeExist(pUser);
	else if(m_nPhase == 3 || m_nPhase == 4)
		return;

	CFamily* pFamily = pUser->QueryFamilyAttr() ? pUser->QueryFamilyAttr()->QueryFamily() : NULL;
	if(!pFamily)
		return;
	OBJID idFamilyMap		= pFamily->GetMapID(0);
	OBJID idChallengeMap	= pFamily->GetMapID(1);
	char szMsg[1024];
	if(idFamilyMap != ID_NONE)
	{
		CFightMap* pFight = QueryFightMap(idFamilyMap);
		if(pFight && pFight->GetChallengerAmount() > 0)
		{
			CGameMap* pMap = MapManager()->GetGameMap(pFight->GetMapID(), true);
			if(pMap && pMap->IsFamilyMap())
			{
				LPCTSTR pszMapName = pMap->GetName();
				sprintf(szMsg, "%s, occupied by our family, has been challenged by another family. Everyone, get ready to defend the family map!", pszMapName ? pszMapName : "");
				pFamily->SendFamilyMsg(pUser, szMsg);
			}
		}
	}
	if(idChallengeMap == ID_NONE)
		return;
	CFightMap* pFight = QueryFightMap(idChallengeMap);
	if(!pFight)
		return;
	CGameMap* pMap = MapManager()->GetGameMap(pFight->GetMapID(), true);
	if(!pMap || !pMap->IsFamilyMap())
		return;
	LPCTSTR pszMapName = pMap->GetName();
	sprintf(szMsg, "The family leader has challenged %s. Everyone, get ready for the family war!", pszMapName ? pszMapName : "");
	pFamily->SendFamilyMsg(pUser, szMsg);
}
void CFamilyFightMgr::QueryMapList(CUser* pUser, int nPageNo)
{
	CHECK(pUser);
	CHECK(nPageNo >=1 && nPageNo <= 2);
	CMsgFamily msg;
	IF_OK(msg.Create( actionFamilyQueryMapList, nPageNo, (IsAllowEnterMap() ? 1:0) ))
	{
		int nCount = 0;
		for(FIGHTMAP_SET::iterator it = m_setFightMap.begin(); it != m_setFightMap.end(); it++)
		{
			CFightMap* pFight = *it;
			if(!pFight)
				continue;
			int nMapLev = pFight->GetMapLev();
			if(nPageNo == 1)
			{
				if(nMapLev < 1 || nMapLev > 3)
					continue;
			}
			else if(nPageNo == 2)
			{
				if(nMapLev < 4 || nMapLev > 5)
					continue;
			}
			else
				continue;
			nCount++;
			char szBuf[1024];
			sprintf(szBuf, "%u %d %s %d %d", pFight->GetMapID(), nMapLev, pFight->GetOwnerName(), pFight->GetChallengerAmount(), (pFight->IsTruce(pFight->GetTruce()) ? 1:0));
			msg.AppendString(szBuf);
			if(nCount > 15)
				break;
		}
		if(nCount > 0 || nPageNo == 1)
			pUser->SendMsg(&msg);
	}
}

void CFamilyFightMgr::QueryPrizeInfo(CUser* pUser, OBJID idMap)
{
	CHECK(pUser);
	CHECK(idMap != ID_NONE);
	CFightMap* pFight = QueryFightMap(idMap);
	CHECK(pFight);
	int nFamilyLev = FAMILY_LEV_MAX;
	CFamily* pFamily = FamilyMgr()->QueryFamily(pFight->GetOwnerFamily());
	if(pFamily)
	{
		nFamilyLev = pFamily->GetInt(FAMILYDATA_RANK);
		if(nFamilyLev >= FAMILY_LEV_MAX)
			nFamilyLev = FAMILY_LEV_MAX;
	}
	bool bPrizeEnable = false;
	OBJID nItemtype = pFight->GetOccupyPrize(pFight->GetMapLev(), nFamilyLev);
	int nHarvestDate = pFight->GetHarvestDate();
	if(nHarvestDate != -1)
		bPrizeEnable = IsBeforeFightDay(nHarvestDate);
	CNpc* pNpc = NULL;
	bool bExpEnable = false;
	IRole* pRole = RoleManager()->QueryDynNpcByRecordID(pFight->GetNpcID());
	IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		return;
	if(!IsSameFightDay(pNpc->GetInt(NPCDATA_TASK6)))
		bExpEnable = CheckMemberExpDate(pUser);
	bool bJoinEnable = CheckMemberJoinDate(pUser);
	int nDays = pFight->GetOccupyDays();
	OBJID idDayPrize = pFight->GetDayPrize(nDays, pFight->GetMapLev(), nFamilyLev, true);
	CMsgFamily msg;
	IF_OK(msg.Create( actionFamilyQueryPrizeInfo, pFight->GetMapID(), nItemtype, (bPrizeEnable ? 0:1) ))
	{
		OBJID idTopPrize = pFight->GetOccupyPrize(pFight->GetMapLev(), FAMILY_LEV_MAX);
		OBJID idTopDayPrize = pFight->GetDayPrize(nDays, pFight->GetMapLev(), FAMILY_LEV_MAX, true);
		char szBuf[1024];
		sprintf(szBuf, "%d %d %d %d %d %d %d", idDayPrize, (bExpEnable ? 0:1), (bJoinEnable ? 1:0), nDays, idTopPrize, idTopDayPrize, nFamilyLev);
		msg.AppendString(szBuf);
		pUser->SendMsg(&msg);
	}
}

bool CFamilyFightMgr::FamilyAction29(CUser* pUser, OBJID idMap)
{
	CHECKF(pUser);
	if(pUser->GetFamilyMemberRank() != FAMILY_MBRANK_LEADER)
		return false;
	if(!IsBeforeFight())
		return false;
	CFamily* pFamily = pUser->QueryFamily();
	CHECKF(pFamily);
	if(pFamily->GetMapID(0) != idMap)
		return false;
	CFightMap* pFight = QueryFightMap(idMap);
	CHECKF(pFight);
	CNpc* pNpc = NULL;
	IRole* pRole = RoleManager()->QueryDynNpcByRecordID(pFight->GetNpcID());
	IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		return false;
	CNpc* pNpcHere = NULL;
	if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, pNpc->GetID(), IPP_OF(pNpcHere)))
		return false;
	int nHarvestDate = pFight->GetHarvestDate();
	if(nHarvestDate == -1)
		return false;
	if(!IsBeforeFightDay(nHarvestDate))
		return false;
	bool bRet = pFight->AwardOccupyPrize(pUser, pFamily->GetInt(FAMILYDATA_RANK));
	if(bRet)
	{
		char szMsg[1024];
		sprintf(szMsg, "Family leader %s has claimed today's family occupation income.", pUser->GetName());
		pFamily->BroadcastFamilyMsg(szMsg, NULL);
		QueryPrizeInfo(pUser, pFight->GetMapID());
		::MyLogSave("gmlog/family", "Occupied map[id=%u, name=%s], claiming family[id=%u, name=%s], claimed by[id=%u, name=%s], claim time[%u], LogType=%d",
				pFight->GetMapID(), pFight->GetMapName(), pFamily->GetID(), pFamily->GetStr(FAMILYDATA_family_name), pUser->GetID(), pUser->GetName(), ::TimeGet(TIME_MINUTE), 3);
	}
	return bRet;
}

bool CFamilyFightMgr::FamilyAction30(CUser* pUser, OBJID idMap)
{
	CHECKF(pUser);
	if(pUser->GetLev() >= ConfigSet()->GetType2001())
	{
		CMsgTalk msg;
		IF_OK(msg.Create( _TXTATR_MESSAGEBOX, STR_FAMILY_FIGHT_AWARD_EXP_LIMIT ))
			pUser->SendMsg(&msg);
		return false;
	}
	if(!IsBeforeFight())
		return false;
	CFamilyAttr* pAttr = pUser->QueryFamilyAttr();
	CHECKF(pAttr);
	CFamily* pFamily = pAttr->QueryFamily();
	if(!pFamily)
		return false;
	if(pFamily->GetMapID(0) == ID_NONE)
		return false;
	CFightMap* pFight = QueryFightMap(idMap);
	CHECKF(pFight);
	CNpc* pNpc = NULL;
	IRole* pRole = RoleManager()->QueryDynNpcByRecordID(pFight->GetNpcID());
	IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		return false;
	CNpc* pNpcHere = NULL;
	if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, pNpc->GetID(), IPP_OF(pNpcHere)))
		return false;
	DWORD dwFightDay = pNpc->GetInt(NPCDATA_TASK6);
	if(IsSameFightDay(dwFightDay))
	{
		bool bGameOver = (dwFightDay%10000 >= 2100);
		CMsgTalk msg;
		IF_OK(msg.Create( _TXTATR_MESSAGEBOX, (bGameOver ? STR_FAMILY_FIGHT_AWARD_EXP_FAIL2:STR_FAMILY_FIGHT_AWARD_EXP_FAIL1) ))
			pUser->SendMsg(&msg);
		return false;
	}
	if(!CheckMemberExpDate(pUser))
	{
		CMsgTalk msg;
		IF_OK(msg.Create( _TXTATR_MESSAGEBOX, STR_FAMILY_FIGHT_AWARD_EXP_ONCE ))
			pUser->SendMsg(&msg);
		return false;
	}
	if(!CheckMemberJoinDate(pUser))
	{
		CMsgTalk msg;
		IF_OK(msg.Create( _TXTATR_MESSAGEBOX, STR_FAMILY_FIGHT_AWARD_EXP_UNABLE ))
			pUser->SendMsg(&msg);
		return false;
	}
	bool bRet = pFight->AwardOccupyExp(pUser);
	if(bRet)
	{
		QueryPrizeInfo(pUser, pFight->GetMapID());
		CMsgTalk msg;
		IF_OK(msg.Create( _TXTATR_MESSAGEBOX, STR_FAMILY_FIGHT_AWARD_EXP_SUCC ))
			pUser->SendMsg(&msg);
	}
	return bRet;
}

CFightMap* CFamilyFightMgr::QueryFightMap(OBJID idMap)
{
	for(FIGHTMAP_SET::iterator it = m_setFightMap.begin(); it != m_setFightMap.end(); it++)
	{
		CFightMap* pFight = *it;
		if(pFight && pFight->GetMapID() == idMap)
			return pFight;
	}
	return NULL;
}
CFightMap* CFamilyFightMgr::QueryFightMapByNpc(OBJID idNpc)
{
	for(FIGHTMAP_SET::iterator it = m_setFightMap.begin(); it != m_setFightMap.end(); it++)
	{
		CFightMap* pFight = *it;
		if(pFight && pFight->GetNpcID() == idNpc)
			return pFight;
	}
	return NULL;
}

int CFamilyFightMgr::GetChallengerAmount(OBJID idMap)
{
	CFightMap* pFight = QueryFightMap(idMap);
	if(pFight)
		return pFight->GetChallengerAmount();
	return 0;
}

bool CFamilyFightMgr::AddFightMap(OBJID idMap, int nMapLev, OBJID idOwnerNpc, OBJID idFamily)
{
	CHECKF(idMap && idOwnerNpc);
	if(QueryFightMap(idMap))
		return false;
	CFightMap* pFight = CFightMap::CreateNew(idMap, nMapLev, idOwnerNpc, idFamily);
	if(!pFight)
		return false;
	pFight->m_idProcess = m_idProcess;

	FIGHTMAP_SET::iterator it = m_setFightMap.begin();
	for(; it != m_setFightMap.end(); it++)
	{
		CFightMap* pMap = *it;
		if(pMap && (pFight->m_nMapLev < pMap->m_nMapLev || (pFight->m_nMapLev == pMap->m_nMapLev && pFight->m_idMap < pMap->m_idMap)))
			break;
	}
	m_setFightMap.insert(it, pFight);
	return true;
}

CFightMap* CFightMap::CreateNew(OBJID idMap, int nMapLev, OBJID idNpc, OBJID idFamily)
{
	return new CFightMap(idMap, nMapLev, idNpc, idFamily);
}

void CFamilyFightMgr::ResetAll()
{
	for(FIGHTMAP_SET::iterator it = m_setFightMap.begin(); it != m_setFightMap.end(); it++)
	{
		CFightMap* pFight = *it;
		if(pFight)
			pFight->Reset();
	}
	m_nPhase = 0;
}

void CFamilyFightMgr::ReleaseAll()
{
	for(FIGHTMAP_SET::iterator it = m_setFightMap.begin(); it != m_setFightMap.end(); it++)
		delete *it;
	m_setFightMap.clear();
}

bool CFamilyFightMgr::AddChallenger(OBJID idMap, OBJID idFamily)
{
	CHECKF(idMap != ID_NONE && idFamily != ID_NONE);
	CFightMap* pFight = QueryFightMap(idMap);
	if(pFight)
	{
		pFight->AddChallenger(idFamily);
		return true;
	}
	return false;
}

bool CFamilyFightMgr::DelChallenger(OBJID idMap, OBJID idFamily)
{
	CHECKF(idMap != ID_NONE && idFamily != ID_NONE);
	CFightMap* pFight = QueryFightMap(idMap);
	if(pFight)
	{
		pFight->DelChallenger(idFamily);
		return true;
	}
	return false;
}

void CFamilyFightMgr::OnDayTimer()
{
	for(int i = 0; i < m_setFightMap.size(); i++)
	{
		CFightMap* pFight = m_setFightMap[i];
		if(pFight)
			pFight->OnDayTimer();
	}
}
