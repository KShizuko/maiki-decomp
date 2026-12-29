#include "AllMsg.h"
#include "package.h"
#include "MapGroup.h"
#include "Npc.h"
#include "MsgPackage.h"
#include "UserManager.h"
#include "RoleManager.h"
#include "LeaveWord.h"
#include "Eudemon.h"
#include "LostItemMgr.h"
CMsgPackage::CMsgPackage()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgPackage::~CMsgPackage()
{
}
BOOL CMsgPackage::Create(int nAction,OBJID id , OBJID idItem, UCHAR ucType, OBJID idPlayer)
{
	CHECKF(id != ID_NONE && idItem != ID_NONE);

	this->Init();

	m_unMsgSize		= sizeof(MSG_Info);
	m_unMsgType		= _MSG_PACKAGE;

	m_pInfo->id			= id;
	m_pInfo->ucAction	= nAction;
	m_pInfo->ucType		= ucType;
	m_pInfo->idItem		= idItem;

	return true;
}

BOOL CMsgPackage::Create(int nAction, OBJID id, const MsgPackageItemInfo* buf, int nSize, UCHAR ucType, OBJID idPlayer)
{
	CHECKF(buf && nSize >= 0 && nSize <= PACKAGE_LIMIT);

	this->Init();

	m_unMsgSize		= sizeof(MSG_Info) + (nSize-1) * sizeof(MsgPackageItemInfo);
	m_unMsgType		= _MSG_PACKAGE;

	m_pInfo->id			= id;
	m_pInfo->ucAction	= nAction;
	m_pInfo->ucType		= ucType;
	m_pInfo->usSize		= nSize;

	if(nSize > 0)
		memcpy(&m_pInfo->setItemInfo, buf, nSize * sizeof(MsgPackageItemInfo));

	return true;
}

BOOL CMsgPackage::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_PACKAGE != this->GetType())
		return false;

	return true;
}

void CMsgPackage::Process(void* pInfo)
{
	DEBUG_TRY
	CUserPtr pUser = UserManager()->GetUser(this);
	CHECK(pUser);

	switch(m_pInfo->ucType)
	{
	case MSGPACKAGE_TYPE_USERLOSTITEM:
		{
			switch(m_pInfo->ucAction)
			{
			case MSGPACKAGE_QUERYLIST:
				{
					DEBUG_TRY
					pUser->QueryLostItemStorage()->SendInfo(pUser);
					DEBUG_CATCH("QueryLostItemPackage()->SendInfo Error")
				}
				break;
			case MSGPACKAGE_CHECKOUT:
				{
					OBJID	idItem = m_pInfo->idItem;
					CItemPtr pItem0 = pUser->QueryLostItemStorage()->GetItemByID(idItem);
					if(!pItem0)
						return ;
					if(pUser->IsItemFull(pItem0->GetInt(ITEMDATA_TYPE), 0))
						return ;

					DEBUG_TRY
					CItemPtr pItem = pUser->QueryLostItemStorage()->CheckOut(pUser, idItem, UPDATE_FALSE);
					CHECK(pItem);
					pUser->AddItem(pItem, SYNCHRO_TRUE, UPDATE_TRUE, 0);
					if(pItem->IsEudemon())
					{
						CEudemon* pEudemon = pUser->QueryEudemonByItemID(pItem->GetID());
						if(pEudemon)
							pEudemon->AutoBindSoulContract();
					}
					else
						pUser->ItemLog(pItem, true);
					LeaveWord()->ShowGetBackWords(pUser, pItem->GetID());
					LostItemMgr()->LogUserOpt(pUser, pItem);
					DEBUG_CATCH("MSGPACKAGE_LOSTITEM_CHECKOUT")
				}
				break;
			}
		}
		break;
	case MSGPACKAGE_TYPE_AUCTION_STORAGE:
		{
			CGameMap* pMap = pUser->GetMap();
			if(pMap && ((pMap->GetType() >> 20) & 1))
				return ;
			switch(m_pInfo->ucAction)
			{
			case MSGPACKAGE_QUERYLIST:
				{
				OBJID	idNpc = m_pInfo->id;
				CNpc* pNpc = NULL;
				IRole* pRole = RoleManager()->QueryRole(idNpc);
				if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
					return ;
				if(!pNpc || !pNpc->IsAuctionNpc())
					return ;
                DEBUG_TRY
				pUser->QueryStorage()->SendStorageInfo(idNpc,ITEMPOSITION_AUCTION_STORAGE);
				DEBUG_CATCH("QueryStorage()->SendStorageInfo Error")
				}
				break;
			case MSGPACKAGE_CHECKOUT:
				{
				OBJID	idNpc = m_pInfo->id;
				OBJID	idItem = m_pInfo->idItem;
				CNpc* pNpc = NULL;
				IRole* pRole = RoleManager()->QueryRole(idNpc);
				if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
					return ;
				if(!pNpc || !pNpc->IsAuctionNpc())
					return ;
				if(pUser->IsItemFull(pUser->QueryStorage()->GetItemType(idItem), 0))
					return ;

				DEBUG_TRY
				CItemPtr pItem = pUser->QueryStorage()->CheckOut(idNpc, idItem, UPDATE_FALSE,ITEMPOSITION_AUCTION_STORAGE);
				if(!pItem)
					return ;
				pUser->AddItem(pItem, SYNCHRO_TRUE, UPDATE_TRUE, 3);
				if(pItem->IsEudemon())
				{
					CEudemon* pEudemon = pUser->QueryEudemonByItemID(pItem->GetID());
					if(pEudemon)
						pEudemon->AutoBindSoulContract();
				}
				else
					pUser->ItemLog(pItem, true);
				DEBUG_CATCH("MSGPACKAGE_AUCTION_CHECKOUT")
				}
				break;
			}
		}
		break;
	case	MSGPACKAGE_TYPE_STORAGE:
		switch(m_pInfo->ucAction)
		{
		case	MSGPACKAGE_QUERYLIST:
			{
				OBJID	idNpc = m_pInfo->id;
				CNpc* pNpc = NULL;
				if(pUser->GetVipLevel() > 0)
				{
					IRole* pRole = RoleManager()->QueryRole(idNpc);
					if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
						return ;
					if((pUser->GetMap()->GetType() >> 20) & 1)
					{
						if(pUser->GetDistance(pNpc->GetPosX(), pNpc->GetPosY()) >= 36)
							return ;
					}
				}
				else if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return ;
				if(!pNpc || !pNpc->IsStorageNpc())
					return ;

				if(m_pInfo->idItem != ID_NONE)
				{
					CUser* pTarget = UserManager()->GetUser((OBJID)m_pInfo->idItem);
					if(!pTarget)
						return ;
					if(pTarget->GetAccountID() != pUser->GetAccountID() || !pTarget->IsSquareDealBusy() || pTarget->GetSubTradeTargetID() != pUser->GetID())
						return ;
					CUserStorage* pStorage = pTarget->QueryUserStorage();
					IF_OK(pStorage)
						pStorage->SendInfoTo(pUser);
					return ;
				}
				CUserStorage* pStorage = pUser->QueryUserStorage();
				IF_OK(pStorage)
					pStorage->SendInfo();
			}
			break;
		case	MSGPACKAGE_CHECKIN:
			{
				OBJID	idItem = m_pInfo->idItem;
				CItemPtr pItem = pUser->GetItem(idItem);
				if(!pItem || !pItem->IsStorageEnable() && !pItem->IsChestItem())
				{
					pUser->SendSysMsg(STR_CANT_STORAGE);
					return ;
				}
				if(pItem->IsType(ITEMTYPE_eudemonEgg) || pItem->IsType(ITEMTYPE_eudemon))
					return ;

				OBJID	idNpc = m_pInfo->id;
				CNpc* pNpc = NULL;
				if(pUser->GetVipLevel() > 0)
				{
					IRole* pRole = RoleManager()->QueryRole(idNpc);
					if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
						return ;
					if((pUser->GetMap()->GetType() >> 20) & 1)
					{
						if(pUser->GetDistance(pNpc->GetPosX(), pNpc->GetPosY()) >= 36)
							return ;
					}
				}
				else if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return ;
				if(!pNpc || !pNpc->IsStorageNpc())
					return ;
				int nSize = pNpc->GetStorageSize();
				if(nSize == 0)
					nSize	= 100;
				if(pUser->QueryUserStorage()->GetAmount() >= nSize)
					return ;

				DEBUG_TRY
				pUser->PopItem(idItem, SYNCHRO_TRUE, UPDATE_FALSE);
				pUser->QueryUserStorage()->CheckIn(pItem, UPDATE_TRUE);
				DEBUG_CATCH("MSGPACKAGE_CHECKIN")
			}
			break;
		case	MSGPACKAGE_CHECKOUT:
			{
				OBJID	idNpc = m_pInfo->id;
				OBJID	idItem = m_pInfo->idItem;
				CNpc* pNpc = NULL;
				if(pUser->GetVipLevel() > 0)
				{
					IRole* pRole = RoleManager()->QueryRole(idNpc);
					if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
						return ;
					if((pUser->GetMap()->GetType() >> 20) & 1)
					{
						if(pUser->GetDistance(pNpc->GetPosX(), pNpc->GetPosY()) >= 36)
							return ;
					}
				}
				else if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return ;
				if(!pNpc || !pNpc->IsStorageNpc())
					return ;
				CItemPtr pItem0 = pUser->QueryUserStorage()->GetItemByID(idItem);
				if(!pItem0)
					return ;
				if(!pUser->CheckSecondPassword())
					return ;
				if(pUser->IsItemFull(pItem0->GetInt(ITEMDATA_TYPE), 0))
					return ;

				DEBUG_TRY
				CItemPtr pItem = pUser->QueryUserStorage()->CheckOut(idItem, UPDATE_FALSE);
				CHECK(pItem);
				pUser->AddItem(pItem, SYNCHRO_TRUE, UPDATE_TRUE, 3);
				DEBUG_CATCH("MSGPACKAGE_CHECKIN")
			}
			break;
		default:
			ASSERT(!"action");
		}
		break;
	case	MSGPACKAGE_TYPE_TRUNK:
		switch(m_pInfo->ucAction)
		{
		case	MSGPACKAGE_QUERYLIST:
			{
				OBJID	idNpc = m_pInfo->id;
				CNpc* pNpc = NULL;
				if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return ;
				if(!pNpc->IsTrunkNpc())
					return ;

				pNpc->QueryTrunk()->QueryPackage()->SendInfo(pUser);
			}
			break;
		case	MSGPACKAGE_CHECKIN:
			{
				OBJID	idItem = m_pInfo->idItem;
				CItemPtr pItem = pUser->GetItem(idItem);
				if(!pItem || !pItem->IsExchangeEnable() || !pItem->IsStorageEnable())
				{
					pUser->SendSysMsg(STR_CANT_STORAGE);
					return ;
				}

				OBJID	idNpc = m_pInfo->id;
				CNpc* pNpc = NULL;
				if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return ;
				if(!pNpc->IsTrunkNpc())
					return ;
				if(pNpc->QueryTrunk()->IsPackageFull())
					return ;

				DEBUG_TRY
				pUser->PopItem(idItem, SYNCHRO_TRUE, UPDATE_FALSE);
				pNpc->QueryTrunk()->QueryPackage()->CheckIn(pUser, pItem, UPDATE_TRUE);
				DEBUG_CATCH("MSGPACKAGE_CHECKIN")

				if(pNpc->IsShelfNpc())
					pNpc->SendSelfToBlock();
			}
			break;
		case	MSGPACKAGE_CHECKOUT:
			{
				OBJID	idNpc = m_pInfo->id;
				OBJID	idItem = m_pInfo->idItem;
				CNpc* pNpc = NULL;
				if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
					return ;
				if(!pNpc->IsTrunkNpc())
					return ;
				if(!pNpc->IsOwnerOf(pUser, CNpc::MATE_ENABLE))
					return ;
				if(!pUser->QueryStorage()->GetItemType(idItem))
					return ;
				if(pUser->IsItemFull(pNpc->QueryTrunk()->QueryPackage()->GetItemTypeByID(idItem), 0))
					return ;

				DEBUG_TRY
				CItemPtr pItem = pNpc->QueryTrunk()->QueryPackage()->CheckOut(pUser, idItem, UPDATE_FALSE);
				if(!pItem)
					return ;
				pUser->AddItem(pItem, SYNCHRO_TRUE, UPDATE_TRUE, 0);

				if (pItem->IsNonsuchItem())
				{
					::MyLogSave("gmlog/Trunk", "%s(%u) checkout item:[id=%u, type=%u], dur=%d, max_dur=%d",
							pUser->GetName(),
							pUser->GetID(),
							pItem->GetID(),
							pItem->GetInt(ITEMDATA_TYPE),
							pItem->GetInt(ITEMDATA_AMOUNT),
							pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
				}
				DEBUG_CATCH("MSGPACKAGE_CHECKOUT")

				if(pNpc->IsShelfNpc())
					pNpc->SendSelfToBlock();
			}
			break;
		default:
			ASSERT(!"action");
		}
		break;
	case	MSGPACKAGE_TYPE_CHEST:
		switch(m_pInfo->ucAction)
		{
		case	MSGPACKAGE_QUERYLIST:
			{
				OBJID	idChest	= m_pInfo->id;
				CItemPtr	pChestItem	= pUser->GetItem(idChest);
				if (!pChestItem || !pChestItem->IsChestItem())
					return ;
				pUser->QueryStorage()->SendStorageInfo(idChest, ITEMPOSITION_CHEST);
			}
			break;
		case	MSGPACKAGE_CHECKIN:
			{
				OBJID	idItem = m_pInfo->idItem;
				CItemPtr pItem = pUser->GetItem(idItem);
				if(!pItem || !pItem->IsExchangeEnable() || !pItem->IsStorageEnable() || pItem->IsChestItem())
				{
					pUser->SendSysMsg(STR_CANT_STORAGE);
					return ;
				}

				OBJID	idChest = m_pInfo->id;
				CItemPtr	pChestItem	= pUser->GetItem(idChest);
				if (!pChestItem || !pChestItem->IsChestItem())
					return ;

				OBJID idType	= pChestItem->GetInt(ITEMDATA_TYPE);
				if(pUser->QueryStorage()->GetStorageCount() >= (idType % 10 +1) * 3)
					return ;

				DEBUG_TRY
				pUser->PopItem(idItem, SYNCHRO_TRUE, UPDATE_FALSE);
				pUser->QueryStorage()->CheckIn(idChest, pItem, UPDATE_TRUE, ITEMPOSITION_CHEST);
				DEBUG_CATCH("MSGPACKAGE_CHECKIN")
			}
			break;
		case	MSGPACKAGE_CHECKOUT:
			{
				OBJID	idChest = m_pInfo->id;
				OBJID	idItem = m_pInfo->idItem;
				CItemPtr	pChestItem	= pUser->GetItem(idChest);
				if (!pChestItem || !pChestItem->IsChestItem())
					return ;
				if(!pUser->QueryStorage()->GetItemType(idItem))
					return ;
				if(pUser->IsItemFull(pUser->QueryStorage()->GetItemType(idItem), 0))
					return ;

				DEBUG_TRY
				CItemPtr pItem = pUser->QueryStorage()->CheckOut(idChest, idItem, UPDATE_FALSE, ITEMPOSITION_CHEST);
				if(!pItem)
					return ;
				pUser->AddItem(pItem, SYNCHRO_TRUE, UPDATE_TRUE, 0);
				if (pItem->IsNonsuchItem())
				{
					::MyLogSave("gmlog/Chest", "%s(%u) checkout item:[id=%u, type=%u], dur=%d, max_dur=%d",
							pUser->GetName(),
							pUser->GetID(),
							pItem->GetID(),
							pItem->GetInt(ITEMDATA_TYPE),
							pItem->GetInt(ITEMDATA_AMOUNT),
							pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
				}
				DEBUG_CATCH("MSGPACKAGE_CHECKIN")
			}
			break;
		default:
			ASSERT(!"action");
		}
		break;
	default:
		LOGERROR("MsgPackage. type[%d], subtype[%d]", m_pInfo->ucType, m_pInfo->ucAction);
	}
	DEBUG_CATCH3("MsgPackage. type[%d], subtype[%d]", m_pInfo->ucType, m_pInfo->ucAction)
}
