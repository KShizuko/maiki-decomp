#include "AllMsg.h"
#include "MsgItem.h"
#include "MapGroup.h"
#include "ItemType.h"
#include "MsgItemInfo.h"
#include "MsgDataArray.h"
#include "Booth.h"
#include "Eudemon.h"
#include "UserEudPackage.h"
#include "Skill.h"
#include "SuspicionMgr.h"
#include "UserManager.h"
#include "RoleManager.h"
#include "Npc.h"
#include "Package.h"
#include "UserPackage.h"
#include "RemoteBoothMgr.h"
const int	UPLEVTIME_TO_POINT	= 10;
CMsgItem::CMsgItem()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgItem::~CMsgItem()
{
}
BOOL CMsgItem::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_ITEM != this->GetType())
		return false;

	return true;
}

BOOL CMsgItem::Create(OBJID id, int nAction, DWORD dwData , OBJID idTarget )
{
	CHECKF(nAction);

	this->Init();
	m_pInfo->usAction	= nAction;
	m_pInfo->id			= id;
	m_pInfo->dwData		= dwData;
	m_pInfo->idTarget	= idTarget;

	m_unMsgType	=_MSG_ITEM;
	m_unMsgSize	=sizeof(MSG_Info);

	return true;
}

BOOL CMsgItem::Create(OBJID id, int nAction, int nNibble, int nByte, int nHigh, OBJID idTarget)
{
	CHECKF(nAction && id);

	this->Init();
	m_pInfo->usAction	= nAction;
	m_pInfo->id			= id;
	m_pInfo->dwNibble	= nNibble;
	m_pInfo->dwByte		= nByte;
	m_pInfo->dwHigh		= nHigh;
	m_pInfo->idTarget	= idTarget;

	m_unMsgType	=_MSG_ITEM;
	m_unMsgSize	=sizeof(MSG_Info);
	return true;
}

BOOL CMsgItem::CreateUint64(OBJID id, int nAction, unsigned __int64 u64Data)
{
	CHECKF(nAction);

	this->Init();
	m_pInfo->usAction	= nAction;
	m_pInfo->id			= id;
	m_pInfo->dwData		= (DWORD)u64Data;
	m_pInfo->idTarget	= (DWORD)(u64Data >> 32);

	m_unMsgType	=_MSG_ITEM;
	m_unMsgSize	=sizeof(MSG_Info);

	return true;
}

bool CMsgItem::Create2(OBJID id, int nAction, DWORD dwData, USHORT usDelItemWay)
{
	this->Init();
	m_pInfo->usAction	= nAction;
	m_pInfo->id			= id;
	m_pInfo->dwData		= dwData;
	m_pInfo->ucTarget2	= (UCHAR)usDelItemWay;

	m_unMsgType	=_MSG_ITEM;
	m_unMsgSize	=sizeof(MSG_Info);

	return true;
}

void CMsgItem::Process(void *pInfo)
{
	CUserPtr pUser = UserManager()->GetUser(this);
	if(!pUser)
		return;

	if(!pUser->IsAlive())
	{
		pUser->SendSysMsg(STR_DIE);
		return ;
	}

	try {
	switch(m_pInfo->usAction)
	{
	case ITEMACT_BUY:
		{
			CUser::BUY_INFO	infoBuy;
			memset(&infoBuy, 0, sizeof(infoBuy));
			infoBuy.dwData1C	= m_pInfo->usTargetLow;
			infoBuy.dwData20	= m_pInfo->ucTarget3;
			pUser->BuyItem(m_pInfo->id, m_pInfo->dwData, &infoBuy, m_pInfo->ucTarget2);
		}
		break;
	case ITEMACT_SELL:
		{
			pUser->SellItem(m_pInfo->id, m_pInfo->dwData);
		}
		break;
	case ITEMACT_DROP:
		{
			IF_NOT(pUser->GetDistance(m_pInfo->usPosX, m_pInfo->usPosY) <= USERDROPITEM_RANGE2)
				return ;

			DEBUG_TRY
			if(pUser->GetStatusMask() & 6)
				return ;
			if(!pUser->CheckSecondPassword())
				return ;
			pUser->DropItem(m_pInfo->id, m_pInfo->usPosX, m_pInfo->usPosY, 1);
			DEBUG_CATCH("ITEMACT_DROP")
		}
		break;
	case ITEMACT_DROPMONEY:
		{
			IF_NOT(pUser->GetDistance(m_pInfo->usPosX, m_pInfo->usPosY) <= USERDROPITEM_RANGE2)
				return ;

			pUser->DropMoney(m_pInfo->id, m_pInfo->usPosX, m_pInfo->usPosY);
		}
		break;
	case ITEMACT_USE:
		{
			CItem* pItem = pUser->GetItem(m_pInfo->id);
			if(!pItem)
				return ;
			if(pItem->IsType(ITEMTYPE_equipment) || pItem->IsType(ITEMTYPE_arrowSort)
					|| (CItem::GetItemSort(pItem->GetInt(ITEMDATA_TYPE)) == ITEMSORT_EXPEND && CItem::GetItemType(pItem->GetInt(ITEMDATA_TYPE)) == 50000)
					|| pItem->IsType(ITEMTYPE_kind40) || pItem->IsType(ITEMTYPE_kind47))
			{
				if(!pUser->CheckSecondPassword())
					return ;
			}
			if (m_pInfo->idTarget == ID_NONE || m_pInfo->idTarget == pUser->GetID())
			{
				if(!pUser->UseItem(m_pInfo->id, m_pInfo->dwData, SYNCHRO_TRUE))
					pUser->SendSysMsg(STR_UNABLE_USE_ITEM);
			}
			else
			{
				if (!pUser->UseItemTo(m_pInfo->idTarget, m_pInfo->id))
					pUser->SendSysMsg(STR_UNABLE_USE_ITEM);
			}
		}
		break;
	case ITEMACT_EQUIP:
		{
			if(m_pInfo->idTarget == ID_NONE)
				return ;
			CEudemon* pEudemon = pUser->QueryEudemonByID(m_pInfo->idTarget);
			CItem* pItem = pUser->GetItem(m_pInfo->id);
			if(!pEudemon || !pItem)
				return ;
			if(!(pItem->IsType(ITEMTYPE_equipment) || pItem->IsType(ITEMTYPE_arrowSort)
					|| (CItem::GetItemSort(pItem->GetInt(ITEMDATA_TYPE)) == ITEMSORT_EXPEND && CItem::GetItemType(pItem->GetInt(ITEMDATA_TYPE)) == 50000)
					|| pItem->IsType(ITEMTYPE_kind40) || pItem->IsType(ITEMTYPE_kind47)))
				return ;
			if(!pEudemon->EquipItem(pItem, m_pInfo->dwData, true))
				pUser->SendSysMsg(STR_UNABLE_USE_ITEM);
		}
		break;
	case ITEMACT_UNEQUIP:
		{
			if(!pUser->CheckSecondPassword())
				return ;
			if(!pUser->UnEquipItem(m_pInfo->dwData, SYNCHRO_TRUE))
				pUser->SendSysMsg(STR_YOUR_BAG_FULL);
		}
		break;
	case ITEMACT_SPLITITEM:
		{
			if(!pUser->SplitItem(m_pInfo->id, m_pInfo->dwData))
				pUser->SendSysMsg(STR_YOUR_BAG_FULL);
		}
		break;
	case ITEMACT_COMBINEITEM:
		{
			pUser->CombineItem(m_pInfo->id, m_pInfo->dwData);
		}
		break;
	case ITEMACT_QUERYMONEYSAVED:
		{
			CNpc* pNpc = NULL;
			if(pUser->GetVipLevel() > 0)
			{
				IRole* pRole = RoleManager()->QueryRole(m_pInfo->id);
				if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
					return ;
			}
			else if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, m_pInfo->id, IPP_OF(pNpc)))
				return ;
			if(!pNpc || !pNpc->IsStorageNpc())
				return;

			CMsgItem	msg;
			IF_OK(msg.CreateUint64( pUser->GetID(), ITEMACT_QUERYMONEYSAVED, pUser->GetMoneySaved() ))
				pUser->SendMsg(&msg);
		}
		break;
	case ITEMACT_SAVEMONEY:
		{
			CNpc* pNpc = NULL;
			if(pUser->GetVipLevel() > 0)
			{
				IRole* pRole = RoleManager()->QueryRole(m_pInfo->id);
				if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
					return ;
			}
			else if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, m_pInfo->id, IPP_OF(pNpc)))
				return ;
			if(!pNpc || !pNpc->IsStorageNpc())
				return;

			pUser->SaveMoney(m_pInfo->dwData, SYNCHRO_TRUE);
		}
		break;
	case ITEMACT_DRAWMONEY:
		{
			CNpc* pNpc = NULL;
			if(pUser->GetVipLevel() > 0)
			{
				IRole* pRole = RoleManager()->QueryRole(m_pInfo->id);
				if(!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
					return ;
			}
			else if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, m_pInfo->id, IPP_OF(pNpc)))
				return ;
			if(!pNpc || !pNpc->IsStorageNpc())
				return;

			pUser->DrawMoney(m_pInfo->dwData, SYNCHRO_TRUE);
		}
		break;
	case ITEMACT_SPENDMONEY:
		{
			ASSERT(!"ITEMACT_SPENDMONEY");
		}
		break;
	case ITEMACT_REPAIR:
		{
			if(pUser->GetVipLevel() < 4)
			{
				CNpc* pNpc = NULL;
				if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, m_pInfo->idTarget, IPP_OF(pNpc)))
					return ;
				if(!pNpc || !pNpc->IsShopNpcEmpty())
					return ;
			}
			pUser->RepairItem(m_pInfo->id, m_pInfo->dwData, ID_NONE, SYNCHRO_TRUE);
		}
		break;
	case 53:
		{
			if(pUser->GetVipLevel() < 4)
			{
				CNpc* pNpc = NULL;
				if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, m_pInfo->idTarget, IPP_OF(pNpc)))
					return ;
				if(!pNpc->IsShopNpcEmpty())
					return ;
			}
			pUser->RepairItem(m_pInfo->id, 1, m_pInfo->dwData, SYNCHRO_TRUE);
		}
		break;
	case ITEMACT_REPAIRALL:
		{
			pUser->RepairAll(SYNCHRO_TRUE);
		}
		break;
	case ITEMACT_IDENT:
		{
			pUser->IdentItem(m_pInfo->id, SYNCHRO_TRUE, m_pInfo->dwData);
		}
		break;
	case ITEMACT_IMPROVE:
		{
			pUser->UpEquipmentQuality(m_pInfo->id, m_pInfo->dwData);
		}
		break;
	case ITEMACT_UPLEV:
		{
			pUser->UpEquipmentLevel(m_pInfo->id, m_pInfo->dwData);
		}
		break;
	case ITEMACT_BOOTH_QUERY:
		{
			CBooth* pBooth;
			if(!pUser->FindAroundObj(OBJ_BOOTH, m_pInfo->dwData, IPP_OF(pBooth)))
				return ;

			pBooth->SendGoods(pUser);
		}
		break;
	case 114:
		{
			MapGroup(PID)->GetRemoteBoothMgr()->QueryRemote(pUser, m_pInfo->dwData, 1);
		}
		break;
	case 118:
		{
			MapGroup(PID)->GetRemoteBoothMgr()->QueryRemote(pUser, m_pInfo->dwData, 0);
		}
		break;
	case 115:
		{
			MapGroup(PID)->GetRemoteBoothMgr()->QueryNext(pUser, m_pInfo->dwData);
		}
		break;
	case ITEMACT_BOOTH_ADD:
		{
			if(pUser->QueryBooth())
			{
				if(pUser->QueryBooth()->AddItem(m_pInfo->id, m_pInfo->dwData, 0))
					pUser->SendMsg(this);
			}
		}
		break;
	case 52:
		{
			if(pUser->QueryBooth())
			{
				if(pUser->QueryBooth()->AddItem(m_pInfo->id, 0, m_pInfo->dwData))
					pUser->SendMsg(this);
			}
		}
		break;
	case ITEMACT_BOOTH_DEL:
		{
			if(pUser->QueryBooth())
				pUser->QueryBooth()->DelItem(m_pInfo->id, 0);
		}
		break;
	case ITEMACT_BOOTH_DEL_REMOTE:
		{
			if(pUser->QueryBooth())
				pUser->QueryBooth()->DelItem(m_pInfo->id, 2);
		}
		break;
	case ITEMACT_BOOTH_BUY:
		{
			CBooth* pBooth;
			if(!pUser->FindAroundObj(OBJ_BOOTH, m_pInfo->dwData, IPP_OF(pBooth)))
				return ;

			pBooth->BuyItem(pUser, m_pInfo->id, false);
		}
		break;
	case 116:
		{
			if(pUser->GetMap()->GetType() & 0x100000)
			{
				pUser->SendSysMsg("Remote purchase is not allowed here.");
				return;
			}
			bool bEmoney = (m_pInfo->usPosX > 0);
			MapGroup(PID)->GetRemoteBoothMgr()->BuyRemote(pUser, m_pInfo->id, m_pInfo->idTarget, bEmoney, m_pInfo->usPosY);
		}
		break;
	case ITEMACT_COMPLETE_TASK:
		{
			pUser->CompleteMercenaryTask(m_pInfo->id, m_pInfo->dwData);
		}
		break;
	case ITEMACT_EUDEMON_EVOLVE:
		{
			if (pUser->EvolveEudemon(m_pInfo->id, m_pInfo->dwData, m_pInfo->idTarget))
				pUser->SendMsg(this);
		}
		break;
	case ITEMACT_EUDEMON_EVOLVE2:
		{
			ASSERT(!"not support evolve2");
		}
		break;
	case ITEMACT_EUDEMON_REBORN:
		{
			ASSERT(!"not support eudemon reborn");
		}
		break;
	case ITEMACT_EUDEMON_ENHANCE:
		{
			ASSERT(!"not support eudemon enhance");
		}
		break;
	case ITEMACT_CALL_EUDEMON:
		{
			CItem* pItem = pUser->GetItem(m_pInfo->id);
			IF_NOT (pItem && pItem->IsEudemon())
				return ;

			pUser->CallOutEudemon(pItem->GetID());
		}
		break;
	case ITEMACT_KILL_EUDEMON:
		{
			pUser->CallBackEudemon(m_pInfo->id, 1);
		}
		break;
	case 110:
		{
			CEudemon* pEudemon = pUser->QueryEudemonByID(m_pInfo->id);
			if(pEudemon)
				pUser->Mount(pEudemon);
		}
		break;
	case ITEMACT_EUDEMON_DISMOUNT:
		{
			pUser->Dismount(0);
		}
		break;
	case ITEMACT_EUDEMON_ATKMODE:
		{
			ASSERT(!"EUDEMON_ATKMODE");
		}
		break;
	case ITEMACT_ATTACH_EUDEMON:
		{
			pUser->CombineEudemon(m_pInfo->id);
		}
		break;
	case ITEMACT_DETACH_EUDEMON:
		{
			CItem* pItem = pUser->GetItem(m_pInfo->id);
			if (pItem)
				pUser->RefreshEudemon(pItem->GetID());
		}
		break;
	case 41:
		{
			CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByItemID(m_pInfo->id);
			if(!pEudemon)
				return ;
			pEudemon->MagicQueryAction(m_pInfo->idTarget, 1, 1);
		}
		break;
	case 62:
		{
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->idTarget);
			if(!pRole)
				return ;
			m_pInfo->dwData	&= ~0x0F;
			CEudemon* pEudemon = NULL;
			CUser* pTarget = NULL;
			if(pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
				m_pInfo->dwNibble	= pEudemon->GetFeedTimes();
			else if(pRole->QueryObj(OBJ_USER, IPP_OF(pTarget)))
				m_pInfo->dwNibble	= pTarget->GetExpBallUsage();
			this->SendMsg(this);
		}
		break;
	case 50:
		{
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->idTarget);
			if(!pRole)
				return ;
			CEudemon* pEudemon = NULL;
			CUser* pTarget = NULL;
			if(pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
				pEudemon->Feed(m_pInfo->id);
			else if(pRole->QueryObj(OBJ_USER, IPP_OF(pTarget)))
				pTarget->UseFeedItem(m_pInfo->id);
		}
		break;
	case 51:
		{
			CNpc* pNpc = NULL;
			if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, m_pInfo->dwData, IPP_OF(pNpc)))
				return ;
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->idTarget);
			if(!pRole)
				return ;
			CEudemon* pEudemon = NULL;
			CUser* pTarget = NULL;
			if(pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
				pEudemon->UseExpBall(m_pInfo->id);
			else if(pRole->QueryObj(OBJ_USER, IPP_OF(pTarget)))
				pTarget->UseExpBallItem(m_pInfo->id);
		}
		break;
	case 63:
		{
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->idTarget);
			if(!pRole)
				return ;
			CEudemon* pEudemon = NULL;
			CUser* pTarget = NULL;
			if(pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
				pEudemon->UseExpBall(m_pInfo->id);
			else if(pRole->QueryObj(OBJ_USER, IPP_OF(pTarget)))
				pTarget->UseExpBallItem(m_pInfo->id);
		}
		break;
	case 56:
		{
			CUserPtr pUser = UserManager()->GetUser(this);
			if(!pUser)
				return ;
			if(!pUser->CheckSecondPassword())
				return ;
			if(pUser->GetStatusMask() & 6)
				return ;
			CNpc* pNpc = NULL;
			if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, m_pInfo->idTarget, IPP_OF(pNpc)))
				return ;
			CItem* pItem = pUser->GetItem(m_pInfo->id);
			if(!pItem)
				return ;
			if(pItem->IsPlunder() || pItem->IsLocked() || (pItem->GetInt(ITEMDATA_IDENT) & 1))
				return ;
			if(!pItem->IsType(ITEMTYPE_equipment))
			{
				pUser->SendSysMsg("Sorry, this kind of item cannot be exchanged for what you need.");
				return ;
			}
			if(pItem->GetInt(ITEMDATA_AMOUNT) == 0)
			{
				pUser->SendSysMsg("Sorry, a completely damaged item cannot be exchanged.");
				return ;
			}
			if(pItem->TestStatus(3))
				return ;
			if(pUser->QueryUserData()->GetBusiness() != 0xFF)
			{
				if(pUser->QueryPackage()->IsBestEquip(pItem))
					return ;
			}

			int nScore = 0;
			switch(pItem->GetInt(ITEMDATA_TYPE) % 10)
			{
			case 1:		nScore = 100;		break;
			case 2:		nScore = 400;		break;
			case 3:		nScore = 2000;		break;
			case 4:		nScore = 18000;		break;
			}
			nScore	+= pItem->GetSuperAddition() * 2000;
			int nGems = 0;
			if(pItem->GetGem1())
				nGems	= 1;
			if(pItem->GetGem2())
				nGems++;
			if(nGems == 1)
				nScore	+= 8000;
			else if(nGems == 2)
				nScore	+= 20000;
			nScore	/= 10;
			if(nScore <= 0)
			{
				pUser->SendSysMsg("Sorry, this equipment is too ordinary.");
				return ;
			}
			if(!pUser->SpendMoney(10000, SYNCHRO_TRUE))
			{
				CItemTypeData* pType = ItemType()->QueryItemType(500002);
				if(!pType)
					return ;
				pUser->SendSysMsg("Sorry, you carry less than 10000 gold. Unable to exchange for %s.", pType->GetStr(ITEMTYPEDATA_NAME));
				return ;
			}
			if(nScore >= 1100)
				::MyLogSave("gmlog/exp_crystal", "equip-->crystal userid:[%u] item[id=%u, type=%u, amount=%u] exp_crystal:[score=%u]",
						pUser->GetID(), pItem->GetID(), pItem->GetInt(ITEMDATA_TYPE), pItem->GetInt(ITEMDATA_DATA), nScore);
			pItem->SetInt(ITEMDATA_AMOUNT, 1, false);
			pItem->SetInt(ITEMDATA_AMOUNTLIMIT, 1, false);
			pItem->SetInt(ITEMDATA_GEM1, 0, false);
			pItem->SetInt(ITEMDATA_GEM2, 0, false);
			pItem->SetInt(ITEMDATA_EUDEMON_ATTACK1, 0, false);
			pItem->SetInt(ITEMDATA_EUDEMON_ATTACK2, 0, false);
			pItem->SetInt(ITEMDATA_EUDEMON_ATTACK3, 0, false);
			pItem->SetInt(ITEMDATA_EUDEMON_ATTACK4, 0, false);
			pItem->SetInt(ITEMDATA_SPECIAL_EFFECT, 0, false);
			pItem->SetInt(ITEMDATA_MAGIC3, 0, false);
			if(!pItem->ChangeType(500002))
				return ;
			pItem->SetInt(ITEMDATA_DATA, nScore, true);
			CMsgItemInfo	msg;
			if(msg.Create(pItem, ITEMINFO_UPDATE))
				pUser->SendMsg(&msg);
			pUser->SendSysMsg("Congratulations! You obtained %s.", pItem->GetStr(ITEMDATA_NAME));
		}
		break;
	case 54:
		{
			CUserPtr pUser = UserManager()->GetUser(this);
			if(!pUser)
				return ;
			CEudemon* pEudemon = pUser->QueryEudemonByID(m_pInfo->idTarget);
			if(!pEudemon)
				return ;
			if(m_pInfo->dwData == 0)
				pEudemon->UseExpBall2(m_pInfo->id);
			else
				pEudemon->UseExpCrystal(m_pInfo->id);
		}
		break;
	case 101:
		{
			CUserPtr pUser = UserManager()->GetUser(this);
			if(!pUser)
				return ;
			CEudemon* pEudemon = pUser->QueryEudemonByID(m_pInfo->idTarget);
			if(!pEudemon)
				return ;
			pEudemon->FeedByEmoney(m_pInfo->dwData);
		}
		break;
	case 103:
		{
			CUserPtr pUser = UserManager()->GetUser(this);
			if(!pUser)
				return ;
			CEudemon* pEudemon = pUser->QueryEudemonByID(m_pInfo->idTarget);
			if(!pEudemon)
				return ;
			pEudemon->UseExpSpar(m_pInfo->dwData);
		}
		break;
	case 57:
		{
			CUserPtr pUser = UserManager()->GetUser(this);
			if(!pUser)
				return ;
			m_pInfo->dwData	= pUser->GetExpCrystalUsage();
			pUser->SendMsg(this);
		}
		break;
	case 58:
		{
			CUserPtr pUser = UserManager()->GetUser(this);
			if(!pUser)
				return ;
			pUser->UseExpCrystalBall(m_pInfo->id);
		}
		break;
	case 59:
		{
			CUserPtr pUser = UserManager()->GetUser(this);
			if(!pUser)
				return ;
			if(m_pInfo->id == ID_NONE || m_pInfo->idTarget == ID_NONE)
				return ;
			pUser->UseItemToItem(m_pInfo->idTarget, m_pInfo->id);
		}
		break;
	case 60:
		{
			CUserPtr pUser = UserManager()->GetUser(this);
			if(!pUser)
				return ;
			CNpc* pNpc = NULL;
			if(pUser->GetVipLevel() == 0)
			{
				if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, m_pInfo->idTarget, IPP_OF(pNpc)))
					return ;
			}
			if(m_pInfo->dwData == 0)
			{
				CEudemon* pEudemon = pUser->QueryEudemonByItemID(m_pInfo->id);
				if(!pEudemon)
					return ;
				long	nLevState = 0, nStarState = 0;
				if(pEudemon->IsRebornOrEvolved())
				{
					if(pEudemon->GetLev() == 1 || pEudemon->GetLev() >= 50)
						nLevState	= 1;
					if(pEudemon->GetInt(EUD_STAR_LEV) <= 700)
						nStarState	= 1;
				}
				else
				{
					nLevState	= 2;
					nStarState	= 2;
				}
				OBJID idType = pEudemon->GetItemType();
				long	nFound = 0, nPoints = 0;
				CBonusPointTypeData* pType = BonusPointTypeSet()->GetObj(idType);
				if(pType)
				{
					nFound	= 1;
					nPoints	= pType->GetInt(2);
				}
				long	setData[4] = { nFound, nLevState, nStarState, nPoints };
				CMsgDataArray	msg;
				if(msg.Create(78, 4, setData))
					pUser->SendMsg(&msg);
			}
			else if(m_pInfo->dwData == 1)
			{
				long	nFound = 0, nPoints = 0;
				CItem* pItem = pUser->GetItem(m_pInfo->id);
				if(!pItem)
					return ;
				CBonusPointTypeData* pType = BonusPointTypeSet()->GetObj(pItem->GetInt(ITEMDATA_TYPE));
				if(pType)
				{
					nFound	= 1;
					nPoints	= pType->GetInt(2);
				}
				long	setData[2] = { nFound, nPoints };
				CMsgDataArray	msg;
				if(msg.Create(79, 2, setData))
					pUser->SendMsg(&msg);
			}
		}
		break;
	case 61:
		{
			CUserPtr pUser = UserManager()->GetUser(this);
			if(!pUser)
				return ;
			CNpc* pNpc = NULL;
			if(pUser->GetVipLevel() == 0)
			{
				if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_NPC, m_pInfo->idTarget, IPP_OF(pNpc)))
					return ;
			}
			OBJID	idErase = ID_NONE;
			CBonusPointTypeData* pType = NULL;
			if(m_pInfo->dwData == 0)
			{
				CEudemon* pEudemon = pUser->QueryEudemonByItemID(m_pInfo->id);
				if(!pEudemon)
					return ;
				if(!pEudemon->IsHaveOperatorAble(9))
					return ;
				if(pEudemon->IsRebornOrEvolved())
				{
					if(pEudemon->GetLev() != 1 && pEudemon->GetLev() < 50)
						return ;
					if(pEudemon->GetInt(EUD_STAR_LEV) > 700)
						return ;
				}
				pType = BonusPointTypeSet()->GetObj(pEudemon->GetItemType());
				if(!pType)
					return ;
				idErase	= pEudemon->GetItemID();
			}
			else if(m_pInfo->dwData == 1)
			{
				CItem* pItem = pUser->GetItem(m_pInfo->id);
				if(!pItem)
					return ;
				pType = BonusPointTypeSet()->GetObj(pItem->GetInt(ITEMDATA_TYPE));
				if(!pType)
					return ;
				idErase	= pItem->GetID();
			}
			else
				return ;
			pUser->EraseItem(idErase, SYNCHRO_TRUE, true);
			DWORD dwPoints = pType->GetInt(2);
			pUser->AddAttrib(_USERATTRIB_BONUSPOINT, dwPoints, SYNCHRO_TRUE);
			pUser->SendSysMsg("Congratulations! You gained %u points.", dwPoints);
		}
		break;
	case 100:
		{
			CEudemon* pEudemon = pUser->QueryEudemonByItemID(m_pInfo->id);
			if(!pEudemon || !pEudemon->IsAlive())
				return ;
			if(!pEudemon->IsHaveOperatorAble(8))
				return ;
			if(pEudemon->GetInt(EUD_REBORN_TIMES) > 5 || pEudemon->GetInt(EUD_DAMAGE_TYPE) == 5)
				return ;
			OBJID idEudType = pEudemon->GetItemType();
			OBJID idType = idEudType - idEudType % 10 + 10000;
			if(pUser->IsItemFull(idType, 0))
				return ;
			CEudExchgData* pData = EudExchgDataSet()->GetObj(idEudType);
			if(!pData)
				return ;
			int nCost = pData->GetInt(2);
			CHECK(nCost > 0);
			CUser::PAY_INFO	infoPay;
			memset(&infoPay, 0, sizeof(infoPay));
			infoPay.nKind	= 2;
			if(!pUser->CanPay(&infoPay, nCost))
				return ;
			infoPay.idUser	= pUser->GetID();
			infoPay.idData	= m_pInfo->id;
			infoPay.nCost	= nCost;
			infoPay.nPart15	= 20;
			infoPay.nPart16	= 4;
			infoPay.idEudType	= idEudType;
			if(!pUser->Pay(&infoPay))
				return ;
			ItemInfoStruct	info;
			CHECK(ItemType()->GetInfo(idType, &info));
			info.idOwner	= pUser->GetID();
			info.idPlayer	= pUser->GetID();
			info.nPosition	= pUser->QueryPackage()->GetItemPositionByType(idType);
			info.nIdent		&= ~1;
			if(infoPay.nKind == 1)
				info.ucMonopoly	|= 2;
			CItem* pEudItem = pEudemon->QueryItem();
			if(pEudItem)
				info.ucMonopoly	|= (pEudItem->GetStatus() & 3);
			CItem* pItem = pUser->AwardItem(&info, SYNCHRO_TRUE, true, 0);
			IF_OK(pItem)
			{
				pUser->EraseItem(pEudemon->GetItemID(), SYNCHRO_TRUE, true);
				pUser->SendSysMsg("You exchanged for %s.", pItem->GetTypeName());
			}
		}
		break;
	case 64:
		{
			CUserPtr pUser = UserManager()->GetUser(this);
			if(!pUser || !pUser->IsAlive())
				return ;
			if(pUser->GetLev() < 50)
				return ;
			CItem* pItem = pUser->GetItem(m_pInfo->id);
			if(!pItem)
				return ;
			CSkill* pSkill = pUser->QuerySkill();
			if(!pSkill)
				return ;
			DWORD nTrainType = (pItem->GetInt(ITEMDATA_TYPE) % 100 + 107600) * 10;
			CSkillData* pData = pSkill->QueryTrainSkill(nTrainType, true);
			if(!pData)
				return ;
			int nExp = 0, nUpLevTime = 0;
			if(pItem->IsType(ITEMTYPE_kind57))
			{
				if(pData->GetInt(3) >= 69)
					return ;
				nExp		= 4000;
				nUpLevTime	= 120;
			}
			else if(pItem->IsType(ITEMTYPE_kind58))
			{
				if(pData->GetInt(3) >= 99)
					return ;
				nExp		= 400;
				nUpLevTime	= 12;
			}
			else
				return ;
			pSkill->AddExp(nTrainType / 10 % 100 + 500, nExp);
			if(nUpLevTime > 0)
			{
				MK_UPLEV_INFO	stAdjust;
				IF_OK(pUser->CalcExpPointAdjust(nUpLevTime*UPLEVTIME_TO_POINT, &stAdjust))
					pUser->ApplyUplevInfo(&stAdjust);
				CItemTypeData* pType = ItemType()->QueryItemType((pItem->GetInt(ITEMDATA_TYPE) % 100 + 107100) * 10);
				if(pType)
				{
					if(pItem->IsType(ITEMTYPE_kind57))
						pUser->SendMessageBox("%s gave 4000 training exp for %s eudemons and EXP worth 0.2 Exp Balls.", pItem->GetStr(ITEMDATA_NAME), pType->GetStr(ITEMTYPEDATA_NAME));
					else
						pUser->SendMessageBox("%s gave 400 training exp for %s eudemons and EXP worth 0.02 Exp Balls.", pItem->GetStr(ITEMDATA_NAME), pType->GetStr(ITEMTYPEDATA_NAME));
				}
			}
			pUser->SpendItem(pItem, 1, 50, true);
		}
		break;
	case 65:
		{
			if(!pUser->IsAlive())
				return ;
			CItem* pItem = pUser->GetItem(m_pInfo->id);
			if(!pItem)
				return ;
			int nData = pItem->GetInt(ITEMDATA_DATA);
			if(!nData)
				return ;
			DWORD nTrainType = (nData*5 + 0x82208) * 2;
			CSkill* pSkill = pUser->QuerySkill();
			if(!pSkill)
				return ;
			CSkillData* pData = pSkill->QueryTrainSkill(nTrainType, true);
			if(!pData || pData->GetInt(3) >= 99)
				return ;
			pSkill->AddExp(nData, 4000);
			pUser->SendSysMsg("%s used Eudemon Training Notes. Training exp of %s eudemons rose by 4000.", pUser->GetName(), ItemType()->QueryItemType(nTrainType)->GetStr(ITEMTYPEDATA_NAME));
			pUser->SpendItem(pItem, 1, 50, true);
		}
		break;
	case 66:
		{
			if(!pUser->IsAlive())
				return ;
			CItem* pItem = pUser->GetItem(m_pInfo->id);
			if(!pItem || pItem->GetInt(ITEMDATA_DATA) != 0)
				return ;
			int nSkill = m_pInfo->dwData / 10 % 100 + 500;
			CSkill* pSkill = pUser->QuerySkill();
			if(!pSkill)
				return ;
			CSkillData* pData = pSkill->QuerySkill(nSkill);
			if(!pData || pData->GetInt(3) < 69)
				return ;
			pSkill->AddExp(nSkill, -10000);
			pItem->SetStr(ITEMDATA_FORGENAME, pUser->GetName(), _MAX_NAMESIZE, false);
			pItem->SetInt(ITEMDATA_DATA, nSkill, true);
			CMsgItemInfo	msg;
			IF_OK(msg.Create(pItem, ITEMINFO_UPDATE))
				pUser->SendMsg(&msg);
		}
		break;
	case 105:
		{
			CItem* pItem = pUser->GetItem(m_pInfo->dwData);
			if(!pItem || !pItem->IsType(ITEMTYPE_kind63))
				return ;
			CEudemon* pEudemon = pUser->QueryEudemonByItemID(m_pInfo->id);
			if(!pEudemon || !pEudemon->IsAlive() || !pEudemon->IsPart12())
				return ;
			if((pEudemon->GetInt(EUD_RELATIONSHIP) >> 1) & 1)
				return ;
			pUser->SpendItem(pItem, 1, 50, true);
			pEudemon->SetRelationBits(2, false);
		}
		break;
	case 106:
		{
			if(pUser->GetStatusMask() & 6)
				return ;
			CItem* pItem = pUser->GetItem(m_pInfo->dwData);
			if(!pItem || !pItem->IsType(ITEMTYPE_kind63))
				return ;
			CEudemon* pEudemon = pUser->QueryEudemonByItemID(m_pInfo->id);
			if(!pEudemon || !pEudemon->IsAlive() || !pEudemon->IsPart12())
				return ;
			if(!((pEudemon->GetInt(EUD_RELATIONSHIP) >> 1) & 1))
				return ;
			pUser->SpendItem(pItem, 1, 50, true);
			pEudemon->ClearRelationBits(2, false);
		}
		break;
	case 120:
		{
			CItem* pScroll = pUser->GetItem(m_pInfo->dwData);
			if(pScroll && !pScroll->IsType(ITEMTYPE_kind67))
				return ;
			CItem* pEquip = pUser->GetEquipItem(m_pInfo->id);
			if(!pEquip)
				pEquip	= pUser->GetItem(m_pInfo->id);
			if(!pEquip)
			{
				CUserStorage* pStorage = pUser->QueryUserStorage();	if(!pStorage)	return ;	pEquip	= pStorage->GetItemByID(m_pInfo->id);
				if(!pEquip)
					return ;
			}
			if(pEquip->IsPlunder())
				return ;
			if(!pEquip->IsType(ITEMTYPE_equipment) && !pEquip->IsType(ITEMTYPE_weapon))
				return ;
			if(pEquip->IsLockedStatus(1) || !pEquip->SetLockStatus(1))
				return ;
			if(pScroll)
				pUser->SpendItem(pScroll, 1, 50, true);
			CMsgItemInfo	msg;
			IF_OK(msg.Create(pEquip, ITEMINFO_UPDATE))
				pUser->SendMsg(&msg);
			CItemTypeData* pType = ItemType()->QueryItemType(pEquip->GetInt(ITEMDATA_TYPE));
			if(pType)
				pUser->SendSysMsg("You have bound %s! While bound, it cannot be traded, sold or dropped.", pType->GetStr(ITEMTYPEDATA_NAME));
		}
		break;
	case 121:
		{
			if(pUser->GetStatusMask() & 6)
				return ;
			CItem* pScroll = pUser->GetItem(m_pInfo->dwData);
			if(!pScroll || !pScroll->IsType(ITEMTYPE_kind68))
				return ;
			CItem* pEquip = pUser->GetEquipItem(m_pInfo->id);
			if(!pEquip)
				pEquip	= pUser->GetItem(m_pInfo->id);
			if(!pEquip)
				return ;
			if(pEquip->IsPlunder())
				return ;
			if(!pEquip->IsType(ITEMTYPE_equipment) && !pEquip->IsType(ITEMTYPE_weapon))
				return ;
			if(!pEquip->IsLockedStatus(1) || !pEquip->SetLockStatus(2))
				return ;
			pUser->SpendItem(pScroll, 1, 50, true);
			pEquip->SendInfo(pUser);
			SuspicionMgr()->CheckItemAction121(pUser, m_pInfo->id);
		}
		break;
	case 108:
		{
			CItem* pItem = pUser->GetItem(m_pInfo->dwData);
			if(!pItem || !pItem->IsType(ITEMTYPE_kind65))
				return ;
			CEudemon* pEudemon = pUser->QueryEudemonByItemID(m_pInfo->id);
			if(!pEudemon || pEudemon->GetInt(EUD_PLUNDER) != 0)
				return ;
			if((pEudemon->GetInt(EUD_RELATIONSHIP) >> 3) & 1)
			{
				pEudemon->SetInt(EUD_CONTRACT_TIME, 0, false);
				pEudemon->SynchroAttrib(53, 0);
				pUser->SpendItem(pItem, 1, 50, true);
			}
			else
			{
				pEudemon->SetRelationBits(8, false);
				pUser->SpendItem(pItem, 1, 50, true);
			}
		}
		break;
	case 109:
		{
			if(pUser->GetStatusMask() & 6)
				return ;
			CEudemon* pEudemon = pUser->QueryEudemonByItemID(m_pInfo->id);
			if(!pEudemon || !((pEudemon->GetInt(EUD_RELATIONSHIP) >> 3) & 1))
				return ;
			DWORD dwNow = ::TimeGet(TIME_MINUTE) / 100;
			if(pEudemon->GetContractTime() >= dwNow)
				return ;
			DWORD dwTime = ::TimeAddHour(dwNow, 120);
			pEudemon->SetInt(EUD_CONTRACT_TIME, dwTime, true);
			pEudemon->SynchroAttrib(53, dwTime);
			SuspicionMgr()->CheckItemAction109(pUser, m_pInfo->id);
		}
		break;
	case 119:
		{
			CEudemon* pEudemon = pUser->QueryEudemonByItemID(m_pInfo->id);
			if(!pEudemon || !((pEudemon->GetInt(EUD_RELATIONSHIP) >> 3) & 1))
				return ;
			pEudemon->SetInt(EUD_CONTRACT_TIME, 0, true);
			pEudemon->SynchroAttrib(53, 0);
		}
		break;
	case ITEMACT_GHOSTEXCHGEXP_BUYGHOSTGEM:
		{
			pUser->BuyGhostGem(m_pInfo->dwData);
		}
		break;
	case ITEMACT_GHOSTEXCHGEXP_UPLEV:
		{
			pUser->TryGhostExchangeAction();
		}
		break;
	case ITEMACT_QUERYMONEY:
		{
			CUser* pTarget = UserManager()->GetUser((OBJID)m_pInfo->id);
			if(!pTarget)
				return ;
			if(pTarget->GetAccountID() != pUser->GetAccountID() || !pTarget->IsSquareDealBusy() || pTarget->GetSubTradeTargetID() != pUser->GetID())
				return ;
			CMsgItem	msg;
			IF_OK(msg.CreateUint64(pTarget->GetID(), ITEMACT_QUERYMONEY, pTarget->GetMoney()))
				pUser->SendMsg(&msg);
		}
		break;
	case ITEMACT_QUERYEMONEY:
		{
			CUser* pTarget = UserManager()->GetUser((OBJID)m_pInfo->id);
			if(!pTarget)
				return ;
			if(pTarget->GetAccountID() != pUser->GetAccountID() || !pTarget->IsSquareDealBusy() || pTarget->GetSubTradeTargetID() != pUser->GetID())
				return ;
			CMsgItem	msg;
			IF_OK(msg.CreateUint64(pTarget->GetID(), ITEMACT_QUERYEMONEY, pTarget->GetEmoney()))
				pUser->SendMsg(&msg);
		}
		break;
	}
	}catch(...)
	{
		::LogSave("switch(MSGITEM) Action [%d], id [%u], data [%u] ", m_pInfo->usAction, m_pInfo->id, m_pInfo->dwData);
	}

#ifdef _MSGDEBUG
	::LogMsg("Process CMsgItem, id:%u", m_pInfo->id);
#endif
}
