#include "GameObj.h"
#include "MapManager.h"
#include "MapGroup.h"
#include "MapItem.h"
#include "Npc.h"
#include "AINpc.h"
#include "RoleManager.h"
MYHEAP_IMPLEMENTATION(CMapManager,s_heap)
CMapManager::CMapManager(PROCESS_ID idProcess) : m_idProcess(idProcess)
{
	m_pMapSet		= CMapSet::CreateNew(true);
	m_setPortal		= CPortalSet::CreateNew(true);
	m_setPassway	= CPasswaySet::CreateNew(true);

	m_bMapItemFull	= false;
	m_pMapItemSet	= CMapItemSet::CreateNew(true);
	m_idLastMapItem	= MAPITEM_FIRSTID - 1;
	m_tMapItem.SetInterval(MAPITEM_ONTIMER_SECS);
	m_tMapItem.Update();

	m_idLastPet		= (PETID_FIRST-1) + MapGroup(PID)->GetID();
	m_idLastDynaNpc		= (DYNANPCID_FIRST-1) + MapGroup(PID)->GetID();
	m_idLastTrap		= (MAGICTRAPID_FIRST-1) + MapGroup(PID)->GetID();
	m_idLastCallPet		= (CALLPETID_FIRST-1) + MapGroup(PID)->GetID();

	m_idLastCopyMap	= COPY_MAP_ID_FIRST;

	m_setMapData	= CGameObjOrderSet<IMapData>::CreateNew(true);
	ASSERT(m_setMapData);
}

CMapManager::~CMapManager()
{
	if(m_pMapItemSet)
		m_pMapItemSet->Release();
	if(m_setPortal)
		m_setPortal->Release();
	if(m_setPassway)
		m_setPassway->Release();
	if(m_pMapSet)
		m_pMapSet->Release();
	SAFE_RELEASE(m_setMapData);
}

void	CMapManager::Release()
{
	delete this;
}

void	CMapManager::OnTimer(time_t tCurr)
{
	for(int i = m_pMapSet->GetAmount()-1; i >= 0; i--)
	{
		CGameMap* pMap = m_pMapSet->GetObjByIndex(i);
		if(pMap)
		{
			pMap->OnTimer(tCurr);

			if(pMap->IsEraseTimeOut())
			{
				DEBUG_TRY
				pMap->PrepareEraseMap();
				DEBUG_CATCH("CGameMap::PrepareEraseMap")
			}

			if(pMap->IsEraseMap())
			{
				DEBUG_TRY
				pMap->EraseAllObj();
				DEBUG_CATCH("CGameMap::EraseAllObj")
				this->DelCopyMap(pMap->GetID());
			}
		}
	}

	if(m_tMapItem.ToNextTime())
	{
		int nAmount = QueryMapItemSet()->GetAmount();
		for(int i = nAmount-1; i >= 0; i--)
		{
			CMapItem* pMapItem = QueryMapItemSet()->GetObjByIndex(i);
			if(pMapItem)
			{
				if(!pMapItem->IsAlive())
				{
					QueryMapItemSet()->DelObj(pMapItem->GetID());
				}
			}
		}

		if(nAmount >= 6000)
		{
			m_bMapItemFull = true;
			LOGERROR("MapItem count[%u].\n", nAmount);
		}
		else
			m_bMapItemFull = false;
	}
}

bool CMapManager::Create()
{
	CHECKF(m_pMapSet);
	CHECKF(m_setPortal);
	CHECKF(m_setPassway);
	CHECKF(m_pMapItemSet);
	CHECKF(m_setMapData);

	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT mapdoc FROM %s GROUP BY mapdoc", _TBL_MAP);
	CAutoPtr<IRecordset> pDocRes = Database()->CreateNewRecordset(szSQL, true);
	if(pDocRes)
	{
		for(int i = 0; i < pDocRes->RecordCount(); i++, pDocRes->MoveNext())
		{
			LOGMSG("Loading map file[%d]...", pDocRes->GetInt(0));
			IMapData* pMapData = IMapData::CreateNew(pDocRes->GetInt(0), (LPCTSTR)true);
			if(!pMapData)
			{
				LOGERROR("Map file[%d]: loading failed!", pDocRes->GetInt(0));
				return false;
			}
			m_setMapData->AddObj(pMapData);
		}
	}

	sprintf(szSQL, "SELECT * FROM %s WHERE (idxserver=-1 || idxserver=%u) && mapgroup=%u ORDER BY id", _TBL_MAP, GetServerID(), MapGroup(PID)->GetMapGroup());
	sprintf(szSQL, "SELECT * FROM %s WHERE (idxserver=-1 || idxserver=%u) && mapgroup=%u ORDER BY id", _TBL_MAP, GetServerID(), MapGroup(PID)->GetMapGroup());
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		int nCount = 0;
		for(int i = 0; i < pRes->RecordCount(); i++, pRes->MoveNext())
		{
			CGameMap* pMap = CGameMap::CreateNew();
			if(!pMap)
				return false;

			IMapData* pMapData = QueryMapData(pRes->GetInt(3));
			if(!pMapData || !pMap->Create(m_idProcess, pRes, pMapData))
			{
				pMap->ReleaseByOwner();
				return false;
			}

			m_pMapSet->AddObj(pMap);
			nCount++;
		}
		LOGMSG("Load Map %d in mapgroup %d.", nCount, MapGroup(PID)->GetMapGroup());
	}

	sprintf(szSQL, "SELECT * FROM %s", _TBL_PORTAL);
	IF_NOT_(m_setPortal->Create(szSQL, Database()))
		return false;
	sprintf(szSQL, "SELECT * FROM %s", _TBL_PASSWAY);
	IF_NOT_(m_setPassway->Create(szSQL, Database()))
		return false;

	return true;
}

OBJID CMapManager::SpawnMapItemID()
{
	m_idLastMapItem++;

	if(m_idLastMapItem > MAPITEM_LASTID)
	{
		LOGERROR("*** MapItemID wrapped, the MAPITEM system may get mixed up! ***");
		m_idLastMapItem	= MAPITEM_FIRSTID;
	}

	return m_idLastMapItem;
}

PROCESS_ID CMapManager::GetProcessID(OBJID idMap)
{
	return MSGPORT_MAPGROUP_FIRST;
}

bool CMapManager::FindPortal(POINT* pPos, OBJID idMap, int idxPortal)
{
	CHECKF(m_setPortal);
	CHECKF(idMap != ID_NONE && pPos);

	for(int i = 0; i < m_setPortal->GetAmount(); i++)
	{
		CPortalData* pData = m_setPortal->GetObjByIndex(i);
		if(pData && pData->GetInt(PORTALDATA_MAPID) == idMap && pData->GetInt(PORTALDATA_INDEX) == idxPortal)
		{
			pPos->x	= pData->GetInt(PORTALDATA_X);
			pPos->y	= pData->GetInt(PORTALDATA_Y);
			return true;
		}
	}
	return false;
}

bool CMapManager::FindPassway(OBJID* pidTarget, int* pidxPortal, OBJID idMap, int idxPortal, OBJID* pidControl)
{
	CHECKF(m_setPassway);
	CHECKF(idMap != ID_NONE && pidTarget && pidxPortal);

	for(int i = 0; i < m_setPassway->GetAmount(); i++)
	{
		CPasswayData* pData = m_setPassway->GetObjByIndex(i);
		if(pData && pData->GetInt(PASSWAYDATA_MAPID) == idMap && pData->GetInt(PASSWAYDATA_INDEX) == idxPortal)
		{
			*pidTarget	= pData->GetInt(PASSWAYDATA_PROTALMAP);
			*pidxPortal	= pData->GetInt(PASSWAYDATA_PROTALIDX);
			if(pidControl)
				*pidControl	= pData->GetInt((PASSWAYDATA)5);
			return true;
		}
	}
	return false;
}

OBJID CMapManager::SpawnNewPetID()
{
	int nNextID = m_idLastPet + MapGroup(PID)->GetMapGroupAmount();
	if(nNextID < PETID_LAST)
	{
		m_idLastPet = nNextID;
		return nNextID;
	}
	else if(m_setPetRecycle.size())
	{
		return m_setPetRecycle.pop();
	}
	else
	{
		m_idLastPet = (PETID_FIRST-1) + MapGroup(PID)->GetID();
		LOGERROR("Not enough PET IDs, wrapped by force! The NPC respawn system is faulty!");
		return m_idLastPet;
	}
}

OBJID CMapManager::SpawnNewNpcID()
{
	int nNextID = m_idLastDynaNpc + MapGroup(PID)->GetMapGroupAmount();
	if(nNextID < DYNANPCID_LAST)
	{
		m_idLastDynaNpc = nNextID;
		return nNextID;
	}
	else if(m_setDynaNpcRecycle.size())
	{
		return m_setDynaNpcRecycle.pop();
	}
	else
	{
		m_idLastDynaNpc = (DYNANPCID_FIRST-1) + MapGroup(PID)->GetID();
		LOGERROR("Not enough NPC IDs, wrapped by force! The NPC respawn system is faulty!");
		return m_idLastDynaNpc;
	}
}

OBJID CMapManager::SpawnNewTrapID()
{
	int nNextID = m_idLastTrap + MapGroup(PID)->GetMapGroupAmount();
	if(nNextID < MAGICTRAPID_LAST)
	{
		m_idLastTrap = nNextID;
		return nNextID;
	}
	else if(m_setTrapRecycle.size())
	{
		return m_setTrapRecycle.pop();
	}
	else
	{
		m_idLastTrap = (MAGICTRAPID_FIRST-1) + MapGroup(PID)->GetID();
		LOGERROR("Not enough NPC IDs, wrapped by force! The NPC respawn system is faulty!");
		return m_idLastTrap;
	}
}

OBJID CMapManager::SpawnNewCallPetID()
{
	int nNextID = m_idLastCallPet + MapGroup(PID)->GetMapGroupAmount();
	if(nNextID < CALLPETID_LAST)
	{
		m_idLastCallPet = nNextID;
		return nNextID;
	}
	else if(m_setCallPetRecycle.size())
	{
		return m_setCallPetRecycle.pop();
	}
	else
	{
		m_idLastCallPet = (CALLPETID_FIRST-1) + MapGroup(PID)->GetID();
		LOGERROR("Not enough CALLPET IDs, wrapped by force! The NPC respawn system is faulty!");
		return m_idLastCallPet;
	}
}

OBJID CMapManager::SpawnCopyMapID()
{
	m_idLastCopyMap++;

	if(m_idLastCopyMap >= 4100000000)
	{
		LOGERROR("Not enough CopyMap IDs, more than %u!", 4100000000);
	}

	return m_idLastCopyMap;
}

CGameMap* CMapManager::GetGameMap(OBJID idMap, BOOL bLoad )
{
	CGameMap* pMap = m_pMapSet->GetObj(idMap);
	if(pMap)
		return pMap;

	if(!bLoad)
		return NULL;

	if(!IsDynaMap(idMap))
		return NULL;

	LOGDUMP("Load dyna map %d", idMap);
	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT * FROM %s WHERE id=%u && mapgroup=%u && del_flag=0 LIMIT 1", _TBL_DYNAMAP, idMap, MapGroup(PID)->GetMapGroup());
	IRecordset* pRes = Database()->CreateNewRecordset(szSQL);
	if(!pRes)
	{
		return NULL;
	}

	{
		pMap = CGameMap::CreateNew();
		if(!pMap)
		{
			pRes->Release();
			return NULL;
		}

		IMapData* pMapData = QueryMapData(pRes->GetInt(3));
		CHECKF(pMapData);
		if(!pMap->Create(m_idProcess, pRes, pMapData))
		{
			pMap->ReleaseByOwner();
			pRes->Release();
			return NULL;
		}

		m_pMapSet->AddObj(pMap);
	}
	pRes->Release();
	LOGDUMP("Load dyna map %d OK!", idMap);

	sprintf(szSQL, "SELECT * FROM %s WHERE mapid=%u", _TBL_DYNANPC, idMap);
	 pRes = Database()->CreateNewRecordset(szSQL, true);
	CHECKF(pRes);
	for(int i = 0; i < pRes->RecordCount(); i++, pRes->MoveNext())
	{
		CNpc* pNpc = CNpc::CreateNew();
		IF_OK(pNpc)
		{
			IF_NOT(pNpc->Create(m_idProcess, pRes, true))
				pNpc->ReleaseByOwner();
			else
				RoleManager()->QuerySet()->AddObj(pNpc->QueryRole());
		}
	}
	pRes->Release();

	sprintf(szSQL, "SELECT * FROM %s WHERE recordmap_id=%u", _TBL_PET, idMap);
	 pRes = Database()->CreateNewRecordset(szSQL, true);
	CHECKF(pRes);
	for(int i = 0; i < pRes->RecordCount(); i++, pRes->MoveNext())
	{
		CMonster* pMonster = CMonster::CreateNew();
		IF_OK(pMonster)
		{
			IF_OK(pMonster->Create(m_idProcess, pRes))
			{
				RoleManager()->QuerySet()->AddObj(pMonster->QueryRole());
				pMonster->EnterMapGroup();
			}
			else
				pMonster->ReleaseByOwner();
		}
	}
	pRes->Release();

	return pMap;
}

OBJID CMapManager::CreateDynaMap(const NewMapInfo* pInfo)
{
	CGameMap* pMap = CGameMap::CreateNew();
	CHECKF(pMap);

	OBJID	idMap = pMap->CreateDynaMap(m_idProcess, pInfo);
	if(idMap)
	{
		m_pMapSet->AddObj(pMap);
		return idMap;
	}
	else
		pMap->ReleaseByOwner();

	return ID_NONE;
}

CGameMap* CMapManager::CreateCopyMap(const NewMapInfo* pInfo)
{
	if(m_pMapSet->GetAmount() >= 1200)
	{
		LOGERROR("Map limit. create new copy map failed.");
		return NULL;
	}

	CGameMap* pMap = CGameMap::CreateNew();
	CHECKF(pMap);

	OBJID	idMap = SpawnCopyMapID();
	if(!pMap->CreateCopyMap(m_idProcess, idMap, pInfo))
	{
		pMap->ReleaseByOwner();
		return NULL;
	}

	m_pMapSet->AddObj(pMap);

	if(pInfo->dwCopyKeyHigh)
	{
		__int64 i64Key = ((__int64)pInfo->dwCopyKeyHigh << 32) | pInfo->dwCopyKeyLow;
		m_setCopyMap[i64Key] = idMap;
	}

	return pMap;
}

bool CMapManager::DelCopyMap(OBJID idMap)
{
	CGameMap* pMap = m_pMapSet->GetObj(idMap);
	CHECKF(pMap);

	COPYMAP_SET::iterator it = m_setCopyMap.find(pMap->GetCopyKey());
	if(it != m_setCopyMap.end())
		m_setCopyMap.erase(it);

	m_pMapSet->DelObj(idMap);
	return true;
}

CGameMap* CMapManager::QueryCopyMap(__int64 i64Key)
{
	COPYMAP_SET::iterator it = m_setCopyMap.find(i64Key);
	if(it == m_setCopyMap.end() || it->second == ID_NONE)
		return NULL;

	return m_pMapSet->GetObj(it->second);
}
