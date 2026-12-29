#include "AllMsg.h"
#include "MapGroup.h"
#include "MsgEudPackage.h"
#include "MsgAction.h"
#include "Msg2050.h"
#include "User.h"
#include "UserManager.h"
#include "RoleManager.h"
#include "GameMap.h"
#include "Npc.h"
#include "NpcStorage.h"
#include "EudPackage.h"
#include "BroodPackage.h"
#include "Item.h"
#include "ItemType.h"
#include "Eudemon.h"
#include "UserEudPackage.h"
#include "BegTradeMgr.h"
#include "OnlineEudemonMgr.h"
#include "EudemonInfo.h"
#include "EudemonSyn.h"
#include "EudAuxRbnRqrData.h"
#include "EudExchgData.h"
#include "GameLogicFunc.h"
#include "MsgItemInfo.h"
CMsgEudPackage::CMsgEudPackage()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgEudPackage::~CMsgEudPackage()	{}
#include "EudStorageSet.h"
#include "Magic.h"
BOOL CMsgEudPackage::Create(int nAction, OBJID id, OBJID idItem, UCHAR ucType)
{
	CHECKF(id != ID_NONE && idItem != ID_NONE);
	this->Init();
	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_EUDPACKAGE;

	m_pInfo->id			= id;
	m_pInfo->ucAction	= nAction;
	m_pInfo->ucType		= ucType;
	m_pInfo->idItem		= idItem;
	return true;
}
BOOL CMsgEudPackage::Create(int nAction, OBJID id, OBJID idItem, UCHAR ucType, DWORD dwSize, OBJID idPlayer )
{
	CHECKF(id != ID_NONE && idItem != ID_NONE);
	this->Init();
	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_EUDPACKAGE;

	m_pInfo->id			= id;
	m_pInfo->ucAction	= nAction;
	m_pInfo->ucType		= ucType;
	m_pInfo->idItem		= idItem;
	m_pInfo->dwData		= dwSize;
	return true;
}
#include "UserHatchBatchPackage.h"
BOOL CMsgEudPackage::Create(int nAction, OBJID id, const EUDPACKAGE_RECORD* pInfo, int nSize, UCHAR ucType, DWORD dwSize , OBJID idPlayer )
{
	CHECKF(nSize >= 0 && nSize <= PACKAGE_LIMIT);

	this->Init();

	m_unMsgType	=_MSG_EUDPACKAGE;
	m_unMsgSize	=sizeof(MSG_Info) - sizeof(EUDPACKAGE_RECORD) + nSize*sizeof(EUDPACKAGE_RECORD);
	CHECKF(m_unMsgSize < _MAX_MSGSIZE);

	m_pInfo->id			= id;	m_pInfo->ucAction	= nAction;	m_pInfo->ucType		= ucType;
	m_pInfo->usSize	= nSize;
	m_pInfo->dwData		= dwSize;
	if(nSize > 0 && pInfo)
		memcpy(m_pInfo->setInfo, pInfo, nSize*sizeof(EUDPACKAGE_RECORD));
	return true;
}
bool CMsgEudPackage::CreateHead(int nAction, OBJID id, UCHAR ucType)
{
	this->Init();
	m_unMsgSize	=sizeof(MSG_Info) - sizeof(EUDPACKAGE_RECORD);
	m_unMsgType	=_MSG_EUDPACKAGE;
	m_pInfo->id			= id;	m_pInfo->ucAction	= nAction;	m_pInfo->ucType		= ucType;
	m_pInfo->usSize	= 0;	m_pInfo->dwData	= 0;
	return true;
}
BOOL CMsgEudPackage::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;
	if(_MSG_EUDPACKAGE != this->GetType())
		return false;
	return true;
}
bool CMsgEudPackage::Append(const EUDPACKAGE_RECORD* pEudInfo)
{
	CHECKF(pEudInfo);
	CHECKF(m_pInfo->usSize < PACKAGE_LIMIT && (m_unMsgSize + sizeof(EUDPACKAGE_RECORD)) <= _MAX_MSGSIZE);
	memcpy(&m_pInfo->setInfo[m_pInfo->usSize], pEudInfo, sizeof(EUDPACKAGE_RECORD));	m_pInfo->usSize++;	m_unMsgSize	+= sizeof(EUDPACKAGE_RECORD);
	return true;
}
void CMsgEudPackage::Process(void* pInfo)
{
	DEBUG_TRY
	CUser* pUser = UserManager()->GetUser(this);
	CHECK(pUser);

	switch(m_pInfo->ucType)
	{
	case MSGPACKAGE_TYPE_EUDEMON_REBORNTIMES_INC:
		if(m_pInfo->ucAction == MSGPACKAGE_QUERYLIST)	{ CEudStorageSet* pStorageSet = pUser->QueryEudStorageSet();	if(pStorageSet)	pStorageSet->SendRebornList(); }
		break;
	case MSGPACKAGE_TYPE_EUDEMON_BROODER_VIP:
		switch(m_pInfo->ucAction)
		{
		case MSGPACKAGE_QUERYLIST:
			{
				OBJID	idNpc	= m_pInfo->id;
				CNpc*	pNpc	= NULL;
				if(pUser->GetVipLevel() > 0)
				{
					IRole* pRole = RoleManager()->QueryRole(idNpc);
					if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
						return;
				}
				else if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return;
				if(!pNpc || !pNpc->IsEudemonBrooderVipNpc())
					return;
				CEudPackage* pPackage = pNpc->QueryEudemonBrooderVip()->QueryPackage(pUser->GetID());
				if(!pPackage)
					return;
				pPackage->SendInfo(pUser);
			}
			break;
		case MSGPACKAGE_CHECKIN:
			{
				OBJID	idItem	= m_pInfo->idItem;
				CItem* pItem = pUser->GetItem(idItem);
				if(!pItem || !pItem->IsStorageEnable() || !pItem->IsEudemonEgg())
				{
					pUser->SendSysMsg("This item cannot be stored!");
					return;
				}
				pUser->CallBackEudemon(pItem->GetID(), 1);
				OBJID	idNpc	= m_pInfo->id;
				CNpc*	pNpc	= NULL;
				if(pUser->GetVipLevel() <= 0)
					return;
				IRole* pRole = RoleManager()->QueryRole(idNpc);
				if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
					return;
				if(!pNpc || !pNpc->IsEudemonBrooderVipNpc())
					return;
				if(pNpc->QueryEudemonBrooderVip()->IsPackageFull(pUser->GetID()))
					return;
				CEudPackage* pPackage = pNpc->QueryEudemonBrooderVip()->QueryPackage(pUser->GetID());
				if(!pPackage)
					return;
				pItem->SetInt(ITEMDATA_AVAILABLETIME, ::TimeGet(TIME_SECOND), true);
				DEBUG_TRY
				pUser->PopItem(idItem, true, false);
				pPackage->CheckIn(pUser, pItem, true);
				DEBUG_CATCH("BROODER_VIP MSGPACKAGE_CHECKIN")
			}
			break;
		case MSGPACKAGE_CHECKOUT:
			{
				OBJID	idNpc	= m_pInfo->id;
				OBJID	idItem	= m_pInfo->idItem;
				CNpc*	pNpc	= NULL;
				if(pUser->GetVipLevel() > 0)
				{
					IRole* pRole = RoleManager()->QueryRole(idNpc);
					if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
						return;
				}
				else if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return;
				if(!pNpc || !pNpc->IsEudemonBrooderVipNpc())
					return;
				CEudPackage* pPackage = pNpc->QueryEudemonBrooderVip()->QueryPackage(pUser->GetID());
				if(!pPackage)
					return;
				CItem* pItem = pPackage->GetItemByID(idItem);
				if(!pItem)
					return;
				if(pUser->IsItemFull(pItem->GetInt(ITEMDATA_TYPE), 0))
					return;
				DEBUG_TRY
				pItem = pPackage->CheckOut(pUser, idItem, false);
				if(!pItem)
					return;
				pItem->SetInt(ITEMDATA_AVAILABLETIME, 0, true);
				pUser->AddItem(pItem, true, true, 3);
				CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByItemID(idItem);
				if(pEudemon)
				{
					pEudemon->AddBroodTimes();
					BegTradeMgr()->OfferEudemon(pUser, pItem, true, false, false);
				}
				if(pItem->IsNonsuchItem())
					::MyLogSave("gmlog/Eudemon", "%s(%u) checkout item:[id=%u, type=%u], dur=%d, max_dur=%d", pUser->GetName(), pUser->GetID(), pItem->GetID(), pItem->GetInt(ITEMDATA_TYPE), pItem->GetInt(ITEMDATA_AMOUNT), pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
				DEBUG_CATCH("BROODER_VIP MSG_Eud_PACKAGE_CHECKOUT")
			}
			break;
		default:
			ASSERT(!"action");
			break;
		}
		break;
	case MSGPACKAGE_TYPE_EUDEMON_BROODER:
		switch(m_pInfo->ucAction)
		{
		case MSGPACKAGE_QUERYLIST:
			{
				OBJID	idNpc	= m_pInfo->id;
				CNpc*	pNpc	= NULL;
				if(pUser->GetVipLevel() >= 5)
				{
					IRole* pRole = RoleManager()->QueryRole(idNpc);
					if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
						return;
				}
				else if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return;
				if(!pNpc || !pNpc->IsEudemonBrooderNpc())
					return;
				CEudPackage* pPackage = pNpc->QueryEudemonBrooder()->QueryPackage(pUser->GetID());
				if(!pPackage)
					return;
				pPackage->SendInfo(pUser);
			}
			break;
		case MSGPACKAGE_CHECKIN:
			{
				OBJID	idItem	= m_pInfo->idItem;
				CItem* pItem = pUser->GetItem(idItem);
				if(!pItem || !pItem->IsStorageEnable() || !pItem->IsEudemonEgg())
				{
					pUser->SendSysMsg("This item cannot be stored!");
					return;
				}
				pUser->CallBackEudemon(pItem->GetID(), 1);
				OBJID	idNpc	= m_pInfo->id;
				CNpc*	pNpc	= NULL;
				if(pUser->GetVipLevel() >= 5)
				{
					IRole* pRole = RoleManager()->QueryRole(idNpc);
					if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
						return;
				}
				else if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return;
				if(!pNpc || !pNpc->IsEudemonBrooderNpc())
					return;
				if(pNpc->QueryEudemonBrooder()->IsPackageFull(pUser->GetID()))
					return;
				CEudPackage* pPackage = pNpc->QueryEudemonBrooder()->QueryPackage(pUser->GetID());
				if(!pPackage)
					return;
				pItem->SetInt(ITEMDATA_AVAILABLETIME, ::TimeGet(TIME_SECOND), true);
				DEBUG_TRY
				pUser->PopItem(idItem, true, false);
				pPackage->CheckIn(pUser, pItem, true);
				DEBUG_CATCH("MSGPACKAGE_CHECKIN")
			}
			break;
		case MSGPACKAGE_CHECKOUT:
			{
				OBJID	idNpc	= m_pInfo->id;
				OBJID	idItem	= m_pInfo->idItem;
				CNpc*	pNpc	= NULL;
				if(pUser->GetVipLevel() >= 5)
				{
					IRole* pRole = RoleManager()->QueryRole(idNpc);
					if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
						return;
				}
				else if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return;
				if(!pNpc || !pNpc->IsEudemonBrooderNpc())
					return;
				CEudPackage* pPackage = pNpc->QueryEudemonBrooder()->QueryPackage(pUser->GetID());
				if(!pPackage)
					return;
				CItem* pItem = pPackage->GetItemByID(idItem);
				if(!pItem)
					return;
				if(pUser->IsItemFull(pItem->GetInt(ITEMDATA_TYPE), 0))
					return;
				DEBUG_TRY
				pItem = pPackage->CheckOut(pUser, idItem, false);
				if(!pItem)
					return;
				pItem->SetInt(ITEMDATA_AVAILABLETIME, 0, true);
				pUser->AddItem(pItem, true, true, 3);
				CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByItemID(idItem);
				if(pEudemon)
				{
					pEudemon->AddBroodTimes();
					BegTradeMgr()->OfferEudemon(pUser, pItem, true, false, false);
				}
				if(pItem->IsNonsuchItem())
					::MyLogSave("gmlog/Eudemon", "%s(%u) checkout item:[id=%u, type=%u], dur=%d, max_dur=%d", pUser->GetName(), pUser->GetID(), pItem->GetID(), pItem->GetInt(ITEMDATA_TYPE), pItem->GetInt(ITEMDATA_AMOUNT), pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
				DEBUG_CATCH("EUDEMON_BROODER MsgEudPackage CHECKOUT")
			}
			break;
		default:
			ASSERT(!"action");
			break;
		}
		break;
	case MSGPACKAGE_TYPE_EUD_BROOD_PACKAGE:
		switch(m_pInfo->ucAction)
		{
		case MSGPACKAGE_QUERYLIST:
			{
				CBroodPackage* pBroodPack = pUser->QueryEudBroodPack();
				if(!pBroodPack)
					return;
				pBroodPack->SendInfo(0);
			}
			break;
		case MSGPACKAGE_CHECKIN:
			{
				OBJID	idItem	= m_pInfo->idItem;
				CItem* pItem = pUser->GetItem(idItem);
				if(!pItem || !pItem->IsStorageEnable() || !pItem->IsEudemonEgg())
				{
					pUser->SendSysMsg("This item cannot be stored!");
					return;
				}
				CBroodPackage* pBroodPack = pUser->QueryEudBroodPack();
				if(!pBroodPack)
					return;
				if(pBroodPack->GetAmount() >= pBroodPack->GetPackageSize())
				{
					pUser->SendSysMsg("This item cannot be stored!");
					return;
				}
				if(!pUser->TryItem(pItem->GetID(), 0xFF, true))
				{
					pUser->SendSysMsg("You do not meet the requirements. Unable to hatch.");
					return;
				}
				pItem->SetInt(ITEMDATA_AVAILABLETIME, ::TimeGet(TIME_SECOND), true);
				DEBUG_TRY
				pUser->PopItem(idItem, true, false);
				pBroodPack->CheckIn(pItem, true);
				DEBUG_CATCH("MSGPACKAGE_CHECKIN")
			}
			break;
		case MSGPACKAGE_CHECKOUT:
			{
				CBroodPackage* pBroodPack = pUser->QueryEudBroodPack();
				OBJID	idItem	= m_pInfo->idItem;
				if(!pBroodPack)
					return;
				CItem* pItem = pBroodPack->GetItemByID(idItem);
				if(!pItem)
					return;
				if(pUser->IsItemFull(pItem->GetInt(ITEMDATA_TYPE), 0))
					return;
				DEBUG_TRY
				pItem = pBroodPack->CheckOut(idItem, false);
				if(!pItem)
					return;
				pItem->SetInt(ITEMDATA_AVAILABLETIME, 0, true);
				pUser->AddItem(pItem, true, true, 3);
				CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByItemID(idItem);
				if(!pEudemon)
					return;
				pEudemon->AddBroodTimes();
				BegTradeMgr()->OfferEudemon(pUser, pItem, true, false, false);
				DEBUG_CATCH("EUD_BROOD_PACKAGE MSGPACKAGE_CHECKOUT")
			}
			break;
		default:
			ASSERT(!"action");
			break;
		}
		break;
	case MSGPACKAGE_TYPE_EUDEMON_STORAGE:
		switch(m_pInfo->ucAction)
		{
		case MSGPACKAGE_QUERYLIST:
			{
				OBJID	idNpc	= m_pInfo->id;
				CNpc*	pNpc	= NULL;
				if(::IsVipEnough(pUser, 1))
				{
					IRole* pRole = RoleManager()->QueryRole(idNpc);
					if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
						return;
				}
				else if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return;
				if(!pNpc || !pNpc->IsEudemonStorageNpc())
					return;
				OBJID	idOwner	= m_pInfo->dwData;
				CEudPackage* pPackage = NULL;
				if(idOwner != ID_NONE)
				{
					CUser* pOwner = UserManager()->GetUser(idOwner);
					if(!pOwner || pOwner->GetAccountID() != pUser->GetAccountID())
						return;
					if(!pOwner->IsSquareDealBusy() || pOwner->GetSubTradeTargetID() != pUser->GetID())
						return;
					pPackage = pNpc->QueryEudemonStorage()->QueryPackage(idOwner);
				}
				else
					pPackage = pNpc->QueryEudemonStorage()->QueryPackage(pUser->GetID());
				if(!pPackage)
					return;
				pPackage->SendInfo(pUser);
			}
			break;
		case MSGPACKAGE_CHECKIN:
			{
				OBJID	idItem	= m_pInfo->idItem;
				CItem* pItem = pUser->GetItem(idItem);
				if(!pItem || !pItem->IsStorageEnable() || !(pItem->IsEudemon() || pItem->IsEudemonEgg()))
				{
					pUser->SendSysMsg("This item cannot be stored!");
					return;
				}
				pUser->CallBackEudemon(pItem->GetID(), 1);
				OBJID	idNpc	= m_pInfo->id;
				CNpc*	pNpc	= NULL;
				if(::IsVipEnough(pUser, 1))
				{
					IRole* pRole = RoleManager()->QueryRole(idNpc);
					if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
						return;
				}
				else if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return;
				if(!pNpc || !pNpc->IsEudemonStorageNpc())
					return;
				if(pNpc->QueryEudemonStorage()->IsPackageFull(pUser->GetID()))
					return;
				CEudPackage* pPackage = pNpc->QueryEudemonStorage()->QueryPackage(pUser->GetID());
				if(!pPackage)
					return;
				DEBUG_TRY
				pUser->PopItem(idItem, true, false);
				pPackage->CheckIn(pUser, pItem, true);
				DEBUG_CATCH("MSGPACKAGE_CHECKIN")
				if(pNpc->IsShelfNpc())
					pNpc->SendSelfToBlock();
			}
			break;
		case MSGPACKAGE_CHECKOUT:
			{
				OBJID	idItem	= m_pInfo->idItem;
				OBJID	idNpc	= m_pInfo->id;
				CNpc*	pNpc	= NULL;
				if(::IsVipEnough(pUser, 1))
				{
					IRole* pRole = RoleManager()->QueryRole(idNpc);
					if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
						return;
				}
				else if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return;
				if(!pNpc || !pNpc->IsEudemonStorageNpc())
					return;
				CEudPackage* pPackage = pNpc->QueryEudemonStorage()->QueryPackage(pUser->GetID());
				if(!pPackage)
					return;
				if(!pUser->CheckSecondPassword())
					return;
				CItem* pItem = pPackage->GetItemByID(idItem);
				if(!pItem)
					return;
				if(pUser->IsItemFull(pItem->GetInt(ITEMDATA_TYPE), 0))
					return;
				DEBUG_TRY
				pItem = pPackage->CheckOut(pUser, idItem, false);
				if(!pItem)
					return;
				pUser->AddItem(pItem, true, true, 3);
				if(pItem->IsNonsuchItem())
					::MyLogSave("gmlog/Eudemon", "%s(%u) checkout item:[id=%u, type=%u], dur=%d, max_dur=%d", pUser->GetName(), pUser->GetID(), pItem->GetID(), pItem->GetInt(ITEMDATA_TYPE), pItem->GetInt(ITEMDATA_AMOUNT), pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
				DEBUG_CATCH("EUDEMON_STORAGE MSGPACKAGE_CHECKOUT")
				if(pNpc->IsShelfNpc())
					pNpc->SendSelfToBlock();
			}
			break;
		default:
			ASSERT(!"action");
			break;
		}
		break;
	case MSGPACKAGE_TYPE_EUDEMON_STORAGE_VIP:
		switch(m_pInfo->ucAction)
		{
		case MSGPACKAGE_QUERYLIST:
			{
				OBJID	idNpc	= m_pInfo->id;
				CNpc*	pNpc	= NULL;
				if(::IsVipEnough(pUser, 5))
				{
					IRole* pRole = RoleManager()->QueryRole(idNpc);
					if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
						return;
				}
				else if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return;
				if(!pNpc || !pNpc->IsEudemonStorageVipNpc())
					return;
				OBJID	idOwner	= m_pInfo->dwData;
				CEudPackage* pPackage = NULL;
				if(idOwner != ID_NONE)
				{
					CUser* pOwner = UserManager()->GetUser(idOwner);
					if(!pOwner || pOwner->GetAccountID() != pUser->GetAccountID())
						return;
					if(!pOwner->IsSquareDealBusy() || pOwner->GetSubTradeTargetID() != pUser->GetID())
						return;
					pPackage = pNpc->QueryEudemonStorageVip()->QueryPackage(idOwner);
				}
				else
					pPackage = pNpc->QueryEudemonStorageVip()->QueryPackage(pUser->GetID());
				if(!pPackage)
					return;
				pPackage->SendInfo(pUser);
			}
			break;
		case MSGPACKAGE_CHECKIN:
			{
				OBJID	idItem	= m_pInfo->idItem;
				CItem* pItem = pUser->GetItem(idItem);
				if(!pItem || !pItem->IsStorageEnable() || !(pItem->IsEudemon() || pItem->IsEudemonEgg()))
				{
					pUser->SendSysMsg("This item cannot be stored!");
					return;
				}
				if(!::IsVipEnough(pUser, 5))
					return;
				pUser->CallBackEudemon(pItem->GetID(), 1);
				OBJID	idNpc	= m_pInfo->id;
				CNpc*	pNpc	= NULL;
				IRole* pRole = RoleManager()->QueryRole(idNpc);
				if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
					return;
				if(!pNpc || !pNpc->IsEudemonStorageVipNpc())
					return;
				if(pNpc->QueryEudemonStorageVip()->IsPackageFull(pUser->GetID()))
					return;
				CEudPackage* pPackage = pNpc->QueryEudemonStorageVip()->QueryPackage(pUser->GetID());
				if(!pPackage)
					return;
				DEBUG_TRY
				pUser->PopItem(idItem, true, false);
				pPackage->CheckIn(pUser, pItem, true);
				DEBUG_CATCH("MSGPACKAGE_CHECKIN")
				if(pNpc->IsShelfNpc())
					pNpc->SendSelfToBlock();
			}
			break;
		case MSGPACKAGE_CHECKOUT:
			{
				OBJID	idNpc	= m_pInfo->id;
				OBJID	idItem	= m_pInfo->idItem;
				CNpc*	pNpc	= NULL;
				IRole* pRole = RoleManager()->QueryRole(idNpc);
				if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
					return;
				if(!pNpc || !pNpc->IsEudemonStorageVipNpc())
					return;
				CEudPackage* pPackage = pNpc->QueryEudemonStorageVip()->QueryPackage(pUser->GetID());
				if(!pPackage)
					return;
				if(!pUser->CheckSecondPassword())
					return;
				CItem* pItem = pPackage->GetItemByID(idItem);
				if(!pItem)
					return;
				if(pUser->IsItemFull(pItem->GetInt(ITEMDATA_TYPE), 0))
					return;
				DEBUG_TRY
				pItem = pPackage->CheckOut(pUser, idItem, false);
				if(!pItem)
					return;
				pUser->AddItem(pItem, true, true, 3);
				if(pItem->IsNonsuchItem())
					::MyLogSave("gmlog/Eudemon", "%s(%u) checkout item:[id=%u, type=%u], dur=%d, max_dur=%d", pUser->GetName(), pUser->GetID(), pItem->GetID(), pItem->GetInt(ITEMDATA_TYPE), pItem->GetInt(ITEMDATA_AMOUNT), pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
				DEBUG_CATCH("EUDEMON_STORAGE_VIP MSGPACKAGE_CHECKOUT")
				if(pNpc->IsShelfNpc())
					pNpc->SendSelfToBlock();
			}
			break;
		default:
			ASSERT(!"action");
			break;
		}
		break;
	case MSGPACKAGE_TYPE_USERHATCHBATCH:
		switch(m_pInfo->ucAction)
		{
		case MSGPACKAGE_EXCHGEGG:
			{
				DEBUG_TRY
				CUserHatchBatchPackage* pPackage = pUser->QueryHatchBatchPackage();
				if(!pPackage)
					return;
				OBJID	idItem	= m_pInfo->idItem;
				CItem* pItem = pPackage->GetItemByID(idItem);
				if(!pItem || !pItem->IsEudemon())
					return;
				OBJID idType = pItem->GetInt(ITEMDATA_TYPE);
				OBJID idEggType = idType - idType % 10 + 10000;
				CEudExchgData* pExchg = EudExchgDataSet()->GetObj(idType);
				if(!pExchg)
					return;
				int nCost = pExchg->GetInt(EUDEXCHGDATA_COST);
				CHECK(nCost > 0);
				if(pUser->GetEmoney() < nCost)
					return;
				ItemInfoStruct	info;
				CHECK(ItemType()->GetInfo(idEggType, &info));
				CUser::PAY_INFO	payInfo;
				memset(&payInfo, 0, sizeof(payInfo));
				payInfo.nKind	= 2;
				if(!pUser->CanPay(&payInfo, nCost))
					return;
				info.idOwner	= pUser->GetID();
				info.idPlayer	= pUser->GetID();
				info.nIdent		&= ~_ITEM_STATUS_NOT_IDENT;
				info.nPosition	= _STORE_USERHATCHBATCHPACKAGE;
				info.dwAvailabeTime	= ::TimeGet(TIME_SECOND);
				if(payInfo.nKind == 1)
					info.ucMonopoly	|= 2;
				info.ucMonopoly	|= (pItem->GetStatus() & 3);
				CItem* pItemNew = CItem::CreateItemObj(&info);
				CHECK(pItemNew);
				payInfo.idUser	= pUser->GetID();
				payInfo.idData	= m_pInfo->id;
				payInfo.nCost	= nCost;
				payInfo.nPart15	= 20;
				payInfo.nPart16	= 4;
				payInfo.idEudType	= idType;
				CHECK(pUser->Pay(&payInfo));
				pPackage->CheckOut(idItem, false);
				pItem->DeleteRecord();
				pItem->Release();
				pUser->PopItem(pItemNew->GetID(), true, false);
				pPackage->CheckIn(pItemNew, true);
				CMsgEudPackage	msg;
				IF_OK(msg.Create(MSGPACKAGE_EXCHGEGG, pUser->GetID(), idItem, m_pInfo->ucType, 1))
					pUser->SendMsg(&msg);
				DEBUG_CATCH("MSGPACKAGE_EXCHGEGG -- batch egg exchange")
			}
			break;
		case MSGPACKAGE_SPENDEMONEY_STATUS:
			{
				int nStatus = pUser->GetSpendEmoneyStatus() != 0;
				CMsgEudPackage	msg;
				IF_OK(msg.Create(MSGPACKAGE_SPENDEMONEY_STATUS, pUser->GetID(), 1, m_pInfo->ucType, nStatus))
					pUser->SendMsg(&msg);
			}
			break;
		case 10:
			pUser->QueryHatchBatchPackage()->OpenHatchShip();
			break;
		case MSGPACKAGE_CHECKIDCARD:
			{
				OBJID	idCard	= m_pInfo->idItem;
				CConfigData* pConfig = ConfigSet()->QueryConfig(0);
				if(!pConfig)
					return;
				if(idCard > (DWORD)pConfig->GetInt(CONFIGDATA_DATA1))
				{
					CMsgEudPackage	msg;
					IF_OK(msg.Create(MSGPACKAGE_CHECKIDCARD, pUser->GetID(), 1, m_pInfo->ucType, 2))
						pUser->SendMsg(&msg);
					return;
				}
				CEudemon* pEudemon = MapGroup(PID)->GetOnlineEudemonMgr()->QueryEudemonByCard(idCard);
				if(!pEudemon)
				{
					CMsgEudPackage	msg;
					IF_OK(msg.Create(MSGPACKAGE_CHECKIDCARD, pUser->GetID(), 1, m_pInfo->ucType, 1))
						pUser->SendMsg(&msg);
					return;
				}
				CItem* pItem = pEudemon->QueryEudemonItem();
				if(pItem)
				{
					CMsgItemInfo	msgInfo;
					IF_OK(msgInfo.Create(pItem, ITEMINFO_QUERY_IDCARD))
						pUser->SendMsg(&msgInfo);
				}
				pEudemon->SendAllAttrib(pUser, 11, true);
			}
			break;
		case 11:
			{
				pUser->SetPart64(0);
				DWORD	dwCount	= m_pInfo->dwData;
				if(dwCount < 4)
					return;
				pUser->SetPart64(dwCount);
				int nUsed = 0;
				int nTimes = 4;
				if(pUser->GetSpendEmoneyStatus())
				{
					nUsed = 1;
					pUser->SetSpendEmoneyStatus(false);
					nTimes = 3;
				}
				for(int i = 0; i < nTimes; i++)
				{
					if(!pUser->HasItemByType(810002))
						break;
					nUsed++;
					pUser->SpendItemByType(810002);
				}
				int nLeft = 4 - nUsed;
				if(nLeft <= 0)
					return;
				int nCost = (int)((nLeft + 1.0) * 0.5);
				CUser::PAY_INFO	payInfo;
				memset(&payInfo, 0, sizeof(payInfo));
				payInfo.nKind	= 2;
				if(!pUser->CanPay(&payInfo, nCost))
				{
					pUser->SetPart64(nUsed);
					return;
				}
				payInfo.idUser	= pUser->GetID();	payInfo.idData	= 99999999;	payInfo.nCost	= nCost;	payInfo.nPart15	= 10;	payInfo.nPart16	= 21;
				pUser->Pay(&payInfo);
				if(nLeft % 2 == 1)
					pUser->SetSpendEmoneyStatus(true);
			}
			break;
		case MSGPACKAGE_OPERATE:
			{
				DEBUG_TRY
				OBJID	idItem	= m_pInfo->idItem;
				CUserHatchBatchPackage* pPackage = pUser->QueryHatchBatchPackage();
				if(!pPackage)
					return;
				DWORD	dwData	= m_pInfo->dwData;
				CItem* pItem = NULL;
				if(dwData == 13)
					pItem = pPackage->GetItemByID(idItem);
				else if(dwData == 12)
				{
					OBJID	idPlayer	= ID_NONE;
					if(idPlayer == ID_NONE)
					{
						pItem = pUser->GetItem(idItem);
						if(!pItem)
							pItem = MapGroup(PID)->GetOnlineEudemonMgr()->QueryEudemonItem(idItem);
					}
					else
					{
						CUser* pOwner = UserManager()->GetUser(idPlayer);
						if(pOwner && pOwner->GetAccountID() == pUser->GetAccountID())
							pItem = pOwner->GetItem(idItem);
					}
					if(!pItem)
					{
						CMsgEudPackage	msg;
						IF_OK(msg.Create(MSGPACKAGE_CHECKIDCARD, pUser->GetID(), 1, m_pInfo->ucType, 1))
							pUser->SendMsg(&msg);
					}
				}
				else
					return;
				if(!pItem)
					return;
				CItemTypeData* pType = ItemType()->QueryItemType(pItem->GetInt(ITEMDATA_TYPE));
				if(!pType)
					return;
				if(m_pInfo->dwData != 12)
				{
					if(pUser->GetPart64() > 0)
						pUser->SetPart64(pUser->GetPart64() - 1);
					else if(pUser->GetSpendEmoneyStatus())
						pUser->SetSpendEmoneyStatus(false);
					else if(pUser->HasItemByType(810002))
						pUser->SpendItemByType(810002);
					else
					{
						CUser::PAY_INFO	payInfo;
						memset(&payInfo, 0, sizeof(payInfo));
						payInfo.nKind	= 2;
						if(pUser->CanPay(&payInfo, 1))
						{
							payInfo.idUser	= pUser->GetID();	payInfo.idData	= 99999999;	payInfo.nCost	= 1;	payInfo.nPart15	= 10;	payInfo.nPart16	= 21;
							pUser->Pay(&payInfo);
							pUser->SetSpendEmoneyStatus(true);
						}
						else
						{
							pUser->SendSysMsg("Not enough EP for the eudemon identification.");
							return;
						}
					}
				}
				CEudemonInfo	infoEud(pItem);
				infoEud.SendInfo(pUser, m_pInfo->dwData, true);
				CEudemonSyn		syn(pItem);
				SCORE_INFO	score;
				memset(&score, 0, sizeof(score));
				syn.CalcScore(&score);
				CMsg2050	msg;
				msg.Create(pItem->GetID(), m_pInfo->dwData, &score);
				pUser->SendMsg(&msg);
				DEBUG_CATCH("MSGPACKAGE_OPERATE -- batch hatching")
			}
			break;
		case MSGPACKAGE_OPERATE2:	break;
		case MSGPACKAGE_QUERYLIST:
			{
				DEBUG_TRY
				CUserHatchBatchPackage* pPackage = pUser->QueryHatchBatchPackage();
				if(!pPackage)	return;
				pPackage->SendInfo();
				DEBUG_CATCH("MSGPACKAGE_QUERYLIST -- batch hatching")
			}
			break;
		case MSGPACKAGE_CHECKIN:
			{
				DEBUG_TRY
				OBJID	idItem	= m_pInfo->idItem;
				CItem* pItem = pUser->GetItem(idItem);
				if(!pItem || !pItem->IsStorageEnable() || !pItem->IsEudemonEgg())
				{
					pUser->SendSysMsg("This item cannot be stored!");
					return;
				}
				CUserHatchBatchPackage* pPackage = pUser->QueryHatchBatchPackage();
				if(!pPackage)
					return;
				if(pPackage->GetAmount() >= pPackage->GetLimit())
				{
					pUser->SendSysMsg("The Eudemon Batch Hatcher has no free space.");
					return;
				}
				pItem->SetInt(ITEMDATA_AVAILABLETIME, ::TimeGet(TIME_SECOND), true);
				pUser->PopItem(idItem, true, false);
				pPackage->CheckIn(pItem, true);
				DEBUG_CATCH("MSGPACKAGE_CHECKIN -- batch hatching")
			}
			break;
		case MSGPACKAGE_CHECKOUT:
			{
				DEBUG_TRY
				OBJID	idItem	= m_pInfo->idItem;
				CUserHatchBatchPackage* pPackage = pUser->QueryHatchBatchPackage();
				if(!pPackage)
					return;
				CItem* pItem = pPackage->GetItemByID(idItem);
				if(!pItem)
					return;
				int nLimit		= pPackage->GetLimit();
				int nCurGrid	= pPackage->GetAmount();
				if(nCurGrid > nLimit && nCurGrid > 0)
				{
					CMsgAction	msg;
					IF_OK(msg.Create(pUser->GetID(), 0, 0, 0, actionOpenEudBatchHatchShip, nCurGrid-1))
						pUser->SendMsg(&msg);
				}
				CUser* pTarget = NULL;
				OBJID	idTarget	= m_pInfo->dwData;
				if(idTarget != ID_NONE)
				{
					pTarget = UserManager()->GetUser(idTarget);
					if(!pTarget)
						return;
				}
				else
					pTarget = pUser;
				if(pTarget->GetAccountID() != pUser->GetAccountID())
					return;
				if(pTarget->GetID() != pUser->GetID() && pItem->TestStatus(3))
					return;
				if(pTarget->IsItemFull(pItem->GetInt(ITEMDATA_TYPE), 0))
					return;
				CItem* pPop = pPackage->CheckOut(idItem, false);
				if(!pPop)
					return;
				pPop->SetInt(ITEMDATA_AVAILABLETIME, 0, true);
				bool bAdd = pTarget->AddItem(pPop, true, true, 3);
				CEudemon* pEudemon = pTarget->QueryEudemonPackage()->QueryEudemonByItemID(idItem);
				if(pEudemon)
				{
					pEudemon->AddBroodTimes();
					if(bAdd && pTarget->GetID() != pUser->GetID())
					{
						CMsgItemInfo	msg;
						IF_OK(msg.Create(pEudemon->QueryEudemonItem(),ITEMINFO_QUERY_OTHER, pTarget->GetID()))
							pUser->SendMsg(&msg);
						pEudemon->SendInfo(pUser);
						pEudemon->SendAllAttrib(pUser, 2, false);
						if(pEudemon->QueryMagic())
							pEudemon->QueryMagic()->SendInfoToClient(pUser);
						pEudemon->SendChartInfo(pUser, false);
					}
					BegTradeMgr()->OfferEudemon(pTarget, pPop, true, false, false);
				}
				if(pPop->IsNonsuchItem())
					::MyLogSave("gmlog/Eudemon", "%s(%u) checkout item:[id=%u, type=%u], dur=%d, max_dur=%d to target:%s(%u)", pUser->GetName(), pUser->GetID(), pPop->GetID(), pPop->GetInt(ITEMDATA_TYPE), pPop->GetInt(ITEMDATA_AMOUNT), pPop->GetInt(ITEMDATA_AMOUNTLIMIT), pTarget->GetName(), pTarget->GetID());
				DEBUG_CATCH("MSGPACKAGE_CHECKOUT -- batch hatching")
			}
			break;
		default:
			ASSERT(!"action");		break;		}		break;
	case MSGPACKAGE_TYPE_EUDEMON_BATCHBROODER:
		switch(m_pInfo->ucAction)
		{
		case MSGPACKAGE_EXCHGEGG:
			{
				DEBUG_TRY
				OBJID	idNpc	= m_pInfo->id;
				OBJID	idItem	= m_pInfo->idItem;
				CNpc*	pNpc	= NULL;
				if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return;
				if(!pNpc || !pNpc->IsEudemonBatchBrooderNpc())
					return;
				CEudPackage* pPackage = pNpc->QueryEudemonBatchBrooder()->QueryPackage(pUser->GetID());
				if(!pPackage)
					return;
				CItem* pItem = pPackage->GetItemByID(idItem);
				if(!pItem || !pItem->IsEudemon())
					return;
				OBJID idType = pItem->GetInt(ITEMDATA_TYPE);
				OBJID idEggType = idType - idType % 10 + 10000;
				CEudExchgData* pExchg = EudExchgDataSet()->GetObj(idType);
				if(!pExchg)
					return;
				int nCost = pExchg->GetInt(EUDEXCHGDATA_COST);
				CHECK(nCost > 0);
				if(pUser->GetEmoney() < nCost)
					return;
				ItemInfoStruct	info;
				CHECK(ItemType()->GetInfo(idEggType, &info));
				info.idOwner	= pUser->GetID();
				info.idPlayer	= pUser->GetID();
				info.nIdent		&= ~_ITEM_STATUS_NOT_IDENT;
				info.nPosition	= 212;
				CItem* pItemNew = CItem::CreateNew();
				CHECK(pItemNew);
				if(!pItemNew->Create(&info))
				{
					pItemNew->DeleteRecord();
					pItemNew->Release();
					ASSERT(!"Create EudBatchHatchShip Egg Error!");
					return;
				}
				CHECK(pUser->AddAttrib(_USERATTRIB_EMONEY, -nCost, SYNCHRO_TRUE));
				::EmoneyCostLog(4, pUser->GetID(), nCost, idNpc, idType, 0, 0, 0, 0, 0);
				::EmoneyTraceLog(20, pUser->GetID(), idNpc, nCost);
				pItemNew->SetInt(ITEMDATA_AVAILABLETIME, ::TimeGet(TIME_SECOND), true);
				pPackage->CheckOut(pUser, idItem, false);
				pItem->DeleteRecord();
				pItem->Release();
				pUser->PopItem(pItemNew->GetID(), true, false);
				pPackage->CheckIn(pUser, pItemNew, true);
				CMsgEudPackage	msg;
				IF_OK(msg.Create(MSGPACKAGE_EXCHGEGG, pUser->GetID(), idItem, m_pInfo->ucType, 1))
					pUser->SendMsg(&msg);
				DEBUG_CATCH("MSGPACKAGE_EXCHGEGG -- batch egg exchange")
			}
			break;
		case MSGPACKAGE_SPENDEMONEY_STATUS:
			{
				int nStatus = pUser->GetSpendEmoneyStatus() != 0;
				CMsgEudPackage	msg;
				IF_OK(msg.Create(MSGPACKAGE_SPENDEMONEY_STATUS, pUser->GetID(), 1, m_pInfo->ucType, nStatus))
					pUser->SendMsg(&msg);
			}
			break;
		case MSGPACKAGE_OPERATE:
			{
				DEBUG_TRY
				OBJID	idNpc	= m_pInfo->id;
				OBJID	idItem	= m_pInfo->idItem;
				CNpc*	pNpc	= NULL;
				if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return;
				if(!pNpc || !pNpc->IsEudemonBatchBrooderNpc())
					return;
				CEudPackage* pPackage = pNpc->QueryEudemonBatchBrooder()->QueryPackage(pUser->GetID());
				if(!pPackage)
					return;
				DWORD	dwData	= m_pInfo->dwData;
				CItem* pItem = NULL;
				if(dwData == 9)
					pItem = pPackage->GetItemByID(idItem);
				else if(dwData == 8)
					pItem = pUser->GetItem(idItem);
				else
					return;
				if(!pItem)
					return;
				if(!pUser->GetSpendEmoneyStatus())
				{
					if(pUser->HasItemByType(810002))
						pUser->SpendItemByType(810002);
					else if(pUser->GetEmoney() >= 1)
					{
						pUser->SpendEMoney(1, idItem, true);
						pUser->SetSpendEmoneyStatus(true);
					}
					else
					{
						pUser->SendSysMsg("Not enough EP for the eudemon identification.");
						return;
					}
				}
				else
					pUser->SetSpendEmoneyStatus(false);
				CEudemonInfo	infoEud(pItem);
				infoEud.SendInfo(pUser, dwData, true);
				CEudemonSyn		syn(pItem);
				SCORE_INFO	score;
				memset(&score, 0, sizeof(score));
				syn.CalcScore(&score);
				CMsg2050	msg;
				msg.Create(pItem->GetID(), dwData, &score);
				pUser->SendMsg(&msg);
				DEBUG_CATCH("MSGPACKAGE_OPERATE -- batch hatching")
			}
			break;
		case MSGPACKAGE_OPERATE2:	break;
		case MSGPACKAGE_QUERYLIST:
			{
				DEBUG_TRY
				OBJID	idNpc	= m_pInfo->id;
				CNpc*	pNpc	= NULL;
				if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return;
				if(!pNpc || !pNpc->IsEudemonBatchBrooderNpc())
					return;
				CEudPackage* pPackage = pNpc->QueryEudemonBatchBrooder()->QueryPackage(pUser->GetID());
				if(!pPackage)	return;
				pPackage->SendInfo(pUser);
				DEBUG_CATCH("MSGPACKAGE_QUERYLIST -- batch hatching")
			}
			break;
		case MSGPACKAGE_CHECKIN:
			{
				DEBUG_TRY
				OBJID	idItem	= m_pInfo->idItem;
				CItem* pItem = pUser->GetItem(idItem);
				if(!pItem || !pItem->IsStorageEnable() || !pItem->IsEudemonEgg())
				{
					pUser->SendSysMsg("This item cannot be stored!");
					return;
				}
				OBJID	idNpc	= m_pInfo->id;
				CNpc*	pNpc	= NULL;
				if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return;
				if(!pNpc || !pNpc->IsEudemonBatchBrooderNpc())
					return;
				CEudPackage* pPackage = pNpc->QueryEudemonBatchBrooder()->QueryPackage(pUser->GetID());
				if(!pPackage)
					return;
				if(pPackage->GetAmount() >= pUser->GetBatchBrooderSize())
				{
					pUser->SendSysMsg("The Eudemon Batch Hatcher has no free space.");
					return;
				}
				pItem->SetInt(ITEMDATA_AVAILABLETIME, ::TimeGet(TIME_SECOND), true);
				pUser->PopItem(idItem, true, false);
				pPackage->CheckIn(pUser, pItem, true);
				DEBUG_CATCH("MSGPACKAGE_CHECKIN -- batch hatching")
			}
			break;
		case MSGPACKAGE_CHECKOUT:
			{
				DEBUG_TRY
				OBJID	idNpc	= m_pInfo->id;
				OBJID	idItem	= m_pInfo->idItem;
				CNpc*	pNpc	= NULL;
				if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return;
				if(!pNpc || !pNpc->IsEudemonBatchBrooderNpc())
					return;
				CEudPackage* pPackage = pNpc->QueryEudemonBatchBrooder()->QueryPackage(pUser->GetID());
				if(!pPackage)
					return;
				CItem* pItem = pPackage->GetItemByID(idItem);
				if(!pItem)
					return;
				if(pUser->IsItemFull(pItem->GetInt(ITEMDATA_TYPE), 0))
					return;
				int nCurGrid = pPackage->GetAmount();
				if(nCurGrid > pUser->GetBatchBrooderSize() && nCurGrid > 0)
				{
					CMsgAction	msg;
					IF_OK(msg.Create(pUser->GetID(), 0, 0, 0, actionOpenEudBatchHatchShip, nCurGrid-1))
						pUser->SendMsg(&msg);
				}
				pItem = pPackage->CheckOut(pUser, idItem, false);
				if(!pItem)
					return;
				pItem->SetInt(ITEMDATA_AVAILABLETIME, 0, true);
				pUser->AddItem(pItem, true, true, 3);
				CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByItemID(idItem);
				if(pEudemon)
				{
					pEudemon->AddBroodTimes();
					BegTradeMgr()->OfferEudemon(pUser, pItem, true, false, false);
				}
				if(pItem->IsNonsuchItem())
					::MyLogSave("gmlog/Eudemon", "%s(%u) checkout item:[id=%u, type=%u], dur=%d, max_dur=%d", pUser->GetName(), pUser->GetID(), pItem->GetID(), pItem->GetInt(ITEMDATA_TYPE), pItem->GetInt(ITEMDATA_AMOUNT), pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
				DEBUG_CATCH("MSGPACKAGE_CHECKOUT -- batch hatching")
			}
			break;
		default:
			ASSERT(!"action");
			break;
		}
		break;
	case MSGPACKAGE_TYPE_EUDEMON_TRUSTEESHIP:
		switch(m_pInfo->ucAction)
		{
		case MSGPACKAGE_OPERATE:
			{
				DEBUG_TRY
				OBJID	idItem	= m_pInfo->idItem;
				OBJID	idNpc	= m_pInfo->id;
				DWORD	dwMode	= m_pInfo->dwData;
				CNpc*	pNpc	= NULL;
				if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return;
				if(!pNpc || !pNpc->IsEudemonTrusteeshipNpc())
					return;
				CEudPackage* pPackage = pNpc->QueryEudemonTrusteeship()->QueryPackage(pUser->GetID());
				if(!pPackage)
					return;
				CItem* pItem = pPackage->GetItemByID(idItem);
				if(!pItem || !pItem->IsEudemon())
					return;
				OBJID idType = pItem->GetInt(ITEMDATA_TYPE);
				int nLeftSecs = 43200 - (int)(::TimeGet(TIME_SECOND) - pItem->GetInt(ITEMDATA_DATA));
				if(nLeftSecs < 0)
					nLeftSecs = 0;
				if(nLeftSecs > 0)
					return;
				int nTimes = 0;
				DWORD dwToday = pItem->GetInt(ITEMDATA_AVAILABLETIME);
				if(::DateStamp() % 10000 == (int)(dwToday / 10))
				{
					nTimes = dwToday % 10 + 1;
					if(nTimes >= 5)
						return;
				}
				CEudemonSyn		syn(pItem);
				CRbnRqrData* pRbnRqr = syn.GetRebornRqr();
				if(!pRbnRqr)
					return;
				int nStarLev = pRbnRqr->GetInt(RBNRQRDATA_SACRIFICE_STARLEV);
				if(nStarLev > 800)
					return;
				CEudAuxRbnRqrData* pAux = EudAuxRbnRqrDataSet()->GetObjByType(idType - idType % 10, nStarLev);
				if(!pAux)
					return;
				DWORD dwEMoney = 0;
				switch(nTimes)
				{
				case 0:	dwEMoney = pAux->GetInt(EUDAUXRBNRQRDATA_AUX1_EMONEY);	break;
				case 1:	dwEMoney = pAux->GetInt(EUDAUXRBNRQRDATA_AUX2_EMONEY);	break;
				case 2:	dwEMoney = pAux->GetInt(EUDAUXRBNRQRDATA_AUX3_EMONEY);	break;
				case 3:	dwEMoney = pAux->GetInt(EUDAUXRBNRQRDATA_AUX4_EMONEY);	break;
				case 4:	dwEMoney = pAux->GetInt(EUDAUXRBNRQRDATA_AUX5_EMONEY);	break;
				default:	return;
				}
				if(dwMode == 1)
					dwEMoney += 9;
				if(pUser->GetEmoney() < dwEMoney)
					return;
				CEudemon* pEudemon = CEudemon::CreateNew();
				CHECK(pEudemon);
				if(!pEudemon->Create(m_idProcess, pUser, pItem, 0))
				{
					pEudemon->ReleaseByOwner();
					return;
				}
				ASSERT(pUser->SpendEMoney(dwEMoney, pNpc->GetID(), SYNCHRO_TRUE));
				::EmoneyCostLog(0, pUser->GetID(), dwEMoney, pNpc->GetID(), 90, 0, 0, 0, 0, 0);
				int nLev = pEudemon->GetInt(0x8A) / 100000;
				int nAddLev = 80 - pEudemon->GetLev();
				if(pEudemon->GetLev() < 80)
				{
					if(nLev < 80)
					{
						pEudemon->SetInt(0x79, 80, false);
						if(nLev > 0)
							pEudemon->AddFidelity((80 - nLev) * 100, true);
						else if(nAddLev > 0)
							pEudemon->AddFidelity(nAddLev * 100, true);
					}
					else
						pEudemon->SetInt(0x79, nLev, false);
					pEudemon->SetInt(0x6F, pEudemon->GetMaxLife(1), false);
					pEudemon->SetInt(0x70, pEudemon->CalcStarLev(NULL, false), false);
				}
				if(pEudemon->IsEvolveEnable(EVO_FIRST_LEVEL))
					pEudemon->Evolve(EVO_FIRST_LEVEL);
				if(pEudemon->IsEvolveEnable(EVO_SECOND_LEVEL))
					pEudemon->Evolve(EVO_SECOND_LEVEL);
				int nAuxStarLev = pAux->GetInt(EUDAUXRBNRQRDATA_AUX_STARLEV);
				int nRate = (nAuxStarLev - pRbnRqr->GetInt(RBNRQRDATA_SACRIFICE_STARLEV)) * 100 / 300;
				if(nRate > 50)
					nRate = 50;
				else if(nRate < 0)
					nRate = 0;
				if(nAuxStarLev >= 100)
					::MyLogSave("syslog/sacrifice", "%s[%d] Trusteeship sacrified eudemon [star_lev:%u] to rebuild main [%u]", pUser->GetName(), pUser->GetID(), nAuxStarLev, pEudemon->GetID());
				pEudemon->RerollGrowRates(nRate, dwMode == 1 ? 1 : 0, 10);
				pEudemon->ResetLevel(true, false);
				pEudemon->SetFeedTimes(pEudemon->GetFeedTimes());
				pEudemon->SendAllAttrib(pUser, 10, true);
				RoleManager()->QuerySet()->DelObj(pEudemon->GetID());
				DEBUG_CATCH("MSGPACKAGE_OPERATE -- brood house")
			}
			break;
		case 5:
			{
				DEBUG_TRY
				OBJID	idNpc	= m_pInfo->id;
				OBJID	idItem	= m_pInfo->idItem;
				CNpc*	pNpc	= NULL;
				if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return;
				if(!pNpc || !pNpc->IsEudemonTrusteeshipNpc())
					return;
				CEudPackage* pPackage = pNpc->QueryEudemonTrusteeship()->QueryPackage(pUser->GetID());
				if(!pPackage)
					return;
				CItem* pItem = pPackage->GetItemByID(idItem);
				if(!pItem || !pItem->IsEudemon())
					return;
				OBJID idType = pItem->GetInt(ITEMDATA_TYPE);
				EUDPACKAGE_RECORD	info;
				memset(&info, 0, sizeof(info));
				info.idItem		= idItem;
				CEudemonSyn		syn(pItem);
				info.nStarLev	= syn.GetGrowRateScore(0);
				USHORT usTimes = 0;
				DWORD dwToday = pItem->GetInt(ITEMDATA_AVAILABLETIME);
				if(::DateStamp() % 10000 == (int)(dwToday / 10))
					usTimes = dwToday % 10 + 1;
				info.usLife		= usTimes;
				int nLeftSecs = 43200 - (int)(::TimeGet(TIME_SECOND) - pItem->GetInt(ITEMDATA_DATA));
				if(nLeftSecs < 0)
					nLeftSecs = 0;
				info.nRemainSecs	= nLeftSecs;
				CRbnRqrData* pRbnRqr = syn.GetRebornRqr();
				if(!pRbnRqr)
					return;
				int nStarLev = pRbnRqr->GetInt(RBNRQRDATA_SACRIFICE_STARLEV);
				if(nStarLev > 800)
				{
					info.i64Exp		= nStarLev;
					CMsgEudPackage	msg;
					IF_OK(msg.Create(MSGPACKAGE_OPERATE2, pNpc->GetID(), &info, 1, MSGPACKAGE_TYPE_EUDEMON_TRUSTEESHIP))
						pUser->SendMsg(&msg);
					return;
				}
				CEudAuxRbnRqrData* pAux = EudAuxRbnRqrDataSet()->GetObjByType(idType - idType % 10, nStarLev);
				if(!pAux)
					return;
				info.i64Exp		= pAux->GetInt(EUDAUXRBNRQRDATA_SACRIFICE_STARLEV);
				info.idType		= pAux->GetInt(EUDAUXRBNRQRDATA_AUX_STARLEV);
				switch(usTimes)
				{
				case 0:	info.dwCardID = pAux->GetInt(EUDAUXRBNRQRDATA_AUX1_EMONEY);	break;
				case 1:	info.dwCardID = pAux->GetInt(EUDAUXRBNRQRDATA_AUX2_EMONEY);	break;
				case 2:	info.dwCardID = pAux->GetInt(EUDAUXRBNRQRDATA_AUX3_EMONEY);	break;
				case 3:	info.dwCardID = pAux->GetInt(EUDAUXRBNRQRDATA_AUX4_EMONEY);	break;
				case 4:	info.dwCardID = pAux->GetInt(EUDAUXRBNRQRDATA_AUX5_EMONEY);	break;
				default:	info.dwCardID = 0;	break;
				}
				CMsgEudPackage	msg;
				IF_OK(msg.Create(MSGPACKAGE_OPERATE2, pNpc->GetID(), &info, 1, MSGPACKAGE_TYPE_EUDEMON_TRUSTEESHIP))
					pUser->SendMsg(&msg);
				DEBUG_CATCH("MSGPACKAGE_QUERYLIST2 -- brood house")
			}
			break;
		case MSGPACKAGE_QUERYLIST:
			{
				DEBUG_TRY
				OBJID	idNpc	= m_pInfo->id;
				CNpc*	pNpc	= NULL;
				if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return;
				if(!pNpc || !pNpc->IsEudemonTrusteeshipNpc())
					return;
				CEudPackage* pPackage = pNpc->QueryEudemonTrusteeship()->QueryPackage(pUser->GetID());
				if(!pPackage)
					return;
				pPackage->SendInfo(pUser);
				DEBUG_CATCH("MSGPACKAGE_QUERYLIST -- brood house")
			}
			break;
		case MSGPACKAGE_CHECKIN:
			{
				DEBUG_TRY
				OBJID	idItem	= m_pInfo->idItem;
				CItem* pItem = pUser->GetItem(idItem);
				if(!pItem || !pItem->IsStorageEnable() || !pItem->IsEudemon())
				{
					pUser->SendSysMsg("This item cannot be stored!");
					return;
				}
				CEudemon* pEudemon = pUser->QueryEudemonByItemID(pItem->GetID());
				if(!pEudemon || !pEudemon->IsAlive())
					return;
				CRbnRqrData* pRbnRqr = pEudemon->QueryRebornRqr();
				CEudAuxRbnRqrData* pAux = NULL;
				if(pRbnRqr)
				{
					int nStarLev = pRbnRqr->GetInt(RBNRQRDATA_SACRIFICE_STARLEV);
					OBJID idType = pItem->GetInt(ITEMDATA_TYPE);
					pAux = EudAuxRbnRqrDataSet()->GetObjByType(idType - idType % 10, nStarLev);
				}
				if(!pAux)
				{
					pUser->SendSysMsg("Too little is known about this eudemon. Unable to take it into trusteeship.");
					return;
				}
				OBJID	idNpc	= m_pInfo->id;
				CNpc*	pNpc	= NULL;
				if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return;
				if(!pNpc || !pNpc->IsEudemonTrusteeshipNpc())
					return;
				if(pNpc->QueryEudemonTrusteeship()->IsPackageFull(pUser->GetID()))
					return;
				CEudPackage* pPackage = pNpc->QueryEudemonTrusteeship()->QueryPackage(pUser->GetID());
				if(!pPackage)
					return;
				pUser->CallBackEudemon(pItem->GetID(), 1);
				pItem->SetInt(ITEMDATA_DATA, ::TimeGet(TIME_SECOND), true);
				pUser->PopItem(idItem, true, false);
				pPackage->CheckIn(pUser, pItem, true);
				DEBUG_CATCH("MSGPACKAGE_CHECKIN -- brood house")
			}
			break;
		case MSGPACKAGE_CHECKOUT:
			{
				DEBUG_TRY
				OBJID	idNpc	= m_pInfo->id;
				OBJID	idItem	= m_pInfo->idItem;
				CNpc*	pNpc	= NULL;
				if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return;
				if(!pNpc || !pNpc->IsEudemonTrusteeshipNpc())
					return;
				CEudPackage* pPackage = pNpc->QueryEudemonTrusteeship()->QueryPackage(pUser->GetID());
				if(!pPackage)
					return;
				CItem* pItem = pPackage->GetItemByID(idItem);
				if(!pItem)
					return;
				if(pUser->IsItemFull(pItem->GetInt(ITEMDATA_TYPE), 0))
					return;
				pItem = pPackage->CheckOut(pUser, idItem, false);
				if(!pItem)
					return;
				pUser->AddItem(pItem, true, true, 3);
				pItem->SetInt(ITEMDATA_DATA, 0, true);
				if(pItem->IsNonsuchItem())
					::MyLogSave("gmlog/Eudemon", "%s(%u) checkout item:[id=%u, type=%u], dur=%d, max_dur=%d", pUser->GetName(), pUser->GetID(), pItem->GetID(), pItem->GetInt(ITEMDATA_TYPE), pItem->GetInt(ITEMDATA_AMOUNT), pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
				DEBUG_CATCH("MSGPACKAGE_CHECKOUT -- brood house")
			}
			break;
		default:
			ASSERT(!"action");
			break;
		}
		break;
	default:
		ASSERT(!"type");	break;
	}
	DEBUG_CATCH3("MsgPackage. type[%d], subtype[%d]", m_pInfo->ucType, m_pInfo->ucAction)
}
