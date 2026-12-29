#include "Castle.h"
#include "CastleBuild.h"
#include "CastleMgr.h"
#include "MapGroup.h"
#include "User.h"
#include "UserManager.h"
#include "GameMap.h"
#include "MapManager.h"
#include "CastleBuildType.h"
#include "CastleLevReq.h"
#include "NetStringPacker.h"
#include "Network/MsgName.h"
#include "Network/MsgAction2.h"
char	szCastleTable[]	= "cq_castle";
#include "GameAction.h"
CCastle::CCastle()
{
	m_idCopyMap		= ID_NONE;	m_idCopyMapDoc	= ID_NONE;
	m_pData			= NULL;
	m_setItem		= CCastleItemSet::CreateNew(true);
	ASSERT(m_setItem);
	m_pBuild		= NULL;
}
#include "Network/MsgCastle.h"
#include "Network/MsgCastleItemPackage.h"
#include "Network/MsgCastleAttrib.h"
#include "Network/MsgUserAttrib.h"
CCastle::~CCastle()
{
	DEBUG_TRY
	if(IsCastleType(CASTLE_MAIN))
	{
		CUser* pUser = UserManager()->GetUser(GetOwnerID());
		if(pUser)
			pUser->m_ucMainCastleLev	= 0;
	}
	KickOut(true, true);
	EraseCopyMap();
	DEBUG_CATCH("~Castle EraseCopyMap")

	SAFE_RELEASE(m_pBuild);
	SAFE_RELEASE(m_setItem);
	if(m_pData)
	{
		m_pData->Update();
		m_pData->Release();
	}
}

bool CCastle::CreateByRes(IRecordset* pRes)
{
	ASSERT(!m_pData);

	m_pData	= CCastleData::CreateNew();
	CHECKF(m_pData);

	IF_NOT(m_pData->Create(pRes))
		return false;

	char	szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s WHERE castle_id=%u", "cq_building", GetID());
	IRecordset* pResBuild = Database()->CreateNewRecordset(szSQL);
	CAutoPtr<IRecordset>	pAutoResBuild(pResBuild);
	if(pResBuild)
	{
		m_pBuild	= new CCastleBuild;
		if(!m_pBuild || !m_pBuild->CreateByRes(pResBuild))
		{
			LOGERROR("Load buiding failed.castle_id[%u]", m_pData->GetID());
			SAFE_RELEASE(m_pData);
			return false;
		}
	}

	sprintf(szSQL, "SELECT * FROM %s WHERE map_id=%u LIMIT 200", "cq_castleitem", GetID());
	IRecordset* pResItem = Database()->CreateNewRecordset(szSQL);
	CAutoPtr<IRecordset>	pAutoResItem(pResItem);
	if(pResItem)
	{
		for(UINT i = 0; i < pResItem->RecordCount(); i++)
		{
			CCastleItem* pItem = new CCastleItem;
			IF_OK(pItem && pItem->CreateByRes(pResItem))
				m_setItem->AddObj(pItem);
			pResItem->MoveNext();
		}
	}

	if(!CreateCopyMap())
		return false;

	if(IsCastleType(CASTLE_MAIN))
	{
		CUser* pUser = UserManager()->GetUser(GetOwnerID());
		if(pUser)
		{
			pUser->m_ucMainCastleLev	= GetMainCastleLev();
			CMsgName	msg;
			IF_OK(msg.CreateHead(NAMEACT_MAIN_CASTLE_LEV, this->GetInt(CASTLEDATA_Level)))
				pUser->SendMsg(&msg);
		}
	}

	CASTLE_EFFECT	info = { 0, 0, 0 };
	CalcBuildEffect(&info);
	if(GetInt(CASTLEDATA_MAX_POPULATION) < info.nMaxPopulation)
		SetInt(CASTLEDATA_MAX_POPULATION, info.nMaxPopulation, true);
	if(GetInt(CASTLEDATA_MAX_FOOD) < info.nMaxFood)
		SetInt(CASTLEDATA_MAX_FOOD, info.nMaxFood, true);
	if(GetInt(CASTLEDATA_HAPPINESS) < info.nHappiness)
		SetInt(CASTLEDATA_HAPPINESS, info.nHappiness, true);

	return true;
}

bool CCastle::CreateByInfo(CASTLE_INFO* pInfo)
{
	CHECKF(pInfo);
	CHECKF(NULL==m_pData);

	m_pData	= CCastleData::CreateNew();
	CHECKF(m_pData);

	IF_NOT(m_pData->Create(Database(), ID_NONE))
	{
		SAFE_RELEASE(m_pData);
		return false;
	}

	m_pData->SetStr(CASTLEDATA_Name, pInfo->szName, _MAX_NAMESIZE);
	m_pData->SetInt(CASTLEDATA_MAPID, pInfo->idMap);
	m_pData->SetInt(CASTLEDATA_TYPE, pInfo->nType);
	m_pData->SetInt(CASTLEDATA_OWNERID, pInfo->idOwner);
	m_pData->SetInt(CASTLEDATA_PORTAL0_X, pInfo->nPortal0X);
	m_pData->SetInt(CASTLEDATA_PORTAL0_Y, pInfo->nPortal0Y);
	m_pData->SetInt(CASTLEDATA_Level, pInfo->nLevel);
	m_pData->SetInt(CASTLEDATA_LINK_MAP, pInfo->idLinkMap);
	m_pData->SetInt(CASTLEDATA_LINK_X, pInfo->nLinkX);
	m_pData->SetInt(CASTLEDATA_LINK_Y, pInfo->nLinkY);
	IF_NOT(m_pData->InsertRecord())
	{
		SAFE_RELEASE(m_pData);
		return false;
	}

	m_pBuild	= new CCastleBuild;
	CHECKF(m_pBuild);

	IF_NOT(m_pBuild->CreateByCastleId(this->GetID()))
	{
		SAFE_RELEASE(m_pBuild);
		return false;
	}

	int nLevel = this->GetInt(CASTLEDATA_Level);
	CCastleLevReqData* pLevReqData = CastleLevReqSet()->QueryLevReq(nLevel);
	IF_OK(pLevReqData)
		m_pBuild->InitBuilding(0, pLevReqData->GetInt(CASTLELEVREQDATA_BUILDING));
	else
		::DataLogSave("Creating a castle: %s has no configuration for level [%d]", "cq_castle_lev_req", nLevel);

	if(!CreateCopyMap())
		return false;

	DWORD dwFlags = 0;
	UpdateBuildEffect(&dwFlags);
	if(IsCastleType(CASTLE_MAIN))
	{
		CUser* pUser = UserManager()->GetUser(GetOwnerID());
		if(pUser)
			pUser->m_ucMainCastleLev	= GetMainCastleLev();
	}
	return true;
}

void CCastle::SendInfo(CUser* pUser, int nRelation)
{
	CHECK(pUser);

	CMsgCastle	msg;
	IF_OK(msg.Create(this, nRelation))
		pUser->SendMsg(&msg);
}

void CCastle::SendBuildInfo(CUser* pUser)
{
	CHECK(pUser && m_pBuild);
	m_pBuild->SendInfo(pUser);
}

void CCastle::SendItemList(CUser* pUser, int nPage)
{
	CHECK(m_setItem);

	int nAmount = m_setItem->GetAmount();
	if(nAmount <= 0)
		return;
	int nLastPage = (nAmount + 14) / 15;
	if(nPage >= nLastPage)
		return;

	int nFirst	= nPage * 15;
	int nLast	= nFirst + 14;
	if(nLast >= nAmount - 1)
		nLast = nAmount - 1;
	CMsgCastleItemPackage	msg;
	msg.Create(nPage, nLastPage - 1);
	CastleItemInfo_t	info;
	memset(&info, 0, sizeof(info));
	for(int i = nFirst; i <= nLast; i++)
	{
		CCastleItem* pItem = m_setItem->GetObjByIndex(i);
		if(pItem && pItem->GetInfo(&info))
			msg.Append(&info);
	}
	pUser->SendMsg(&msg);
}

void CCastle::SetInt(int idx, int nData, bool bUpdate)
{
	CHECK(idx);
	CHECK(m_pData);

	m_pData->SetInt((CASTLEDATA)idx, nData);
	if(bUpdate)
		m_pData->Update();
}

bool CCastle::SetStr(int idx, LPCTSTR pszStr, int nSize, bool bUpdate)
{
	CHECKF(pszStr);
	CHECKF(m_pData);

	m_pData->SetStr((CASTLEDATA)idx, pszStr, nSize);
	if(bUpdate)
		m_pData->Update();
	return true;
}

#include "Item.h"
#include "Npc.h"
#include "RoleManager.h"
#include "GameConfig.h"
CCastleItem* CCastle::PlaceItem(CUser* pUser, OBJID idItem, USHORT usPosX, USHORT usPosY, USHORT usDir)
{
	CHECKF(pUser);

	if(!IsInCastle(pUser))
		return NULL;
	if(!CheckOperate(pUser, OPERATE_PLACE))
	{
		pUser->SendSysMsg("You cannot place objects in another player's castle.");
		return NULL;
	}
	if(GetItemAmount() >= GetMaxItemAmount())
	{
		pUser->SendSysMsg("The castle cannot hold more objects.");
		return NULL;
	}

	CItem* pItem = pUser->GetItem(idItem);
	CHECKF(pItem);
	if((DWORD)pItem->GetInt(ITEMDATA_TYPE) % 10000000 / 100000 != 2)
		return NULL;

	USHORT usBuildType = (USHORT)(pItem->GetInt(ITEMDATA_TYPE) % 100000 / 10 * 10 + usDir % 10);
	if(usBuildType / 10000 == 2)
	{
		CCastleLevReqData* pLevReq = CastleLevReqSet()->QueryLevReq(this->GetInt(CASTLEDATA_Level));
		if(!pLevReq)
		{
			::DataLogSave("Upgrading a castle: %s has no configuration for level [%d]", "cq_castle_lev_req", this->GetInt(CASTLEDATA_Level));
			return NULL;
		}
		if(this->GetInt(CASTLEDATA_BUILD_OPER_TIMES) >= pLevReq->GetInt(CASTLELEVREQDATA_BUILD_OPER_LIMIT))
			return NULL;
	}
	IF_NOT(pUser->SpendItem(pItem))
		return NULL;

	CCastleItem* pCastleItem = new CCastleItem;
	CHECKF(pCastleItem);

	CastleItemInfo_t	info;
	info.idMap			= this->GetID();
	info.usBuildType	= usBuildType;
	info.usPosX			= usPosX;
	info.usPosY			= usPosY;
	info.usJoinDate		= (USHORT)(::TimeGet(TIME_DAY, 0) % 10000);
	info.ucLife			= 0xFF;
	IF_NOT(pCastleItem->CreateByInfo(&info))
	{
		SAFE_RELEASE(pCastleItem);
		return NULL;
	}
	IF_NOT(m_setItem->AddObj(pCastleItem))
	{
		SAFE_RELEASE(pCastleItem);
		return NULL;
	}
	pCastleItem->SendInfo(pUser, OPERATE_PLACE);
	if(pCastleItem->GetBuildKind() == 2)
	{
		int nTimes = this->GetInt(CASTLEDATA_BUILD_OPER_TIMES) + 1;
		OBJID idType = pCastleItem->GetInt(CASTLEITEMDATA_BUILDTYPE);
		CBuildTypeData* pType = CastleBuildTypeSet()->QueryBuildType(idType);
		if(!pType)
		{
			::DataLogSave("%s has no configuration for type [%u]", "cq_buildingtype", idType);
			return pCastleItem;
		}
		CMsgCastleAttrib	msg;
		msg.Create(this->GetID());
		msg.Append(5, nTimes);
		int nEffect	= pType->GetInt(BUILDTYPEDATA_EFFECT);
		int nType	= pType->GetInt(BUILDTYPEDATA_TYPE);
		if(nEffect > 0)
		{
			if(nType & 2)
			{
				int nData = this->GetInt(CASTLEDATA_HAPPINESS) + nEffect;
				SetInt(CASTLEDATA_HAPPINESS, nData, false);
				msg.Append(1, nData);
			}
			else if(nType & 4)
			{
				int nData = this->GetInt(CASTLEDATA_MAX_POPULATION) + nEffect;
				SetInt(CASTLEDATA_MAX_POPULATION, nData, false);
				msg.Append(4, nData);
			}
			else if(nType & 8)
			{
				int nData = this->GetInt(CASTLEDATA_MAX_FOOD) + nEffect;
				SetInt(CASTLEDATA_MAX_FOOD, nData, false);
				msg.Append(3, nData);
			}
		}
		SetInt(CASTLEDATA_BUILD_OPER_TIMES, nTimes, true);
		pUser->SendMsg(&msg);
	}
	return pCastleItem;
}

bool CCastle::RemoveItem(CUser* pUser, OBJID idItem)
{
	CHECKF(pUser);

	if(!IsInCastle(pUser))
		return false;
	if(!CheckOperate(pUser, OPERATE_REMOVE))
	{
		pUser->SendSysMsg("You cannot remove objects from another player's castle.");
		return false;
	}
	CCastleItem* pCastleItem = m_setItem->PopObj(idItem);
	if(!pCastleItem)
		return false;

	pCastleItem->SendInfo(pUser, OPERATE_REMOVE);
	pCastleItem->DeleteRecord();
	SAFE_RELEASE(pCastleItem);
	return true;
}

bool CCastle::MoveItem(CUser* pUser, OBJID idItem, USHORT usPosX, USHORT usPosY, USHORT usDir)
{
	CHECKF(pUser);

	if(!IsInCastle(pUser))
		return false;
	if(!CheckOperate(pUser, OPERATE_MOVE))
	{
		pUser->SendSysMsg("You cannot move objects in another player's castle!");
		return false;
	}
	CCastleItem* pCastleItem = m_setItem->GetObj(idItem);
	if(!pCastleItem)
		return false;

	if(usPosX == pCastleItem->GetInt(CASTLEITEMDATA_POSX) && usPosY == pCastleItem->GetInt(CASTLEITEMDATA_POSY)
		&& usDir == pCastleItem->GetInt(CASTLEITEMDATA_BUILDTYPE) % 10)
		return false;

	int nBuildType = pCastleItem->GetInt(CASTLEITEMDATA_BUILDTYPE);
	pCastleItem->SetInt(CASTLEITEMDATA_POSX, usPosX, false);
	pCastleItem->SetInt(CASTLEITEMDATA_POSY, usPosY, false);
	pCastleItem->SetInt(CASTLEITEMDATA_BUILDTYPE, (USHORT)((USHORT)nBuildType / 10 * 10 + usDir % 10), true);
	pCastleItem->SendInfo(pUser, OPERATE_MOVE);
	return true;
}

bool CCastle::TurnItem(CUser* pUser, OBJID idItem, USHORT usDir)
{
	CHECKF(pUser);

	if(!IsInCastle(pUser))
		return false;
	if(!CheckOperate(pUser, OPERATE_TURN))
	{
		pUser->SendSysMsg("You cannot move objects in another player's castle!");
		return false;
	}
	CCastleItem* pCastleItem = m_setItem->GetObj(idItem);
	if(!pCastleItem)
		return false;

	if(usDir == pCastleItem->GetInt(CASTLEITEMDATA_BUILDTYPE) % 10)
		return false;

	pCastleItem->SetInt(CASTLEITEMDATA_BUILDTYPE, (USHORT)((USHORT)pCastleItem->GetInt(CASTLEITEMDATA_BUILDTYPE) / 10 * 10 + usDir % 10), true);
	pCastleItem->SendInfo(pUser, OPERATE_TURN);
	return true;
}

bool CCastle::CheckOperate(CUser* pOperator, USHORT usOperType)
{
	CHECKF(pOperator);
	CHECKF(usOperType>OPERATE_Begin && usOperType<OPERATE_End);
	CHECKF(m_pData);

	if(pOperator->GetID() == (OBJID)m_pData->GetInt(CASTLEDATA_OWNERID))
		return true;
	CUser* pMate = UserManager()->GetUser(pOperator->GetMate());
	if(pMate && pMate->GetID() == this->GetOwnerID())
		return usOperType != OPERATE_REMOVE;
	return false;
}

bool CCastle::IsInCastle(CUser* pUser)
{
	CHECKF(pUser);
	CHECKF(m_pData);

	OBJID idMap = pUser->GetMapID();
	return idMap != ID_NONE && idMap == m_idCopyMap;
}

int CCastle::GetItemAmount()
{
	CHECKF(m_setItem);
	return m_setItem->GetAmount();
}

int CCastle::GetMaxItemAmount()
{
	int nAmount = 50;
	switch(this->GetInt(CASTLEDATA_Level))
	{
	case 1:		nAmount = 50;	break;
	case 2:		nAmount = 80;	break;
	case 3:		nAmount = 100;	break;
	case 4:		nAmount = 120;	break;
	case 5:		nAmount = 150;	break;
	case 6:		nAmount = 180;	break;
	case 7:	case 8:	case 9:	case 10:	nAmount = 200;	break;
	}
	return nAmount;
}

bool CCastle::UplevCastle(CUser* pUser)
{
	CHECKF(pUser);
	CHECKF(m_pData);
	CHECKF(m_pBuild);

	int nNewLev = m_pData->GetInt(CASTLEDATA_Level) + 1;
	if(nNewLev > ConfigSet()->GetType2005())
		return false;
	CCastleLevReqData* pLevReq = CastleLevReqSet()->QueryLevReq(nNewLev);
	if(!pLevReq)
	{
		::DataLogSave("Upgrading a castle: %s has no configuration for level [%d]", "cq_castle_lev_req", nNewLev);
		return false;
	}
	int nCostEmoney	= pLevReq->GetInt(CASTLELEVREQDATA_EMONEY);
	int nCostMoney	= pLevReq->GetInt(CASTLELEVREQDATA_MONEY);
	int nCostWood	= pLevReq->GetInt(CASTLELEVREQDATA_WOOD);
	if(pUser->GetMoney() < (DWORD)nCostMoney)
		return false;
	if(pUser->GetWood() < (DWORD)nCostWood)
		return false;
	if(this->GetInt(CASTLEDATA_POPULATION) < pLevReq->GetInt(CASTLELEVREQDATA_POPULATION))
		return false;

	std::vector<OBJID>	setBuildType;
	m_pBuild->GetBuildTypes(&setBuildType);
	int nBuildAmount = setBuildType.size();
	for(int i = 0; i < setBuildType.size(); i++)
	{
		CBuildTypeData* pType = CastleBuildTypeSet()->QueryBuildType(setBuildType[i]);
		if(pType && nNewLev > pType->GetInt(BUILDTYPEDATA_CASTLE_SUPPORT) % 10 + 1)
			return false;
	}

	if(nCostEmoney > 0)
	{
		CUser::PAY_INFO	payInfo;
		memset(&payInfo, 0, sizeof(payInfo));
		if(!pUser->CanPay(&payInfo, nCostEmoney))
			return false;
		payInfo.idUser	= pUser->GetID();
		payInfo.idData	= this->GetID();
		payInfo.nCost	= nCostEmoney;
		payInfo.nPart15	= 32;
		payInfo.nPart16	= 25;
		if(!pUser->Pay(&payInfo))
			return false;
	}
	IF_NOT(pUser->SpendMoney(nCostMoney, SYNCHRO_FALSE))
		return false;
	IF_NOT(pUser->SpendWood(nCostWood,SYNCHRO_FALSE))
		return false;

	CMsgUserAttrib	msg;
	IF_OK(msg.Create(pUser->GetID(), _USERATTRIB_EMONEY, pUser->GetEmoney()))
	{
		msg.Append(_USERATTRIB_MONEY, pUser->GetMoney());
		if(msg.Append(_USERATTRIB_WOOD, pUser->GetWood()))
			pUser->SendMsg(&msg);
	}

	CMsgName	msgName;
	IF_OK(msgName.Create(NAMEACT_CASTLE_UPLEV_SUCC, pUser->GetName(), this->GetID()))
		pUser->BroadcastMapMsg(&msgName, true);

	KickOut(true, false);
	EraseCopyMap();

	OBJID idMap = pLevReq->GetInt(CASTLELEVREQDATA_MAP_ID);
	CGameMap* pMap = MapManager()->QueryMap(idMap, true);
	CHECKF(pMap);

	POINT pos = pMap->GetPortal();
	SetInt(CASTLEDATA_PORTAL0_X, pos.x, false);
	SetInt(CASTLEDATA_PORTAL0_Y, pos.y, false);
	SetInt(CASTLEDATA_LINK_MAP, pMap->GetLinkMap(), false);
	SetInt(CASTLEDATA_LINK_X, pMap->GetLinkX(), false);
	SetInt(CASTLEDATA_LINK_Y, pMap->GetLinkY(), false);
	SetInt(CASTLEDATA_Level, nNewLev, false);
	SetInt(CASTLEDATA_MAPID, idMap, true);
	CreateCopyMap();

	int nNewBuildAmount = pLevReq->GetInt(CASTLELEVREQDATA_BUILDING);
	if(nNewBuildAmount > nBuildAmount)
		m_pBuild->InitBuilding(nBuildAmount, nNewBuildAmount);

	DWORD dwFlags = 0;
	if(UpdateBuildEffect(&dwFlags))
		SendAttrib(pUser, dwFlags);
	CastleMgr()->SetPart3(this->GetID(), this->GetOwnerID());
	SetCastleNpcLev(nNewLev);
	if(IsCastleType(CASTLE_MAIN))
		pUser->m_ucMainCastleLev	= GetMainCastleLev();
	return true;
}

void CCastle::SetCastleNpcLev(int nLev)
{
	for(CRoleSet::Iterator pRole = RoleManager()->QuerySet()->NewEnum(); pRole.Next(); )
	{
		CNpc* pNpc = NULL;
		if(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)) && pNpc->IsDynaNpc()
			&& pNpc->GetInt(NPCDATA_DATA0) == this->GetInt(CASTLEDATA_ID_)
			&& (pNpc->GetType() == 47 || pNpc->GetType() == 48))
			pNpc->SetInt(NPCDATA_DATA1, nLev, true);
	}
}

int CCastle::GetUserAmount(bool bIncludeOwner)
{
	CHECKF(m_pData);

	CGameMap* pMap = MapManager()->QueryMap(m_idCopyMap, false);
	CHECKF(pMap);

	int nAmount = pMap->GetUserAmount(false);
	if(nAmount > 0 && !bIncludeOwner)
	{
		CUser* pOwner = UserManager()->GetUser(GetOwnerID());
		if(pOwner && pOwner->GetMapID() == m_idCopyMap)
			nAmount--;
	}
	return nAmount;
}

void CCastle::KickOut(bool bOwner, bool bNotify)
{
	CHECK(m_pData);

	CGameMap* pMap = MapManager()->QueryMap(m_idCopyMap, false);
	CHECK(pMap);

	std::vector<CUser*>	setUser;
	for(CGameMap::USER_SET::iterator iter = pMap->m_setUser.begin(); iter != pMap->m_setUser.end(); iter++)
	{
		CUser* pUser = UserManager()->GetUser(iter->second);
		if(pUser && pUser->GetID() != GetOwnerID())
			setUser.push_back(pUser);
	}

	CUser* pOwner = UserManager()->GetUser(GetOwnerID());
	OBJID idMate = ID_NONE;
	if(pOwner)
	{
		CUser* pMate = pOwner->QueryMateUser();
		if(pMate)
			idMate = pMate->GetID();
	}
	OBJID	idLinkMap	= GetInt(CASTLEDATA_LINK_MAP);
	int		nPosX		= GetInt(CASTLEDATA_LINK_X);
	int		nPosY		= GetInt(CASTLEDATA_LINK_Y);
	for(int i = 0; i < setUser.size(); i++)
	{
		CUser* pUser = setUser[i];
		if(!pUser)
			continue;

		if(bNotify)
		{
			if(pUser->GetID() == idMate)
				pUser->SendSysMsg("Your spouse has logged off; you can no longer stay in the castle.");
			else
				pUser->SendSysMsg("The owner of %s, %s, has left the game. The castle butler politely saw you out. Please come again!", GetStr(CASTLEDATA_Name), pOwner ? pOwner->GetName() : "");
		}
		IF_NOT(pUser->FlyMap(idLinkMap, nPosX, nPosY) != FLYMAP_ERROR)
			LOGWARNING("Moving a player out of the castle map failed.");
	}

	if(bOwner && pOwner && pOwner->GetMapID() == m_idCopyMap)
	{
		IF_NOT(pOwner->FlyMap(idLinkMap, nPosX, nPosY) != FLYMAP_ERROR)
			LOGWARNING("Moving the castle's owner out of the castle map failed.");
	}
}

void CCastle::CalcBuildEffect(CASTLE_EFFECT* pInfo)
{
	CHECK(m_pBuild);
	CHECK(pInfo);

	std::vector<OBJID>	setBuildType;
	m_pBuild->GetBuildTypes(&setBuildType);
	pInfo->nMaxFood			= 0;
	pInfo->nHappiness		= 0;
	pInfo->nMaxPopulation	= 0;
	for(int i = 0; i < setBuildType.size(); i++)
	{
		CBuildTypeData* pType = CastleBuildTypeSet()->QueryBuildType(setBuildType[i]);
		if(!pType)
			continue;
		DWORD	dwType	= pType->GetInt(BUILDTYPEDATA_TYPE);
		int		nEffect	= pType->GetInt(BUILDTYPEDATA_EFFECT);
		if(dwType & 2)
			pInfo->nHappiness		+= nEffect;
		else if(dwType & 4)
			pInfo->nMaxPopulation	+= nEffect;
		else if(dwType & 8)
			pInfo->nMaxFood			+= nEffect;
	}

	int nAmount = m_setItem->GetAmount();
	for(int i = 0; i < nAmount; i++)
	{
		CCastleItem* pItem = m_setItem->GetObjByIndex(i);
		if(pItem && pItem->GetBuildKind() == 2)
		{
			OBJID idType = pItem->GetInt(CASTLEITEMDATA_BUILDTYPE);
			CBuildTypeData* pType = CastleBuildTypeSet()->QueryBuildType(idType);
			if(!pType)
			{
				::DataLogSave("%s has no configuration for type [%u]", "cq_buildingtype", idType);
			}
			else
			{
				DWORD	dwType	= pType->GetInt(BUILDTYPEDATA_TYPE);
				int		nEffect	= pType->GetInt(BUILDTYPEDATA_EFFECT);
				if(dwType & 2)
					pInfo->nHappiness		+= nEffect;
				else if(dwType & 4)
					pInfo->nMaxPopulation	+= nEffect;
				else if(dwType & 8)
					pInfo->nMaxFood			+= nEffect;
			}
		}
	}
}

bool CCastle::UpdateBuildEffect(DWORD* pdwFlags)
{
	CASTLE_EFFECT	info = { 0, 0, 0 };
	CalcBuildEffect(&info);
	if(GetInt(CASTLEDATA_HAPPINESS) != info.nHappiness)
	{
		*pdwFlags	|= 1;
		SetInt(CASTLEDATA_HAPPINESS, info.nHappiness, false);
	}
	if(GetInt(CASTLEDATA_MAX_FOOD) != info.nMaxFood)
	{
		*pdwFlags	|= 2;
		SetInt(CASTLEDATA_MAX_FOOD, info.nMaxFood, false);
	}
	if(GetInt(CASTLEDATA_MAX_POPULATION) != info.nMaxPopulation)
	{
		*pdwFlags	|= 4;
		SetInt(CASTLEDATA_MAX_POPULATION, info.nMaxPopulation, false);
	}
	return *pdwFlags != 0;
}

void CCastle::SendAttrib(CUser* pUser, DWORD dwFlags)
{
	CHECK(pUser);

	if(!dwFlags)
		return;
	CMsgCastleAttrib	msg;
	msg.Create(this->GetID());
	if(dwFlags | 0x01)
		msg.Append(1, this->GetInt(CASTLEDATA_HAPPINESS));
	if(dwFlags | 0x02)
		msg.Append(3, this->GetInt(CASTLEDATA_MAX_FOOD));
	if(dwFlags | 0x04)
		msg.Append(4, this->GetInt(CASTLEDATA_MAX_POPULATION));
	pUser->SendMsg(&msg);
}

bool CCastle::CreateCopyMap()
{
	OBJID idOwner = GetInt(CASTLEDATA_OWNERID);
	CGameMap* pMap = MapManager()->QueryCopyMap(((__int64)1 << 32) | idOwner);
	if(pMap && pMap->IsCopyMap() && pMap->GetDocID() == m_idCopyMapDoc
			&& (pMap->m_nEraseState == CGameMap::ERASE_MAP_NONE || pMap->StopEraseMap()))
	{
		SetCopyMap(pMap);
		return true;
	}

	pMap = MapManager()->QueryMap(GetInt(CASTLEDATA_MAPID), true);
	CHECKF(pMap);

	NewMapInfo	info;
	memset(&info, 0, sizeof(NewMapInfo));
	info.nMapDoc		= pMap->GetDocID();
	info.nType			= pMap->GetType();
	info.idOwner		= idOwner;
	info.idLikeMap		= GetInt(CASTLEDATA_LINK_MAP);
	info.nLinkX			= GetInt(CASTLEDATA_LINK_X);
	info.nLinkY			= GetInt(CASTLEDATA_LINK_Y);
	info.nPortalX		= GetInt(CASTLEDATA_PORTAL0_X);
	info.nPortalY		= GetInt(CASTLEDATA_PORTAL0_Y);
	info.dwCopyKeyHigh	= 1;
	info.dwCopyKeyLow	= idOwner;
	CGameMap* pCopyMap = MapManager()->CreateCopyMap(&info);
	CHECKF(pCopyMap);
	SetCopyMap(pCopyMap);
	return true;
}

void CCastle::EraseCopyMap()
{
	CGameMap* pMap = MapManager()->QueryMap(m_idCopyMap, true);
	if(pMap)
		pMap->StartEraseMap();
	ClearCopyMap();
}

void CCastle::SetCopyMap(CGameMap* pMap)
{
	CHECK(pMap);

	m_idCopyMap		= pMap->GetID();
	m_idCopyMapDoc	= pMap->GetDocID();
}

void CCastle::ClearCopyMap()
{
	m_idCopyMap		= ID_NONE;
	m_idCopyMapDoc	= ID_NONE;
}

bool CCastle::Enter(CUser* pUser)
{
	CHECKF(pUser);

	OBJID	idMap	= m_idCopyMap;
	int		nPosX	= GetInt(CASTLEDATA_PORTAL0_X);
	int		nPosY	= GetInt(CASTLEDATA_PORTAL0_Y);
	if(!MapManager()->QueryMap(idMap, true))
	{
		if(!CreateCopyMap())
			return false;
	}
	if(pUser->FlyMap(idMap, nPosX, nPosY) == FLYMAP_ERROR)
		return false;

	int		nRelation	= 2;
	OBJID	idCastle	= this->GetID();
	if(CastleMgr()->QueryCastle(pUser->GetID(), idCastle))
		nRelation	= 0;
	else if(CastleMgr()->QueryCastle(pUser->GetMateID(), idCastle))
		nRelation	= 1;
	SendInfo(pUser, nRelation);

	if(CastleMgr()->IsInPart3(idCastle))
	{
		CMsgAction2 msg;
		IF_OK(msg.CreateHead2(action2_CastleUplevToday, this->GetOwnerID(), idCastle))
			pUser->SendMsg(&msg);
	}
	return true;
}

void CCastle::BuildingAction(CUser* pUser, int nType, OBJID idTarget)
{
	CHECK(pUser);
	CHECK(m_pBuild);
	CHECK(nType == 0 || nType == 1);

	if(this->GetOwnerID() != pUser->GetID())
		return;

	CBuildTypeData* pType = NULL;
	if(nType == 0)
	{
		if(!m_pBuild->HasBuild(idTarget))
			return;
		pType = CastleBuildTypeSet()->QueryBuildType(idTarget);
	}
	else if(nType == 1)
	{
		CCastleItem* pItem = m_setItem->GetObj(idTarget);
		if(!pItem)
			return;
		pType = CastleBuildTypeSet()->QueryBuildType(pItem->GetInt(CASTLEITEMDATA_BUILDTYPE));
	}
	else
		return;
	if(!pType)
		return;

	OBJID idTask = pType->GetInt(BUILDTYPEDATA_TASK_ID);
	if(idTask == ID_NONE)
		return;
	pUser->ClearTaskID();
	pUser->SetTaskNpcID(ID_NONE);
	CTaskData* pTask = TaskSet()->GetObj(idTask);
	if(!pTask)
		return;
	if(!pUser->TestTask(pTask))
		return;
	GameAction()->ProcessAction(pTask->GetInt(TASKDATA_IDNEXT), pUser);
}

int CCastle::GetMainCastleLev()
{
	CHECKF(IsCastleType(CASTLE_MAIN));

	return GetInt(CASTLEDATA_Level);
}
