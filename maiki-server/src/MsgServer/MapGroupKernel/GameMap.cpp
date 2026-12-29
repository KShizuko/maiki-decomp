#pragma warning(disable: 4786)

#include "GameObj.h"
#include "GameMap.h"
#include <algorithm>
#include "AllMsg.h"
#include "GameData.h"
#include "I_MapData.h"
#include "MapGroup.h"
#include "BaseFunc.h"
#include "WeatherRegion.h"
#include "RoleManager.h"
#include "Array.h"
#include "User.h"
#include "Npc.h"
#include "AINpc.h"
#include "Eudemon.h"
#include "MapItem.h"
#include "MapManager.h"
#include "UserManager.h"
#include "GameAction.h"
#include "PKGameMgr.h"
#include "ClusterMsg.h"

#define		MAPDATA_VERSION		((LPCTSTR)true)
const DWORD	DEFAULT_LIGHTRGB		= 0xFFFFFFFF;

MYHEAP_IMPLEMENTATION(CGameMap,s_heap)
char	szMapTable[]		= _TBL_MAP;
char	szRegionTable[]		= _TBL_REGION;
char	szPortalTable[]		= _TBL_PORTAL;
char	szPasswayTable[]	= _TBL_PASSWAY;
POINT	s_posAround[]		= { {-1,0}, {1,0}, {0,-1}, {0,1}, {-1,1}, {1,1}, {-1,-1}, {1,-1} };
UINT	s_nAroundAmount		= sizeof(s_posAround)/sizeof(s_posAround[0]);
#include "G_Common.h"

CDbGameMapData::~CDbGameMapData()
{
	SAFE_RELEASE(m_pData);
}

bool CDbGameMapData::Create(IRecordset* pRes)
{
	CHECKF(m_pData == NULL);

	m_pData = CGameMapData::CreateNew();
	CHECKF(m_pData);

	return m_pData->Create(pRes);
}

CMemGameMapData::~CMemGameMapData()
{
}

bool CMemGameMapData::Create(const NewMapInfo* pInfo)
{
	memcpy(&m_info, pInfo, sizeof(m_info));
	return true;
}

int CMemGameMapData::GetInt(GAMEMAPDATA idx)
{
	switch(idx)
	{
	case	GAMEMAPDATA_MAPDOC:			return m_info.nMapDoc;
	case	GAMEMAPDATA_TYPE:			return m_info.nType;
	case	GAMEMAPDATA_OWNERID_:		return m_info.idOwner;
	case	GAMEMAPDATA_MAPGROUP:		return m_info.nMapGroup;
	case	GAMEMAPDATA_PORTAL0_X:		return m_info.nPortalX;
	case	GAMEMAPDATA_PORTAL0_Y:		return m_info.nPortalY;
	case	GAMEMAPDATA_REBORN_MAPID:	return m_info.idRebornMap;
	case	GAMEMAPDATA_REBORN_PORTAL:	return m_info.nRebornPortal;
	case	GAMEMAPDATA_RESOURCE_LEV:	return m_info.nResLev;
	case	GAMEMAPDATA_OWNERTYPE:		return m_info.nOwnerType;
	case	GAMEMAPDATA_LINKMAP:		return m_info.idLikeMap;
	case	GAMEMAPDATA_LINK_X:			return m_info.nLinkX;
	case	GAMEMAPDATA_LINK_Y:			return m_info.nLinkY;
	}
	LOGERROR("CMemGameMapData::GetInt idx:%u", idx);
	return 0;
}

LPCTSTR CMemGameMapData::GetStr(GAMEMAPDATA idx)
{
	if(idx == GAMEMAPDATA_NAME)
		return m_info.szName;

	LOGERROR("CMemGameMapData::GetInt idx:%u", idx);
	return "";
}

void CMemGameMapData::SetInt(GAMEMAPDATA idx, int nData)
{
	switch(idx)
	{
	case	GAMEMAPDATA_MAPDOC:			m_info.nMapDoc			= nData;	return;
	case	GAMEMAPDATA_TYPE:			m_info.nType			= nData;	return;
	case	GAMEMAPDATA_OWNERID_:		m_info.idOwner			= nData;	return;
	case	GAMEMAPDATA_MAPGROUP:		m_info.nMapGroup		= nData;	return;
	case	GAMEMAPDATA_PORTAL0_X:		m_info.nPortalX			= nData;	return;
	case	GAMEMAPDATA_PORTAL0_Y:		m_info.nPortalY			= nData;	return;
	case	GAMEMAPDATA_REBORN_MAPID:	m_info.idRebornMap		= nData;	return;
	case	GAMEMAPDATA_REBORN_PORTAL:	m_info.nRebornPortal	= nData;	return;
	case	GAMEMAPDATA_RESOURCE_LEV:	m_info.nResLev			= nData;	return;
	case	GAMEMAPDATA_OWNERTYPE:		m_info.nOwnerType		= nData;	return;
	case	GAMEMAPDATA_LINKMAP:		m_info.idLikeMap		= nData;	return;
	case	GAMEMAPDATA_LINK_X:			m_info.nLinkX			= nData;	return;
	case	GAMEMAPDATA_LINK_Y:			m_info.nLinkY			= nData;	return;
	}
	LOGERROR("CMemGameMapData::SetInt idx:%u", idx);
}

void CMemGameMapData::SetStr(GAMEMAPDATA idx, LPCTSTR szData, int nSize)
{
	if(idx == GAMEMAPDATA_NAME)
		SafeCopy(m_info.szName, szData, nSize);

	LOGERROR("CMemGameMapData::SetStr idx:%u", idx);
}

CGameMap::CGameMap()
{
	SetObjType(OBJ_MAP);

	m_idProcess = PROCESS_NONE;

	m_pData		= NULL;
	m_pMapData	= NULL;
	m_setRegion	= NULL;
	m_dwRegionTypeMask	= 0;
	m_setWeather	= NULL;
	m_dwLightRGB	= DEFAULT_LIGHTRGB;
	m_nStatus	= STATUS_NONE;
	m_pDataEx	= NULL;
	m_nCellSize	= 0;
	m_id		= ID_NONE;
	m_nEraseDelay	= 0;
	m_tEraseStart	= 0;
	m_nEraseState	= ERASE_MAP_NONE;
	m_i64CopyKey	= 0;
	m_dwPart56	= 0;
	m_tMinute	= 0;
}

CGameMap::~CGameMap()
{
	if(m_pDataEx)
		free(m_pDataEx);
	if(m_pData)
	{
		if(IsDynaMap())
			m_pData->Update();
		m_pData->Release();
	}
	if(m_setRegion)
		m_setRegion->Release();
	if(m_setWeather)
		m_setWeather->Release();
	m_setUser.clear();
}

bool CGameMap::Create(PROCESS_ID idProcess, IRecordset* pRes, IMapData* pMapData)
{
	CHECKF(pMapData);

	m_idProcess = idProcess;

	CDbGameMapData* pData	= new CDbGameMapData;
	if(!pData || !pData->Create(pRes))
		return false;
	m_pMapData	= pMapData;
	m_pData		= pData;
	m_id		= m_pData->GetInt(GAMEMAPDATA(0));

	m_setBlock.resize(GetWidthOfBlock());
	for(int i = 0; i < m_setBlock.size(); i++)
	{
		m_setBlock[i].resize(GetHeightOfBlock());
		for(int j = 0; j < m_setBlock[i].size(); j++)
			m_setBlock[i][j].Create();
	}
	m_nCellSize	= GetWidth() * GetHeight();
	m_pDataEx	= (BYTE*)calloc(1, m_nCellSize);
	CHECKF(m_pDataEx);

	m_setRegion = CRegionSet::CreateNew(true);
	CHECKF(m_setRegion);
	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT * FROM %s WHERE mapid=%u", szRegionTable, GetID());
	if(!m_setRegion->Create(szSQL, Database()))
		return false;
	for(int i = 0; i < m_setRegion->GetAmount(); i++)
	{
		CRegionData*	pData = m_setRegion->GetObjByIndex(i);
		if(pData)
			m_dwRegionTypeMask	|= pData->GetInt(REGIONDATA_TYPE);
	}

	m_setWeather	= CWeatherSet::CreateNew(true);
	CHECKF(m_setWeather);
	for(int i = 0; i < m_setRegion->GetAmount(); i++)
	{
		CRegionData*	pData = m_setRegion->GetObjByIndex(i);
		if(pData && (pData->GetInt(REGIONDATA_TYPE) & REGION_WEATHER))
		{
			CWeatherRegion* pWeather = CWeatherRegion::CreateNew();
			CHECKF(pWeather);
			IF_OK(pWeather->Create(pData, idProcess))
				m_setWeather->AddObj(pWeather);
			else
				pWeather->ReleaseByOwner();
		}
	}

	m_tMinute	= clock() / 1000;
	return true;
}

bool CGameMap::CreateCopyMap(PROCESS_ID idProcess, OBJID idMap, const NewMapInfo* pInfo)
{
	m_idProcess = idProcess;
	CMemGameMapData* pData	= new CMemGameMapData;
	CHECKF(pData);
	m_id	= idMap;
	if(!pData->Create(pInfo))
		return false;
	m_pData	= pData;

	m_pMapData	= MapManager()->QueryMapData(pInfo->nMapDoc);
	CHECKF(m_pMapData);

	m_i64CopyKey	= ((__int64)(int)pInfo->dwCopyKeyHigh << 32) | pInfo->dwCopyKeyLow;

	m_setBlock.resize(GetWidthOfBlock());
	for(int i = 0; i < m_setBlock.size(); i++)
	{
		m_setBlock[i].resize(GetHeightOfBlock());
		for(int j = 0; j < m_setBlock[i].size(); j++)
			m_setBlock[i][j].Create();
	}
	m_nCellSize	= GetWidth() * GetHeight();
	m_pDataEx	= (BYTE*)calloc(1, m_nCellSize);
	CHECKF(m_pDataEx);

	m_setRegion = CRegionSet::CreateNew(true);
	CHECKF(m_setRegion);

	m_setWeather	= CWeatherSet::CreateNew(true);
	CHECKF(m_setWeather);
	return true;
}

void CGameMap::OnTimer(DWORD tCurr)
{
	if(clock() / 1000 >= m_tMinute + 60)
	{
		m_tMinute	= clock() / 1000;
		MapGroup(PID)->GetPKGameMgr()->OnMapTimer(this);
	}
	for(int i = 0; i < m_setWeather->GetAmount(); i++)
	{
		CWeatherRegion* pWeather = m_setWeather->GetObjByIndex(i);
		if(pWeather)
			pWeather->QueryWeather()->OnTimer();
	}
}

bool CGameMap::QueryObjInPos(int nPosX, int nPosY, OBJID idObjType, void** ppObj)
{
	*ppObj = NULL;
	CHECKF(idObjType != ID_NONE);

	IThingSet* pSet = QueryBlock(nPosX, nPosY).QuerySet();
	for(int i = 0; i < pSet->GetAmount(); i++)
	{
		IMapThing* pTarget = pSet->GetObjByIndex(i);
		void* pTemp;
		if(pTarget && pTarget->QueryObj(idObjType, &pTemp) && pTarget->GetPosX() == nPosX && pTarget->GetPosY() == nPosY)
		{
			*ppObj = pTemp;
			return true;
		}
	}
	return false;
}

bool CGameMap::QueryObj(int nCenterX, int nCenterY, OBJID idObjType, OBJID idObj, void** ppObj)
{
	*ppObj = NULL;
	CHECKF(idObjType != ID_NONE);

	void* pTemp = NULL;
	int x,y,z;
	FOR_9_BLOCKTHINGS(this, nCenterX, nCenterY)
	{
		IMapThing* pTarget = QueryThingByIndex(x,y,z);
		if(pTarget && pTarget->QueryObj(idObjType, &pTemp))
		{
			if (idObj != ID_NONE)
			{
				if (pTarget->GetID() == idObj)
				{
					*ppObj = pTemp;
					return true;
				}
			}
			else
			{
				*ppObj = pTemp;
				return true;
			}
		}
	}
	return false;
}

IRole* CGameMap::QueryRole(int nCenterX, int nCenterY, OBJID idObj)
{

	IRole*	pRole	= NULL;
	int x,y,z;
	FOR_9_BLOCKTHINGS(this, nCenterX, nCenterY)
	{
		IMapThing* pTarget = QueryThingByIndex(x,y,z);
		if (pTarget && pTarget->QueryRole(IPP_OF(pRole)))
		{
			if (idObj == ID_NONE
					&& pTarget->GetPosX() == nCenterX
					&& pTarget->GetPosY() == nCenterY)
			{
				return pRole;
			}

			if (pTarget->GetID() == idObj)
				return pRole;
		}
	}
	return NULL;
}

IRole* CGameMap::QueryRoleByPos(int nPosX, int nPosY)
{
	if(!IsValidPoint(nPosX, nPosY))
		return NULL;

	IRole*	pRole	= NULL;
	IThingSet* pSet = QueryBlock(nPosX, nPosY).QuerySet();
	for(int i = 0; i < pSet->GetAmount(); i++)
	{
		IMapThing* pTarget = pSet->GetObjByIndex(i);
		if (pTarget && pTarget->QueryRole(IPP_OF(pRole))
					&& pTarget->GetPosX() == nPosX && pTarget->GetPosY() == nPosY)
		{
			return pRole;
		}
	}
	return NULL;
}

void CGameMap::SendBlockInfo(IRole* pRole)
{
	CHECK(pRole);

	void* pTemp = NULL;
	if(pRole->QueryObj(OBJ_USER, IPP_OF(pTemp)))
	{
		int x,y;
		FOR_9_BLOCKS(this, pRole->GetPosX(), pRole->GetPosY())
		{
			IThingSet* pSet = BlockByIndex(x,y).QuerySet();
			for(int i = 0; i < pSet->GetAmount(); i++)
			{
				IMapThing* pMapThing = pSet->GetObjByIndex(i);
				if(pMapThing && !(pMapThing->GetObjType() == OBJ_USER && pMapThing->GetID() == pRole->GetID()) )
				{
					if(!( IsNewbieMap() && pMapThing->GetObjType() == OBJ_USER ))
						pMapThing->SendShow(pRole);
				}
			}
		}
	}
	else
	{
		CUser* pUser = NULL;
		int x,y;
		FOR_9_BLOCKS(this, pRole->GetPosX(), pRole->GetPosY())
		{
			IThingSet* pSet = BlockByIndex(x,y).QuerySet();
			for(int i = 0; i < pSet->GetAmount(); i++)
			{
				IMapThing* pMapThing = pSet->GetObjByIndex(i);
				if(pMapThing && pMapThing->GetObjType() == OBJ_USER)
				{
					pMapThing->SendShow(pRole);
				}
			}
		}
	}
}
void CGameMap::BroadcastBlockMsg(IMapThing* pThing, CNetMsg* pMsg, bool bSendSelf )
{
	ASSERT(pMsg);

	void*	pObj	= NULL;
	IRole*	pRole	= NULL;
	CMonster* pMonster = NULL;
	bool	bSendToNpc = (pThing->QueryObj(OBJ_USER, IPP_OF(pObj))
							|| (pThing->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)) && (pMonster->IsCallPet() || pMonster->IsEudemon()))
							|| bSendSelf);

	DEBUG_TRY
	CClusterMsg	msgCluster;
	CHECK(msgCluster.Create(pMsg));

	int		nPosX	= pThing->GetPosX();
	int		nPosY	= pThing->GetPosY();
	OBJID	idThing	= pThing->GetID();
	CEudemon* pEudemon = NULL;
	if(pThing->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
	{
		CUser* pOwner = pEudemon->QueryOwnerUser();
		if(pOwner)
			idThing	= pOwner->GetID();
	}

	int x,y,z;
	FOR_9_BLOCKTHINGS(this, nPosX, nPosY)
	{
		IMapThing* pTarget = QueryThingByIndex(x,y,z);
		if(pTarget && pTarget->QueryRole(IPP_OF(pRole)) && pRole->IsObjType(OBJ_USER|OBJ_MONSTER) && pRole->GetDistance(nPosX, nPosY) <= CELLS_PER_VIEW)
		{
			if(bSendSelf || pRole->GetID() != idThing)
			{
				CUser* pUser = NULL;
				if(pTarget->QueryObj(OBJ_USER, IPP_OF(pUser)))
				{
					msgCluster.AddSocket(pUser->GetSocketID());
				}
				else if(bSendToNpc && pTarget->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)) && pMonster->IsObjType(OBJ_MONSTER))
				{
					pMonster->SendMsg(pMsg);
					bSendToNpc = false;
				}
			}
		}
	}

	if(msgCluster.GetSocketAmount() > 0)
		MapGroup(PID)->QueryIntraMsg()->SendClientMsgList(&msgCluster);
	DEBUG_CATCH("BroadcastBlockMsg")
}

void CGameMap::BroadcastBlockUserMsg(IMapThing* pThing, CNetMsg* pMsg, bool bSendSelf )
{
	CHECK(pMsg);

	IRole*	pRole	= NULL;

	DEBUG_TRY
	CClusterMsg	msgCluster;
	CHECK(msgCluster.Create(pMsg));

	int		nPosX	= pThing->GetPosX();
	int		nPosY	= pThing->GetPosY();
	OBJID	idThing	= pThing->GetID();
	CEudemon* pEudemon = NULL;
	if(pThing->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
		idThing	= pEudemon->GetOwnerID();

	int x,y,z;
	FOR_9_BLOCKTHINGS(this, nPosX, nPosY)
	{
		IMapThing* pTarget = QueryThingByIndex(x,y,z);
		CUser* pUser = NULL;
		if(pTarget && pTarget->QueryRole(IPP_OF(pRole)) && pRole->IsObjType(OBJ_USER) && pRole->GetDistance(nPosX, nPosY) <= CELLS_PER_VIEW
				&& (bSendSelf || pRole->GetID() != idThing) && pTarget->QueryObj(OBJ_USER, IPP_OF(pUser)))
		{
			msgCluster.AddSocket(pUser->GetSocketID());
		}
	}

	if(msgCluster.GetSocketAmount() > 0)
		MapGroup(PID)->QueryIntraMsg()->SendClientMsgList(&msgCluster);
	DEBUG_CATCH("BroadcastBlockMsg")
}

void CGameMap::BroadcastBlockMsg(int nPosX, int nPosY, CNetMsg* pMsg)
{
	ASSERT(pMsg);

	bool bSendNpcAlready = false;
	void*	pObj	= NULL;
	IRole*	pRole	= NULL;

	int x,y,z;
	FOR_9_BLOCKTHINGS(this, nPosX, nPosY)
	{
		DEBUG_TRY
		IMapThing* pTarget = QueryThingByIndex(x,y,z);
		if(pTarget && pTarget->QueryRole(IPP_OF(pRole)) && pRole->GetDistance(nPosX, nPosY) <= CELLS_PER_VIEW)
		{
			CMonster* pMonster = NULL;
			if (pTarget->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)) && !bSendNpcAlready)
			{
				if (pMonster->IsCallPet() || pMonster->IsEudemon())
				{
				}
				else
				{
					pRole->SendMsg(pMsg);
					bSendNpcAlready = true;
				}
			}

			CUser* pUser;
			if (pTarget->QueryObj(OBJ_USER, IPP_OF(pUser)))
			{
				if(!pUser->IsAgent())
				{
					pRole->SendMsg(pMsg);
				}
				else if(!bSendNpcAlready)
				{
					pRole->SendMsg(pMsg);
					bSendNpcAlready = true;
				}
			}
		}
		DEBUG_CATCH("BroadcastBlockMsg")
	}
}

void CGameMap::EnterRoom(IMapThing* pThing, BOOL bWithBlock )
{
	CHECK(pThing);

	int nPosX = pThing->GetPosX();
	int nPosY = pThing->GetPosY();
	CGameBlock* pBlock = QueryBlockPtr(nPosX, nPosY);
	if(pBlock)
	{
		pBlock->QuerySet()->AddObj(pThing);
		if(bWithBlock)
			m_pMapData->IncRole(nPosX, nPosY);

		CUser* pUser = NULL;
		if(pThing->QueryObj(OBJ_USER, IPP_OF(pUser)))
			AddUser(pUser->GetID());
	}
}

void CGameMap::LeaveRoom(IMapThing* pThing, BOOL bWithBlock )
{
	CHECK(pThing);

	int nPosX = pThing->GetPosX();
	int nPosY = pThing->GetPosY();
	CGameBlock* pBlock = QueryBlockPtr(nPosX, nPosY);
	if(pBlock)
	{
		pBlock->QuerySet()->DelObj(pThing->GetID(), pThing->GetObjType());
		if(bWithBlock)
			m_pMapData->DecRole(nPosX, nPosY);

		CUser* pUser = NULL;
		if(pThing->QueryObj(OBJ_USER, IPP_OF(pUser)))
			DelUser(pUser->GetID());
	}
}

void CGameMap::MoveTo(IRole* pRole, int nNewPosX, int nNewPosY, BOOL bLeaveBlock , BOOL bEnterBlock )
{
	CHECK(pRole);

	if(bLeaveBlock)
		m_pMapData->DecRole(pRole->GetPosX(), pRole->GetPosY());
	if(bEnterBlock)
		m_pMapData->IncRole(nNewPosX, nNewPosY);

	if(Block(pRole->GetPosX()) == Block(nNewPosX) && Block(pRole->GetPosY()) == Block(nNewPosY))
		return;

	IMapThing* pThing = pRole->QueryMapThing();
	CHECK(pThing);

	QueryBlock(pThing->GetPosX(), pThing->GetPosY()).QuerySet()->DelObj(pThing->GetID(), pThing->GetObjType());
	QueryBlock(nNewPosX, nNewPosY).QuerySet()->AddObj(pThing);
}

void CGameMap::SendRegionInfo(CUser* pUser)
{
	for(int i = 0; i < m_setWeather->GetAmount(); i++)
	{
		CWeatherRegion* pRegion = m_setWeather->GetObjByIndex(i);
		if(pRegion && IsInRegion(pRegion->QueryRegion(), pUser->GetMapID(), pUser->GetPosX(), pUser->GetPosY()))
		{
			pRegion->QueryWeather()->SendWeather(pUser);
			pUser->SetWeatherID(pRegion->GetID());
			return;
		}
	}
}

void CGameMap::ClearRegionInfo(CUser* pUser)
{
	if(pUser->GetWeatherID() != ID_NONE)
	{
		CWeather::SendNoWeather(pUser);
		pUser->SetWeatherID(ID_NONE);
	}
}

void CGameMap::ChangeRegion(CUser* pUser, int nNewPosX, int nNewPosY)
{
	for(int i = 0; i < m_setWeather->GetAmount(); i++)
	{
		CWeatherRegion* pRegion = m_setWeather->GetObjByIndex(i);
		if(pRegion && IsInRegion(pRegion->QueryRegion(), pUser->GetMapID(), nNewPosX, nNewPosY))
		{
			if(pUser->GetWeatherID() != pRegion->GetID())
			{
				pRegion->QueryWeather()->SendWeather(pUser);
				pUser->SetWeatherID(pRegion->GetID());
			}
			return;
		}
	}

	if(pUser->GetWeatherID() != ID_NONE)
	{
		CWeather::SendNoWeather(pUser);
		pUser->SetWeatherID(ID_NONE);
	}
}

bool CGameMap::FindStandPos(int x, int y, int nRange, POINT* pPos)
{
	if(IsStandEnable(x, y))
	{
		pPos->x	= x;
		pPos->y	= y;
		return true;
	}

	bool	bFound	= false;
	pPos->x	= -1;
	pPos->y	= -1;
	for(int r = 1; r < nRange - 1; r++)
	{
		for(UINT k = 0; k < s_nAroundAmount; k++)
		{
			int	nPosX	= x + s_posAround[k].x + r;
			int	nPosY	= y + s_posAround[k].y + r;
			if(IsStandEnable(nPosX, nPosY))
			{
				pPos->x	= nPosX;
				pPos->y	= nPosY;
				bFound	= true;
				return bFound;
			}
		}
	}
	for(UINT k = 0; k < s_nAroundAmount / 2; k++)
	{
		int	nPosX	= x + s_posAround[k].x + (nRange - 1);
		int	nPosY	= y + s_posAround[k].y + (nRange - 1);
		if(IsStandEnable(nPosX, nPosY))
		{
			pPos->x	= nPosX;
			pPos->y	= nPosY;
			bFound	= true;
			return bFound;
		}
	}
	return bFound;
}

bool CGameMap::IsStandEnable(int nPosX, int nPosY)
{
	if(!IsValidPoint(nPosX, nPosY))
		return false;
	if(GetDataEx(nPosX, nPosY) & 2)
		return false;
	return (m_pMapData->GetFloorMask(nPosX, nPosY) == 0);
}

bool CGameMap::IsMoveEnable(int x, int y)
{
	if(!IsValidPoint(x, y))
		return false;
	if(m_pMapData->GetFloorMask(x, y) != 0)
		return false;

	return !(GetDataEx(x, y) & 2);
}

bool CGameMap::IsMoveEnable(int xSour, int ySour, int x, int y, int nClimbCap)
{
	if(!IsValidPoint(x, y))
		return false;
	if(m_pMapData->GetFloorMask(x, y) != 0)
		return false;
	if(GetDataEx(x, y) & 2)
		return false;
	if(m_pMapData->GetFloorAlt(x, y) - m_pMapData->GetFloorAlt(xSour, ySour) > nClimbCap)
		return false;

	return true;
}

bool CGameMap::IsAltEnable(const POINT& posSour, const POINT& pos, int nAltDiff)
{
	if(!IsValidPoint(pos))
		return false;
	if(abs(m_pMapData->GetFloorAlt(pos.x, pos.y) - m_pMapData->GetFloorAlt(posSour.x, posSour.y)) >= nAltDiff)
		return false;

	return true;
}

bool CGameMap::IsAltOver(const POINT& pos, int nAlt)
{
	if(!IsValidPoint(pos))
		return false;

	if(m_pMapData->GetFloorAlt(pos.x, pos.y) > nAlt)
		return true;

	return false;
}

bool CGameMap::IsInRegionType(DWORD nRegionTypeMask, int x, int y)
{
	if(!(m_dwRegionTypeMask & nRegionTypeMask))
		return false;

	DWORD	dwType8		= nRegionTypeMask & 0x08;
	DWORD	dwType10	= nRegionTypeMask & 0x10;
	DWORD	dwType80	= nRegionTypeMask & 0x80;
	if(dwType8 && (dwType10 || dwType80) || dwType10 && dwType80)
	{
		ASSERT(!"nRegionTypeMask error.");
		return false;
	}

	OBJID	idMap	= GetID();
	DWORD	dwMask	= nRegionTypeMask & ~(0x08|0x10|0x80);
	if(dwMask)
	{
		for(int i = 0; i < QueryRegionSet()->GetAmount(); i++)
		{
			CRegionData* pData = QueryRegionSet()->GetObjByIndex(i);
			if(pData && (pData->GetInt(REGIONDATA_TYPE) & dwMask) && IsInRegion(pData, idMap, x, y))
				return true;
		}
	}

	int		nPriority		= 0;
	int		nPriorityOther	= 0;
	bool	bFound			= false;
	if(dwType8 == 0x08)
	{
		for(int i = 0; i < QueryRegionSet()->GetAmount(); i++)
		{
			CRegionData* pData = QueryRegionSet()->GetObjByIndex(i);
			if(!pData)
				continue;
			if((pData->GetInt(REGIONDATA_TYPE) & 0x08) && IsInRegion(pData, GetID(), x, y))
			{
				if(nPriority <= pData->GetInt(REGIONDATA_PRIORITY))
					nPriority	= pData->GetInt(REGIONDATA_PRIORITY);
				bFound	= true;
			}
			else if((pData->GetInt(REGIONDATA_TYPE) & 0x10) && IsInRegion(pData, GetID(), x, y))
			{
				if(nPriorityOther <= pData->GetInt(REGIONDATA_PRIORITY))
					nPriorityOther	= pData->GetInt(REGIONDATA_PRIORITY);
			}
		}
	}
	else if(dwType10 == 0x10)
	{
		for(int i = 0; i < QueryRegionSet()->GetAmount(); i++)
		{
			CRegionData* pData = QueryRegionSet()->GetObjByIndex(i);
			if(!pData)
				continue;
			if((pData->GetInt(REGIONDATA_TYPE) & 0x08) && IsInRegion(pData, GetID(), x, y))
			{
				if(nPriorityOther <= pData->GetInt(REGIONDATA_PRIORITY))
					nPriorityOther	= pData->GetInt(REGIONDATA_PRIORITY);
			}
			else if((pData->GetInt(REGIONDATA_TYPE) & 0x10) && IsInRegion(pData, GetID(), x, y))
			{
				if(nPriority <= pData->GetInt(REGIONDATA_PRIORITY))
					nPriority	= pData->GetInt(REGIONDATA_PRIORITY);
				bFound	= true;
			}
		}
	}
	else if(dwType80 == 0x80)
	{
		for(int i = 0; i < QueryRegionSet()->GetAmount(); i++)
		{
			CRegionData* pData = QueryRegionSet()->GetObjByIndex(i);
			if(!pData)
				continue;
			if((pData->GetInt(REGIONDATA_TYPE) & 0x80) && IsInRegion(pData, GetID(), x, y))
			{
				if(nPriority <= pData->GetInt(REGIONDATA_PRIORITY))
					nPriority	= pData->GetInt(REGIONDATA_PRIORITY);
				bFound	= true;
			}
			else if((pData->GetInt(REGIONDATA_TYPE) & 0x10) && IsInRegion(pData, GetID(), x, y))
			{
				if(nPriorityOther <= pData->GetInt(REGIONDATA_PRIORITY))
					nPriorityOther	= pData->GetInt(REGIONDATA_PRIORITY);
			}
		}
	}
	else
		return false;

	if(bFound)
		return nPriority >= nPriorityOther;
	return false;
}

bool CGameMap::IsInRegion(CRegionData* pData, OBJID idMap, int x, int y)
{
	if(idMap == pData->GetInt(REGIONDATA_MAPID)
			&& x >= pData->GetInt(REGIONDATA_BOUND_X) && x < pData->GetInt(REGIONDATA_BOUND_X) + pData->GetInt(REGIONDATA_BOUND_CX)
			&& y >= pData->GetInt(REGIONDATA_BOUND_Y) && y < pData->GetInt(REGIONDATA_BOUND_Y) + pData->GetInt(REGIONDATA_BOUND_CY))
		return true;

	return false;
}

bool CGameMap::IsNearRegionType(DWORD nRegionTypeMask, int x, int y)
{
	if(!nRegionTypeMask)
		return false;

	RECT	rectView;
	MakeViewRect(x, y, &rectView);
	for(int i = 0; i < QueryRegionSet()->GetAmount(); i++)
	{
		CRegionData* pData = QueryRegionSet()->GetObjByIndex(i);
		if(pData && (pData->GetInt(REGIONDATA_TYPE) & nRegionTypeMask))
		{
			RECT	rectRegion;
			rectRegion.left		= pData->GetInt(REGIONDATA_BOUND_X);
			rectRegion.top		= pData->GetInt(REGIONDATA_BOUND_Y);
			rectRegion.right	= pData->GetInt(REGIONDATA_BOUND_X) + pData->GetInt(REGIONDATA_BOUND_CX);
			rectRegion.bottom	= pData->GetInt(REGIONDATA_BOUND_Y) + pData->GetInt(REGIONDATA_BOUND_CY);
			if(IsRectIntersect(&rectView, &rectRegion, NULL))
				return true;
		}
	}

	return false;
}

void CGameMap::CollectMapThing(MAPTHING_SET& setMapThing, const POINT pos, int nRange, OBJID idObjTypeUnion)
{

	int	nSize		= nRange*2 + 1;
	int	nBufSize	= nSize * nSize;
	setMapThing.resize(nBufSize);

	int x,y,z;
	FOR_9_BLOCKTHINGS(this, pos.x, pos.y)
	{
		IMapThing* pThing = QueryThingByIndex(x,y,z);
		if(pThing && ::IsObjType(pThing->GetObjType(), idObjTypeUnion)
				&& Distance(pThing->GetPosX(), pThing->GetPosY(), pos.x, pos.y) <= nRange)
		{
			int idx = POS2INDEX(pThing->GetPosX() - (pos.x - nRange), pThing->GetPosY() - (pos.y - nRange), nSize, nSize);
			IF_OK(idx >= 0 && idx < nBufSize)
				setMapThing[idx]	= pThing;
		}
	}
}

void CGameMap::CollectTargetByFan(MAPTHING_SET& setMapThing, OBJID idObjTypeUnion, const POINT& posSour, const POINT& posTarget, int nRange, int nAngle)
{
	CHECK(nAngle > 0 && nAngle < 360);

	setMapThing.clear();
	if(posSour.x == posTarget.x && posSour.y == posTarget.y)
		return;

	const float	PI	= static_cast<float>(3.1415926535);
	float	fHalfAngle	= nAngle * (PI / 360);
	float	fDir		= GetRadian(posSour.x, posSour.y, posTarget.x, posTarget.y);

	int x,y,z;
	FOR_9_BLOCKTHINGS(this, posSour.x, posSour.y)
	{
		IMapThing* pThing = QueryThingByIndex(x,y,z);
		if(pThing && ::IsObjType(pThing->GetObjType(), idObjTypeUnion)
				&& Distance(pThing->GetPosX(), pThing->GetPosY(), posSour.x, posSour.y) <= nRange
				&& !(pThing->GetPosX() == posSour.x && pThing->GetPosY() == posSour.y))
		{
			double	fDelta	= fabs(fDir - GetRadianD(posSour.x, posSour.y, pThing->GetPosX(), pThing->GetPosY()));
			if(fDelta <= fHalfAngle || fDelta >= (double)(2*PI) - fHalfAngle)
				setMapThing.push_back(pThing);
		}
	}
}

void CGameMap::CollectTargetByCircle(MAPTHING_SET& setMapThing, OBJID idObjTypeUnion, const POINT& pos, int nRange)
{
	setMapThing.clear();

	int x,y,z;
	FOR_9_BLOCKTHINGS(this, pos.x, pos.y)
	{
		IMapThing* pThing = QueryThingByIndex(x,y,z);
		if(pThing && ::IsObjType(pThing->GetObjType(), idObjTypeUnion)
				&& IsInCircleRange(pThing->GetPosX(), pThing->GetPosY(), pos.x, pos.y, nRange))
			setMapThing.push_back(pThing);
	}
}

void CGameMap::CollectTargetByRect(MAPTHING_SET& setMapThing, OBJID idObjTypeUnion, int x, int y, int cx, int cy)
{
	CHECK(idObjTypeUnion != ID_NONE);

	int	nRight		= x + cx;
	int	nBottom		= y + cy;
	int	nBlockLeft	= x / CELLS_PER_BLOCK;
	int	nBlockTop	= y / CELLS_PER_BLOCK;
	int	nBlockRight	= (nRight % CELLS_PER_BLOCK) ? nRight / CELLS_PER_BLOCK + 1 : nRight / CELLS_PER_BLOCK;
	int	nBlockBottom	= (nBottom % CELLS_PER_BLOCK) ? nBottom / CELLS_PER_BLOCK + 1 : nBottom / CELLS_PER_BLOCK;
	int	nMaxBlockX	= (GetWidth() - 1) / CELLS_PER_BLOCK;
	int	nMaxBlockY	= (GetHeight() - 1) / CELLS_PER_BLOCK;
	nBlockLeft		= __min(nBlockLeft, nMaxBlockX);
	nBlockTop		= __min(nBlockTop, nMaxBlockY);
	nBlockRight		= __min(nBlockRight, nMaxBlockX);
	nBlockBottom	= __min(nBlockBottom, nMaxBlockY);

	for(int i = nBlockLeft; i <= nBlockRight; i++)
	{
		for(int j = nBlockTop; j <= nBlockBottom; j++)
		{
			IThingSet* pSet = BlockByIndex(i, j).QuerySet();
			if(!pSet)
				continue;
			for(int k = 0; k < pSet->GetAmount(); k++)
			{
				IMapThing* pThing = pSet->GetObjByIndex(k);
				if(pThing && ::IsObjType(pThing->GetObjType(), idObjTypeUnion)
						&& pThing->GetPosX() >= x && pThing->GetPosX() <= nRight
						&& pThing->GetPosY() >= y && pThing->GetPosY() <= nBottom)
					setMapThing.push_back(pThing);
			}
		}
	}
}

void CGameMap::CollectTargetByPolygon(MAPTHING_SET& setMapThing, OBJID idObjTypeUnion, const POINT& pos, POINT* setVertex, int nVertex)
{
	setMapThing.clear();
	CHECK(setVertex && nVertex > 0);

	HRGN	hRgn	= ::CreatePolygonRgn(setVertex, nVertex, ALTERNATE);
	DEBUG_TRY
	int x,y,z;
	FOR_9_BLOCKTHINGS(this, pos.x, pos.y)
	{
		IMapThing* pThing = QueryThingByIndex(x,y,z);
		if(pThing && ::IsObjType(pThing->GetObjType(), idObjTypeUnion)
				&& ::PtInRegion(hRgn, pThing->GetPosX(), pThing->GetPosY()))
			setMapThing.push_back(pThing);
	}
	DEBUG_CATCH("CollectTargetByPolygon")
	::DeleteObject(hRgn);
}

bool CGameMap::FindDropItemCell(int nRange, POINT* pPos)
{
	int	nSize		= nRange*2 + 1;
	int	nBufSize	= nSize * nSize;
	MAPTHING_SET	setItem;

	CollectMapThing(setItem, *pPos, nRange, OBJ_MAPITEM);

	int		nIndex = ::RandGet(nBufSize);
	if(!setItem[nIndex])
	{
		POINT	posTest;
		int		nLeft	= pPos->x - nRange;
		int		nTop	= pPos->y - nRange;
		posTest.x	= nLeft + INDEX2X(nIndex, nSize, nSize);
		posTest.y	= nTop + INDEX2Y(nIndex, nSize, nSize);
		if(IsLayItemEnable(posTest.x, posTest.y))
		{
			*pPos = posTest;
			return true;
		}
	}

	int		nMinRange = nRange + 1;
	int		ret	= false;
	POINT	posFree;
	for(int i = __max(pPos->x-nRange, 0); i <= pPos->x+nRange && i < GetWidth(); i++)
	{
		for(int j = __max(pPos->y-nRange, 0); j <= pPos->y+nRange && j < GetHeight(); j++)
		{
			int idx = POS2INDEX(i - (pPos->x - nRange), j - (pPos->y - nRange), nSize, nSize);
			IF_OK(idx >= 0 && idx < nBufSize)
				if(setItem[idx])
					continue;

			if(IsLayItemEnable(i, j))
			{
				int	nDistance = Distance(i, j, pPos->x, pPos->y);
				if(nDistance < nMinRange)
				{
					nMinRange = nDistance;
					posFree.x	= i;
					posFree.y	= j;
					ret = true;
				}
			}
		}
	}

	if(ret)
	{
		*pPos = posFree;
		return true;
	}
	else
	{
		return false;
	}
}

bool CGameMap::GetPassageMap(OBJID* pidMap, POINT* pposTarget, const POINT& pos, OBJID* pidControl)
{
	CHECKF(pos.x >= 0 && pos.x < GetWidth() && pos.y >=0 && pos.y < GetHeight());

	int	idxPassage = m_pMapData->GetPassage(pos.x, pos.y);
	if(idxPassage == PASSAGE_NONE)
		return false;

	if(IsDynaMap())
	{
		*pidMap				= m_pData->GetInt(GAMEMAPDATA_LINKMAP);
		pposTarget->x		= m_pData->GetInt(GAMEMAPDATA_LINK_X);
		pposTarget->y		= m_pData->GetInt(GAMEMAPDATA_LINK_Y);
		return true;
	}

	OBJID	idTargetMap	= ID_NONE;
	int		idxPortal	= 0;
	if(!MapManager()->FindPassway(&idTargetMap, &idxPortal, GetID(), idxPassage, pidControl))
	{
		LOGWARNING("Map[%d]: portal[%d] not found! Data error in %s.", GetID(), idxPassage, _TBL_PASSWAY);
		return false;
	}

	POINT	posNew;
	if(!MapManager()->FindPortal(&posNew, idTargetMap, idxPortal))
	{
		LOGWARNING("Map entry point [%u][%d] not found, the default one used! Data error in %s.", idTargetMap, idxPortal, _TBL_PORTAL);
		CGameMapData* pTargetMap = MapManager()->QuerySystemMapSet()->GetObj(idTargetMap);
		IF_NOT(pTargetMap)
		{
			LOGERROR("Target map[%u] not found! Data error in %s.", idTargetMap, _TBL_PORTAL);
			return false;
		}
		posNew.x	= pTargetMap->GetInt(GAMEMAPDATA(GAMEMAPDATA_PORTAL0_X));
		posNew.y	= pTargetMap->GetInt(GAMEMAPDATA(GAMEMAPDATA_PORTAL0_Y));
	}

	*pidMap	= idTargetMap;
	*pposTarget	= posNew;

	return true;
}

bool CGameMap::SetStatus(int nStatus, bool flag)
{
	int	nOldStatus = m_nStatus;
	if(flag)
		m_nStatus	|= nStatus;
	else
		m_nStatus	&= ~nStatus;

	if(nOldStatus != m_nStatus)
	{
		CMsgAction	msg;
		IF_OK(msg.Create(GetID(),1,1,1,actionMapStatus, m_nStatus))
			MapGroup(PID)->QueryIntraMsg()->SendNpcMsg(ID_NONE, &msg);

		return true;
	}

	return false;
}

bool CGameMap::GetRebornMap(OBJID* pidMap, POINT* pposTarget)
{
	OBJID	idTargetMap	= m_pData->GetInt(GAMEMAPDATA_REBORN_MAPID);
	int		idxPortal	= m_pData->GetInt(GAMEMAPDATA_REBORN_PORTAL);
	CHECKF(idTargetMap != ID_NONE);

	CGameMapData* pTargetMap = MapManager()->QuerySystemMapSet()->GetObj(idTargetMap);
	IF_NOT(pTargetMap)
	{
		LOGERROR("Target map[%u] not found!", idTargetMap);
		return false;
	}

	POINT	posNew;
	posNew.x	= pTargetMap->GetInt(GAMEMAPDATA(GAMEMAPDATA_PORTAL0_X));
	posNew.y	= pTargetMap->GetInt(GAMEMAPDATA(GAMEMAPDATA_PORTAL0_Y));

	IF_NOT (posNew.x != 0 || posNew.y != 0)
		return false;

	*pidMap	= idTargetMap;
	*pposTarget	= posNew;

	return true;
}

void CGameMap::SendMapInfo(CUser* pUser)
{
	IF_NOT (pUser)
		return;

	CMsgMapInfo msg;
	IF_OK (msg.Create(this))
		pUser->SendMsg(&msg);
}

void CGameMap::SetSynID(OBJID idSyn, bool bWithAllNpc)
{
	if(!IsDynaMap())
		m_pData->SetInt(GAMEMAPDATA_OWNERTYPE, OWNER_SYN);
	if(m_pData->GetInt(GAMEMAPDATA_OWNERTYPE) == OWNER_SYN)
	{
		m_pData->SetInt(GAMEMAPDATA_OWNERID_, idSyn);
		m_pData->Update();
	}

	if(bWithAllNpc)
	{
		for(IRoleSet::Iter i = RoleManager()->QuerySet()->Begin(); i != RoleManager()->QuerySet()->End(); i++)
		{
			IRole* pRole = RoleManager()->QuerySet()->GetObjByIter(i);
			CNpc* pNpc;
			if(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)) && pNpc->GetInt(NPCDATA_OWNERTYPE) == OWNER_SYN
					&& pNpc->IsNpcKindB())
				pNpc->SetSynOwnerID(idSyn, true);
		}
	}

}

OBJID CGameMap::CreateDynaMap(PROCESS_ID idProcess, const NewMapInfo* pInfo)
{
	m_idProcess		= idProcess;
	CHECKF(pInfo);

	CDbGameMapData* pData	= new CDbGameMapData;
	if(!pData || !pData->Create(::MapGroup(PID)->QueryDataDefault()->GetDynaMap()))
		return false;
	m_pData	= pData;
	m_pData->SetStr(GAMEMAPDATA_NAME, pInfo->szName, _MAX_NAMESIZE);
	m_pData->SetInt(GAMEMAPDATA_OWNERTYPE,		pInfo->nOwnerType);
	m_pData->SetInt(GAMEMAPDATA_OWNERID_,		pInfo->idOwner);
	m_pData->SetInt(GAMEMAPDATA_MAPDOC,			pInfo->nMapDoc);
	m_pData->SetInt(GAMEMAPDATA_TYPE,			pInfo->nType);
	m_pData->SetInt(GAMEMAPDATA_MAPGROUP,		pInfo->nMapGroup);
	m_pData->SetInt(GAMEMAPDATA_LINKMAP,		pInfo->idLikeMap);
	m_pData->SetInt(GAMEMAPDATA_LINK_X,			pInfo->nLinkX);
	m_pData->SetInt(GAMEMAPDATA_LINK_Y,			pInfo->nLinkY);
	m_pData->SetInt(GAMEMAPDATA_PORTAL0_X,		pInfo->nPortalX);
	m_pData->SetInt(GAMEMAPDATA_PORTAL0_Y,		pInfo->nPortalY);
	m_pData->SetInt(GAMEMAPDATA_REBORN_MAPID,	pInfo->idRebornMap);
	m_pData->SetInt(GAMEMAPDATA_REBORN_PORTAL,	pInfo->nRebornPortal);
	m_pData->SetInt(GAMEMAPDATA_RESOURCE_LEV,	pInfo->nResLev);
	OBJID idMap = m_pData->InsertRecord();
	CHECKF(idMap != ID_NONE);
	m_id	= idMap;

	m_pMapData	= MapManager()->QueryMapData(m_pData->GetInt(GAMEMAPDATA_MAPDOC));
	if(!m_pMapData)
	{
		LOGERROR("Dynamic map file[%d]: loading failed!", m_pData->GetInt(GAMEMAPDATA_MAPDOC));
		return ID_NONE;
	}

	m_setBlock.resize(GetWidthOfBlock());
	for(int i = 0; i < m_setBlock.size(); i++)
	{
		m_setBlock[i].resize(GetHeightOfBlock());
		for(int j = 0; j < m_setBlock[i].size(); j++)
			m_setBlock[i][j].Create();
	}
	m_setRegion = CRegionSet::CreateNew(true);
	CHECKF(m_setRegion);
	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT * FROM %s WHERE mapid=%u", szRegionTable, GetID());
	IF_NOT(m_setRegion->Create(szSQL, Database()))
		return ID_NONE;
	for(int i = 0; i < m_setRegion->GetAmount(); i++)
	{
		CRegionData*	pData = m_setRegion->GetObjByIndex(i);
		if(pData)
			m_dwRegionTypeMask	|= pData->GetInt(REGIONDATA_TYPE);
	}

	m_setWeather	= CWeatherSet::CreateNew(true);
	CHECKF(m_setWeather);
	for(int i = 0; i < m_setRegion->GetAmount(); i++)
	{
		CRegionData*	pData = m_setRegion->GetObjByIndex(i);
		if(pData && (pData->GetInt(REGIONDATA_TYPE) & REGION_WEATHER))
		{
			CWeatherRegion* pWeather = CWeatherRegion::CreateNew();
			CHECKF(pWeather);
			IF_OK(pWeather->Create(pData, idProcess))
				m_setWeather->AddObj(pWeather);
			else
				pWeather->ReleaseByOwner();
		}
	}

	return idMap;
}

bool CGameMap::IsEraseTimeOut()
{
	if(IsCopyMap() && m_nEraseState == ERASE_MAP_DELAY && clock() / 1000 >= m_nEraseDelay + m_tEraseStart)
		return true;
	return false;
}

bool CGameMap::IsEraseMap()
{
	if(IsCopyMap() && m_nEraseState == ERASE_MAP_KICK && clock() / 1000 >= m_nEraseDelay + m_tEraseStart)
	{
		if(GetUserAmount(false) <= 0)
			return true;

		PrepareEraseMap();
		ASSERT(!"CGameMap::IsEraseMap");
	}
	return false;
}

void CGameMap::EraseAllObj()
{
	CRoleSet::Iterator	pRole = RoleManager()->QuerySet()->NewEnum();
	while(pRole.Next())
	{
		if(pRole && pRole->GetMap()->GetID() == GetID() && !pRole->IsObjType(OBJ_USER))
			RoleManager()->QuerySet()->DelObj(pRole->GetID());
	}

	CMapItemSet::Iterator pMapItem = MapManager()->QueryMapItemSet()->NewEnum();
	while(pMapItem.Next())
	{
		if(pMapItem && pMapItem->GetMap()->GetID() == GetID())
			MapManager()->QueryMapItemSet()->DelObj(pMapItem->GetID());
	}
}

void CGameMap::PrepareEraseMap()
{
	CHECK(IsCopyMap());
	CHECK(m_nEraseState != ERASE_MAP_NONE);

	vector<CUser*>	setUser;
	for(USER_SET::iterator iter = m_setUser.begin(); iter != m_setUser.end(); iter++)
	{
		CUser* pUser = UserManager()->GetUser(iter->second);
		if(pUser)
			setUser.push_back(pUser);
	}
	for(int i = 0; i < setUser.size(); i++)
	{
		if(setUser[i])
			UserManager()->KickOutSocket(setUser[i]->GetSocketID(), "Kickout by gamemap::remove all obj.");
	}

	m_nEraseState	= ERASE_MAP_KICK;
	m_nEraseDelay	= 60;
	m_tEraseStart	= clock() / 1000;
}

bool CGameMap::StartEraseMap()
{
	CHECKF(IsCopyMap());
	m_nEraseState	= ERASE_MAP_DELAY;
	m_nEraseDelay	= 180;
	m_tEraseStart	= clock() / 1000;
	return true;
}
bool CGameMap::StopEraseMap()
{
	CHECKF(IsCopyMap());

	m_tEraseStart	= 0;	m_nEraseDelay	= 0;	m_nEraseState	= ERASE_MAP_NONE;
	return true;
}

bool CGameMap::EraseMap()
{
	CHECKF(IsDynaMap());
	ASSERT(!"Disable EraseMap");
	return false;
}

bool CGameMap::ChangeMapDoc(OBJID idDoc)
{
	int nOldDoc = m_pData->GetInt(GAMEMAPDATA_MAPDOC);
	m_pData->SetInt(GAMEMAPDATA_MAPDOC, idDoc);
	m_pData->Update();
	m_pData->SetInt(GAMEMAPDATA_MAPDOC, nOldDoc);
	m_pData->ClearUpdateFlags();
	return true;
}

bool CGameMap::AddTerrainObj(OBJID idOwner, int x, int y, OBJID idTerrainObj)
{
	if(m_pMapData->AddTerrainItem(idOwner, x, y, idTerrainObj))
	{
		CMsgAction	msg;
		IF_OK(msg.Create(GetID(), x, y, 0, actionAddTerrainObj, idOwner))
			MapGroup(PID)->QueryIntraMsg()->SendNpcMsg(idTerrainObj, &msg);

		return true;
	}
	return false;
}

bool CGameMap::DelTerrainObj(OBJID idOwner)
{
	if(m_pMapData->DelTerrainItem(idOwner))
	{
		CMsgAction	msg;
		IF_OK(msg.Create(GetID(), 0, 0, 0, actionDelTerrainObj, idOwner))
			MapGroup(PID)->QueryIntraMsg()->SendNpcMsg(ID_NONE, &msg);

		return true;
	}
	return false;
}

void CGameMap::DelNpcByType(int nType)
{
	for(IRoleSet::Iter i = RoleManager()->QuerySet()->Begin(); i != RoleManager()->QuerySet()->End(); )
	{
		IRole* pRole = RoleManager()->QuerySet()->GetObjByIter(i);
		i++;

		CNpc* pNpc;
		if(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)) && pNpc->GetMapID() == GetID() && pNpc->GetType() == nType)
		{
			if(!pNpc->IsDeleted())
			{
				ASSERT(pNpc->DelNpc());
			}
		}
	}
}

void CGameMap::ProcessRpc(CEventPack &pack)
{
	switch(pack.GetAction())
	{
	case	RPC_MAP_DELNPC:
		{
			int nType = 0;
			pack >> nType;
			this->DelNpcByType(nType);
		}
	default:
		ASSERT(!"CGameMap::ProcessRpc");
	}
}

bool CGameMap::GetRandomPos(int &nX,int &nY)
{
	int nWidth = this->GetWidth();
	int nHeight = this->GetHeight();

	int nNum=0;

	while(nNum<20)
	{
		nX = ::RandGet(nWidth);
		nY = ::RandGet(nHeight);
		if(this->IsStandEnable(nX,nY))
			return true;
		else
		{
			nNum++;
			continue;
		}
	}

	return false;
}

void CGameMap::AddDataEx(int x, int y, BYTE ucFlag)
{
	int idx = POS2INDEX(x, y, GetWidth(), GetHeight());
	CHECK(idx < m_nCellSize && m_pDataEx);
	m_pDataEx[idx]	|= ucFlag;
}

void CGameMap::DelDataEx(int x, int y, BYTE ucFlag)
{
	int idx = POS2INDEX(x, y, GetWidth(), GetHeight());
	CHECK(idx < m_nCellSize && m_pDataEx);
	m_pDataEx[idx]	&= ~ucFlag;
}

CGameBlock* CGameMap::QueryBlockPtr(int nPosX, int nPosY)
{
	int x = Block(nPosX);
	int y = Block(nPosY);
	int w = GetWidthOfBlock();
	int h = GetHeightOfBlock();
	CHECKF(x < w && y < h);

	return &m_setBlock[x][y];
}

BYTE CGameMap::GetDataEx(int x, int y)
{
	int idx = POS2INDEX(x, y, GetWidth(), GetHeight());
	CHECKF(idx < m_nCellSize && m_pDataEx);

	return m_pDataEx[idx];
}

void CGameMap::CollectNewBlock(vector<CGameBlock*>& setBlock, int nPosX, int nPosY, int nDir)
{
	int	x	= Block(nPosX);
	int	y	= Block(nPosY);
	int	w	= GetWidthOfBlock();
	int	h	= GetHeightOfBlock();

	switch(nDir)
	{
	case	0:
		if(y+1 < h)
		{
			setBlock.push_back(&m_setBlock[x][y+1]);
			if(x-1 >= 0)
				setBlock.push_back(&m_setBlock[x-1][y+1]);
			if(x+1 < w)
				setBlock.push_back(&m_setBlock[x+1][y+1]);
		}
		break;
	case	1:
		if(x-1 >= 0)
		{
			setBlock.push_back(&m_setBlock[x-1][y]);
			if(y-1 >= 0)
				setBlock.push_back(&m_setBlock[x-1][y-1]);
			if(y+1 < h)
				setBlock.push_back(&m_setBlock[x-1][y+1]);
		}
		if(y+1 < h)
		{
			setBlock.push_back(&m_setBlock[x][y+1]);
			if(x+1 < w)
				setBlock.push_back(&m_setBlock[x+1][y+1]);
		}
		break;
	case	2:
		if(x-1 >= 0)
		{
			setBlock.push_back(&m_setBlock[x-1][y]);
			if(y-1 >= 0)
				setBlock.push_back(&m_setBlock[x-1][y-1]);
			if(y+1 < h)
				setBlock.push_back(&m_setBlock[x-1][y+1]);
		}
		break;
	case	3:
		if(x-1 >= 0)
		{
			setBlock.push_back(&m_setBlock[x-1][y]);
			if(y-1 >= 0)
				setBlock.push_back(&m_setBlock[x-1][y-1]);
			if(y+1 < h)
				setBlock.push_back(&m_setBlock[x-1][y+1]);
		}
		if(y-1 >= 0)
		{
			setBlock.push_back(&m_setBlock[x][y-1]);
			if(x+1 < w)
				setBlock.push_back(&m_setBlock[x+1][y-1]);
		}
		break;
	case	4:
		if(y-1 >= 0)
		{
			setBlock.push_back(&m_setBlock[x][y-1]);
			if(x-1 >= 0)
				setBlock.push_back(&m_setBlock[x-1][y-1]);
			if(x+1 < w)
				setBlock.push_back(&m_setBlock[x+1][y-1]);
		}
		break;
	case	5:
		if(y-1 >= 0)
		{
			setBlock.push_back(&m_setBlock[x][y-1]);
			if(x-1 >= 0)
				setBlock.push_back(&m_setBlock[x-1][y-1]);
			if(x+1 < w)
				setBlock.push_back(&m_setBlock[x+1][y-1]);
		}
		if(x+1 < w)
		{
			setBlock.push_back(&m_setBlock[x+1][y]);
			if(y+1 < h)
				setBlock.push_back(&m_setBlock[x+1][y+1]);
		}
		break;
	case	6:
		if(x+1 < w)
		{
			setBlock.push_back(&m_setBlock[x+1][y]);
			if(y-1 >= 0)
				setBlock.push_back(&m_setBlock[x+1][y-1]);
			if(y+1 < h)
				setBlock.push_back(&m_setBlock[x+1][y+1]);
		}
		break;
	case	7:
		if(x+1 < w)
		{
			setBlock.push_back(&m_setBlock[x+1][y]);
			if(y-1 >= 0)
				setBlock.push_back(&m_setBlock[x+1][y-1]);
			if(y+1 < h)
				setBlock.push_back(&m_setBlock[x+1][y+1]);
		}
		if(y+1 < h)
		{
			setBlock.push_back(&m_setBlock[x][y+1]);
			if(x-1 >= 0)
				setBlock.push_back(&m_setBlock[x-1][y+1]);
		}
		break;
	}
}

void CGameMap::AddUser(OBJID idUser)
{
	m_setUser[idUser]	= idUser;
}

void CGameMap::DelUser(OBJID idUser)
{
	USER_SET::iterator iter = m_setUser.find(idUser);
	if(iter != m_setUser.end())
		m_setUser.erase(iter);
}

int CGameMap::GetUserAmount(bool bAliveOnly)
{
	int nAmount = m_setUser.size();
	if(bAliveOnly && nAmount > 0)
	{
		for(USER_SET::iterator iter = m_setUser.begin(); iter != m_setUser.end(); iter++)
		{
			CUser* pUser = UserManager()->GetUser(iter->second);
			if((!pUser || !pUser->IsAlive()) && nAmount > 0)
				nAmount--;
		}
	}
	return nAmount;
}

bool CGameMap::ProcessUserAction(OBJID idAction, int nAmount)
{
	if(idAction == ID_NONE || nAmount < -1 || nAmount == 0)
		return false;

	USER_SET	setUser	= m_setUser;
	if(setUser.size() == 0)
		return false;

	if(nAmount == -1)
	{
		for(USER_SET::iterator iter = setUser.begin(); iter != setUser.end(); iter++)
		{
			CUser* pUser = UserManager()->GetUser(iter->second);
			if(pUser)
				GameAction()->ProcessAction(idAction, pUser);
		}
		return true;
	}

	vector<OBJID>	setID(setUser.size(), ID_NONE);
	int	nIndex = 0;
	for(USER_SET::iterator iter = setUser.begin(); iter != setUser.end(); iter++)
		setID[nIndex++]	= iter->first;

	int nCount = __min(nAmount, (int)setID.size());
	for(int i = 0; i < nCount; i++)
	{
		int k = ::RandGet(setID.size());
		CUser* pUser = UserManager()->GetUser(setID[k]);
		if(pUser)
			GameAction()->ProcessAction(idAction, pUser);
		setID.erase(setID.begin() + k);
	}
	return true;
}

bool IsRectIntersect(const RECT* pRect1, const RECT* pRect2, RECT* pRectOut)
{
	RECT	rect;
	rect.left	= __max(pRect1->left, pRect2->left);
	rect.top	= __max(pRect1->top, pRect2->top);
	rect.right	= __min(pRect1->right, pRect2->right);
	rect.bottom	= __min(pRect1->bottom, pRect2->bottom);
	if(rect.left <= rect.right && rect.top <= rect.bottom)
	{
		if(pRectOut)
			*pRectOut	= rect;
		return true;
	}
	return false;
}

void MakeViewRect(int x, int y, RECT* pRect)
{
	pRect->left		= x - 27;
	pRect->top		= y - 27;
	pRect->right	= x + 27;
	pRect->bottom	= y + 27;
}
