#include "AllMsg.h"
#include "windows.h"
#include "Gameobj.h"
#include "MapGroup.h"
#include "define.h"
#include "Npc.h"
#include "NpcTask.h"
#include "NpcScene.h"
#include "NpcLink.h"
#include "NpcStorage.h"
#include "BetOutside.h"
#include "MsgNpcInfo.h"
#include "MsgNpcInfoEx.h"
#include "MsgNpc.h"
#include "MsgMagicEffect.h"
#include "NpcShop.h"
#include "Auction.h"
#include "NpcTable.h"
#include "NpcEudEvolve.h"
#include "NpcMercenaryMission.h"
#include "StatusMore.h"
#include "GameLogicFunc.h"
#include "SynWarMgr.h"
#include "BoothMgr.h"
#include "Syndicate.h"
#include "SynAttr.h"
#include "User.h"
#include "CastleLandPointMgr.h"
#include "AdNpcSet.h"
#include "MapManager.h"
#include "UserManager.h"
#include "SynManager.h"
#include "GameAction.h"
#include "Magic.h"
#include "Booth.h"
#include "MsgBoothBusInfo.h"
#include "MsgCastleLandInfo.h"
const int	FIXSYNFLAG_SECS				= 10;
const int	MAX_FIXMONEY				= 2000;
const int	FIXLIFE_PER_MONEY			= 10;
const int	BROADCASTSCORE_SECS			= 30;
const int	TRANSNPC_FEE				= 10000;
#define		_TBL_NPCINCOME				_TBL_PREHEAD "npc_income"
#define		SynWarMgr()					(MapGroup(PID)->GetSynWarMgr())
#define	SAFE_RELEASEBYOWNER(ptr) { if(ptr){ try{ ptr->ReleaseByOwner(); }catch(...){ LOGERROR("CATCH: *** SAFE_RELEASE() crash! ***\n"); } ptr = 0; } }
char	szNpcTable[] = _TBL_NPC;
char	szDynTable[] = _TBL_DYNANPC;
char	szNpcIncomeTable[] = _TBL_NPCINCOME;
MYHEAP_IMPLEMENTATION(CNpc,s_heap)

CNpc::CNpc()
{
	SetObjType(OBJ_NPC);
	m_link.Init(this);
	m_id	= ID_NONE;
	m_pData	= NULL;
	m_bDynaNpc	= false;

	m_pShop		= NULL;
	m_pAuction  = NULL;
	m_pTask		= NULL;
	m_pTrunk	= NULL;
	m_pScene	= NULL;
	m_pLinkMap	= NULL;
	m_pBet		= NULL;
	m_pEudemonBrooder	= NULL;
	m_pEudemonBrooderVip	= NULL;
	m_pEudemonBatchBrooder	= NULL;
	m_pEudemonStorage	= NULL;
	m_pEudemonStorageVip	= NULL;
	m_pEudemonTrusteeship	= NULL;
	m_setIncome	= NULL;
	m_idBoothUser	= ID_NONE;
	m_pMercenaryMission	= NULL;
	m_nAwardRate	= 0;
	m_tPriceDecay.Startup(15*60*1000);
	m_ucPart72	= 0;
	m_pEudemonEvo	= NULL;
	m_bFeeOK	= false;
}

CNpc::~CNpc()
{
	CastleLandPointMgr()->DelLandNpc(m_id);
	if(m_pMap)
	{
		SendLeaveFromBlock();

		if(m_pMap)
		{
			m_pMap->LeaveRoom(QueryMapThing(), WITH_BLOCK);
			UpdateHoldFloor(false);
		}
	}

	SAFE_RELEASE (m_setStatus);

	if(m_pData)
	{
		if(IsDynaNpc())
		{
			if(IsAlive())
				SaveInfo();
			else if(!IsNpcKindA() && !IsCannotBeDel())
				DeleteRecord();
		}
		m_pData->Release();
	}
	if(m_pShop)
	{
		m_pShop->Release();
	}
	if(m_pAuction)
	{
		m_pAuction->Release();
	}
	if(m_pMercenaryMission)
	{
		m_pMercenaryMission->Release();
	}
	if(m_pTask)
	{
		m_pTask->Release();
	}
	if(m_pLinkMap)
	{
		m_pLinkMap->Release();
	}
	if(m_pScene)
	{
		m_pScene->Release();
	}
	if(m_pTrunk)
	{
		m_pTrunk->Release();
	}
	if(m_pBet)
	{
		m_pBet->Release();
	}
	if (m_pEudemonBrooder)
		SAFE_RELEASE (m_pEudemonBrooder);
	if (m_pEudemonBrooderVip)
		SAFE_RELEASE (m_pEudemonBrooderVip);
	if (m_pEudemonBatchBrooder)
		SAFE_RELEASE (m_pEudemonBatchBrooder);
	if (m_pEudemonStorage)
		SAFE_RELEASE (m_pEudemonStorage);
	if (m_pEudemonStorageVip)
		SAFE_RELEASE (m_pEudemonStorageVip);
	if (m_pEudemonTrusteeship)
		SAFE_RELEASE (m_pEudemonTrusteeship);
	if (m_setIncome)
		SAFE_RELEASE (m_setIncome);
}

bool CNpc::Create(PROCESS_ID idProcess, NPCINFO_ST* pInfo, OBJID idItemType, LPCTSTR szName)
{
	m_idProcess = idProcess;
	m_bDynaNpc	= true;

	m_pMap = MapManager()->QueryMap(pInfo->idMap);
	IF_NOT(m_pMap)
		return false;

	ASSERT(!m_pData);
	CDynaNpcData* pData = CDynaNpcData::CreateNew();
	if(pData)
		m_pData	= pData->QueryInterface();
	IF_NOT(m_pData && m_pData->Create(GameDataDefault()->GetDynaNpc(), ID_NONE))
		return false;
	m_pData->SetInt(NPCDATA_OWNERID,	pInfo->idOwner);
	m_pData->SetInt(NPCDATA_OWNERTYPE,	pInfo->nOwnerType);
	m_pData->SetInt(NPCDATA_TYPE,		pInfo->nType);
	m_pData->SetStr(NPCDATA_NAME,		szName, _MAX_NAMESIZE);
	m_pData->SetInt(NPCDATA_LOOKFACE,	pInfo->nLookFace);
	m_pData->SetInt(NPCDATA_LENGTH,		pInfo->cLength);
	m_pData->SetInt(NPCDATA_FAT,		pInfo->cFat);
	m_pData->SetInt(NPCDATA_IDXSERVER,	-1);
	m_pData->SetInt(NPCDATA_MAPID,		pInfo->idMap);
	m_pData->SetInt(NPCDATA_POSX_,		pInfo->nPosX);
	m_pData->SetInt(NPCDATA_POSY_,		pInfo->nPosY);
	m_pData->SetInt(NPCDATA_TASK0,		pInfo->setTask[0]);
	m_pData->SetInt(NPCDATA_TASK1,		pInfo->setTask[1]);
	m_pData->SetInt(NPCDATA_TASK2,		pInfo->setTask[2]);
	m_pData->SetInt(NPCDATA_TASK3,		pInfo->setTask[3]);
	m_pData->SetInt(NPCDATA_TASK4,		pInfo->setTask[4]);
	m_pData->SetInt(NPCDATA_TASK5,		pInfo->setTask[5]);
	m_pData->SetInt(NPCDATA_TASK6,		pInfo->setTask[6]);
	m_pData->SetInt(NPCDATA_TASK7,		pInfo->setTask[7]);
	m_pData->SetInt(NPCDATA_DATA0,		pInfo->setData[0]);
	m_pData->SetInt(NPCDATA_DATA1,		pInfo->setData[1]);
	m_pData->SetInt(NPCDATA_DATA2,		pInfo->setData[2]);
	m_pData->SetInt(NPCDATA_DATA3,		pInfo->setData[3]);
	m_pData->SetStr(NPCDATA_DATASTR,	pInfo->szData, _MAX_NAMESIZE);
	m_pData->SetInt(NPCDATA_LINKID,		pInfo->idLink);
	m_pData->SetInt(NPCDATA_LIFE,		pInfo->nLife);
	m_pData->SetInt(NPCDATA_MAXLIFE,	pInfo->nLife);
	m_pData->SetInt(NPCDATA_BASE,		pInfo->idBase);
	m_pData->SetInt(NPCDATA_SORT,		pInfo->nSort);
	if(pInfo->nSort & NPCSORT_RECYCLE)
		m_pData->SetInt(NPCDATA_ITEMTYPE,		idItemType);
	m_pData->SetInt(NPCDATA_SIZE_FRONT,	pInfo->setSize[0]);
	m_pData->SetInt(NPCDATA_SIZE_BACK,	pInfo->setSize[1]);
	m_pData->SetInt(NPCDATA_SIZE_LEFT,	pInfo->setSize[2]);
	m_pData->SetInt(NPCDATA_SIZE_RIGHT,	pInfo->setSize[3]);
	m_pData->InsertRecord();

	m_id	= MapManager()->SpawnNewNpcID();
	m_nPosX = m_pData->GetInt(NPCDATA_POSX_);
	m_nPosY = m_pData->GetInt(NPCDATA_POSY_);

	if (this->IsTrunkNpc()
			|| this->IsShopNpc()
				|| this->IsSceneNpc()
					|| this->IsTaskNpc()
						|| this->IsBetNpc()
							|| this->IsShopNpcKind1()
								|| this->IsShopNpc123())
	{
		IF_NOT(CreateFuncObj(idProcess))
			return false;
	}

	IF_NOT(CheckSortMutex())
		return false;

	m_setStatus = CStatusSet::CreateNew(true);
	CHECKF(m_setStatus);

	m_pMap->EnterRoom(QueryMapThing(), WITH_BLOCK);
	UpdateHoldFloor(true);
	SendSelfToBlock();

	if(IsSynFlag())
	{
		GetMap()->SetSynID(GetSynID(), true);

		OBJID idMoreMap = GetData(SYNFLAGNPC_MOREMAPID);
		if(idMoreMap != ID_NONE)
		{
			CGameMap* pMoreMap = MapManager()->QueryMap(idMoreMap);
			if(pMoreMap)
				pMoreMap->SetSynID(GetSynID(), true);
		}
	}

	if(GetType() == 33 || GetType() == 111 || GetType() == 47 || GetType() == 48 || GetType() == 127)
	{
		SAFE_RELEASE (m_setIncome);
		m_setIncome = CGameObjSet<CNpcIncomeData>::CreateNew(true);
		CHECKF(m_setIncome);

		SQLBUF	szSQL;
		sprintf(szSQL, "SELECT * FROM %s WHERE npc_id=%u", _TBL_NPCINCOME, m_pData->GetID());
		IRecordset* pRes = Database()->CreateNewRecordset(szSQL);
		if(pRes)
		{
			for(int i = 0; i < pRes->RecordCount(); i++, pRes->MoveNext())
			{
				CNpcIncomeData* pData = CNpcIncomeData::CreateNew();
				IF_OK(pData && pData->Create(pRes))
				{
					m_setIncome->AddObj(pData);
					if(GetType() == 33 && pData->GetInt64(NPCINCOMEDATA_INCOME_MONEY) > 0
							&& (pData->GetInt(NPCINCOMEDATA_OWNERTYPE) == 1 || pData->GetInt(NPCINCOMEDATA_OWNERTYPE) == 2))
						MapGroup(PID)->GetBoothMgr()->AddBooth(pData->GetInt(NPCINCOMEDATA_OWNERTYPE), pData->GetInt(NPCINCOMEDATA_OWNERID), GetRecordID(), 2);
				}
			}
			pRes->Release();
		}
	}

	if(GetType() == 33 && (m_pData->GetInt(NPCDATA_OWNERTYPE) == 1 || m_pData->GetInt(NPCDATA_OWNERTYPE) == 2))
		MapGroup(PID)->GetBoothMgr()->AddBooth(m_pData->GetInt(NPCDATA_OWNERTYPE), m_pData->GetInt(NPCDATA_OWNERID), GetRecordID(), 1);

	if(GetType() == 47 || GetType() == 48)
		CastleLandPointMgr()->AddLandNpc(GetID(), GetInt(NPCDATA_DATA0));

	if(GetType() == 127)
		AdNpcSet()->AddNpc(GetID());

	CheckAdNpcLease();

	return true;
}

bool CNpc::Create(PROCESS_ID idProcess, IRecordset* pRecordset, bool bDynaNpc)
{
	m_idProcess = idProcess;
	m_bDynaNpc	= bDynaNpc;

	ASSERT(!m_pData);
	if(bDynaNpc)
	{
		CDynaNpcData* pData = CDynaNpcData::CreateNew();
		if(pData)
			m_pData	= pData->QueryInterface();
	}
	else
	{
		CNpcData* pData = CNpcData::CreateNew();
		if(pData)
			m_pData	= pData->QueryInterface();
	}
	IF_NOT(m_pData && m_pData->Create(pRecordset))
		return false;

	CGameMap* pMap = MapManager()->QueryMap(m_pData->GetInt(NPCDATA_MAPID), false);
	if(!pMap)
		return false;

	if(bDynaNpc)
	{
		m_id	= MapManager()->SpawnNewNpcID();
		if(IsSynFlag())
			SynWarMgr()->SetWarNpc(m_id, m_pData->GetInt(NPCDATA_OWNERID));
		else if(GetType() == 124)
			SynWarMgr()->SetBroodNpcID(m_id);
	}
	else
		m_id	= m_pData->GetID();
	m_nPosX = m_pData->GetInt(NPCDATA_POSX_);
	m_nPosY = m_pData->GetInt(NPCDATA_POSY_);

	if (this->IsTrunkNpc()
			|| this->IsShopNpc()
				|| this->IsSceneNpc()
					|| this->IsTaskNpc()
						|| this->IsBetNpc()
							|| this->IsAuctionNpc()
								|| this->IsShopNpcKind1()
									|| this->IsShopNpc123() )
	{
		IF_NOT(CreateFuncObj(idProcess))
			return false;
	}

	IF_NOT(CheckSortMutex())
		return false;

	m_setStatus = CStatusSet::CreateNew(true);
	CHECKF(m_setStatus);
	m_pMap = pMap;

	if(!GetMap()->IsValidPoint(GetPosX(), GetPosY()))
	{
		::DataLogSave("NPC data error[%u], illegal coordinates[%d,%d]", GetRecordID(), GetPosX(), GetPosY());
		m_pMap	= NULL;
		return false;
	}

	m_pMap->EnterRoom(QueryMapThing(), WITH_BLOCK);
	UpdateHoldFloor(true);
	SendSelfToBlock();

	if(IsSynFlag())
	{
		GetMap()->SetSynID(GetSynID(), false);

		OBJID idMoreMap = GetData(SYNFLAGNPC_MOREMAPID);
		if(idMoreMap != ID_NONE)
		{
			CGameMap* pMoreMap = MapManager()->QueryMap(idMoreMap);
			if(pMoreMap)
				pMoreMap->SetSynID(GetSynID(), false);
		}
	}

	if(GetType() == 124)
		m_nAwardRate = GetData(0);

	if(GetType() == 33 || GetType() == 111 || GetType() == 47 || GetType() == 48 || GetType() == 127)
	{
		SAFE_RELEASE (m_setIncome);
		m_setIncome = CGameObjSet<CNpcIncomeData>::CreateNew(true);
		CHECKF(m_setIncome);

		SQLBUF	szSQL;
		sprintf(szSQL, "SELECT * FROM %s WHERE npc_id=%u", _TBL_NPCINCOME, m_pData->GetID());
		IRecordset* pRes = Database()->CreateNewRecordset(szSQL);
		if(pRes)
		{
			for(int i = 0; i < pRes->RecordCount(); i++, pRes->MoveNext())
			{
				CNpcIncomeData* pData = CNpcIncomeData::CreateNew();
				IF_OK(pData && pData->Create(pRes))
				{
					m_setIncome->AddObj(pData);
					if(GetType() == 33 && pData->GetInt64(NPCINCOMEDATA_INCOME_MONEY) > 0
							&& (pData->GetInt(NPCINCOMEDATA_OWNERTYPE) == 1 || pData->GetInt(NPCINCOMEDATA_OWNERTYPE) == 2))
						MapGroup(PID)->GetBoothMgr()->AddBooth(pData->GetInt(NPCINCOMEDATA_OWNERTYPE), pData->GetInt(NPCINCOMEDATA_OWNERID), GetRecordID(), 2);
				}
			}
			pRes->Release();
		}
	}

	if(GetType() == 33 && (m_pData->GetInt(NPCDATA_OWNERTYPE) == 1 || m_pData->GetInt(NPCDATA_OWNERTYPE) == 2))
		MapGroup(PID)->GetBoothMgr()->AddBooth(m_pData->GetInt(NPCDATA_OWNERTYPE), m_pData->GetInt(NPCDATA_OWNERID), GetRecordID(), 1);

	if(!IsDynaNpc() && GetMaxLife(1) > 0)
	{
		LOGERROR("A static NPC can't have a maximum life other than 0: [%d]", GetID());
	}

	if(GetType() == 47 || GetType() == 48)
		CastleLandPointMgr()->AddLandNpc(GetID(), GetInt(NPCDATA_DATA0));

	if(GetType() == 127)
		AdNpcSet()->AddNpc(GetID());

	CheckAdNpcLease();

	return true;
}

BOOL CNpc::	ChangePos (OBJID idMap, int nPosX, int nPosY)
{
	if(idMap == GetMapID() && nPosX == GetPosX() && nPosY == GetPosY())
		return true;

	CGameMap* pMap = MapManager()->QueryMap(idMap);
	if (!pMap)
		return false;
	if(!pMap->IsValidPoint(nPosX, nPosY))
		::DataLogSave("changepos valid pos. NPC:%u idMap:%u X:%u Y:%u", GetID(), pMap->GetID(), nPosX, nPosY);

	this->SendLeaveFromBlock();
	m_pMap->LeaveRoom(QueryMapThing(), WITH_BLOCK);
	UpdateHoldFloor(false);

	m_pMap = pMap;
	m_nPosX = nPosX;
	m_nPosY = nPosY;

	m_pMap->EnterRoom(QueryMapThing(), WITH_BLOCK);
	UpdateHoldFloor(true);
	SendSelfToBlock();

	return true;
}

bool CNpc::CreateFuncTrunk(PROCESS_ID idProcess)
{
	if(IsTrunkNpc())
	{
		ASSERT(!m_pTrunk);
		m_pTrunk = CNpcTrunk::CreateNew();
		IF_NOT(m_pTrunk && m_pTrunk->Create(idProcess, GetRecordID(), GetData(TRUNKNPC_SIZE), ITEMPOSITION_TRUNK))
			return false;
	}
	return true;
}

bool CNpc::CreateFuncEudemonBrooder(PROCESS_ID idProcess)
{
	if (IsEudemonBrooderNpc())
	{
		ASSERT(!m_pEudemonBrooder);
		m_pEudemonBrooder = CNpcEudTrunk::CreateNew();
		IF_NOT(m_pEudemonBrooder && m_pEudemonBrooder->Create(idProcess, GetRecordID(), GetData(EUDEMON_BROODER_NPC_SIZE), ITEMPOSITION_EUDEMON_BROODER))
			return false;
	}
	return true;
}
bool CNpc::CreateFuncEudemonBrooderVip(PROCESS_ID idProcess)
{
	if (IsEudemonBrooderVipNpc())
	{
		ASSERT(!m_pEudemonBrooderVip);
		m_pEudemonBrooderVip = CNpcEudTrunk::CreateNew();
		IF_NOT(m_pEudemonBrooderVip && m_pEudemonBrooderVip->Create(idProcess, GetRecordID(), GetData(EUDEMON_BROODER_NPC_SIZE), ITEMPOSITION_EUDEMON_BROODER_VIP))
			return false;
	}
	return true;
}
bool CNpc::CreateFuncEudemonBatchBrooder(PROCESS_ID idProcess)
{
	if (IsEudemonBatchBrooderNpc())
	{
		ASSERT(!m_pEudemonBatchBrooder);
		m_pEudemonBatchBrooder = CNpcEudTrunk::CreateNew();
		IF_NOT(m_pEudemonBatchBrooder && m_pEudemonBatchBrooder->Create(idProcess, GetRecordID(), GetData(EUDEMON_BROODER_NPC_SIZE), ITEMPOSITION_EUDEMON_BROODER_BATCH))
			return false;
	}
	return true;
}

bool CNpc::CreateFuncEudemonStorage(PROCESS_ID idProcess)
{
	if (IsEudemonStorageNpc())
	{
		ASSERT(!m_pEudemonStorage);
		m_pEudemonStorage = CNpcEudTrunk::CreateNew();
		IF_NOT(m_pEudemonStorage && m_pEudemonStorage->Create(idProcess, GetRecordID(), GetData(EUDEMON_STORAGE_NPC_SIZE), ITEMPOSITION_EUDEMON_STORAGE))
			return false;
	}
	return true;
}
bool CNpc::CreateFuncEudemonStorageVip(PROCESS_ID idProcess)
{
	if (IsEudemonStorageVipNpc())
	{
		ASSERT(!m_pEudemonStorageVip);
		m_pEudemonStorageVip = CNpcEudTrunk::CreateNew();
		IF_NOT(m_pEudemonStorageVip && m_pEudemonStorageVip->Create(idProcess, GetRecordID(), GetData(EUDEMON_STORAGE_NPC_SIZE), ITEMPOSITION_EUDEMON_STORAGE_VIP))
			return false;
	}
	return true;
}
bool CNpc::CreateFuncEudemonTrusteeship(PROCESS_ID idProcess)
{
	if (IsEudemonTrusteeshipNpc())
	{
		ASSERT(!m_pEudemonTrusteeship);
		m_pEudemonTrusteeship = CNpcEudTrunk::CreateNew();
		IF_NOT(m_pEudemonTrusteeship && m_pEudemonTrusteeship->Create(idProcess, GetRecordID(), GetData(EUDEMON_STORAGE_NPC_SIZE), ITEMPOSITION_EUDEMON_TRUSTEESHIP))
			return false;
	}
	return true;
}

bool CNpc::CreateFuncEudemonEvo(PROCESS_ID idProcess)
{
	if (IsEudemonEvoNpc())
	{
		ASSERT(!m_pEudemonEvo);
		m_pEudemonEvo = new CNpcEudEvolve;
		IF_NOT(m_pEudemonEvo && m_pEudemonEvo->Create(idProcess))
			return false;
	}
	return true;
}

bool CNpc::CreateFuncObj(PROCESS_ID idProcess)
{
	if(IsShopNpc() || IsShopNpcKind1() || IsShopNpc123())
	{
		ASSERT(!m_pShop);
		m_pShop = CNpcShop::CreateNew();
		IF_NOT(m_pShop && m_pShop->Create(idProcess, this, GetRecordID()))
			return false;
	}
	if(IsAuctionNpc())
	{
		ASSERT(!m_pAuction);
		m_pAuction = CAuction::CreateNew(idProcess);
		IF_NOT(m_pAuction->Create(idProcess,GetRecordID()))
			return false;
	}
	if(IsTaskNpc())
	{
		ASSERT(!m_pTask);
		m_pTask = CNpcTask::CreateNew();
		IF_NOT(m_pTask && m_pTask->Create(idProcess, this, m_pData))
			return false;
	}
	if(IsSceneNpc())
	{
		CGameMap* pMap = MapManager()->QueryMap(m_pData->GetInt(NPCDATA_MAPID), false);
		if(!pMap)
			return false;

		ASSERT(!m_pScene);
		m_pScene = CNpcScene::CreateNew();
		IF_NOT(m_pScene && m_pScene->Create(this, pMap))
			return false;
	}
	if(IsLinkNpc())
	{
		ASSERT(!m_pLinkMap);
		m_pLinkMap = CNpcLink::CreateNew(m_idProcess, this);
		IF_NOT(m_pLinkMap)
			return false;
	}
	if(IsBetNpc())
	{
		ASSERT(!m_pBet);
		m_pBet = CNpcBet::CreateNew(m_idProcess, this);
		IF_NOT(m_pBet)
			return false;
	}
	if((m_pData->GetInt(NPCDATA_SORT) & NPCSORT_TABLE) != 0)
	{
		ASSERT(!m_pTable);
		m_pTable = CNpcTable::CreateNew();
		IF_NOT(m_pTable && m_pTable->Create(idProcess, this, GetRecordID()))
			return false;
	}
	if(IsMercenaryMissionNpc())
	{
		ASSERT(!m_pMercenaryMission);
		m_pMercenaryMission = CNpcMercenaryMission::CreateNew();
		IF_NOT(m_pMercenaryMission && m_pMercenaryMission->Create(idProcess, this))
			return false;
	}

	return true;
}

int CNpc::GetMountTypeID()
{ return IsShelfNpc() ? QueryTrunk()->QueryPackage()->GetItemType(0) : m_pData->GetInt(STATUARYDATA_HELMET); }
int CNpc::GetArmorTypeID()
{ return IsShelfNpc() ? QueryTrunk()->QueryPackage()->GetItemType(1) : m_pData->GetInt(STATUARYDATA_ARMOR); }
int CNpc::GetWeaponRTypeID()
{ return IsShelfNpc() ? QueryTrunk()->QueryPackage()->GetItemType(2) : m_pData->GetInt(STATUARYDATA_WEAPONR); }
int CNpc::GetWeaponLTypeID()
{ return IsShelfNpc() ? QueryTrunk()->QueryPackage()->GetItemType(3) : m_pData->GetInt(STATUARYDATA_WEAPONL); }
void CNpc::SendShow(IRole* pRole)
{
	if(IsStatuary() || IsShelfNpc())
	{
		CMsgPlayer msg;
		IF_OK(msg.Create(QueryRole()))
			pRole->SendMsg(&msg);
	}
	else if(IsDynaNpc() && GetMaxLife(1) > 0)
	{
		CMsgNpcInfoEx	msg;
		IF_OK(msg.Create(this))
			pRole->SendMsg(&msg);
	}
	else if(IsDynaNpc() && (GetType() == 47 || GetType() == 48))
	{
		CMsgNpcInfo	msg;
		IF_OK(msg.CreateA(this))
			pRole->SendMsg(&msg);
	}
	else if(IsDynaNpc() && GetType() == 127)
	{
		CMsgNpcInfo	msg;
		IF_OK(msg.CreateB(this))
			pRole->SendMsg(&msg);
	}
	else
	{
		CMsgNpcInfo	msg;
		IF_OK(msg.Create(this))
			pRole->SendMsg(&msg);
	}
}

bool CNpc::SendSelfToBlock()
{
	CHECKF(GetMap());

	if(IsStatuary() || IsShelfNpc())
	{
		CMsgPlayer msg;
		IF_OK(msg.Create(QueryRole()))
			GetMap()->BroadcastBlockMsg(QueryMapThing(), &msg);
	}
	else if(IsDynaNpc() && GetMaxLife(1) > 0)
	{
		CMsgNpcInfoEx	msg;
		IF_OK(msg.Create(this))
			GetMap()->BroadcastBlockMsg(QueryMapThing(), &msg);
	}
	else if(IsDynaNpc() && (GetType() == 47 || GetType() == 48))
	{
		CMsgNpcInfo	msg;
		IF_OK(msg.CreateA(this))
			GetMap()->BroadcastBlockMsg(QueryMapThing(), &msg);
	}
	else if(IsDynaNpc() && GetType() == 127)
	{
		CMsgNpcInfo	msg;
		IF_OK(msg.CreateB(this))
			GetMap()->BroadcastBlockMsg(QueryMapThing(), &msg);
	}
	else
	{
		CMsgNpcInfo	msg;
		IF_OK(msg.Create(this))
			GetMap()->BroadcastBlockMsg(QueryMapThing(), &msg);
	}

	return true;
}

bool CNpc::SendLeaveFromBlock()
{
	CHECKF(GetMap());

	CMsgNpc	msg;
	CHECKF(msg.Create(EVENT_LEAVEMAP, GetID()));
	GetMap()->BroadcastBlockMsg(QueryMapThing(), &msg);

	return true;
}

bool CNpc::ActivateNpc(IRole* pRole, int nAction)
{
	CUser* pUser = NULL;
	if(IsTaskNpc() && IsAlive() && pRole->QueryObj(OBJ_USER, IPP_OF(pUser)))
		return QueryTask()->ActivateTask(pUser);

	return false;
}

OBJID CNpc::GetMapID()
{
	CHECKF(m_pMap);
	return m_pMap->GetID();
}

void CNpc::OnTimer(time_t tCurr, int* pTimerState)
{
	CheckAdNpcLease();
	if(m_tPriceDecay.ToNextTime())
		DecAdNpcPrice();

	if(IsAuctionNpc())
		QueryAuction()->OnTimer(tCurr);

	if(SynWarMgr()->IsSynWarTime() && (IsSynFlag() || GetType() == 124))
	{
		if(m_tSynWarLife.ToNextTime(BROADCASTSCORE_SECS))
		{
			int nType = IsSynFlag() ? 172 : 173;
			CMsgName	msgBrood;
			IF_OK(msgBrood.CreateHead(nType, this->GetLife()))
				UserManager()->BroadcastMapMsg(GetMap()->GetID(), &msgBrood);
		}
	}

	if(this->IsSynWarLetter())
	{
		if(!m_tSynWarLetter.IsActive())
			m_tSynWarLetter.Startup(SYNWARLETTERNPC_CHECKINTERVAL);
		if(m_tSynWarLetter.ToNextTime())
		{

			int nOccupyTime = this->GetData(SYNWARLETTER_OCCUPYTIME);
			time_t tTmp = nOccupyTime;
			tm * pTm = localtime(&tTmp);
			if(!pTm)
				return;
			tm	tmOccupy;
			memset(&tmOccupy, 0, sizeof(tm));
			tmOccupy =*pTm;
			tmOccupy.tm_mday	+= 7;

			time_t	tAfterOccupy7 = mktime(&tmOccupy);

			time_t	tCur;
			tCur = time(NULL);

			if(tCur>=tAfterOccupy7)
			{
				CSyndicate * pSyn = SynManager()->QuerySyndicate(this->GetSynID());
				if(pSyn)
				{
					const int nRepute = 500000;
					pSyn->AddData(SYNDATA_REPUTE, nRepute, true, true);
				}
				SetData(SYNWARLETTER_OCCUPYTIME,(int)tCur,true);
			}

		}

	}

	if(GetType() == 124 && !SynWarMgr()->IsSynWarTime() && GetLife() < GetMaxLife(1))
		AddAttrib(_USERATTRIB_LIFE, GetMaxLife(1) - GetLife(), SYNCHRO_BROADCAST);

	if(IsSynFlag())
	{
		if(m_tSynEvent.ToNextTime(FIXSYNFLAG_SECS))
		{
			RecruitLife();
		}
	}

	if(IsDynaNpc() && GetType() == _SYNTRANS_NPC)
	{
		time_t	tCurr	= time(NULL);
		tm*		pTm		= localtime(&tCurr);
		if(m_bFeeOK)
		{
			if(pTm->tm_hour != 00)
				m_bFeeOK	= false;
		}
		else
		{
			if(pTm->tm_hour == 00)
			{
				m_bFeeOK	= true;

				OBJID idSyn = GetSynID();
				if(idSyn != ID_NONE)
				{
					CSyndicate*	pSyn = SynManager()->QuerySyndicate(idSyn);
					IF_OK(pSyn)
						pSyn->AddMoney(-1*TRANSNPC_FEE, true);
				}
			}
		}
	}

	if(IsTaskNpc())
		QueryTask()->OnTimer(tCurr);
	if(IsBetNpc())
		QueryBet()->OnTimer();
}

void CNpc::BroadcastRoomMsg(CNetMsg* pMsg, bool bSendSelf)
{
	CRole::BroadcastRoomMsg(pMsg, bSendSelf);
	CHECK(GetMap());

	GetMap()->BroadcastBlockMsg(QueryMapThing(), pMsg, bSendSelf);
}

void CNpc::BroadcastRoomMsg(LPCTSTR szMsg, bool bSendSelf)
{
	CMsgTalk	msg;
	if(msg.Create(GetName(), ALLUSERS_NAME, szMsg, NULL, 0xff0000, _TXTATR_SYSTEM))
		this->BroadcastRoomMsg(&msg, bSendSelf);
}

void CNpc::BeKill(IRole* pTarget )
{
	CHECK(IsDynaNpc());

	if(IsDeleted())
		return ;

	if(IsNpcKindA())
		AddAttrib(_USERATTRIB_LIFE, GetMaxLife(1), SYNCHRO_BROADCAST);

	if(GetType() == 124)
	{
		SynWarMgr()->SetFlag98(1);
		if(SynWarMgr()->GetFlag99())
			SynWarMgr()->FinishByFlag();

		CMsgTalk	msgExternNpcDead;
		IF_OK(msgExternNpcDead.Create(STR_SYN_WAR_EXTERNNPC_ISBEDESTORY))
			UserManager()->BroadcastMapMsg(GetMap()->GetID(), &msgExternNpcDead);
	}

	if(IsSynFlag() && pTarget)
	{
		CUser* pUser = pTarget->QueryOwnerUser();
		if(pUser)
		{
			MSGBUF	szMsg;
			CSyndicate* pSyn = SynManager()->QuerySyndicate(GetSynID());
			if(pSyn)
			{
				CSyndicate* pAtkSyn = pUser->GetSyndicate();
				if(pAtkSyn)
					sprintf(szMsg, "United and mighty, %s destroyed the LegionPole of %s", pAtkSyn->GetStr(SYNDATA_NAME), pSyn->GetStr(SYNDATA_NAME));
				else
					sprintf(szMsg, "Single-handed, the valiant %s destroyed the LegionPole of %s", pUser->GetName(), pSyn->GetStr(SYNDATA_NAME));
			}
			else
			{
				CSyndicate* pAtkSyn = pUser->GetSyndicate();
				if(pAtkSyn)
					sprintf(szMsg, "United and mighty, %s destroyed the LegionPole", pAtkSyn->GetStr(SYNDATA_NAME));
				else
					sprintf(szMsg, "Single-handed, the valiant %s destroyed the LegionPole", pUser->GetName());
			}

			CMsgTalk	msg;
			IF_OK(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, _COLOR_WHITE, _TXTATR_GM))
				UserManager()->BroadcastMsg(&msg);

			if(pUser->GetSyndicate())
			{
				pUser->QuerySynAttr()->AddProffer(100000);
				CSyndicate* pAtkSyn = pUser->GetSyndicate();
				if(pAtkSyn)
					pAtkSyn->GetMasterSyn()->AddSynWarScore(GetID(), 1000000);
			}
		}

		SynWarMgr()->SetFlag99(1);
		SynWarMgr()->OnFlagNpcDie();
		if(SynWarMgr()->GetFlag98())
			SynWarMgr()->FinishByFlag();
	}

	if(IsDieAction())
	{
		OBJID idAction = m_pData->GetInt(NPCDATA_LINKID);
		if(idAction == ID_NONE)
		{
			::DataLogSave("cq_npc: wrong ACTION field. NPC[%d] is of a type with a 'death ACTION' but has no ACTION (linkid). The NPC will not be deleted automatically.", GetRecordID());
			return ;
		}

		if(!pTarget)
			return ;
		CUser* pTargetUser = pTarget->QueryOwnerUser();
		IF_OK(pTargetUser != NULL)
			GameAction()->ProcessAction(idAction, pTargetUser, QueryRole());
	}
	else if(!IsNpcKindA() && !IsCannotBeDel())
	{
		this->SetStatus(STATUS_DIE);
		ASSERT(DelNpc());
	}
}

bool CNpc::DelNpc()
{
	CHECKF(IsDynaNpc() && !IsDeleted() && !IsCannotBeDel());

	if(IsLinkNpc())
	{
		if(!QueryLinkMap()->EraseMap())
			return false;
	}
	if(IsSceneNpc())
	{
		QueryScene()->DelTerrainObj();
	}

	m_pData->SetInt(NPCDATA_LIFE, 0);

	if(IsNpcKindB())
		UpdateHoldFloor(false);

	m_tDie.Startup(DYNANPCDIEDELAY_SECS);

	if(IsSynFlag())
	{

		GetMap()->SetSynID(ID_NONE, true);

		OBJID idMoreMap = GetData(SYNFLAGNPC_MOREMAPID);
		if(idMoreMap != ID_NONE)
		{
			CGameMap* pMoreMap = MapManager()->QueryMap(idMoreMap);
			if(pMoreMap)
				pMoreMap->SetSynID(ID_NONE, true);
		}
	}

	SendLeaveFromBlock();
	return true;
}

bool CNpc::BeAttack(bool bMagic, IRole* pAttacker, int nPower, bool bReflectEnable )
{
	if(!IsDynaNpc())
		return true;

	int nMaxLife = GetMaxLife(1);
	if(GetType() == 124 && nMaxLife > 0)
	{
		__int64 i64Award = (__int64)((double)m_nAwardRate * nPower * 80.0 / (nMaxLife * 100.0) + 0.5);
		int nAward = (int)::CutRange<__int64>(i64Award, 0, 0x7FFFFFFF);
		CUser* pOwner = NULL;
		if(pAttacker)
			pOwner = pAttacker->QueryOwnerUser();
		if(pOwner)
			pOwner->AwardSynWarMoney(nAward);
	}

	if(IsSynNpc())
	{
		CUser * pUser = NULL;
		CHECKF(pAttacker && (pAttacker->QueryObj(OBJ_USER, IPP_OF(pUser)) || ::IsObjType(OBJ_EUDEMON, pAttacker->QueryMapThing()->GetObjType())));
	}

	return true;
}

bool CNpc::AddAttrib(int idxAttr, __int64 i64Data, int nSynchro)
{
	CHECKF(IsDynaNpc());

	CMsgUserAttrib	msg;
	if(!msg.Create(GetID(), _USERATTRIB_NONE, _USERATTRIB_NONE))
		return false;

	if(i64Data)
	{
		switch(idxAttr)
		{
		case	_USERATTRIB_LIFE:
			{
				IF_NOT(!( IsAwardScore() && !SynWarMgr()->IsSynWarTime() && i64Data < 0 ))
					return false;

				if ((int)this->GetLife() + i64Data <= 0)
				{
					m_pData->SetInt(NPCDATA_LIFE, 0);
				}
				else
					m_pData->SetInt(NPCDATA_LIFE, this->GetLife() + i64Data);
				if(!msg.Append(_USERATTRIB_LIFE, GetLife()))
					return false;
			}
			break;
		case	_USERATTRIB_MANA:
				return false;
			break;
		case	_USERATTRIB_EXP:
				return false;
			break;
		case	_USERATTRIB_MONEY:
				return false;
			break;
		default:
			return false;
		}
	}

	if(nSynchro != SYNCHRO_FALSE)
	{
		this->BroadcastRoomMsg(&msg, INCLUDE_SELF);
	}

	return true;
}

void CNpc::SaveInfo()
{
	if(m_pData && IsDynaNpc())
		m_pData->Update();
}

void CNpc::TransPos(int nPosX, int nPosY)
{
}

void CNpc::SetStatus(int nStatus, bool bSynchro)
{
	DWORD	dwOldEffect[4];
	GetEffect(dwOldEffect);
	switch (nStatus)
	{
	case	STATUS_NORMAL:
		{
			ClearEffect();
		}
		break;
	case	STATUS_DIE:
		{
			int	setKeep[3] = { 1, 6, 7 };
			KeepEffect(setKeep, 3);
			SetEffect(2);
		}
		break;
	case	STATUS_PKVALUE:
		break;
	default:
		{
			int nEffect = ::GetEffectByStatus(nStatus);
			if(nEffect)
				SetEffect(nEffect);
		}
		break;
	}

	if(bSynchro && !IsEffectEqual(dwOldEffect))
	{
		CMsgUserAttrib	msg;
		if(msg.Create(GetID(), GetEffect(NULL)))
		{
			if(nStatus == STATUS_MAXLIFE)
			{
				msg.Append(_USERATTRIB_MAXLIFE, GetMaxLife(1));
				msg.Append(_USERATTRIB_LIFE, GetLife());
			}
			BroadcastRoomMsg(&msg, INCLUDE_SELF);
		}
	}
}

void CNpc::ClsStatus(int nStatus, bool bSynchro)
{
	DWORD	dwOldEffect[4];
	GetEffect(dwOldEffect);
	switch (nStatus)
	{
	case	STATUS_NORMAL:
		{
			ASSERT(!"STATUS_NORMAL");
		}
		break;
	case	STATUS_PKVALUE:
		break;
	default:
		{
			int nEffect = ::GetEffectByStatus(nStatus);
			if(nEffect)
				ClrEffect(nEffect);
		}
		break;
	}

	if(bSynchro && !IsEffectEqual(dwOldEffect))
	{
		CMsgUserAttrib	msg;
		if(msg.Create(GetID(), GetEffect(NULL)))
		{
			if(nStatus == STATUS_MAXLIFE)
			{
				msg.Append(_USERATTRIB_MAXLIFE, GetMaxLife(1));
				msg.Append(_USERATTRIB_LIFE, GetLife());
			}
			BroadcastRoomMsg(&msg, INCLUDE_SELF);
		}
	}
}

CItem* CNpc::Recycle(OBJID idUser)
{
	CHECKF(IsRecycleEnable());

	OBJID idType = GetInt(NPCDATA_ITEMTYPE);
	if(idType != 0)
	{
		CItem* pItem = CItem::CreateNew();
		IF_OK(pItem && pItem->CreateByType(idType, idUser, ITEMPOSITION_BACKPACK))
		{
			if(IsDynaNpc() && GetMaxLife(1) > 0 && GetLife() < GetMaxLife(1))
				pItem->SetInt(ITEMDATA_DATA, GetLife());
			return pItem;
		}
		else
			SAFE_RELEASEBYOWNER(pItem);
	}

	return NULL;
}

bool CNpc::IsOwnerOf(CUser* pUser, bool bMateEnable )
{
	CHECKF(pUser);

	if(IsSynNpc() && GetInt(NPCDATA_OWNERID) == pUser->GetSynID() && pUser->GetSynRankShow() == RANK_Leader)
		return true;

	if(IsUserNpc() && GetInt(NPCDATA_OWNERID) == pUser->GetID())
		return true;

	if(bMateEnable && IsUserNpc() && GetInt(NPCDATA_OWNERID) == pUser->GetMateID())
		return true;

	return false;
}

bool CNpc::IsSynMoneyEmpty()
{
	CHECKF(IsSynFlag());

	CSyndicate* pSyn = SynManager()->QuerySyndicate(GetInt(NPCDATA_OWNERID));
	if(pSyn)
	{
		if(pSyn->GetInt64(SYNDATA_MONEY) > 0)
			return false;
	}

	return true;
}

bool CNpc::CheckSortMutex()
{
	DWORD	dwSort = GetSort() & NPCSORT_USELINKID;

	if(GetType() == _SYNTRANS_NPC && dwSort != 0)
		return false;

	for(int i = 0; i < 32; i++)
	{
		if(dwSort == 0)
			return true;

		if((dwSort & 1) != 0 && (dwSort >>= 1) != 0)
		{
			ASSERT(!"_TBL_NPC(_TBL_DYNANPC) link id mutex!!!");
			return false;
		}
	}

	return true;
}

void CNpc::RecruitLife()
{
	if(IsAlive() && GetLife() < GetMaxLife(1) && GetData(SYNFLAGNPC_FIXFUND) > 0)
	{
		int nFixMoney = ::CutOverflow(GetData(SYNFLAGNPC_FIXFUND), MAX_FIXMONEY);
		int nLoseLife = GetMaxLife(1) - GetLife();
		nFixMoney = ::CutOverflow(nFixMoney, (nLoseLife-1) / FIXLIFE_PER_MONEY + 1);
		SetData(SYNFLAGNPC_FIXFUND, ::CutTrail(GetData(SYNFLAGNPC_FIXFUND) - nFixMoney, 0), UPDATE_FALSE);

		int nFixLife = ::CutOverflow(nLoseLife, nFixMoney * FIXLIFE_PER_MONEY);
		AddAttrib(_USERATTRIB_LIFE, nFixLife, SYNCHRO_BROADCAST);

		CMsgMagicEffect	msg;
		IF_OK(msg.Create(GetID(), MAGICSORT_RECRUIT, 0, GetID(), nFixLife, GetDir()))
			BroadcastRoomMsg(&msg);
	}
}
#include "MsgSynWar.h"
#include <map>
using namespace std;
void CNpc::BroadcastScore()
{
	typedef	multimap<int, OBJID>	TOP_SET;
	TOP_SET	setTop;

	OBJID idNpc = GetID();
	int i;
	for(i = 0; i < SynManager()->QuerySynSet()->GetAmount(); i++)
	{
		CSyndicate* pSyn = SynManager()->QuerySynSet()->GetObjByIndex(i);
		if(pSyn)
		{
			int nScore = pSyn->GetSynWarScore(idNpc);
			if(nScore > 0)
				setTop.insert(TOP_SET::value_type(nScore, pSyn->GetID()));
		}
	}
	CMsgSynWar	msgSort;
	bool		bFirst = true;
	i=1;
	for(TOP_SET::reverse_iterator iter = setTop.rbegin(); iter != setTop.rend() && i <= 3; iter++, i++)
	{
		OBJID	idSyn	= iter->second;
		int		nScore	= iter->first;
		if(nScore == 0)
			break;
		CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
		if(!pSyn)
			continue;
		SYN_WAR_SCORE_INFO	info;
		info.dwData	= nScore;
		::SafeCopy(info.szName, pSyn->GetStr(SYNDATA_NAME), _MAX_NAMESIZE);
		if(bFirst)
		{
			IF_NOT(msgSort.Create(MSGSYNWAR_SCORE_LIST, &info))
				return;
			bFirst = false;
		}
		else
		{
			IF_NOT(msgSort.Append(info.dwData, info.szName))
				return;
		}
	}
	if(!bFirst)
		UserManager()->BroadcastMapMsg(GetMap()->GetID(), &msgSort, NULL);
}

LPCTSTR	CNpc::GetName()
{
	if(IsSynFlag() && GetInt(NPCDATA_OWNERID) != ID_NONE)
	{
		CSyndicate* pSyn = SynManager()->QuerySyndicate(GetInt(NPCDATA_OWNERID));
		if(pSyn)
			return pSyn->GetStr(SYNDATA_NAME);
	}

	return m_pData->GetStr(NPCDATA_NAME);
}

bool CNpc::IsBeAtkable(DWORD dwData)
{
	if((IsSynFlag() || GetType() == 124 || GetType() == _ROLE_CITY_GATE_NPC) && !SynWarMgr()->IsSynWarTime())
		return false;

	return IsDynaNpc() && GetMaxLife(1) > 0;
}

bool CNpc::SetSynOwnerID(OBJID idSyn, BOOL bWithLinkMap)
{
	if(GetInt(NPCDATA_OWNERTYPE) != OWNER_SYN)
		return false;

	SetInt(NPCDATA_OWNERID, idSyn, true);

	if(bWithLinkMap && IsLinkNpc())
	{
		CGameMap* pMap = QueryLinkMap()->GetLinkMap();
		IF_OK(pMap)
			pMap->SetSynID(idSyn, true);
	}

	return true;
}

bool CNpc::IsDelEnable()
{
	if( (GetSort() & NPCSORT_DELENABLE) == 0 )
		return false;

	if(IsTrunkNpc() && !QueryTrunk()->IsEmpty())
		return false;

	return true;
}

void CNpc::UpdateHoldFloor(bool bEnter)
{
	CGameMap* pMap = GetMap();
	CHECK(pMap);

	int nDirFront	= GetDir();
	int nDirBack	= (GetDir() + 4) % 8;
	int nDirLeft	= (GetDir() + 8 - 2) % 8;
	int nDirRight	= (GetDir() +2) % 8;

	POINT posFront, posBack, posLeft, posRight;
	posFront.x = GetPosX() + _DELTA_X[nDirFront] * this->GetInt(NPCDATA_SIZE_FRONT);
	posFront.y = GetPosY() + _DELTA_Y[nDirFront] * this->GetInt(NPCDATA_SIZE_FRONT);

	posBack.x = GetPosX() + _DELTA_X[nDirBack] * this->GetInt(NPCDATA_SIZE_BACK);
	posBack.y = GetPosY() + _DELTA_Y[nDirBack] * this->GetInt(NPCDATA_SIZE_BACK);

	posLeft.x = GetPosX() + _DELTA_X[nDirLeft] * this->GetInt(NPCDATA_SIZE_LEFT);
	posLeft.y = GetPosY() + _DELTA_Y[nDirLeft] * this->GetInt(NPCDATA_SIZE_LEFT);

	posRight.x = GetPosX() + _DELTA_X[nDirRight] * this->GetInt(NPCDATA_SIZE_RIGHT);
	posRight.y = GetPosY() + _DELTA_Y[nDirRight] * this->GetInt(NPCDATA_SIZE_RIGHT);

	int nMinX = __min(__min(posFront.x, posBack.x), __min(posLeft.x, posRight.x));
	int nMinY = __min(__min(posFront.y, posBack.y), __min(posLeft.y, posRight.y));

	int nMaxX = __max(__max(posFront.x, posBack.x), __max(posLeft.x, posRight.x));
	int nMaxY = __max(__max(posFront.y, posBack.y), __max(posLeft.y, posRight.y));

	for (int i=nMinX; i<=nMaxX; i++)
	{
		for (int j=nMinY; j<=nMaxY; j++)
		{
			if (pMap->IsValidPoint(i, j))
			{
				if (bEnter)
					pMap->AddDataEx(i, j, 2);
				else
					pMap->DelDataEx(i, j, 2);
			}
		}
	}
}

void CNpc::SetOccupyTime()
{
	if(!this->IsSynWarLetter())
		return;

	time_t	tCur;
	tCur = time(NULL);
	SetData(SYNWARLETTER_OCCUPYTIME,(int)tCur,true);
}

__int64 CNpc::GetBusPrice()
{
	if(GetInt(NPCDATA_OWNERTYPE) == 0)
	{
		if(GetType() != 127)
			return GetInt(NPCDATA_INITIAL_PRICE);
		return GetInt(NPCDATA_INITIAL_PRICE) * (GetSecsToNextReset() / 60 / 15);
	}

	if(GetType() != 127)
		return GetInt64(NPCDATA_PRICE) + GetInt64(NPCDATA_DEPOSIT);
	return GetInt64(NPCDATA_PRICE) * GetInt(NPCDATA_BUY_RATIO) / 10;
}

__int64 CNpc::GetBusValue()
{
	if(GetInt(NPCDATA_OWNERTYPE) == 0)
		return GetInt(NPCDATA_INITIAL_PRICE);

	return (GetInt64(NPCDATA_PRICE) + GetInt64(NPCDATA_DEPOSIT)) * GetInt(NPCDATA_BUY_RATIO) / 10;
}
bool CNpc::PurchaseBoothByUser(CUser* pUser, int nPayType)
{
	CHECKF(pUser);
	CHECKF(nPayType == PAYTYPE_MONEY || nPayType == PAYTYPE_Emoney);
	if(GetType() != 33)
		return false;
	if(GetType() == 127)
		return false;

	if(GetInt(NPCDATA_OWNERTYPE) == OWNER_USER && GetInt(NPCDATA_OWNERID) == pUser->GetID())
	{
		pUser->SendSysMsg("%s already belongs to you. No need to buy it out again!", GetStr(NPCDATA_NAME));
		return false;
	}

	__int64	nPurchasePrice	= GetBusValue();
	if(nPayType == PAYTYPE_MONEY)
	{
		if(pUser->GetMoneySaved() < nPurchasePrice)
		{
			pUser->SendSysMsg("Buyout failed: the money in your warehouse cannot pay the buyout fee.");
			return false;
		}

		IF_OK(pUser->AddAttrib(_USERATTRIB_MONEYSAVED, -1 * nPurchasePrice, SYNCHRO_TRUE))
		{
			PayOldOwner(nPurchasePrice);

			__int64	nPayMoney	= nPurchasePrice - GetInt64(NPCDATA_DEPOSIT);
			CHECKF(nPayMoney > 0);

			OBJID	idOldOwner		= GetInt(NPCDATA_OWNERID);
			__int64	i64OldPrice		= GetInt64(NPCDATA_PRICE);
			__int64	i64OldDeposit	= GetInt64(NPCDATA_DEPOSIT);
			SetInt(NPCDATA_OWNERID, pUser->GetID());
			SetInt(NPCDATA_OWNERTYPE, OWNER_USER);
			SetStr(NPCDATA_OWNER_NAME, pUser->GetName(), _MAX_NAMESIZE);
			SetInt64(NPCDATA_PRICE, nPayMoney, true);
			pUser->SendSysMsg("You have bought out %s!", GetStr(NPCDATA_NAME));
			::DLogSave("booth_business", "Purchase booth by user use money. npc_id[%u] old_user[%u] user_id[%u] price_money[%I64u] old_price[%I64u] old_deposit[%I64u]",
						GetRecordID(), idOldOwner, pUser->GetID(), nPurchasePrice, i64OldPrice, i64OldDeposit);
			return true;
		}
	}
	else if(nPayType == PAYTYPE_Emoney)
	{
		DWORD	dwEmoney	= nPurchasePrice / 73000;
		if(nPurchasePrice * (1.0/73000) - dwEmoney > 0.00000000001)
			dwEmoney++;
		if(dwEmoney < 1)
			dwEmoney = 1;
		if(dwEmoney > 0)
		{
			if(pUser->GetEmoney() < dwEmoney)
			{
				pUser->SendSysMsg("Buyout failed: your EP cannot pay the buyout fee.");
				return false;
			}

			IF_OK(pUser->AddAttrib(_USERATTRIB_EMONEY, -1 * dwEmoney, SYNCHRO_TRUE))
			{
				PayOldOwner(nPurchasePrice);

				__int64	nPayMoney	= nPurchasePrice - GetInt64(NPCDATA_DEPOSIT);
				CHECKF(nPayMoney > 0);

				OBJID	idOldOwner		= GetInt(NPCDATA_OWNERID);
				__int64	i64OldPrice		= GetInt64(NPCDATA_PRICE);
				__int64	i64OldDeposit	= GetInt64(NPCDATA_DEPOSIT);
				SetInt(NPCDATA_OWNERID, pUser->GetID());
				SetInt(NPCDATA_OWNERTYPE, OWNER_USER);
				SetStr(NPCDATA_OWNER_NAME, pUser->GetName(), _MAX_NAMESIZE);
				SetInt64(NPCDATA_PRICE, nPayMoney, true);
				pUser->SendSysMsg("You have bought out %s!", GetStr(NPCDATA_NAME));
				::EmoneyTraceLog(12, pUser->GetID(), GetRecordID(), dwEmoney);
				::EmoneyCostLog(6, pUser->GetID(), dwEmoney, GetRecordID(), 0, 0, 0, 0, 0, 0);
				::DLogSave("booth_business", "Purchase booth by user use e_money. npc_id[%u] old_user[%u] user_id[%u] price_e_money[%u] old_price[%I64u] old_deposit[%I64u]",
							GetRecordID(), idOldOwner, pUser->GetID(), dwEmoney, i64OldPrice, i64OldDeposit);
			}
		}
	}

	return true;
}

bool CNpc::PurchaseBoothBySyn(CUser* pUser)
{
	CHECKF(pUser);
	if(GetType() != 33)
		return false;

	OBJID	idSyn	= pUser->GetSynID();
	if(idSyn == ID_NONE)
		return false;
	CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
	if(!pSyn)
		return false;
	if(pSyn->GetInt(SYNDATA_LEADERID) != pUser->GetID())
		return false;
	if(GetInt(NPCDATA_OWNERTYPE) == OWNER_SYN && GetInt(NPCDATA_OWNERID) == pSyn->GetID())
	{
		pUser->SendSysMsg("%s already belongs to your /rank9999. No need to buy it out again!", GetStr(NPCDATA_NAME));
		return false;
	}

	__int64	nPurchasePrice	= GetBusValue();
	CHECKF(nPurchasePrice > 0);
	if(pSyn->GetInt64(SYNDATA_MONEY) < nPurchasePrice)
	{
		pUser->SendSysMsg("Buyout failed: your /rank9999 fund cannot pay the buyout fee.");
		return false;
	}

	pSyn->AddMoney(-nPurchasePrice, false);
	PayOldOwner(nPurchasePrice);

	__int64	nPayMoney	= nPurchasePrice - GetInt64(NPCDATA_DEPOSIT);
	CHECKF(nPayMoney > 0);

	OBJID	idOldOwner		= GetInt(NPCDATA_OWNERID);
	__int64	i64OldPrice		= GetInt64(NPCDATA_PRICE);
	__int64	i64OldDeposit	= GetInt64(NPCDATA_DEPOSIT);
	SetInt(NPCDATA_OWNERID, idSyn);
	SetInt(NPCDATA_OWNERTYPE, OWNER_SYN);
	SetStr(NPCDATA_OWNER_NAME, pSyn->GetStr(SYNDATA_NAME), _MAX_NAMESIZE);
	SetInt64(NPCDATA_PRICE, nPayMoney, true);
	pUser->SendSysMsg("Your /rank9999 has bought out %s!", GetStr(NPCDATA_NAME));
	::DLogSave("booth_business", "Purchase booth by syn use money. npc_id[%u] old_owner_id[%u] syn_id[%u] user_id[%u] cost_money[%I64u] old_price[%I64u] old_deposit[%I64u]",
				GetRecordID(), idOldOwner, idSyn, pUser->GetID(), nPurchasePrice, i64OldPrice, i64OldDeposit);
	return true;
}

__int64 CNpc::GetOwnerShare(__int64 nPrice)
{
	if(nPrice < 0)
		return 0;

	int	nRatio	= GetInt(NPCDATA_BUY_RATIO);
	if(nRatio == 0)
		return 0;

	__int64	i64Base	= nPrice * 10 / nRatio;
	return i64Base + (nPrice - i64Base) * 50 / 100;
}

void CNpc::PayOldOwner(__int64 nPrice)
{
	CHECK(m_setIncome);

	if(GetInt(NPCDATA_OWNERTYPE) == OWNER_USER)
		AddUserIncome(GetInt(NPCDATA_OWNERID), GetOwnerShare(nPrice));
	else if(GetInt(NPCDATA_OWNERTYPE) == OWNER_SYN)
		AddSynIncome(GetInt(NPCDATA_OWNERID), GetOwnerShare(nPrice));
	else if(GetInt(NPCDATA_OWNERTYPE) == 3)
		AddFamilyIncome(GetInt(NPCDATA_OWNERID), nPrice);
}

void CNpc::AddUserIncome(OBJID idUser, __int64 nIncome)
{
	CHECK(idUser && m_setIncome);

	if(GetType() != 33)
		return;

	if(nIncome > 0)
		MapGroup(PID)->GetBoothMgr()->SetOwnerFlag(OWNER_USER, idUser, GetRecordID(), 2);
	else if(nIncome < 0)
		MapGroup(PID)->GetBoothMgr()->ClrOwnerFlag(OWNER_USER, idUser, GetRecordID(), 2);

	for(int i = 0; i < m_setIncome->GetAmount(); i++)
	{
		CNpcIncomeData* pData = m_setIncome->GetObjByIndex(i);
		if(pData && pData->GetInt(NPCINCOMEDATA_OWNERID) == idUser && pData->GetInt(NPCINCOMEDATA_OWNERTYPE) == OWNER_USER)
		{
			pData->SetInt64(NPCINCOMEDATA_INCOME_MONEY, pData->GetInt64(NPCINCOMEDATA_INCOME_MONEY) + nIncome);
			pData->Update();
			return;
		}
	}

	if(nIncome < 0)
		return;

	CNpcIncomeData* pData = CNpcIncomeData::CreateNew();
	IF_OK(pData && pData->Create(Database(), ID_NONE))
	{
		pData->SetInt(NPCINCOMEDATA_NPCID, m_pData->GetID());
		pData->SetInt(NPCINCOMEDATA_OWNERID, idUser);
		pData->SetInt(NPCINCOMEDATA_OWNERTYPE, OWNER_USER);
		pData->SetInt64(NPCINCOMEDATA_INCOME_MONEY, nIncome);
		pData->InsertRecord();
		m_setIncome->AddObj(pData);
	}
}

void CNpc::AddSynIncome(OBJID idSyn, __int64 nIncome)
{
	CHECK(idSyn && m_setIncome);

	if(GetType() != 33)
		return;

	if(nIncome > 0)
		MapGroup(PID)->GetBoothMgr()->SetOwnerFlag(OWNER_SYN, idSyn, GetRecordID(), 2);
	else if(nIncome < 0)
		MapGroup(PID)->GetBoothMgr()->ClrOwnerFlag(OWNER_SYN, idSyn, GetRecordID(), 2);

	for(int i = 0; i < m_setIncome->GetAmount(); i++)
	{
		CNpcIncomeData* pData = m_setIncome->GetObjByIndex(i);
		if(pData && pData->GetInt(NPCINCOMEDATA_OWNERID) == idSyn && pData->GetInt(NPCINCOMEDATA_OWNERTYPE) == OWNER_SYN)
		{
			pData->SetInt64(NPCINCOMEDATA_INCOME_MONEY, pData->GetInt64(NPCINCOMEDATA_INCOME_MONEY) + nIncome);
			pData->Update();
			return;
		}
	}

	if(nIncome < 0)
		return;

	CNpcIncomeData* pData = CNpcIncomeData::CreateNew();
	IF_OK(pData && pData->Create(Database(), ID_NONE))
	{
		pData->SetInt(NPCINCOMEDATA_NPCID, m_pData->GetID());
		pData->SetInt(NPCINCOMEDATA_OWNERID, idSyn);
		pData->SetInt(NPCINCOMEDATA_OWNERTYPE, OWNER_SYN);
		pData->SetInt64(NPCINCOMEDATA_INCOME_MONEY, nIncome);
		pData->InsertRecord();
		m_setIncome->AddObj(pData);
	}
}

void CNpc::AddFamilyIncome(OBJID idFamily, __int64 nIncome)
{
	CHECK(idFamily && m_setIncome);

	if(GetType() != 111)
		return;

	for(int i = 0; i < m_setIncome->GetAmount(); i++)
	{
		CNpcIncomeData* pData = m_setIncome->GetObjByIndex(i);
		if(pData && pData->GetInt(NPCINCOMEDATA_OWNERID) == idFamily && pData->GetInt(NPCINCOMEDATA_OWNERTYPE) == 3)
		{
			__int64	i64Income	= pData->GetInt64(NPCINCOMEDATA_INCOME_MONEY);
			if(nIncome > 0)
				i64Income = ((unsigned __int64)nIncome >= (unsigned __int64)(_I64_MAX - i64Income)) ? _I64_MAX : i64Income + nIncome;
			else
				i64Income = ((unsigned __int64)i64Income < (unsigned __int64)(-nIncome)) ? 0 : i64Income + nIncome;
			pData->SetInt64(NPCINCOMEDATA_INCOME_MONEY, i64Income);
			pData->Update();
			return;
		}
	}

	if(nIncome < 0)
		return;

	CNpcIncomeData* pData = CNpcIncomeData::CreateNew();
	IF_OK(pData && pData->Create(Database(), ID_NONE))
	{
		pData->SetInt(NPCINCOMEDATA_NPCID, m_pData->GetID());
		pData->SetInt(NPCINCOMEDATA_OWNERID, idFamily);
		pData->SetInt(NPCINCOMEDATA_OWNERTYPE, 3);
		pData->SetInt64(NPCINCOMEDATA_INCOME_MONEY, nIncome);
		pData->InsertRecord();
		m_setIncome->AddObj(pData);
	}
}

__int64 CNpc::GetUserIncome(OBJID idUser)
{
	CHECKF(idUser && m_setIncome);

	if(GetType() != 33)
		return 0;

	for(int i = 0; i < m_setIncome->GetAmount(); i++)
	{
		CNpcIncomeData* pData = m_setIncome->GetObjByIndex(i);
		if(pData && pData->GetInt(NPCINCOMEDATA_OWNERID) == idUser && pData->GetInt(NPCINCOMEDATA_OWNERTYPE) == OWNER_USER)
			return pData->GetInt64(NPCINCOMEDATA_INCOME_MONEY);
	}

	return 0;
}

__int64 CNpc::GetSynIncome(OBJID idSyn)
{
	CHECKF(idSyn && m_setIncome);

	if(GetType() != 33)
		return 0;

	for(int i = 0; i < m_setIncome->GetAmount(); i++)
	{
		CNpcIncomeData* pData = m_setIncome->GetObjByIndex(i);
		if(pData && pData->GetInt(NPCINCOMEDATA_OWNERID) == idSyn && pData->GetInt(NPCINCOMEDATA_OWNERTYPE) == OWNER_SYN)
			return pData->GetInt64(NPCINCOMEDATA_INCOME_MONEY);
	}

	return 0;
}

__int64 CNpc::GetFamilyIncome(OBJID idFamily)
{
	CHECKF(idFamily!=ID_NONE && m_setIncome);

	if(GetType() != 111)
		return 0;

	for(int i = 0; i < m_setIncome->GetAmount(); i++)
	{
		CNpcIncomeData* pData = m_setIncome->GetObjByIndex(i);
		if(pData && pData->GetInt(NPCINCOMEDATA_OWNERID) == idFamily && pData->GetInt(NPCINCOMEDATA_OWNERTYPE) == 3)
			return pData->GetInt64(NPCINCOMEDATA_INCOME_MONEY);
	}

	return 0;
}

void CNpc::SendBusInfo(CUser* pTarget)
{
	CHECK(pTarget);

	if(GetType() == 33)
	{
		CMsgBoothBusInfo	msg;
		if(msg.Create(this))
			pTarget->SendMsg(&msg);
	}
}

void CNpc::DropBoothByUser(CUser* pUser)
{
	CHECK(pUser);

	if(GetType() != 33)
		return;

	OBJID	idUser	= pUser->GetID();
	if(GetInt(NPCDATA_OWNERID) != idUser || GetInt(NPCDATA_OWNERTYPE) != OWNER_USER)
		return;

	__int64	i64Income	= (__int64)GetInt(NPCDATA_INITIAL_PRICE) + GetInt64(NPCDATA_DEPOSIT);
	AddUserIncome(idUser, i64Income);

	__int64	i64OldPrice		= GetInt64(NPCDATA_PRICE);
	__int64	i64OldDeposit	= GetInt64(NPCDATA_DEPOSIT);
	SetInt(NPCDATA_OWNERID, ID_NONE);
	SetInt(NPCDATA_OWNERTYPE, OWNER_NONE);
	SetStr(NPCDATA_OWNER_NAME, "", _MAX_NAMESIZE);
	SetInt64(NPCDATA_PRICE, 0);
	SetInt64(NPCDATA_DEPOSIT, 0, true);
	pUser->SendSysMsg("You gave up the buyout of %s. The booth flag's original value will be added to your earnings.", GetStr(NPCDATA_NAME));
	::DLogSave("booth_business", "Drop booth by user. npc_id[%u] user_id[%u] got money[%I64u] old_price[%I64u] old_deposit[%I64u]",
				GetRecordID(), idUser, i64Income, i64OldPrice, i64OldDeposit);
}

void CNpc::DropBoothBySyn(CUser* pUser)
{
	CHECK(pUser);

	if(GetType() != 33)
		return;

	CSyndicate* pSyn = pUser->GetSyndicate();
	if(!pSyn)
		return;
	if(pSyn->GetInt(SYNDATA_LEADERID) != pUser->GetID())
		return;

	OBJID	idUser	= pUser->GetID();
	if(GetInt(NPCDATA_OWNERID) != pSyn->GetID() || GetInt(NPCDATA_OWNERTYPE) != OWNER_SYN)
		return;

	__int64	i64Income	= (__int64)GetInt(NPCDATA_INITIAL_PRICE) + GetInt64(NPCDATA_DEPOSIT);
	AddSynIncome(pSyn->GetID(), i64Income);

	__int64	i64OldPrice		= GetInt64(NPCDATA_PRICE);
	__int64	i64OldDeposit	= GetInt64(NPCDATA_DEPOSIT);
	SetInt(NPCDATA_OWNERID, ID_NONE);
	SetInt(NPCDATA_OWNERTYPE, OWNER_NONE);
	SetStr(NPCDATA_OWNER_NAME, "", _MAX_NAMESIZE);
	SetInt64(NPCDATA_PRICE, 0);
	SetInt64(NPCDATA_DEPOSIT, 0, true);
	pUser->SendSysMsg("On behalf of %s /rank9999, you gave up the buyout of %s. The booth flag's original value will be added to your earnings.", pSyn->GetStr(SYNDATA_NAME), GetStr(NPCDATA_NAME));
	::DLogSave("booth_business", "Drop booth by syn. npc_id[%u] syn_id[%u] user_id[%u] got money[%I64u] old_price[%I64u] old_deposit[%I64u]",
				GetRecordID(), pSyn->GetID(), idUser, i64Income, i64OldPrice, i64OldDeposit);
}

void CNpc::ExpelBooth(CUser* pUser, OBJID idBooth)
{
	CHECK(pUser);

	if(GetType() != 33)
		return;

	int	nFee	= GetInt(NPCDATA_INCOME_VALUE);
	CHECK(nFee > 0);
	if(pUser->GetMoney() < nFee)
		return;

	if(GetInt(NPCDATA_OWNERTYPE) == OWNER_USER)
	{
		if(GetInt(NPCDATA_OWNERID) != pUser->GetID())
			return;

		CBooth* pBooth = NULL;
		if(!pUser->FindAroundObj(OBJ_BOOTH, idBooth, (void**)&pBooth))
			return;
		CUser* pTarget = pBooth->QueryUser();
		if(!pTarget)
			return;

		IF_OK(pUser->AddAttrib(_USERATTRIB_MONEY, -nFee, SYNCHRO_TRUE))
		{
			pTarget->DestroyBooth();
			pTarget->AddAttrib(_USERATTRIB_MONEY, nFee, SYNCHRO_TRUE);
			pTarget->JumpPosRand(pTarget->GetPosX(), pTarget->GetPosY(), 5, 5, 0);
		}
	}
	else if(GetInt(NPCDATA_OWNERTYPE) == OWNER_SYN)
	{
		CSyndicate* pSyn = pUser->GetSyndicate();
		if(!pSyn)
			return;

		int	nRank	= pUser->GetSynRank();
		if(nRank < 880)
		{
			pUser->SendSysMsg("Your level is too low to evict!");
			return;
		}

		if(GetInt(NPCDATA_OWNERID) != pSyn->GetID())
			return;

		CBooth* pBooth = NULL;
		if(!pUser->FindAroundObj(OBJ_BOOTH, idBooth, (void**)&pBooth))
			return;
		CUser* pTarget = pBooth->QueryUser();
		if(!pTarget)
			return;

		if(pTarget->GetSynID() == pSyn->GetID() && pTarget->GetSynRank()/100 >= nRank/100)
		{
			pUser->SendSysMsg("Your level is too low to evict!");
			return;
		}

		IF_OK(pUser->AddAttrib(_USERATTRIB_MONEY, -nFee, SYNCHRO_TRUE))
		{
			pTarget->DestroyBooth();
			pTarget->AddAttrib(_USERATTRIB_MONEY, nFee, SYNCHRO_TRUE);
			pTarget->JumpPosRand(pTarget->GetPosX(), pTarget->GetPosY(), 5, 5, 0);
		}
	}
}

bool CNpc::IsBoothOwner(CUser* pUser)
{
	CHECKF(pUser);

	if(GetInt(NPCDATA_OWNERTYPE) == OWNER_USER && GetInt(NPCDATA_OWNERID) == pUser->GetID())
		return true;

	if(GetInt(NPCDATA_OWNERTYPE) == OWNER_SYN)
	{
		CSyndicate* pSyn = pUser->GetSyndicate();
		if(pSyn && GetInt(NPCDATA_OWNERID) == pSyn->GetID() && pSyn->GetInt(SYNDATA_LEADERID) == pUser->GetID())
			return true;
	}

	return false;
}

bool CNpc::CheckBoothUser()
{
	if(m_idBoothUser == ID_NONE)
		return false;

	CUser* pUser = UserManager()->GetUser(m_idBoothUser);
	if(!pUser)
	{
		m_idBoothUser = ID_NONE;
		return false;
	}

	CBooth* pBooth = pUser->QueryBooth();
	if(!pBooth)
	{
		m_idBoothUser = ID_NONE;
		return false;
	}

	if(pUser->GetDistance(GetPosX(), GetPosY()) > 3)
	{
		pUser->DestroyBooth();
		m_idBoothUser = ID_NONE;
		return false;
	}

	if(pBooth->GetNpcID() != GetID())
		::ErrorLogSave("Booth", "Booth npc id mismatching. user record npc_id[%u] real npc_id[%u]", pBooth->GetNpcID(), GetID());
	return true;
}

__int64 CNpc::GetLandPrice()
{
	if(GetType() != 47 && GetType() != 48)
		return 0;

	if(GetInt(NPCDATA_OWNERTYPE) == OWNER_NONE)
		return GetInt(NPCDATA_INITIAL_PRICE);

	return GetInt64(NPCDATA_PRICE) + GetInt64(NPCDATA_DEPOSIT);
}

__int64 CNpc::GetLandValue()
{
	if(GetType() != 47 && GetType() != 48)
		return 0;

	if(GetInt(NPCDATA_OWNERTYPE) == OWNER_NONE)
		return GetInt(NPCDATA_INITIAL_PRICE);

	return (GetInt64(NPCDATA_PRICE) + GetInt64(NPCDATA_DEPOSIT)) * GetInt(NPCDATA_BUY_RATIO) / 10;
}

bool CNpc::PurchaseLandByUser(CUser* pUser, int nPayType)
{
	CHECKF(pUser);
	CHECKF(nPayType == PAYTYPE_MONEY || nPayType == PAYTYPE_Emoney);
	if(GetType() != 47 && GetType() != 48)
		return false;

	if(GetInt(NPCDATA_OWNERTYPE) == OWNER_USER && GetInt(NPCDATA_OWNERID) == pUser->GetID())
	{
		pUser->SendSysMsg("%s already belongs to you. No need to buy it out again!", GetStr(NPCDATA_NAME));
		return false;
	}

	__int64	nPurchasePrice	= GetLandValue();
	if(nPayType == PAYTYPE_MONEY)
	{
		if(pUser->GetMoneySaved() < nPurchasePrice)
		{
			pUser->SendSysMsg("Buyout failed: the money in your warehouse cannot pay the buyout fee.");
			return false;
		}

		IF_OK(pUser->AddAttrib(_USERATTRIB_MONEYSAVED, -1 * nPurchasePrice, SYNCHRO_TRUE))
		{
			PayLandOldOwner(nPurchasePrice);

			__int64	nPayMoney	= nPurchasePrice - GetInt64(NPCDATA_DEPOSIT);
			CHECKF(nPayMoney > 0);

			OBJID	idOldOwner		= GetInt(NPCDATA_OWNERID);
			__int64	i64OldPrice		= GetInt64(NPCDATA_PRICE);
			__int64	i64OldDeposit	= GetInt64(NPCDATA_DEPOSIT);
			SetInt(NPCDATA_OWNERID, pUser->GetID());
			SetInt(NPCDATA_OWNERTYPE, OWNER_USER);
			SetStr(NPCDATA_OWNER_NAME, pUser->GetName(), _MAX_NAMESIZE);
			SetStr(NPCDATA_DATASTR, "", _MAX_NAMESIZE);
			SetInt64(NPCDATA_PRICE, nPayMoney);
			SetInt(NPCDATA_DATA0, 0);
			SetInt(NPCDATA_DATA1, 0, true);
			pUser->SendSysMsg("You have bought out %s!", GetStr(NPCDATA_NAME));
			::DLogSave("land_business", "Purchase land by user use money. npc_id[%u] old_user[%u] user_id[%u] price_money[%I64u] old_price[%I64u] old_deposit[%I64u]",
						GetRecordID(), idOldOwner, pUser->GetID(), nPurchasePrice, i64OldPrice, i64OldDeposit);
		}
	}
	else if(nPayType == PAYTYPE_Emoney)
	{
		DWORD	dwEmoney	= nPurchasePrice / 73000;
		if(nPurchasePrice * (1.0/73000) - dwEmoney > 0.00000000001)
			dwEmoney++;
		if(dwEmoney < 1)
			dwEmoney = 1;
		if(dwEmoney > 0)
		{
			if(pUser->GetEmoney() < dwEmoney)
			{
				pUser->SendSysMsg("Buyout failed: your EP cannot pay the buyout fee.");
				return false;
			}

			IF_OK(pUser->AddAttrib(_USERATTRIB_EMONEY, -1 * dwEmoney, SYNCHRO_TRUE))
			{
				PayLandOldOwner(nPurchasePrice);

				__int64	nPayMoney	= nPurchasePrice - GetInt64(NPCDATA_DEPOSIT);
				CHECKF(nPayMoney > 0);

				OBJID	idOldOwner		= GetInt(NPCDATA_OWNERID);
				__int64	i64OldPrice		= GetInt64(NPCDATA_PRICE);
				__int64	i64OldDeposit	= GetInt64(NPCDATA_DEPOSIT);
				SetInt(NPCDATA_OWNERID, pUser->GetID());
				SetInt(NPCDATA_OWNERTYPE, OWNER_USER);
				SetStr(NPCDATA_OWNER_NAME, pUser->GetName(), _MAX_NAMESIZE);
				SetInt64(NPCDATA_PRICE, nPayMoney);
				SetInt(NPCDATA_DATA0, 0);
				SetInt(NPCDATA_DATA1, 0, true);
				pUser->SendSysMsg("You have bought out %s!", GetStr(NPCDATA_NAME));
				::EmoneyTraceLog(30, pUser->GetID(), GetRecordID(), dwEmoney);
				::EmoneyCostLog(24, pUser->GetID(), dwEmoney, GetRecordID(), 0, 0, 0, 0, 0, 0);
				::DLogSave("land_business", "Purchase land by user use e_money. npc_id[%u] old_user[%u] user_id[%u] price_e_money[%u] old_price[%I64u] old_deposit[%I64u]",
							GetRecordID(), idOldOwner, pUser->GetID(), dwEmoney, i64OldPrice, i64OldDeposit);
			}
		}
	}

	CastleLandPointMgr()->DelLandNpc(GetID());
	SendSelfToBlock();
	return true;
}

void CNpc::SendLandInfo(CUser* pTarget)
{
	CHECK(pTarget);

	if(GetType() == 47 || GetType() == 48)
	{
		CMsgCastleLandInfo	msg;
		if(msg.Create(this))
			pTarget->SendMsg(&msg);
	}
}

__int64 CNpc::GetLandUserIncome(OBJID idUser)
{
	CHECKF(idUser && m_setIncome);

	if(GetType() != 47 && GetType() != 48)
		return 0;

	for(int i = 0; i < m_setIncome->GetAmount(); i++)
	{
		CNpcIncomeData* pData = m_setIncome->GetObjByIndex(i);
		if(pData && pData->GetInt(NPCINCOMEDATA_OWNERID) == idUser && pData->GetInt(NPCINCOMEDATA_OWNERTYPE) == OWNER_USER)
			return pData->GetInt64(NPCINCOMEDATA_INCOME_MONEY);
	}

	return 0;
}

void CNpc::PayLandOldOwner(__int64 nPrice)
{
	CHECK(m_setIncome);

	if(GetInt(NPCDATA_OWNERTYPE) == OWNER_USER)
		AddLandUserIncome(GetInt(NPCDATA_OWNERID), GetLandOwnerShare(nPrice));
}
void CNpc::AddLandUserIncome(OBJID idUser, __int64 nIncome)
{
	CHECK(idUser && m_setIncome);

	if(GetType() != 47 && GetType() != 48)
		return;

	for(int i = 0; i < m_setIncome->GetAmount(); i++)
	{
		CNpcIncomeData* pData = m_setIncome->GetObjByIndex(i);
		if(pData && pData->GetInt(NPCINCOMEDATA_OWNERID) == idUser && pData->GetInt(NPCINCOMEDATA_OWNERTYPE) == OWNER_USER)
		{
			pData->SetInt64(NPCINCOMEDATA_INCOME_MONEY, pData->GetInt64(NPCINCOMEDATA_INCOME_MONEY) + nIncome);
			pData->Update();
			return;
		}
	}

	if(nIncome < 0)
		return;

	CNpcIncomeData* pData = CNpcIncomeData::CreateNew();
	IF_OK(pData && pData->Create(Database(), ID_NONE))
	{
		pData->SetInt(NPCINCOMEDATA_NPCID, m_pData->GetID());
		pData->SetInt(NPCINCOMEDATA_OWNERID, idUser);
		pData->SetInt(NPCINCOMEDATA_OWNERTYPE, OWNER_USER);
		pData->SetInt64(NPCINCOMEDATA_INCOME_MONEY, nIncome);
		pData->InsertRecord();
		m_setIncome->AddObj(pData);
	}
}
void CNpc::DropLandByUser(CUser* pUser)
{
	CHECK(pUser);

	if(GetType() != 47 && GetType() != 48)
		return;

	OBJID	idUser	= pUser->GetID();
	if(GetInt(NPCDATA_OWNERID) != idUser || GetInt(NPCDATA_OWNERTYPE) != OWNER_USER)
	{
		SendSelfToBlock();
		return;
	}

	__int64	i64Income	= (__int64)GetInt(NPCDATA_INITIAL_PRICE) + GetInt64(NPCDATA_DEPOSIT);
	AddLandUserIncome(idUser, i64Income);

	__int64	i64OldPrice		= GetInt64(NPCDATA_PRICE);
	__int64	i64OldDeposit	= GetInt64(NPCDATA_DEPOSIT);
	SetInt(NPCDATA_OWNERID, ID_NONE);
	SetInt(NPCDATA_OWNERTYPE, OWNER_NONE);
	SetStr(NPCDATA_OWNER_NAME, "", _MAX_NAMESIZE);
	SetStr(NPCDATA_DATASTR, "", _MAX_NAMESIZE);
	SetInt64(NPCDATA_PRICE, 0);
	SetInt64(NPCDATA_DEPOSIT, 0);
	SetInt(NPCDATA_DATA0, 0);
	SetInt(NPCDATA_DATA1, 0, true);
	CastleLandPointMgr()->DelLandNpc(GetID());
	::DLogSave("land_business", "Drop land by user. npc_id[%u] user_id[%u] got money[%I64u] old_price[%I64u] old_deposit[%I64u]",
				GetRecordID(), idUser, i64Income, i64OldPrice, i64OldDeposit);
	SendSelfToBlock();
}

__int64 CNpc::GetLandOwnerShare(__int64 nPrice)
{
	if(nPrice < 0)
		return 0;

	int	nRatio	= GetInt(NPCDATA_BUY_RATIO);
	if(nRatio == 0)
		return 0;

	__int64	i64Base	= nPrice * 10 / nRatio;
	return i64Base + (nPrice - i64Base) * 50 / 100;
}

DWORD CNpc::GetShowLookFace()
{
	int	nOwnerType	= GetInt(NPCDATA_OWNERTYPE);
	if(nOwnerType == OWNER_NONE)
	{
		if(GetType() == 47)
			return 98900;
		if(GetType() == 48)
			return 99900;
	}
	else if(nOwnerType == OWNER_USER)
	{
		if(GetInt(NPCDATA_DATA0) == 0)
		{
			if(GetType() == 47)
				return 98910;
			if(GetType() == 48)
				return 99910;
		}
		else if(GetType() == 47)
		{
			int	nLook	= __max(GetInt(NPCDATA_DATA1) - 1, 0) + 9800;
			if(nLook <= 9809)
				return nLook * 10;
		}
		else if(GetType() == 48)
		{
			int	nLook	= __max(GetInt(NPCDATA_DATA1) - 1, 0) + 9900;
			if(nLook <= 9909)
				return nLook * 10;
		}
	}

	return GetLookFace();
}

bool CNpc::IsShopNpcKind3()
{
	int	nType	= m_pData->GetInt(NPCDATA_TYPE);
	return (nType == _SHOPKEEPER_NPC || nType == 123) && m_pData->GetInt(NPCDATA_DATA1) == 3;
}

void CNpc::ClearUserStorage(OBJID idUser)
{
	CHECK(idUser);

	if(IsEudemonBrooderNpc() && m_pEudemonBrooder && m_pEudemonBrooder->IsOwner(idUser))
	{
		SAFE_RELEASE(m_pEudemonBrooder);
	}

	if(IsEudemonBrooderVipNpc() && m_pEudemonBrooderVip && m_pEudemonBrooderVip->IsOwner(idUser))
	{
		SAFE_RELEASE(m_pEudemonBrooderVip);
	}

	if(IsEudemonBatchBrooderNpc() && m_pEudemonBatchBrooder && m_pEudemonBatchBrooder->IsOwner(idUser))
	{
		SAFE_RELEASE(m_pEudemonBatchBrooder);
	}

	if(IsEudemonStorageNpc() && m_pEudemonStorage && m_pEudemonStorage->IsOwner(idUser))
	{
		SAFE_RELEASE(m_pEudemonStorage);
	}

	if(IsEudemonStorageVipNpc() && m_pEudemonStorageVip && m_pEudemonStorageVip->IsOwner(idUser))
	{
		SAFE_RELEASE(m_pEudemonStorageVip);
	}

	if(IsEudemonTrusteeshipNpc() && m_pEudemonTrusteeship && m_pEudemonTrusteeship->IsOwner(idUser))
	{
		SAFE_RELEASE(m_pEudemonTrusteeship);
	}
}

void CNpc::CheckAdNpcLease()
{
	if(GetType() != 127)
		return;

	DWORD	dwNow	= ::TimeGet(TIME_STAMP) % 100000000 / 100;
	DWORD	dwEnd	= GetInt(NPCDATA_DATA1);
	if(dwEnd == 0)
		return;

	int	nDay	= dwNow / 10000;
	if(nDay > 1 && dwEnd / 10000 == 1)
		dwEnd += nDay * 10000;

	if(dwNow >= dwEnd)
	{
		SetInt(NPCDATA_OWNERID, ID_NONE);
		SetInt(NPCDATA_OWNERTYPE, OWNER_NONE);
		SetInt64(NPCDATA_PRICE, 0);
		SetStr(NPCDATA_DATASTR, "", _MAX_NAMESIZE);
		SetStr(NPCDATA_OWNER_NAME, "", _MAX_NAMESIZE);
		SetInt(NPCDATA_DATA1, 0, true);
		SendSelfToBlock();
	}
}

DWORD CNpc::GetSecsToNextReset()
{
	DWORD	dwTime	= ::TimeGet(TIME_DAYTIME);
	DWORD	dwSecs	= (dwTime / 10000) * 3600 + (dwTime % 10000 / 100) * 60 + dwTime % 100;
	return (dwTime >= 70000 ? 111600 : 25200) - dwSecs;
}

void CNpc::DecAdNpcPrice()
{
	if(GetType() != 127)
		return;

	__int64	i64Price	= GetInt64(NPCDATA_PRICE);
	if(i64Price <= 0)
		return;

	DWORD	dwSecs	= GetSecsToNextReset();
	if(dwSecs == 0)
	{
		SetInt64(NPCDATA_PRICE, 0, true);
		return;
	}

	DWORD	dwDec	= i64Price * 900 / dwSecs;
	if(i64Price <= dwDec)
	{
		SetInt64(NPCDATA_PRICE, 0, true);
		return;
	}

	SetInt64(NPCDATA_PRICE, i64Price - dwDec, true);
	m_tPriceDecay.Startup(900000);
}

bool CNpc::PurchaseAdNpcBySyn(CUser* pUser, int nCost, LPCTSTR pszContent)
{
	CHECKF(pUser);
	if(GetType() != 127)
		return false;
	if(nCost <= 0)
		return false;

	OBJID	idSyn	= pUser->GetSynID();
	if(idSyn == ID_NONE)
		return false;
	CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
	if(!pSyn)
		return false;
	if((int)pUser->GetSynRank() < 920)
		return false;
	if(GetInt(NPCDATA_OWNERTYPE) == OWNER_SYN && GetInt(NPCDATA_OWNERID) == pSyn->GetID())
	{
		pUser->SendSysMsg("%s already belongs to your /rank9999. No need to buy it out again!", GetStr(NPCDATA_NAME));
		return false;
	}

	DWORD	dwMinutes	= GetSecsToNextReset() / 60;
	if(dwMinutes < 15)
	{
		pUser->SendSysMsg("A buyout is not possible at the moment. Please try again after the maintenance!");
		return false;
	}

	int		nLowest		= GetAdNpcLowestPurchasePrice();
	DWORD	dwSynEmoney	= pSyn->GetInt(SYNDATA_EMONEY);
	if(dwSynEmoney < (DWORD)nCost || nCost < nLowest)
	{
		pUser->SendSysMsg("Buyout failed: your /rank9999 fund cannot pay the buyout fee.");
		return false;
	}

	OBJID	idOldOwner	= GetInt(NPCDATA_OWNERID);
	pSyn->SetEmoney(dwSynEmoney - nCost, true);
	if(GetInt(NPCDATA_OWNERTYPE) != OWNER_NONE)
	{
		int		nOldPrice	= GetInt64(NPCDATA_PRICE);
		int		nIncome		= (nCost - (int)GetInt64(NPCDATA_PRICE)) * 0.5 + nOldPrice;
		if(nIncome > 0)
			AddAdSynIncome(idOldOwner, nIncome);
	}

	int		nOldPrice	= GetInt64(NPCDATA_PRICE);
	SetInt(NPCDATA_OWNERID, idSyn);
	SetInt(NPCDATA_OWNERTYPE, OWNER_SYN);
	SetStr(NPCDATA_OWNER_NAME, pSyn->GetStr(SYNDATA_NAME), _MAX_NAMESIZE);
	if(pszContent)
		SetStr(NPCDATA_DATASTR, pszContent, 200);
	SetInt64(NPCDATA_PRICE, nCost);

	DWORD	dwToday		= ::TimeGet(TIME_DAY);
	int		nYear		= dwToday / 10000;
	int		nMonth		= dwToday % 10000 / 100;
	int		nDay		= dwToday % 100;
	bool	bLeapYear	= (nYear % 4 == 0);
	int		setDayLeap[12]	= { 31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	int		setDay[12]		= { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	int*	pDay		= bLeapYear ? setDayLeap : setDay;
	int		nLastDay	= nDay;
	if(nLastDay >= pDay[nMonth-1])
		nLastDay	= 0;

	DWORD	dwTime		= ::TimeGet(TIME_STAMP) % 100000000 / 100 % 10000;
	if(dwTime >= 700)
		SetInt(NPCDATA_DATA1, nLastDay * 10000 + 10700, true);
	else
		SetInt(NPCDATA_DATA1, nDay * 10000 + 700, true);

	pUser->SendSysMsg("Your /rank9999 has bought out %s!", GetStr(NPCDATA_NAME));
	::DLogSave("ad_npc", "purchase adnpc by syn use emoney. time minute[%u] npcid[%u] oldsyn[%u] oldprice[%d] cursynid[%u] curprice[%d]",
				dwMinutes, GetID(), idOldOwner, nOldPrice, pSyn->GetID(), nCost);
	DecAdNpcPrice();
	SendSelfToBlock();

	CMsgNpcAdvert	msgSucc;
	IF_OK(msgSucc.Create(MSG_AD_HIRE_POS, this->GetID(), nCost))
		pUser->SendMsg(&msgSucc);
	return true;
}
bool CNpc::SendAdInfo(CUser* pUser, int nMsgType)
{
	if(!pUser)
		return false;

	char	szBuf[1024]	= "";
	sprintf(szBuf, "%u %u %u %s %s", GetSecsToNextReset() / 60, (DWORD)GetInt64(NPCDATA_PRICE), GetInt(NPCDATA_OWNERTYPE), GetStr(NPCDATA_NAME), GetStr(NPCDATA_OWNER_NAME));
	CMsgNpcAdvert	msg;
	IF_OK(msg.Create(nMsgType, this->GetID(), this->GetAdNpcLowestPurchasePrice(), szBuf))
		pUser->SendMsg(&msg);
	return true;
}
void CNpc::AddAdSynIncome(OBJID idSyn, int nIncome)
{
	if(idSyn == ID_NONE)
		return;
	CHECK(m_setIncome);

	for(int i = 0; i < m_setIncome->GetAmount(); i++)
	{
		CNpcIncomeData* pData = m_setIncome->GetObjByIndex(i);
		if(pData && pData->GetInt(NPCINCOMEDATA_OWNERID) == idSyn && pData->GetInt(NPCINCOMEDATA_OWNERTYPE) == OWNER_SYN)
		{
			pData->SetInt(NPCINCOMEDATA_INCOME_EMONEY, pData->GetInt(NPCINCOMEDATA_INCOME_EMONEY) + nIncome);
			pData->Update();
			return;
		}
	}
	if(nIncome <= 0)
		return;
	CNpcIncomeData* pData = CNpcIncomeData::CreateNew();
	IF_OK(m_pData && pData && pData->Create(Database(), ID_NONE))
	{
		pData->SetInt(NPCINCOMEDATA_NPCID, m_pData->GetID());
		pData->SetInt(NPCINCOMEDATA_OWNERID, idSyn);
		pData->SetInt(NPCINCOMEDATA_OWNERTYPE, OWNER_SYN);
		pData->SetInt(NPCINCOMEDATA_INCOME_EMONEY, nIncome);
		pData->InsertRecord();
		m_setIncome->AddObj(pData);
	}
}
bool CNpc::UpdateAdContent(CUser* pUser, LPCTSTR pszContent)
{
	if(!pUser || !pszContent)
		return false;
	OBJID	idSyn	= pUser->GetSynID();
	CSyndicate* pSyn = idSyn == ID_NONE ? NULL : SynManager()->QuerySyndicate(idSyn);
	if(!pSyn || (int)pUser->GetSynRank() < 920)
		return false;
	if(GetInt(NPCDATA_OWNERTYPE) != OWNER_SYN || GetInt(NPCDATA_OWNERID) != pSyn->GetID())
		return false;
	SetStr(NPCDATA_DATASTR, pszContent, 200, true);
	SendSelfToBlock();
	CMsgNpcAdvert	msgSucc;
	IF_OK(msgSucc.Create(MSG_AD_UPDATE_CONTENT, this->GetID(), 0))
		pUser->SendMsg(&msgSucc);
	return true;
}
int CNpc::GetAdNpcLowestPurchasePrice()
{
	if(GetType() != 127)
		return 0;
	if(GetInt(NPCDATA_OWNERTYPE) == OWNER_NONE)
		return GetInt(NPCDATA_INITIAL_PRICE) * (GetSecsToNextReset() / 60 / 15);
	return GetInt64(NPCDATA_PRICE) * GetInt(NPCDATA_BUY_RATIO) / 10;
}
int CNpc::GetAdSynIncome(OBJID idSyn)
{
	CHECKF(idSyn && m_setIncome);
	if(GetType() != 127)
		return 0;

	for(int i = 0; i < m_setIncome->GetAmount(); i++)
	{
		CNpcIncomeData* pData = m_setIncome->GetObjByIndex(i);
		if(pData && pData->GetInt(NPCINCOMEDATA_OWNERID) == idSyn && pData->GetInt(NPCINCOMEDATA_OWNERTYPE) == OWNER_SYN)
			return pData->GetInt(NPCINCOMEDATA_INCOME_EMONEY);
	}
	return 0;
}
int CNpc::FetchAdIncomeBySyn(CUser* pUser)
{
	if(!pUser || GetType() != 127)
		return 0;
	CSyndicate* pSyn = pUser->GetSyndicate();
	if(!pSyn)
		return 0;
	if(pUser->GetSynRank() != RANK_Leader)
		return 0;

	int	nIncome	= GetAdSynIncome(pSyn->GetID());
	if(nIncome <= 0)
		return 0;
	AddAdSynIncome(pSyn->GetID(), -nIncome);
	pSyn->AddEmoney(nIncome, true);
	::DLogSave("ad_npc_take", "Fetch income by syn. npc_id[%u] syn_id[%u] user_id[%u] income[%d]", GetID(), pSyn->GetID(), pUser->GetID(), nIncome);
	return nIncome;
}

void CNpc::DelSynAdvert(OBJID idSyn)
{
	if(idSyn == ID_NONE)
		return;
	if(GetType() != 127)
		return;
	if(GetInt(NPCDATA_OWNERID) != idSyn)
		return;

	SetInt(NPCDATA_OWNERID, ID_NONE);
	SetInt(NPCDATA_OWNERTYPE, OWNER_NONE);
	SetStr(NPCDATA_OWNER_NAME, "", _MAX_NAMESIZE);
	SetStr(NPCDATA_DATASTR, "", 200);
	SetInt64(NPCDATA_PRICE, 0, true);

	CHECK(m_setIncome);
	for(int i = 0; i < m_setIncome->GetAmount(); i++)
	{
		CNpcIncomeData* pData = m_setIncome->GetObjByIndex(i);
		if(pData && pData->GetInt(NPCINCOMEDATA_OWNERID) == idSyn && pData->GetInt(NPCINCOMEDATA_OWNERTYPE) == OWNER_SYN)
		{
			OBJID	idData	= pData->GetID();
			pData->DeleteRecord();
			m_setIncome->DelObj(idData);
			return;
		}
	}
}
