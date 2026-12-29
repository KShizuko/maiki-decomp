#include "AllMsg.h"
#include "User.h"
#include "MapGroup.h"
#include "netmsg.h"
#include "ItemType.h"
#include "MapItem.h"
#include "Package.h"
#include "UserPackage.h"
#include "MsgItem.h"
#include "MsgItemInfo.h"
#include "MsgDataArray.h"
#include "UserEudPackage.h"
#include "UserHatchBatchPackage.h"
#include "BroodPackage.h"
#include "EudemonOfficial.h"
#include "Eudemon.h"
#include "CounterMgr.h"
#include "Magic.h"
#include "AutoPtr.h"
#include "RoleManager.h"
#include "GameAction.h"
#include "I_MDatabase.h"
extern I_MemDb*	g_pMemDb;
#undef	SAFE_RELEASEBYOWNER
#define	SAFE_RELEASEBYOWNER(ptr) { if(ptr){ try{ ptr->ReleaseByOwner(); }catch(...){ LOGERROR("CATCH: *** SAFE_RELEASE() crash! ***\n"); } ptr = 0; } }

const int	MINI_ADDLIFE_DRAG				= 100;
const int	STORAGE_NPC_ID					= 1005;
const int	_MINE_RANGE						= 1;

bool CUser::CreateAllItem(IDatabase* pDb)
{
	ASSERT(m_pPackage);

	if (!m_pPackage->Create(this, pDb))
	{
		return false;
	}

	CAutoPtr<IRecordset> pRes(g_pMemDb->GetRecordset(GetID(), 7));
	if(pRes)
	{
		for(int i = 0; i < pRes->RecordCount(); i++)
		{
			CItemPtr	pItem = CItem::CreateNew();
			if(pItem)
			{
				if(pItem->CreateByRes(pRes))
				{
					int nPosition = pItem->GetInt(ITEMDATA_POSITION);
					CItemPtr& refpEquip = GetEquipItemRef(nPosition);
					if(!refpEquip)
					{
						refpEquip = pItem;
						EquipMagicItem(pItem, nPosition);
					}
					else
					{
						char err[256];
						sprintf(err,"Found same position of user equip.The Item ID: %d",pItem->GetID());
						LOGWARNING(err);
						pItem->ReleaseByOwner();
					}
				}
				else
				{
					LOGERROR("Player[%s] can't load item[%u]", GetName(), pItem->GetID());
					pItem->ReleaseByOwner();
				}
			}

			pRes->MoveNext();
		}
	}

	UpdateWeight();
	return true;
}

bool CUser::CreateLostItemStorage()
{
	m_pLostItemStorage = CPackage::CreateNew();
	CHECKF(m_pLostItemStorage);
	CHECKF(m_pLostItemStorage->Create(_STORE_USERLOSTITEM_STORAGE, this->GetID(), this->GetID(), Database()));
	return true;
}

bool CUser::CreateHatchBatchPackage()
{
	m_pHatchBatchPackage = CUserHatchBatchPackage::CreateNew();
	CHECKF(m_pHatchBatchPackage);
	CAutoPtr<IRecordset> pRes(g_pMemDb->GetRecordset(GetID(), 24));
	return m_pHatchBatchPackage->Create(this, _STORE_USERHATCHBATCHPACKAGE, 50, Database(), pRes);
}

bool CUser::CreateEudBroodPack()
{
	m_pEudBroodPack = CBroodPackage::CreateNew();
	CHECKF(m_pEudBroodPack);
	CAutoPtr<IRecordset> pRes(g_pMemDb->GetRecordset(GetID(), 11));
	return m_pEudBroodPack->Create(this, _STORE_EUD_BROOD_PACKAGE, GetEudBroodPackSize(), Database(), pRes);
}

bool CUser::SetEudBroodPackSize(int nSize)
{
	CHECKF(m_pEudBroodPack);
	if(!m_pEudBroodPack->SetPackageSize(nSize))
		return false;
	SetAttrib(_USERATTRIB_EUDBROODPACKSIZE, nSize, SYNCHRO_TRUE);
	return true;
}

void CUser::SaveItemInfo()
{
	if(m_pHelmet)
		m_pHelmet->SaveInfo();
	if(m_pNecklace)
		m_pNecklace->SaveInfo();
	if(m_pArmor)
		m_pArmor->SaveInfo();
	if(m_pWeaponR)
		m_pWeaponR->SaveInfo();
	if(m_pWeaponL)
		m_pWeaponL->SaveInfo();
	if(m_pRingR)
		m_pRingR->SaveInfo();
	if(m_pRingL)
		m_pRingL->SaveInfo();
	if(m_pShoes)
		m_pShoes->SaveInfo();
	if(m_pMount)
		m_pMount->SaveInfo();
	if(m_pSprite)
		m_pSprite->SaveInfo();
	if (m_pMantle)
		m_pMantle->SaveInfo();
	if (m_pCoat)
		m_pCoat->SaveInfo();

	m_pPackage->SaveAllInfo();
}

void CUser::DeleteAllItem()
{
	SAFE_RELEASEBYOWNER(m_pHelmet);
	SAFE_RELEASEBYOWNER(m_pNecklace);
	SAFE_RELEASEBYOWNER(m_pArmor);
	SAFE_RELEASEBYOWNER(m_pWeaponR);
	SAFE_RELEASEBYOWNER(m_pWeaponL);
	SAFE_RELEASEBYOWNER(m_pRingR);
	SAFE_RELEASEBYOWNER(m_pRingL);
	SAFE_RELEASEBYOWNER(m_pShoes);
	SAFE_RELEASEBYOWNER(m_pMount);
	SAFE_RELEASEBYOWNER(m_pSprite);
	SAFE_RELEASEBYOWNER(m_pMantle);
	SAFE_RELEASEBYOWNER(m_pCoat);

	m_pPackage->ClearAll();

	UpdateWeight();
}

void CUser::SendAllItemInfo()
{
	if(m_pHelmet)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pHelmet, ITEMINFO_ADDITEM))
			this->SendMsg(&msg);
	}
	if(m_pNecklace)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pNecklace, ITEMINFO_ADDITEM))
			this->SendMsg(&msg);
	}
	if(m_pArmor)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pArmor, ITEMINFO_ADDITEM))
			this->SendMsg(&msg);
	}
	if(m_pWeaponR)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pWeaponR, ITEMINFO_ADDITEM))
			this->SendMsg(&msg);
	}
	if(m_pWeaponL)
	{
		{
		}
		{
			CMsgItemInfo	msg;
			if(msg.Create(m_pWeaponL, ITEMINFO_ADDITEM))
				this->SendMsg(&msg);
		}
	}
	if(m_pRingR)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pRingR, ITEMINFO_ADDITEM))
			this->SendMsg(&msg);
	}
	if(m_pRingL)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pRingL, ITEMINFO_ADDITEM))
			this->SendMsg(&msg);
	}
	if(m_pShoes)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pShoes, ITEMINFO_ADDITEM))
			this->SendMsg(&msg);
	}
	if(m_pMount)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pMount, ITEMINFO_ADDITEM))
			this->SendMsg(&msg);
	}
	if(m_pSprite)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pSprite, ITEMINFO_ADDITEM))
			this->SendMsg(&msg);
	}
	if(m_pMantle)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pMantle, ITEMINFO_ADDITEM))
			this->SendMsg(&msg);
	}
	if(m_pCoat)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pCoat, ITEMINFO_ADDITEM))
			this->SendMsg(&msg);
	}

	m_pPackage->SendAllItemInfo();
}

void CUser::SendAllEquipInfoTo(CUser* pRecv)
{
	CHECK(pRecv);

	if(m_pHelmet)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pHelmet, ITEMINFO_OTHERPLAYER_EQUIPMENT, GetID()))
			pRecv->SendMsg(&msg);
	}
	if(m_pNecklace)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pNecklace, ITEMINFO_OTHERPLAYER_EQUIPMENT, GetID()))
			pRecv->SendMsg(&msg);
	}
	if(m_pArmor)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pArmor, ITEMINFO_OTHERPLAYER_EQUIPMENT, GetID()))
			pRecv->SendMsg(&msg);
	}
	if(m_pWeaponR)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pWeaponR, ITEMINFO_OTHERPLAYER_EQUIPMENT, GetID()))
			pRecv->SendMsg(&msg);
	}
	if(m_pWeaponL)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pWeaponL, ITEMINFO_OTHERPLAYER_EQUIPMENT, GetID()))
			pRecv->SendMsg(&msg);
	}
	if(m_pRingR)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pRingR, ITEMINFO_OTHERPLAYER_EQUIPMENT, GetID()))
			pRecv->SendMsg(&msg);
	}
	if(m_pRingL)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pRingL, ITEMINFO_OTHERPLAYER_EQUIPMENT, GetID()))
			pRecv->SendMsg(&msg);
	}
	if(m_pShoes)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pShoes, ITEMINFO_OTHERPLAYER_EQUIPMENT, GetID()))
			pRecv->SendMsg(&msg);
	}
	if(m_pMount)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pMount, ITEMINFO_OTHERPLAYER_EQUIPMENT, GetID()))
			pRecv->SendMsg(&msg);
	}
	if(m_pSprite)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pSprite, ITEMINFO_OTHERPLAYER_EQUIPMENT, GetID()))
			pRecv->SendMsg(&msg);
	}
	if(m_pMantle)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pMantle, ITEMINFO_OTHERPLAYER_EQUIPMENT, GetID()))
			pRecv->SendMsg(&msg);
	}
	if(m_pCoat)
	{
		CMsgItemInfo	msg;
		if(msg.Create(m_pCoat, ITEMINFO_OTHERPLAYER_EQUIPMENT, GetID()))
			pRecv->SendMsg(&msg);
	}

	long bStatus = 0;
	if(QueryStatus(152))
		bStatus = 1;
	CMsgDataArray	msgData;
	long setData[6];
	setData[0] = GetID();
	setData[1] = GetLevTotal(0);
	setData[2] = bStatus;
	setData[3] = m_infoDefence.idBattleSource;
	setData[4] = m_infoDefence.nOfferBattle;
	setData[5] = GetMemberTitle();
	if(msgData.Create(71, 6, setData))
		pRecv->SendMsg(&msgData);

	char szMsg[1024];
	wsprintf(szMsg, "%s is looking your equipment and Eudemons up and down, a strange glint in their eyes.", pRecv->GetName());
	this->SendSysMsg(szMsg);

	if(IsSubUser() && QueryMainUserInfo())
	{
		SUBUSER_INFO* pMainInfo = QueryMainUserInfo();
		CMsgName	msgMain;
		IF_OK(msgMain.Create(NAMEACT_MAIN_USER_NAME, pMainInfo->szName, pMainInfo->id))
			pRecv->SendMsg(&msgMain);
	}
}

bool CUser::IsItemFull(OBJID idItemType, int nMk)
{
	CHECKF(m_pPackage);
	return m_pPackage->IsPackFull(idItemType, nMk);
}

bool CUser::IsPackFull(int nPosition)
{
	CHECKF(m_pPackage);
	return m_pPackage->IsPackFull(nPosition);
}

bool CUser::IsItemFull(ItemInfoStruct* pInfo)
{
	IF_NOT(pInfo)
		return true;

	if(!IsItemFull(pInfo->idType, 0))
		return false;

	if(CItem::IsCountable(pInfo->idType) && !CItem::IsNeedIdent(pInfo->nIdent) && pInfo->nAmount < pInfo->nAmountLimit)
	{
		CItem* pOther = FindCombineItem(pInfo->idType);
		if(pOther && pOther->GetInt(ITEMDATA_AMOUNT) + pInfo->nAmount <= pInfo->nAmountLimit)
			return false;
	}
	return true;
}

bool CUser::IsBackPackSpare(int nNum, int nPosition, int nWeight)
{
	CHECKF(m_pPackage);
	return m_pPackage->IsPackSpare(nNum, nPosition);
}

CItem* CUser::GetItem(OBJID idItem)
{
	CHECKF(m_pPackage);
	return m_pPackage->GetItem(idItem);
}

CItem* CUser::GetItemByType(OBJID idType)
{
	CHECKF(m_pPackage);
	return m_pPackage->GetItemByType(idType);
}

void CUser::GetItemsByType(vector<CItem*>& setItem, OBJID idType, int nPosition)
{
	CHECK(m_pPackage);
	m_pPackage->GetItemsByType(setItem, idType, nPosition);
}

CItem* CUser::GetTaskItem(LPCTSTR szItemName, bool bFlag)
{
	CHECKF(m_pPackage);
	return m_pPackage->GetTaskItem(szItemName, bFlag);
}

CItem* CUser::GetTaskItemByType(OBJID idType, int nAmount , bool bFlag)
{
	CHECKF(m_pPackage);
	return m_pPackage->GetTaskItemByType(idType, nAmount, bFlag);
}

CItem* CUser::FindSpaceTransSpell()
{
	CHECKF(m_pPackage);
	return m_pPackage->FindSpaceTransSpell();
}

CItem* CUser::GetEquipItem(OBJID idItem)
{
	if(m_pHelmet && m_pHelmet->GetID() == idItem)
		return m_pHelmet;
	else if(m_pNecklace && m_pNecklace->GetID() == idItem)
		return m_pNecklace;
	else if(m_pArmor && m_pArmor->GetID() == idItem)
		return m_pArmor;
	else if(m_pWeaponR && m_pWeaponR->GetID() == idItem)
		return m_pWeaponR;
	else if(m_pWeaponL && m_pWeaponL->GetID() == idItem)
		return m_pWeaponL;
	else if(m_pRingR && m_pRingR->GetID() == idItem)
		return m_pRingR;
	else if(m_pRingL && m_pRingL->GetID() == idItem)
		return m_pRingL;
	else if(m_pShoes && m_pShoes->GetID() == idItem)
		return m_pShoes;
	else if(m_pMount && m_pMount->GetID() == idItem)
		return m_pMount;
	else if(m_pSprite && m_pSprite->GetID() == idItem)
		return m_pSprite;
	else if(m_pMantle && m_pMantle->GetID() == idItem)
		return m_pMantle;
	else if(m_pCoat && m_pCoat->GetID() == idItem)
		return m_pCoat;

	return NULL;
}

CItem* CUser::GetEquipItemByPos(int nPosition)
{
	CItemPtr* ppEquip = this->GetEquipItemPtr(nPosition);
	if (!ppEquip)
		return NULL;

	return *ppEquip;
}

CItemPtr* CUser::GetEquipItemPtr(int nPosition)
{
	switch(nPosition)
	{
	case	ITEMPOSITION_HELMET:
		return &m_pHelmet;
	case	ITEMPOSITION_NECKLACE:
		return &m_pNecklace;
	case	ITEMPOSITION_ARMOR:
		return &m_pArmor;
	case	ITEMPOSITION_WEAPONR:
		return &m_pWeaponR;
	case	ITEMPOSITION_WEAPONL:
		return &m_pWeaponL;
	case	ITEMPOSITION_RINGR:
		return &m_pRingR;
	case	ITEMPOSITION_RINGL:
		return &m_pRingL;
	case	ITEMPOSITION_SHOES:
		return &m_pShoes;
	case	ITEMPOSITION_MOUNT:
		return &m_pMount;
	case	ITEMPOSITION_SPRITE:
		return &m_pSprite;
	case	ITEMPOSITION_MANTLE:
		return &m_pMantle;
	case	12:
		return &m_pCoat;
	}

	return NULL;
}

bool CUser::DelItem	(OBJID idItem, bool bSynchro)
{
	if (m_pPackage->DelItem(idItem))
	{
		if(bSynchro)
		{
			CMsgItem msg;
			if(msg.Create(idItem, ITEMACT_DROP, 0, GetID()))
				this->SendMsg(&msg);
		}
		return true;
	}
	else
		return false;
}

bool CUser::AddItem (CItem* pItem, bool bSynchro, bool bUpdate , int nFlag )
{
	CHECKF(pItem);

	if (pItem->GetInt(ITEMDATA_OWNERID) != GetID())
		pItem->SetInt(ITEMDATA_OWNERID, GetID());

	if (pItem->GetInt(ITEMDATA_PLAYERID) != GetID())
		pItem->SetInt(ITEMDATA_PLAYERID, GetID());

	if (!m_pPackage->AddItem(pItem, bUpdate))
		return false;

	if(bSynchro)
	{
		CMsgItemInfo msg;
		if(msg.Create(pItem, ITEMINFO_ADDITEM, ID_NONE, nFlag))
			this->SendMsg(&msg);
	}

	if(pItem->IsEudemon() && !QueryEudemonPackage()->IsFull())
		QueryEudemonPackage()->AddEudemonByItem(pItem);

	UpdateWeight();
	return true;
}

bool CUser::DelItemPt (OBJID idItem)
{
	if (m_pPackage->PopItem(idItem))
	{
		UpdateWeight();
		return true;
	}
	return false;
}

CItem* CUser::PopItem (OBJID idItem, bool bSynchro, bool bUpdate)
{
	CItemPtr pItem = m_pPackage->PopItem(idItem);
	if (pItem)
	{
		pItem->SetInt(ITEMDATA_OWNERID, ID_NONE, bUpdate);
		if(bSynchro)
		{
			CMsgItem msg;
			if(msg.Create(idItem, ITEMACT_DROP, 0, GetID()))
				this->SendMsg(&msg);
		}

		UpdateWeight();
		return pItem;
	}
	return NULL;
}

CItem* CUser::AwardItemByItem(CItem* pItem, bool bSynchro, bool bAutoCombine, int nMk)
{
	CHECKF(pItem);

	ItemInfoStruct info;
	pItem->GetInfo(&info);
	int nItemType = pItem->GetInt(ITEMDATA_TYPE);
	CItemTypeData* pType = ItemType()->QueryItemType(nItemType);
	CHECKF(pType);

	if(bAutoCombine && CItem::IsCountable(nItemType) && !CItem::IsNeedIdent(info.nIdent) && info.nAmount < info.nAmountLimit)
	{
		CItem* pOther = FindCombineItem(nItemType);
		if(pOther)
		{
			if(pOther->GetInt(ITEMDATA_AMOUNT) + info.nAmount > info.nAmountLimit
					&& m_pPackage->IsPackFull(pOther))
			{
				OBJID idOther = pOther->GetInt(ITEMDATA_TYPE);
				if(CItem::IsGhostGem(idOther))
					this->SendSysMsg(STR_GEMBAG_FULL);
				else if(CItem::IsEudemon(idOther) || CItem::IsEudemonEgg(idOther))
					this->SendSysMsg("Your eudemon bag is full and cannot hold more Eudemons.");
				else
					this->SendSysMsg(STR_ITEMBAG_FULL);
				ASSERT(!"AwardItemByItem check size");
				pItem->DeleteRecord();
				pItem->Release();
				return NULL;
			}

			CItem* pNew = CombineNewItem(pOther, &info, bSynchro);
			pItem->DeleteToCache();
			pItem->Release();
			return pNew;
		}
	}

	if(!AddItem(pItem, bSynchro, true, 0))
	{
		::LogSave("AddItem failed in CUser::AwardItemByItem.");
		pItem->DeleteRecord();
		pItem->ReleaseByOwner();
		return NULL;
	}
	return pItem;
}

CItem* CUser::AwardItem(int nItemType, bool bSynchro, bool bIdentOK , bool bAutoCombine , int nFlag)
{
	ItemInfoStruct info;
	CHECKF(ItemType()->GetInfo(nItemType, &info));
	if(CItem::IsType(nItemType, ITEMTYPE_kind53) && nItemType % 1000 == 0)
	{
		CItemTypeData* pType = ItemType()->QueryItemType(nItemType);
		if(pType)
			info.nData = pType->GetInt(ITEMTYPEDATA_MANA);
	}
	info.idOwner	= GetID();
	info.idPlayer	= GetID();
	info.nPosition	= this->QueryPackage()->GetItemPositionByType(nItemType);
	if(bIdentOK)
		info.nIdent	&= ~_ITEM_STATUS_NOT_IDENT;

	return AwardItem(&info, bSynchro, bAutoCombine, nFlag);
}

CItem* CUser::AwardItem(ItemInfoStruct* pInfo, bool bSynchro, bool bAutoCombine , int nFlag)
{
	CHECKF (pInfo);

	int nItemType = pInfo->idType;

	if(bAutoCombine && CItem::IsCountable(nItemType))
	{
		if(!CItem::IsNeedIdent(pInfo->nIdent) && pInfo->nAmount < pInfo->nAmountLimit)
		{
			CItem* pItem = FindCombineItem(nItemType);
			if(pItem)
			{
				if(pItem->GetInt(ITEMDATA_AMOUNT) + pInfo->nAmount > pInfo->nAmountLimit
						&& m_pPackage->IsPackFull(pItem))
				{
					if (pItem->IsGhostGem())
						this->SendSysMsg(STR_GEMBAG_FULL);
					else if (pItem->IsEudemon() || pItem->IsEudemonEgg())
						this->SendSysMsg("Your eudemon bag is full and cannot hold more Eudemons.");
					else
						this->SendSysMsg(STR_ITEMBAG_FULL);
					return NULL;
				}

				return CombineNewItem(pItem, pInfo, bSynchro);
			}
		}
	}

	if (IsItemFull(nItemType, 0))
	{
		if (CItem::IsGhostGem(nItemType))
			this->SendSysMsg(STR_GEMBAG_FULL);
		else if (CItem::IsType(nItemType, ITEMTYPE_eudemon) || CItem::IsType(nItemType, ITEMTYPE_eudemonEgg))
			this->SendSysMsg("Your eudemon bag is full and cannot hold more Eudemons.");
		else
			this->SendSysMsg(STR_ITEMBAG_FULL);
		return NULL;
	}

	CItemPtr pItem = CItem::CreateItemObj(pInfo);
	CHECKF(pItem);

	DEBUG_TRY
	if (!AddItem(pItem, bSynchro, true, nFlag))
	{
		::LogSave("AddItem failed in CUser::AwardItem.");
		pItem->DeleteRecord();
		pItem->ReleaseByOwner();
		return NULL;
	}
	DEBUG_CATCH("CUser::AwardItem AddItem")

	if(!pItem->IsEudemon() && nFlag != 1 && nFlag != 2)
		ItemLog(pItem, true);
	return pItem;
}

bool CUser::EraseItem(OBJID idItem, bool bSynchro, bool b3)
{
	CItemPtr pItem = m_pPackage->PopItem(idItem);
	if (pItem)
	{
		if(pItem->IsEudemon())
		{
			QueryEudemonOfficial()->DelEudemon(pItem->GetID());
			CEudemonData* pData = pItem->QueryEudemonData();
			if(pData && (pData->GetInt(EUDEMONDATA_REBORN_TIMES) > 0 || CEudemon::GetEvolveLevel(pItem) > 0))
				CounterMgr()->EudStarDownAll(pData->GetInt(EUDEMONDATA_ITEM_TYPE), pData->GetInt(EUDEMONDATA_STAR_LEV)/100);
		}
		pItem->DeleteToCache();
		pItem->ReleaseByOwner();

		if(bSynchro)
		{
			CMsgItem msg;
			if(msg.Create(idItem, ITEMACT_DROP, 0, GetID()))
				this->SendMsg(&msg);
		}

		UpdateWeight();
		return true;
	}
	else
		return false;
}

bool CUser::EraseEquip(int nPosition, bool bSynchro)
{
	CItemPtr& refpEquip = GetEquipItemRef(nPosition);
	CHECKF(refpEquip);

	OBJID idItem = refpEquip->GetID();
	refpEquip->DeleteToCache();
	refpEquip->ReleaseByOwner();
	refpEquip = NULL;

	if(bSynchro)
	{
		CMsgItem msg;
		if(msg.Create(idItem, ITEMACT_DROPEQUIPMENT, nPosition))
			this->SendMsg(&msg);

		if(nPosition == ITEMPOSITION_HELMET
				|| nPosition == ITEMPOSITION_ARMOR
				|| nPosition == ITEMPOSITION_WEAPONR
				|| nPosition == ITEMPOSITION_WEAPONL
				|| nPosition == ITEMPOSITION_MANTLE )
		{
			CMsgPlayer msgPlayer;
			if (msgPlayer.Create(this->QueryRole()))
				this->BroadcastRoomMsg(&msgPlayer, EXCLUDE_SELF);
		}
	}

	UpdateWeight();
	return true;
}

bool CUser::EquipItem(CItem* pItem, int nPosition, bool bSynchro)
{
	CHECKF(pItem);

	if (QueryMagic())
		QueryMagic()->AbortMagic();

	OBJID idItem = pItem->GetID();
	if (!this->TryItem(idItem, nPosition, true))
		return false;

	int nOldMaxMana = GetMaxMana();
	if(nPosition >= ITEMPOSITION_PACK_BEGIN && nPosition < ITEMPOSITION_PACK_END)
	{
		if (this->IsWing())
			return false;

		if(pItem->IsHelmet())
		{
			nPosition	= ITEMPOSITION_HELMET;
		}
		else if(pItem->IsNecklace())
		{
			nPosition	= ITEMPOSITION_NECKLACE;
		}
		else if(pItem->IsArmor())
		{
			nPosition	= ITEMPOSITION_ARMOR;
		}
		else if(pItem->IsHoldEnable())
		{
			if(pItem->IsArrowSort())
			{
				nPosition	= ITEMPOSITION_WEAPONL;
			}
			else if(pItem->IsWeapon2())
			{
				nPosition	= ITEMPOSITION_WEAPONR;
			}
			else if(pItem->IsWeapon1() && (!m_pWeaponR || m_pWeaponL))
			{
				nPosition	= ITEMPOSITION_WEAPONR;
			}
			else
			{
				nPosition	= ITEMPOSITION_WEAPONL;
			}
		}
		else if(pItem->IsRing())
		{
			nPosition	= ITEMPOSITION_RINGR;
		}
		else if (pItem->IsBangle())
		{
			nPosition	= ITEMPOSITION_RINGL;
		}
		else if(pItem->IsShoes())
		{
			nPosition	= ITEMPOSITION_SHOES;
		}
		else if(pItem->IsMount())
		{
			nPosition	= ITEMPOSITION_MOUNT;
		}
		else if(pItem->IsSprite())
		{
			nPosition	= ITEMPOSITION_SPRITE;
		}
		else if(pItem->IsMantle())
		{
			nPosition	= ITEMPOSITION_MANTLE;
		}
		else if(pItem->IsType(ITEMTYPE_kind40) || pItem->IsType(ITEMTYPE_kind47))
		{
			nPosition	= 12;
		}
	}

	if(pItem->IsType(ITEMTYPE_kind40) && IsExpBallRefineFull())
	{
		this->SendSysMsg("You have charged many Exp Balls today and cannot equip more. Please try again tomorrow.");
		return false;
	}

	CHECKF(DelItemPt(idItem));
	bool	bRet	= false;
	switch(nPosition)
	{
	case	ITEMPOSITION_HELMET:
		{
			if(pItem->IsHelmet())
			{
				UnEquipOnly(nPosition);
				m_pHelmet = pItem;
				pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_HELMET);
				bRet	= true;
			}
		}
		break;
	case	ITEMPOSITION_NECKLACE:
		{
			if(pItem->IsNecklace())
			{
				UnEquipOnly(nPosition);
				m_pNecklace = pItem;
				pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_NECKLACE);
				bRet	= true;
			}
		}
		break;
	case	ITEMPOSITION_ARMOR:
		{
			if(pItem->IsArmor())
			{
				UnEquipOnly(nPosition);
				m_pArmor = pItem;
				pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_ARMOR);
				bRet	= true;
			}
		}
		break;
	case	ITEMPOSITION_WEAPONR:
		{
			if(pItem->IsHoldEnable())
			{
				if(pItem->IsWeapon2())
				{
					if(!( m_pWeaponR && m_pWeaponL && !IsBackPackSpare(2, ITEMPOSITION_BACKPACK, 0) ))
					{
						UnEquipOnly(ITEMPOSITION_WEAPONR);
						if(m_pWeaponL && !(m_pWeaponL->IsArrow() && pItem->IsBow() || m_pWeaponL->IsDart() && pItem->IsCrossBow()))
							UnEquipOnly(ITEMPOSITION_WEAPONL);

						m_pWeaponR = pItem;
						pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_WEAPONR);
						bRet	= true;
					}
				}
				else if(pItem->IsWeapon1())
				{
					if(!(m_pWeaponL && (m_pWeaponL->IsArrow() || m_pWeaponL->IsDart()) && !IsBackPackSpare(2, ITEMPOSITION_BACKPACK, 0) ))
					{
						UnEquipOnly(ITEMPOSITION_WEAPONR);
						if(m_pWeaponL && m_pWeaponL->IsArrowSort())
							UnEquipOnly(ITEMPOSITION_WEAPONL);

						m_pWeaponR = pItem;
						pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_WEAPONR);
						bRet	= true;
					}
				}
			}
		}
		break;
	case	ITEMPOSITION_WEAPONL:
		{
			if(pItem->IsHoldEnable())
			{
				if(m_pWeaponR)
				{
					if( m_pWeaponR->IsWeapon1() && (pItem->IsWeapon1()||pItem->IsShield())
						|| m_pWeaponR->IsBow() && pItem->IsArrow() || m_pWeaponR->IsCrossBow() && pItem->IsDart() )
					{
						UnEquipOnly(nPosition);
						m_pWeaponL = pItem;
						pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_WEAPONL);
						UnequipMagicItem(ITEMPOSITION_WEAPONL);
						bRet	= true;
					}
				}
			}
		}
		break;
	case	ITEMPOSITION_RINGR:
		{
			if(pItem->IsRing())
			{
				UnEquipOnly(nPosition);
				m_pRingR = pItem;
				pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_RINGR);
				bRet	= true;
			}
		}
		break;
	case	ITEMPOSITION_RINGL:
		{
			if(pItem->IsBangle())
			{
				UnEquipOnly(nPosition);
				m_pRingL = pItem;
				pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_RINGL);
				bRet	= true;
			}
		}
		break;
	case	ITEMPOSITION_SHOES:
		{
			if(pItem->IsShoes())
			{
				UnEquipOnly(nPosition);
				m_pShoes = pItem;
				pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_SHOES);
				bRet	= true;
			}
		}
		break;
	case	ITEMPOSITION_MOUNT:
		{
			if(pItem->IsMount())
			{
				UnEquipOnly(nPosition);
				m_pMount = pItem;
				pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_MOUNT);
				int nSpeed = pItem->GetInt(ITEMDATA_ATKSPEED);
				if(nSpeed < 1)
					nSpeed = 1;
				else if(nSpeed > 255)
					nSpeed = 255;
				CMsgUserAttrib	msgAttrib;
				if(msgAttrib.Create(GetID(), _USERATTRIB_SPEED, nSpeed))
					this->SendMsg(&msgAttrib);
				bRet	= true;
			}
		}
		break;
	case	ITEMPOSITION_SPRITE:
		{
			if (pItem->IsSprite())
			{
				UnEquipOnly(nPosition);
				m_pSprite = pItem;
				pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_SPRITE);
				bRet	= true;
			}
		}
		break;
	case	ITEMPOSITION_MANTLE:
		{
			if (pItem->IsMantle())
			{
				UnEquipOnly(nPosition);
				m_pMantle = pItem;
				pItem->SetInt(ITEMDATA_POSITION, ITEMPOSITION_MANTLE);
				bRet	= true;
			}
		}
		break;
	case	12:
		{
			if (pItem->IsType(ITEMTYPE_kind40) || pItem->IsType(ITEMTYPE_kind47))
			{
				UnEquipOnly(nPosition);
				m_pCoat = pItem;
				pItem->SetInt(ITEMDATA_POSITION, 12);
				bRet	= true;
			}
		}
		break;
	default:
		ASSERT(!"switch");
	}
	if(!bRet)
		AddItem(pItem, SYNCHRO_FALSE);

	if(bRet)
	{
		if(pItem->GetWarGhostLevel()==MAX_LEVEL_WARLEVEL-1)
			UpdateEquipmentExp_Startup(nPosition,EQUIPMENT_EXP_ADD_SECS_AFTER9);
		else if(pItem->GetWarGhostLevel()<MAX_LEVEL_WARLEVEL-1)
			UpdateEquipmentExp_Startup(nPosition,EQUIPMENT_EXP_ADD_SECS);

		if(bSynchro)
		{
			CMsgItem msg;
			if(msg.Create(idItem, ITEMACT_EQUIP, nPosition))
				this->SendMsg(&msg);

			if(nPosition == ITEMPOSITION_HELMET
					|| nPosition == ITEMPOSITION_ARMOR
					|| nPosition == ITEMPOSITION_WEAPONR
					|| nPosition == ITEMPOSITION_WEAPONL
					|| nPosition == ITEMPOSITION_MANTLE
					|| nPosition == ITEMPOSITION_MOUNT
					|| nPosition == 12 )
			{
				CMsgPlayer msgPlayer;
				if (msgPlayer.Create(this->QueryRole()))
					this->BroadcastRoomMsg(&msgPlayer, EXCLUDE_SELF);
			}

			if((nPosition == ITEMPOSITION_HELMET || nPosition == ITEMPOSITION_NECKLACE || nPosition == ITEMPOSITION_ARMOR
					|| nPosition == ITEMPOSITION_WEAPONR || nPosition == ITEMPOSITION_RINGL || nPosition == ITEMPOSITION_SHOES)
					&& GetEquipMinQuality() == 4)
			{
				CMsgAction msgAction;
				if(msgAction.Create(GetID(), GetPosX(), GetPosY(), GetDir(), 150, 0))
					this->BroadcastRoomMsg(&msgAction, INCLUDE_SELF);
			}
		}

		CalcFightRate();
		EquipMagicItem(pItem, nPosition);
		if(pItem->GetLife())
			UpdateMaxLife(true);
		if(GetMaxMana() != nOldMaxMana)
			SynchroMaxMana();
		if(nPosition == ITEMPOSITION_HELMET || nPosition == ITEMPOSITION_NECKLACE || nPosition == ITEMPOSITION_ARMOR
				|| nPosition == ITEMPOSITION_WEAPONR || nPosition == ITEMPOSITION_RINGL || nPosition == ITEMPOSITION_SHOES)
		{
			BATTLECHANGE_INFO info = { pItem, NULL, 2 };
			UpdateBattleValue(&info);
		}
		return true;
	}
	else
	{
		return false;
	}
}

bool CUser::TryItem(OBJID idItem, int nPosition, bool bCheckPlunder)
{
	CItemPtr pItem = GetItem(idItem);
	if(!pItem)
		return false;

	if (bCheckPlunder && !pItem->IsEudemon() && !pItem->IsEquipment() && !pItem->IsArrowSort() && !pItem->IsSprite()
			&& !pItem->IsType(ITEMTYPE_kind40) && !pItem->IsType(ITEMTYPE_kind47) && pItem->IsPlunder())
		return false;

	if (pItem->IsTaskItem())
		return false;

	if (pItem->GetInt(ITEMDATA_REQ_LEVEL) && pItem->GetInt(ITEMDATA_REQ_LEVEL) > GetLev())
		return false;

	if (pItem->IsNeedIdent())
		return false;

	if (pItem->GetInt(ITEMDATA_REQ_SEX) &&
			(pItem->GetInt(ITEMDATA_REQ_SEX) & (1<<(GetSex()-1))) == 0)
		return false;

	if(pItem->IsMount())
	{
		if(pItem->GetInt(ITEMDATA_AMOUNT) == 0)
			return false;
		if(GetNobilityRank() < pItem->GetInt(ITEMDATA_TYPE) % 10)
			return false;
	}

	if(this->GetMetempsychosis() && GetLev() >= 70)
		return true;

	if (pItem->GetInt(ITEMDATA_REQ_PROF) != 0)
	{
		int nRequireProfSort	= (pItem->GetInt(ITEMDATA_REQ_PROF)%1000)/10;
		int nRequireProfLevel	= pItem->GetInt(ITEMDATA_REQ_PROF)%10;

		int nProfSort  = this->GetProfessionSort();
		int nProfLevel = this->GetProfessionLevel();
		if (nRequireProfSort == 19)
		{
			if (nProfSort < 10)
				return false;
			else
			{
				if (ITEMPOSITION_WEAPONL == nPosition)
					return false;
			}
		}
		else
		{
			if (nRequireProfSort != nProfSort)
				return false;
		}

		if (nProfLevel < nRequireProfLevel)
			return false;
	}

	if ((pItem->GetInt(ITEMDATA_REQ_FORCE) && pItem->GetInt(ITEMDATA_REQ_FORCE) > GetForce())
		|| (pItem->GetInt(ITEMDATA_REQ_DEX) && pItem->GetInt(ITEMDATA_REQ_DEX) > GetDex())
		|| (pItem->GetInt(ITEMDATA_REQ_HEALTH) && pItem->GetInt(ITEMDATA_REQ_HEALTH) > GetHealth())
		|| (pItem->GetInt(ITEMDATA_REQ_SOUL) && pItem->GetInt(ITEMDATA_REQ_SOUL) > GetSoul()))
	{
		return false;
	}

	return true;
}

bool CUser::ChkUseItem(CItem* pItem, IRole* pTarget)
{
	CHECKF (pItem);
	CHECKF (pTarget);

	USHORT	usTarget = pItem->GetInt(ITEMDATA_TARGET);
	if (usTarget == TARGET_NONE)
	{
		if (pTarget->GetID() == this->GetID())
			return true;
		else
			return false;
	}

	if (usTarget&TARGET_FORBIDDEN)
		return false;

	CUser* pUser = NULL;
	if (pTarget->QueryObj(OBJ_USER, IPP_OF(pUser)))
	{
		if ((usTarget&TARGET_SELF) && pUser->GetID() != this->GetID()
			|| (usTarget&TARGET_OTHERS) && pUser->GetID() == this->GetID())
			return false;

		if (((usTarget&TARGET_BODY) && pUser->IsAlive())
			|| (!(usTarget&TARGET_BODY) && !pUser->IsAlive()))
			return false;
	}
	else
	{
		CMonster* pMonster = NULL;
		if (!pTarget->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
			return false;

		if (!((usTarget&TARGET_MONSTER) && pMonster->IsMonster())
			&& !((usTarget&TARGET_EUDEMON) && pMonster->IsEudemon()))
			return false;

		CUser* pOwner = pMonster->QueryOwnerUser();
		if (pOwner)
		{
			if ((usTarget&TARGET_SELF) && pOwner->GetID() != this->GetID()
				|| (usTarget&TARGET_OTHERS) && pOwner->GetID() == this->GetID())
				return false;
		}

	}

	return true;
}

bool CUser::UseItem(OBJID idItem, int nPosition, bool bSynchro)
{
	if (!this->TryItem(idItem, nPosition, true))
		return false;

	CItemPtr pItem = GetItem(idItem);
	if(!pItem)
		return false;

	if (!ChkUseItem(pItem, this->QueryRole()))
		return false;

	if(pItem->IsActionItem() || pItem->IsGameCard() || pItem->IsType(ITEMTYPE_kind45))
	{
		ClearTaskID();
		SetTaskNpcID(ID_NONE);
		SetTaskItemID(pItem->GetID());
		GameAction()->ProcessAction(pItem->GetInt(ITEMDATA_ACTION), this, NULL, pItem);
		return true;
	}
	else if(pItem->IsEquipEnable() || pItem->IsType(ITEMTYPE_kind40) || pItem->IsType(ITEMTYPE_kind47))
		return EquipItem(pItem, nPosition, bSynchro);
	else if(pItem->IsEatEnable())
	{
		int	nAddLife	= pItem->GetInt(ITEMDATA_LIFE);
		int	nAddMana	= pItem->GetInt(ITEMDATA_MANA);
		int	nAddSoul	= pItem->GetInt(ITEMDATA_SOUL_VALUE);

		if(QueryStatus(164) && (nAddLife > 0 || nAddMana > 0 || nAddSoul > 0))
		{
			this->SendSysMsg("You cannot use recovery potions while transformed into the Demon Dragon!");
			return false;
		}
		if(nAddSoul > 0 && GetEnergy() >= GetMaxEnergy())
			return false;

		DEBUG_TRY
		int nTimes = pItem->GetInt(ITEMDATA_ATKSPEED);
		IF_NOT(SpendItem(pItem))
			return false;

		if(nAddLife > 0)
		{
			int nFirstAdd	= (nTimes<2) ? nAddLife : 2*nAddLife/(nTimes+1);
			int nNextAdd	= (nTimes>=2) ? (nAddLife - nFirstAdd) / (nTimes - 1) : 0;
			int nLastAdd	= nAddLife - nFirstAdd;
			if (nTimes > 2)
				nLastAdd -= nNextAdd*(nTimes - 2);

			typedef std::vector<int>	ADDLIFE_LIST;
			ADDLIFE_LIST	setAddLife;
			if (m_setSlowHealUp2Life.Size() == 0)
			{
				AddAttrib(_USERATTRIB_LIFE, nFirstAdd, SYNCHRO_TRUE);
			}
			else
				setAddLife.push_back(nFirstAdd);
			if (nNextAdd > 0)
			{
				for (int i=1; i<nTimes-1; i++)
					setAddLife.push_back(nNextAdd);
			}
			if (nLastAdd > 0)
				setAddLife.push_back(nLastAdd);

			int nMinNum = __min(setAddLife.size(), m_setSlowHealUp2Life.Size());
			int i;
			for (i=0; i<nMinNum; i++)
			{
				if (setAddLife[i] > m_setSlowHealUp2Life[i])
					m_setSlowHealUp2Life[i] = setAddLife[i];
			}
			for (i=nMinNum; i<setAddLife.size(); i++)
				m_setSlowHealUp2Life.Push(setAddLife[i]);

			m_tSlowHealLife.Update();

			{
				if((IsCheater(_TYPE_WS)||IsCheater(_TYPE_FY)) && IsCheater(_TYPE_USE_LIFE) && ::RandGet(3)==0)
					KickoutCheat(_TYPE_USE_LIFE);
			}
		}
		else if (nAddLife < 0)
		{
			AddAttrib(_USERATTRIB_LIFE, nAddLife, SYNCHRO_TRUE);
		}

		if(nAddMana > 0)
		{
			int nFirstAdd	= (nTimes<2) ? nAddMana : 2*nAddMana/(nTimes+1);
			int nNextAdd	= (nTimes>=2) ? (nAddMana - nFirstAdd) / (nTimes - 1) : 0;
			int nLastAdd	= nAddMana - nFirstAdd;
			if (nTimes > 2)
				nLastAdd -= nNextAdd*(nTimes - 2);

			typedef std::vector<int>	ADDMANA_LIST;
			ADDMANA_LIST	setAddMana;
			if (m_setSlowHealUp2Mana.Size() == 0)
			{
				AddAttrib(_USERATTRIB_MANA, nFirstAdd, SYNCHRO_TRUE);
			}
			else
				setAddMana.push_back(nFirstAdd);
			if (nNextAdd > 0)
			{
				for (int i=1; i<nTimes-1; i++)
					setAddMana.push_back(nNextAdd);
			}
			if (nLastAdd > 0)
				setAddMana.push_back(nLastAdd);

			int nMinNum = __min(setAddMana.size(), m_setSlowHealUp2Mana.Size());
			int i;
			for (i=0; i<nMinNum; i++)
			{
				if (setAddMana[i] > m_setSlowHealUp2Mana[i])
					m_setSlowHealUp2Mana[i] = setAddMana[i];
			}
			for (i=nMinNum; i<setAddMana.size(); i++)
				m_setSlowHealUp2Mana.Push(setAddMana[i]);

			m_tSlowHealMana.Update();

			{
				if((IsCheater(_TYPE_WS)||IsCheater(_TYPE_FY)) && IsCheater(_TYPE_USE_MANA) && ::RandGet(3)==0)
					KickoutCheat(_TYPE_USE_MANA);
			}
		}
		else if (nAddMana < 0)
		{
			AddAttrib(_USERATTRIB_MANA, nAddMana, SYNCHRO_TRUE);
		}

		if(nAddSoul > 0)
		{
			int nFirstAdd	= (nTimes<2) ? nAddSoul : 2*nAddSoul/(nTimes+1);
			int nNextAdd	= (nTimes>=2) ? (nAddSoul - nFirstAdd) / (nTimes - 1) : 0;
			int nLastAdd	= nAddSoul - nFirstAdd;
			if (nTimes > 2)
				nLastAdd -= nNextAdd*(nTimes - 2);

			typedef std::vector<int>	ADDSOUL_LIST;
			ADDSOUL_LIST	setAddSoul;
			if (m_setSlowHealUp2Soul.Size() == 0)
			{
				AddAttrib(_USERATTRIB_SOUL_VALUE, nFirstAdd, SYNCHRO_TRUE);
			}
			else
				setAddSoul.push_back(nFirstAdd);
			if (nNextAdd > 0)
			{
				for (int i=1; i<nTimes-1; i++)
					setAddSoul.push_back(nNextAdd);
			}
			if (nLastAdd > 0)
				setAddSoul.push_back(nLastAdd);

			int nMinNum = __min(setAddSoul.size(), m_setSlowHealUp2Soul.Size());	int i;
			for (i=0; i<nMinNum; i++)
			{
				if (setAddSoul[i] > m_setSlowHealUp2Soul[i])
					m_setSlowHealUp2Soul[i] = setAddSoul[i];
			}
			for (i=nMinNum; i<setAddSoul.size(); i++)
				m_setSlowHealUp2Soul.Push(setAddSoul[i]);

			m_tSlowHealSoul.Update();

			CMsgName	msg;
			IF_OK(msg.CreateHead(NAMEACT_USE_SOUL_VALUE_ITEM_OK, 0))
				this->SendMsg(&msg);

			{
				if((IsCheater(_TYPE_WS)||IsCheater(_TYPE_FY)) && IsCheater(_TYPE_USE_SOUL) && ::RandGet(3)==0)
					KickoutCheat(_TYPE_USE_SOUL);
			}
		}
		else if (nAddSoul < 0)
		{
			AddAttrib(_USERATTRIB_SOUL_VALUE, nAddSoul, SYNCHRO_TRUE);
		}
		DEBUG_CATCH("UseItem")

		UpdateWeight();
		return true;
	}
	else if(pItem->IsType(ITEMTYPE_kind53) && pItem->GetInt(ITEMDATA_TYPE) % 1000 == 0)
	{
		int nCharge = pItem->GetInt(ITEMDATA_DATA);
		int nAdd = 0;
		bool bDone = false;
		bool bRecover = false;
		DEBUG_TRY
		if(nCharge > 0)
		{
			int nMana = GetMana();
			int nMaxMana = GetMaxMana();
			if(nMana <= nMaxMana/2)
				nAdd = __min(nMaxMana - nMana, nCharge);
			if(nAdd >= nMaxMana/2)
				bRecover = true;
		}
		nCharge -= nAdd;
		if(nAdd > 0)
		{
			AddAttrib(_USERATTRIB_MANA, nAdd, SYNCHRO_TRUE);
			bDone = true;
			this->SendSysMsg(bRecover ? "Your mana was restored automatically by %s." : "Your %s has run out of energy.", pItem->GetStr(ITEMDATA_NAME));
		}
		if(nCharge > 0)
		{
			if(nAdd > 0)
			{
				pItem->SetInt(ITEMDATA_DATA, nCharge, true);
				CMsgItemInfo msg;
				IF_OK(msg.Create(pItem))
					this->SendMsg(&msg);
			}
		}
		else
		{
			IF_NOT(SpendItem(pItem))
			{
				pItem->SetInt(ITEMDATA_DATA, 0, true);
				CMsgItemInfo msg;
				IF_OK(msg.Create(pItem))
					this->SendMsg(&msg);
			}
		}
		DEBUG_CATCH("Auto recover mana")
		return bDone;
	}

	return false;
}

bool CUser::UseItemTo(OBJID idTarget, OBJID idItem)
{
	if (idTarget == ID_NONE)
		return false;

	if (!this->TryItem(idItem, ITEMPOSITION_GHOSTGEM_PACK, true))
		return false;

	CItemPtr pItem = GetItem(idItem);
	if(!pItem)
		return false;

	IRole* pTarget = RoleManager()->QueryRole(idTarget);
	if (!pTarget)
		return false;

	if (!ChkUseItem(pItem, pTarget))
		return false;

	IF_OK(pItem->IsActionItem())
	{
		SetTaskItemID(pItem->GetID());
		GameAction()->ProcessAction(pItem->GetInt(ITEMDATA_ACTION), this, pTarget, pItem);
		return true;
	}

	return false;
}

bool CUser::UseItemToItem(OBJID idTargetItem, OBJID idItem)
{
	if (idTargetItem == ID_NONE || idItem == ID_NONE)
		return false;

	if (!this->TryItem(idItem, ITEMPOSITION_GHOSTGEM_PACK, true))
		return false;

	CItemPtr pItem = GetItem(idItem);
	CItemPtr pTarget = GetItem(idTargetItem);
	if(!pItem || !pTarget)
		return false;

	IF_OK(pItem->IsActionItem())
	{
		SetTaskItemID(pItem->GetID());
		GameAction()->ProcessAction(pItem->GetInt(ITEMDATA_ACTION), this, NULL, pItem, NULL, (DWORD)pTarget);
		return true;
	}

	return false;
}

bool CUser::UseItemWithText(OBJID idItem, LPCTSTR szText)
{
	if (!szText || strlen(szText) > 15)	return false;

	if (!::TalkStrCheck((char*)szText, true))
	{
		this->SendSysMsg("The message contains illegal characters!");
		return false;
	}

	if (!this->TryItem(idItem, ITEMPOSITION_BACKPACK, true))
		return false;

	CItemPtr pItem = GetItem(idItem);
	if(!pItem)	return false;

	IF_OK(pItem->IsActionItem())
	{
		SetTaskItemID(pItem->GetID());
		GameAction()->ProcessAction(pItem->GetInt(ITEMDATA_ACTION), this, NULL, pItem, szText);
		return true;
	}

	return false;
}

bool CUser::UnEquipItem(int nPosition, bool bSynchro)
{
	if(!( nPosition >= ITEMPOSITION_EQUIPBEGIN && nPosition < ITEMPOSITION_EQUIPEND ))
		return false;

	if (QueryMagic())
		QueryMagic()->AbortMagic();

	CItem* pEquip = GetEquipItemByPos(nPosition);
	if(!pEquip)
		return false;

	if(nPosition == ITEMPOSITION_WEAPONR && m_pWeaponL && (m_pWeaponL->IsShield() || m_pWeaponL->IsArrowSort()))
	{
		if(!IsBackPackSpare(2, ITEMPOSITION_BACKPACK, 0))
			return false;
	}
	else
	{
		if(!IsBackPackSpare(1, ITEMPOSITION_BACKPACK, 0))
		{
			if(pEquip->IsType(ITEMTYPE_kind47))
				this->SendSysMsg(STR_ITEMBAG_FULL);
			return false;
		}
	}

	int nOldMaxMana = GetMaxMana();
	CItemPtr pItem = UnEquipOnly(nPosition);
	CHECKF(pItem);

	if(nPosition == ITEMPOSITION_MOUNT)
	{
		int nSpeed = AdjustSpeed(m_data.m_Info.usSpeed);
		if(nSpeed < 1)
			nSpeed = 1;
		else if(nSpeed > 255)
			nSpeed = 255;
		CMsgUserAttrib	msgAttrib;
		if(msgAttrib.Create(GetID(), _USERATTRIB_SPEED, nSpeed))
			this->SendMsg(&msgAttrib);
	}

	UpdateEquipmentExp_Stop(nPosition);

	if(!m_pWeaponR && m_pWeaponL)
	{
		if(m_pWeaponL->IsWeapon1())
		{
			m_pWeaponR = m_pWeaponL;
			m_pWeaponL = NULL;
		}
		else if(m_pWeaponL->IsShield() || m_pWeaponL->IsArrowSort())
		{
			UnEquipOnly(ITEMPOSITION_WEAPONL);
		}
	}

	if(bSynchro)
	{
		CMsgItem msg;
		if(msg.Create(pItem->GetID(), ITEMACT_UNEQUIP, nPosition))
			this->SendMsg(&msg);

		if(nPosition == ITEMPOSITION_HELMET
				|| nPosition == ITEMPOSITION_ARMOR
				|| nPosition == ITEMPOSITION_WEAPONR
				|| nPosition == ITEMPOSITION_WEAPONL
				|| nPosition == ITEMPOSITION_MANTLE
				|| nPosition == ITEMPOSITION_MOUNT
				|| nPosition == 12 && pItem->IsType(ITEMTYPE_kind47) )
		{
			CMsgPlayer msgPlayer;
			if (msgPlayer.Create(this->QueryRole()))
				this->BroadcastRoomMsg(&msgPlayer, EXCLUDE_SELF);
		}
	}

	if(GetMana() > GetMaxMana())
		SetAttrib(_USERATTRIB_MANA, GetMaxMana(), SYNCHRO_TRUE);

	if(GetMaxMana() != nOldMaxMana)
		SynchroMaxMana();

	CalcFightRate();
	return true;
}

CItem* CUser::UnEquipOnly(int nPosition)
{

	CItem* pItem = NULL;
	CItemPtr& refpEquip = GetEquipItemRef(nPosition);
	if (refpEquip == NULL)
		return NULL;

	CHECKF(!m_pPackage->IsPackFull(refpEquip));

	if(refpEquip)
	{
		pItem = refpEquip;
		m_pPackage->AddItem(pItem);

		refpEquip = NULL;

	}

	UnequipMagicItem(nPosition);
	if(pItem->GetLife())
		UpdateMaxLife(true);
	return pItem;
}

bool CUser::HasEudRebornItemA()		{ return QueryPackage()->GetItemByType(810007) != NULL; }
bool CUser::SpendEudRebornItemA()	{ CItem* pItem = QueryPackage()->GetItemByType(810007); if(pItem) return SpendItem(pItem, 1, ITEMPOSITION_BACKPACK, true); return false; }
bool CUser::HasEudRebornItemB()		{ return QueryPackage()->GetItemByType(831003) != NULL; }
bool CUser::SpendEudRebornItemB()	{ CItem* pItem = QueryPackage()->GetItemByType(831003); if(pItem) return SpendItem(pItem, 1, ITEMPOSITION_BACKPACK, true); return false; }
bool CUser::HasItemByType(OBJID idType)		{ if(idType == ID_NONE) return false; return QueryPackage()->GetItemByType(idType) != NULL; }
bool CUser::SpendItemByType(OBJID idType)	{ if(idType == ID_NONE) return false; CItem* pItem = QueryPackage()->GetItemByType(idType); if(pItem) return SpendItem(pItem, 1, ITEMPOSITION_BACKPACK, true); return false; }

#include "NpcShop.h"
#include "GameConfig.h"
#include "VarData.h"
#include "Msg2050.h"
#include "EudemonFunc.h"
#include "MapManager.h"
const int	NAMEACT_VIS_SHOP_BUY_SUCC		= 255;
const int	_VIS_SHOP_STATUS				= 152;
bool CUser::BuyGhostGem(int nBuyNumber)
{
	CHECKF(nBuyNumber > 0);
	if(GetMapID() != 601)
		return false;

	PAY_INFO	payInfo;
	memset(&payInfo, 0, sizeof(payInfo));
	if(!CanPay(&payInfo, nBuyNumber * 100))
		return false;
	OBJID idType = ITEMTYPE_GHOSTGEM_FORQUALITY;
	ItemInfoStruct info;
	CHECKF(ItemType()->GetInfo(idType, &info));
	info.idOwner	= GetID();
	info.idPlayer	= GetID();
	info.nPosition	= QueryPackage()->GetItemPositionByType(idType);
	info.nIdent	&= ~_ITEM_STATUS_NOT_IDENT;
	if(payInfo.nKind == 1)
		info.ucMonopoly	|= 2;

	bool bOK = true;
	int i = 0;
	for(; i < nBuyNumber; i++)
	{
		if(!AwardItem(&info, SYNCHRO_TRUE, true, 0))
		{
			bOK = false;
			break;
		}
	}
	if(i == 0)
		bOK = false;
	else
	{
		payInfo.idUser		= GetID();
		payInfo.idData		= ID_NONE;
		payInfo.nCost		= i * 100;
		payInfo.nPart15		= 27;
		payInfo.nPart16		= 19;
		payInfo.idEudType	= idType;
		Pay(&payInfo);
	}
	CMsgItem	msgBuy;
	if(bOK)
	{
		IF_OK(msgBuy.Create(this->GetID(), ITEMACT_GHOSTEXCHGEXP_BUYGHOSTGEM, 1))
			SendMsg(&msgBuy);
	}
	else
	{
		IF_OK(msgBuy.Create(this->GetID(), ITEMACT_GHOSTEXCHGEXP_BUYGHOSTGEM, 2))
			SendMsg(&msgBuy);
	}
	return true;
}

bool CUser::BuyHatchBatchByNpc(OBJID idNpc, OBJID idType, BUY_INFO* pBuy)
{
	CNpc* pNpc = NULL;
	if(!GetMap()->QueryObj(GetPosX(), GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
		return false;

	return BuyHatchBatch(idType, pBuy);
}

bool CUser::BuyVisItem(CNpc* pNpc, OBJID idType, BUY_INFO* pBuy)
{
	if(!pNpc)
		return false;

	int nIndex = 0;
	if(pBuy)
	{
		nIndex = pBuy->dwData1C;
		if(nIndex < 0)
			return false;
	}
	if(ConfigSet()->GetListValue(nIndex) != idType)
		return false;

	int nVar = 0;
	int* pVar = VarDataSet()->QueryData(GetID(), 1);
	if(pVar)
		nVar = *pVar;
	int nLev = GetLev();
	int nVip = GetVipLevel();
	if(IsSubUser() && nIndex > 3)
		return false;
	bool bStatus = (QueryStatus(_VIS_SHOP_STATUS) != NULL);
	int nInc = 0;
	int nMax = 0;
	switch(nIndex)
	{
	case 0:	if(nLev < 100 || !bStatus || nVar % 10 >= 1) return false;		nInc = 1;		break;
	case 1:	if(nLev < 110 || !bStatus || (nVar % 100) / 10 >= 1) return false;		nInc = 10;		break;
	case 2:	if(nLev < 90 || !bStatus || (nVar % 1000) / 100 >= 2) return false;		nInc = 100;		break;
	case 4:	if(nLev < 100) return false;		if(nVip > 0) nMax = 1;		if((nVar % 100000) / 10000 >= nMax) return false;		nInc = 10000;		break;
	case 5:	if(nLev < 110) return false;		if(nVip > 0) nMax = 1;		if((nVar % 1000000) / 100000 >= nMax) return false;		nInc = 100000;		break;
	case 6:	if(nLev < 90) return false;		if(nVip > 0 && nVip <= 3) nMax = 2; else if(nVip > 3) nMax = 4;		if((nVar % 10000000) / 1000000 >= nMax) return false;		nInc = 1000000;		break;
	case 7:	if(nLev < 100) return false;		if(nVip > 0) nMax = 1;		if((nVar % 100000000) / 10000000 >= nMax) return false;		nInc = 10000000;		break;
	default:	return false;
	}

	int nDistance = GetDistance(pNpc->GetPosX(), pNpc->GetPosY());
	if(nVip < 1 && nDistance >= 18)
		return false;
	if(!CheckSecondPassword())
		return false;
	if(!pNpc->QueryShop()->IsOpen())
		return false;
	CItemTypeData* pType = pNpc->QueryShop()->QueryItemType(idType);
	if(!pType)
	{
		::DataLogSave("cq_goods error. Item type[%d] sent by the client not found in the shop of NPC[%d].", idType, pNpc->GetRecordID());
		return false;
	}
	int nPrice = pType->GetInt((ITEMTYPEDATA)38);
	CHECKF(nPrice > 0);
	if(GetEmoney() < nPrice)
		return false;

	if(!AwardItem(idType, SYNCHRO_TRUE, true, true, 0))
		return false;
	ASSERT(this->SpendEMoney(nPrice, pNpc->GetID(), SYNCHRO_TRUE));
	::EmoneyCostLog(0, GetID(), nPrice, pNpc->GetID(), idType, nPrice, 1, 0, 0, 0);
	UpdateWeight();
	VarDataSet()->SetData(GetID(), 1, nVar + nInc);
	char szBuf[1024];
	sprintf(szBuf, "%d", nIndex);
	CMsgName	msgBuy;
	IF_OK(msgBuy.Create(NAMEACT_VIS_SHOP_BUY_SUCC, szBuf, idType))
		SendMsg(&msgBuy);
	if(pBuy)
	{
		pBuy->dwData1C	= 1;	pBuy->dwData00	= 1;	pBuy->dwData08	= nPrice;	pBuy->dwData04	= 0;
		strcpy((char*)pBuy->dwPart21, pType->GetStr(ITEMTYPEDATA_NAME));
		SendSysMsg("You spent %d EP to buy %d %s.", nPrice, 1, (char*)pBuy->dwPart21);
	}
	return true;
}

bool CUser::BuyEMoneyItem(CNpc* pNpc, OBJID idType, BUY_INFO* pBuy)
{
	if(!CheckSecondPassword() || !pNpc || !pNpc->QueryShop()->IsOpen())
		return false;
	CItemTypeData* pType = pNpc->QueryShop()->QueryItemType(idType);
	if(!pType)
	{
		::DataLogSave("cq_goods error. Item type[%d] sent by the client not found in the shop of NPC[%d].", idType, pNpc->GetRecordID());
		return false;
	}
	int nPrice = pType->GetInt((ITEMTYPEDATA)38);
	CHECKF(nPrice > 0);

	PAY_INFO	payInfo;
	memset(&payInfo, 0, sizeof(payInfo));
	payInfo.nKind	= pBuy->dwData20;
	payInfo.dwPart43	= 1;
	payInfo.dwPart32	= idType;
	if(!CanPay(&payInfo, nPrice * pBuy->dwData1C))
		return false;
	ItemInfoStruct info;
	CHECKF(ItemType()->GetInfo(idType, &info));
	info.idOwner	= GetID();
	info.idPlayer	= GetID();
	info.nPosition	= QueryPackage()->GetItemPositionByType(idType);
	info.nIdent	&= ~_ITEM_STATUS_NOT_IDENT;
	if(payInfo.nKind == 1)
		info.ucMonopoly	|= 2;

	int i = 0;
	for(; i < (int)pBuy->dwData1C; i++)
	{
		if(!AwardItem(&info, SYNCHRO_TRUE, true, 0))
			break;
	}
	if(i == 0)
		return false;

	int nCost = i * nPrice;
	payInfo.idUser		= GetID();
	payInfo.idData		= pNpc->GetID();
	payInfo.nCost		= nCost;
	payInfo.nPart15		= 10;
	payInfo.nPart16		= 0;
	payInfo.idEudType	= idType;
	payInfo.dwPart46		= nPrice;
	payInfo.dwPart50		= i;
	Pay(&payInfo);

	if(pBuy)
	{
		pBuy->dwData00	= 1;	pBuy->dwData08	= nCost;	pBuy->dwData04	= 0;
		SafeCopy((char*)pBuy->dwPart21, pType->GetStr(ITEMTYPEDATA_NAME), 16);
		SendSysMsg("You spent %d EP to buy %d %s.", nCost, i, (char*)pBuy->dwPart21);
	}
	CounterMgr()->AddCounterValue(idType, i);
	return true;
}

bool CUser::BuyHatchBatch(OBJID idType, BUY_INFO* pBuy)
{
	CHECKF(m_pHatchBatchPackage);
	if(m_pHatchBatchPackage->GetAmount() >= m_pHatchBatchPackage->GetLimit())
	{
		SendSysMsg("The Eudemon Batch Hatcher has no free space.");
		return false;
	}
	CItemTypeData* pType = ItemType()->QueryItemType(idType);
	if(!pType)
	{
		::DataLogSave("cq_goods error. Item type[%d] sent by the client not found in the player's batch hatchery.", idType);
		return false;
	}
	OBJID idEudItemType = pType->GetInt(ITEMTYPEDATA_MONSTERTYPE);
	int nPrice = pType->GetInt((ITEMTYPEDATA)38);
	CHECKF(nPrice > 0);

	PAY_INFO	payInfo;
	memset(&payInfo, 0, sizeof(payInfo));
	payInfo.nKind	= 2;
	if(!CanPay(&payInfo, pBuy->dwData1C * nPrice))
	{
		SendSysMsg("You don't have enough EP.");
		return false;
	}
	ItemInfoStruct info;
	CHECKF(ItemType()->GetInfo(idEudItemType, &info));
	info.idOwner	= GetID();
	info.idPlayer	= GetID();
	info.nIdent	&= ~_ITEM_STATUS_NOT_IDENT;
	info.nPosition	= _STORE_USERHATCHBATCHPACKAGE;
	info.dwAvailabeTime	= TimeGet(TIME_SECOND);
	if(payInfo.nKind == 1)
		info.ucMonopoly	|= 2;

	int nCount = 0;
	for(int i = 0; i < (int)pBuy->dwData1C; i++)
	{
		nCount++;
		CItem* pItem = CItem::CreateItemObj(&info);
		if(!pItem)
			break;
		DEBUG_TRY
		PopItem(pItem->GetID(), true, false);
		if(!m_pHatchBatchPackage->CheckIn(pItem, true))
			break;
		DEBUG_CATCH("MSGPACKAGE_CHECKIN")
	}
	if(nCount == 0)
		return false;

	int nCost = nCount * nPrice;
	payInfo.idUser		= GetID();
	payInfo.idData		= idEudItemType;
	payInfo.idEudType	= idEudItemType;
	payInfo.dwPart50		= nCount;
	payInfo.nCost		= nCost;
	payInfo.dwPart46		= nPrice;
	payInfo.nPart15		= 10;
	payInfo.nPart16		= 14;
	Pay(&payInfo);

	if(pBuy)
	{
		pBuy->dwData00	= 2;	pBuy->dwData08	= nPrice;	pBuy->dwData04	= 0;
		SafeCopy((char*)pBuy->dwPart21, pType->GetStr(ITEMTYPEDATA_NAME), 16);
		SendSysMsg("You spent %d EP to buy %d %s.", nCost, nCount, (char*)pBuy->dwPart21);
	}
	return true;
}

bool CUser::BuyItem (OBJID idNpc, OBJID idType, BUY_INFO* pBuy, USHORT usFlag)
{
	if(usFlag == 1)
		return BuyHatchBatch(idType, pBuy);

	CNpc* pNpc = NULL;
	IRole* pRole = RoleManager()->QueryRole(idNpc);
	IF_NOT(pRole)
		return false;
	IF_NOT(pRole->QueryObj(OBJ_NPC,IPP_OF(pNpc)))
		return false;
	if(pNpc->IsShopNpcKind1())
		return BuyEMoneyItem(pNpc, idType, pBuy);
	if(pNpc->IsEudemonBatchBrooderNpc())
		return BuyHatchBatchByNpc(idNpc, idType, pBuy);
	if(pNpc->IsShopNpcKind4())
	{
		bool bRet = BuyVisItem(pNpc, idType, pBuy);
		if(!bRet)
		{
			CMsgName	msgBuyVisItem;
			IF_OK(msgBuyVisItem.CreateHead(NAMEACT_VIS_SHOP_BUY_SUCC, 0))
				SendMsg(&msgBuyVisItem);
		}
		return bRet;
	}

	if(!pNpc->IsShopNpcKind2() && !pNpc->IsShopNpcKind3())
	{
		if(!GetMap()->QueryObj(GetPosX(), GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
			return false;
	}
	if(!pNpc->IsShopNpc() && !pNpc->IsShopNpc123())
		return false;
	if(!pNpc->QueryShop()->IsOpen())
		return false;

	CItemTypeData* pType = pNpc->QueryShop()->QueryItemType(idType);
	if(!pType)
	{
		::DataLogSave("cq_goods error. Item type[%d] sent by the client not found in the shop of NPC[%d].", idType, pNpc->GetRecordID());
		return false;
	}

	int nPrice = pType->GetInt(ITEMTYPEDATA_PRICE);
	int nRawPrice = nPrice;
	pType->GetInt(ITEMTYPEDATA_REQ_LEVEL);
	if(!pNpc->IsShopNpc123())
	{
		nPrice = pNpc->QueryShop()->Rebate(nPrice, GetSynID(), GetSynRankShow());
		nPrice = MulDiv(nPrice, 100 - m_nDiscountPart91, 100);
		if(QueryStatus(_VIS_SHOP_STATUS))
			nPrice = MulDiv(nPrice, 70, 100);
	}
	if(pBuy)
	{
		pBuy->dwData00	= 0;	pBuy->dwData08	= 0;	pBuy->dwData04	= 0;
		SafeCopy((char*)pBuy->dwPart21, pType->GetStr(ITEMTYPEDATA_NAME), 16);
	}
	if(this->GetMoney() < nPrice)
	{
		this->SendSysMsg(STR_NOT_SO_MUCH_MONEY);
		return false;
	}

	DEBUG_TRY
	if(CItem::IsType(idType, ITEMTYPE_kind32))
	{
		if(!AwardItem(idType, SYNCHRO_FALSE, true, true, 0))
			return false;
		CItem* pItem = m_pPackage->GetItemByType(idType);
		CHECKF(pItem);
		OBJID idItem = pItem->GetID();
		if(TryItem(idItem, 255, true))
		{
			ASSERT(this->SpendMoney(nPrice, SYNCHRO_TRUE));
			if(idType == ITEMTYPE_GHOSTGEM_FORQUALITY || idType == 810007)
			{
				SpendShadinessMoney(nPrice, false);
				AddShadinessEmoney(idType == ITEMTYPE_GHOSTGEM_FORQUALITY ? 80 : 10, false);
			}
			if(pItem->GetInt(ITEMDATA_ACTION) == 0)
				LOGWARNING("Data error: item type[%d] is a special action item but has no action_id.", pItem->GetInt(ITEMDATA_TYPE));
			SetTaskItemID(idItem);
			GameAction()->ProcessAction(pItem->GetInt(ITEMDATA_ACTION), this, NULL, pItem, NULL, 0);
		}
		EraseItem(idItem, SYNCHRO_FALSE, true);
		return false;
	}
	DEBUG_CATCH("BuyItem::ProcessDirectAction")

	if(!AwardItem(idType, SYNCHRO_TRUE, true, true, 0))
		return false;
	ASSERT(this->SpendMoney(nPrice, SYNCHRO_TRUE));
	if(idType == ITEMTYPE_GHOSTGEM_FORQUALITY || idType == 810007)
	{
		SpendShadinessMoney(nPrice, false);
		AddShadinessEmoney(idType == ITEMTYPE_GHOSTGEM_FORQUALITY ? 80 : 10, false);
	}
	if(nRawPrice >= 100000)
		::MyLogSave("gmlog/shopping", "user_id[%u] user_name[%s] item_type[%u] raw_price[%u] price[%u]", GetID(), GetName(), idType, nRawPrice, nPrice);
	UpdateWeight();
	if(pBuy)
		pBuy->dwData04	= nPrice;
	return true;
}

void CUser::SellItem(OBJID idNpc, OBJID idItem)
{
	CNpc* pNpc;
	if(!GetMap()->QueryObj(GetPosX(), GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
		return ;
	if(!pNpc->IsShopNpc() && !pNpc->IsShopNpc123())
		return;
	if(pNpc->IsShopNpcKind1())
		return;
	if(!CheckSecondPassword())
		return;

	CItemPtr pItem = this->GetItem(idItem);
	if(!pItem)
	{
		this->SendSysMsg(STR_ITEM_NOT_FOUND);
		return;
	}

	if ((pItem->GetInt(ITEMDATA_MONOPOLY) & SELL_DISABLE_MASK) != 0 || pItem->IsGameCard() || pItem->IsPlunder() || pItem->IsLocked() || pItem->TestStatus(3))
	{
		this->SendSysMsg(STR_NOT_SELL_ENABLE);
		return;
	}
	if(m_data.GetBusiness() != 0xFF && QueryPackage()->IsBestEquip(pItem))
		return;

	if (pItem->IsNonsuchItem())
	{
		::MyLogSave("gmlog/sell_item", "%s(%u) sell item:[id=%u, type=%u], dur=%d, max_dur=%d",
				this->GetName(),
				this->GetID(),
				pItem->GetID(),
				pItem->GetInt(ITEMDATA_TYPE),
				pItem->GetInt(ITEMDATA_AMOUNT),
				pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
	}

	DEBUG_TRY
	DWORD	dwMoney = pItem->GetSellPrice();
	if(QueryStatus(_VIS_SHOP_STATUS))
		dwMoney = MulDiv(dwMoney, 130, 100);
	if(!this->EraseItem(idItem, SYNCHRO_TRUE, true))
	{
		this->SendSysMsg(STR_ITEM_INEXIST);
		return;
	}

	if(!this->GainMoney(dwMoney, SYNCHRO_TRUE))
		this->SendSysMsg("The item you sold is worthless!");
	DEBUG_CATCH("SellItem")

	UpdateWeight();
}
static bool CheckDropValue(CUser* pUser, CItem* pItem)
{
	CHECKF(pUser && pItem);

	int nValue = pItem->GetValueForOwner(pUser);
	if(nValue >= 1350)
	{
		pUser->SendMessageBox("Please don't throw away such a valuable item.");
		return false;
	}
	if(!pItem->IsPlunder() && nValue >= 1000)
		pItem->SetPlunder(false, false);
	return true;
}

static bool IsDropDestroy(CUser* pUser, CItem* pItem)
{
	CHECKF(pUser && pItem);

	bool bDestroy = false;
	if((pItem->GetInt(ITEMDATA_MONOPOLY) & 1) || pItem->TestStatus(3))
		bDestroy = true;
	if(pItem->IsEudemon() && (pItem->QueryEudemonData()->GetInt(EUDEMONDATA_RELATIONSHIP) & 1))
		bDestroy = true;
	return bDestroy;
}

bool CUser::DropItem(OBJID idItem, int x, int y, int nDropType)
{
	CHECKF(GetMap()->IsLayItemEnable(x, y));

	CItemPtr pItem = NULL;
	int i;
	for(i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		CItemPtr& refpEquip = GetEquipItemRef(i);

		if(refpEquip && refpEquip->GetID() == idItem)
		{
			if(nDropType == 1 && !CheckDropValue(this, refpEquip))
				return false;
			if(QueryUserData()->GetBusiness() != 0xFF && QueryPackage()->IsBestEquip(refpEquip))
				return false;
			if(!refpEquip->IsGameCard() && !refpEquip->IsLocked())
				return false;

			CMsgItem msg;
			if (msg.Create(refpEquip->GetID(), ITEMACT_DROPEQUIPMENT, i))
				this->SendMsg(&msg);

			this->SendSysMsg(STR_DROPITEM_PROMPT, refpEquip->GetStr(ITEMDATA_NAME));

			pItem	= refpEquip;
			refpEquip	= NULL;

			pItem->WarGhostLevelReset();

			if (pItem->IsNonsuchItem())
			{
				::MyLogSave("gmlog/drop_item", "%s(%u) pk(%u) drop equip:[id=%u, type=%u], dur=%d, max_dur=%d drop_type:%u",
						this->GetName(),
						this->GetID(),
						this->GetPk(),
						pItem->GetID(),
						pItem->GetInt(ITEMDATA_TYPE),
						pItem->GetInt(ITEMDATA_AMOUNT),
						pItem->GetInt(ITEMDATA_AMOUNTLIMIT),
						nDropType);
			}
			break;
		}
	}
	if(i >= ITEMPOSITION_EQUIPEND)
	{
		pItem = GetItem(idItem);
		if (pItem)
		{
			if (pItem->IsNonsuchItem())
			{
				::MyLogSave("gmlog/drop_item", "%s(%u) pk(%u) drop item:[id=%u, type=%u], dur=%d, max_dur=%d",
						this->GetName(),
						this->GetID(),
						this->GetPk(),
						pItem->GetID(),
						pItem->GetInt(ITEMDATA_TYPE),
						pItem->GetInt(ITEMDATA_AMOUNT),
						pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
			}

			if(nDropType == 1 && !CheckDropValue(this, pItem))
				return false;
			if(QueryUserData()->GetBusiness() != 0xFF && QueryPackage()->IsBestEquip(pItem))
				return false;
			if(pItem->IsGameCard() || pItem->IsLocked())
			{
				this->SendSysMsg(STR_NOT_DISCARDABLE);
				return false;
			}

			if (pItem->IsEudemon())
			{
				CEudemon* pEudemon = QueryEudemonPackage()->QueryEudemonByItemID(pItem->GetID());
				IF_OK(pEudemon)
				{
					if(!pEudemon->IsHaveOperatorAble(1))
						return false;
					int nFidelity = (strcmp(this->GetName(), pEudemon->GetStr(EUD_ORI_OWNER_NAME)) == 0) ? -2000 : -1000;
					pEudemon->AddFidelity(nFidelity, true);
					QueryEudemonOfficial()->DelEudemon(pItem->GetID());
				}
			}
			pItem->WarGhostLevelReset();

			this->SendSysMsg(STR_DROPITEM_PROMPT, pItem->GetStr(ITEMDATA_NAME));
			CItem* pPopItem = PopItem(idItem, SYNCHRO_TRUE, false);
			ASSERT(pItem->GetID() == pPopItem->GetID());
			AddShadinessEmoneyByItem(pItem);
		}
	}
	if(!pItem)
		return false;

	if(IsDropDestroy(this, pItem))
	{
		pItem->DeleteToCache();
		pItem->Release();
	}
	else
	{
		POINT	pos;
		pos.x	= x;
		pos.y	= y;
		CMapItem* pMapItem = CMapItem::CreateNew();
		if(pMapItem)
		{
			IF_OK(pMapItem->CreateByItem(MapManager()->SpawnMapItemID(), GetMap(), pos, pItem))
			{
				MapManager()->QueryMapItemSet()->AddObj(pMapItem);
			}
			else
			{
				this->SendSysMsg(STR_MAKE_ITEM_FAILED, pMapItem->GetInfo()->idType);
				pMapItem->ReleaseByOwner();
			}
		}
	}

	UpdateWeight();
	return true;
}

bool CUser::DropMoney (DWORD dwMoney, int x, int y)
{
	CHECKF(GetMap()->IsLayItemEnable(x, y));
	if(this->GetMoney() < dwMoney)
		return false;

	POINT	pos;
	pos.x	= x;
	pos.y	= y;
	CMapItem* pMapItem = CMapItem::CreateNew();
	if(pMapItem)
	{
		if(pMapItem->CreateMoney(MapManager()->SpawnMapItemID(), GetMap(), pos, dwMoney))
		{
			this->SpendMoney(dwMoney, SYNCHRO_TRUE);
			MapManager()->QueryMapItemSet()->AddObj(pMapItem);
			if (this->IsAlive())
				this->SendSysMsg(STR_DROP_MONEY_SUCC, dwMoney);
			else
				this->SendSysMsg(STR_DIE_DROP_MONEY, dwMoney);
		}
		else
		{
			this->SendSysMsg(STR_MAKE_MONEY_FAILED, dwMoney);
			pMapItem->ReleaseByOwner();
		}
	}
	return true;
}
bool CUser::SplitItem		(OBJID idItem, int nNum)
{
	CItemPtr pItem = GetItem(idItem);
	if(!pItem || !pItem->IsPileEnable() || nNum <= 0 || nNum >= pItem->GetInt(ITEMDATA_AMOUNT))
		return false;

	if (this->IsItemFull(pItem->GetInt(ITEMDATA_TYPE), 0))
	{
		return false;
	}

	CItemPtr pOther = pItem->Split(nNum, Database());
	CHECKF(pOther);
	AddItem(pOther, SYNCHRO_TRUE);

	{
		CMsgItem	msg;
		IF_OK(msg.Create(pItem->GetID(), ITEMACT_SYNCHRO_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNT)))
			SendMsg(&msg);
	}

	return true;
}

bool CUser::CombineItem		(OBJID idItem, OBJID idOther)
{
	CItemPtr pItem = GetItem(idItem);
	if(!pItem || !pItem->IsPileEnable())
		return false;
	CItemPtr pOther = GetItem(idOther);
	if(!pOther || pItem->GetInt(ITEMDATA_TYPE) != pOther->GetInt(ITEMDATA_TYPE))
		return false;
	int nNewNum		= pItem->GetInt(ITEMDATA_AMOUNT) + pOther->GetInt(ITEMDATA_AMOUNT);
	if(nNewNum > pItem->GetInt(ITEMDATA_AMOUNTLIMIT))
	{
		pOther->SetInt(ITEMDATA_AMOUNT, nNewNum - pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
		{
			CMsgItem	msg;
			IF_OK(msg.Create(pOther->GetID(), ITEMACT_SYNCHRO_AMOUNT, pOther->GetInt(ITEMDATA_AMOUNT)))
				SendMsg(&msg);
		}
		pItem->SetInt(ITEMDATA_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
		{
			CMsgItem	msg;
			IF_OK(msg.Create(pItem->GetID(), ITEMACT_SYNCHRO_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNT)))
				SendMsg(&msg);
		}
	}
	else
	{
		EraseItem(idOther, SYNCHRO_TRUE);		if(pOther == pItem)		return true;
		pItem->SetInt(ITEMDATA_AMOUNT, nNewNum);
		{
			CMsgItem	msg;
			IF_OK(msg.Create(pItem->GetID(), ITEMACT_SYNCHRO_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNT)))
				SendMsg(&msg);
		}
	}

	return true;
}

CItem* CUser::CombineNewItem	(CItem* pItem, ItemInfoStruct* pInfo, bool bSynchro)
{
	CHECKF(CItem::IsCountable(pInfo->idType));
	CHECKF(pItem->GetInt(ITEMDATA_TYPE) == pInfo->idType);

	int nNewNum		= pItem->GetInt(ITEMDATA_AMOUNT) + pInfo->nAmount;
	if(nNewNum > pItem->GetInt(ITEMDATA_AMOUNTLIMIT))
	{
		pInfo->nAmount	= nNewNum - pItem->GetInt(ITEMDATA_AMOUNTLIMIT);

		CItemPtr pOther = CItem::CreateNew();
		CHECKF(pOther);
		if(!pOther->Create(pInfo))
		{
			pOther->ReleaseByOwner();
			return NULL;
		}

		this->AddItem(pOther, bSynchro);

		pItem->SetInt(ITEMDATA_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
		if(bSynchro)
		{
			CMsgItem	msg;
			IF_OK(msg.Create(pItem->GetID(), ITEMACT_SYNCHRO_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNT)))
				SendMsg(&msg);
		}

		return pOther;
	}
	else
	{
		pItem->SetInt(ITEMDATA_AMOUNT, nNewNum);
		if(bSynchro)
		{
			CMsgItem	msg;
			IF_OK(msg.Create(pItem->GetID(), ITEMACT_SYNCHRO_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNT)))
				SendMsg(&msg);
		}

		return pItem;
	}
}

CItem* CUser::FindCombineItem	(OBJID idType)
{
	return m_pPackage->FindCombineItem(idType);
}

bool CUser::SpendArrow()
{
	CItem* pArrow = GetEquipItemByPos(ITEMPOSITION_WEAPONL);
	if(!pArrow)
		return false;
	CHECKF(pArrow->IsArrowSort());

	return SpendItem(pArrow, 1, ITEMPOSITION_WEAPONL);
}

bool CUser::SpendItem(CItem* pItem, int nNum , int nPosition , bool bSynchro )
{
	if(pItem->IsPileEnable() && pItem->GetInt(ITEMDATA_AMOUNT) > nNum)
	{
		pItem->SetInt(ITEMDATA_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNT) - nNum);

		if(bSynchro)
		{
			CMsgItem	msg;
			IF_OK(msg.Create(pItem->GetID(), ITEMACT_SYNCHRO_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNT)))
				SendMsg(&msg);
		}
	}
	else
	{
		if(pItem->IsPileEnable())
			ASSERT(pItem->GetInt(ITEMDATA_AMOUNT) == nNum);

		if(nPosition >= ITEMPOSITION_PACK_BEGIN && nPosition < ITEMPOSITION_PACK_END)
			EraseItem(pItem->GetID(), bSynchro);
		else
		{
			ASSERT(nPosition >= ITEMPOSITION_EQUIPBEGIN && nPosition < ITEMPOSITION_EQUIPEND);
			EraseEquip(nPosition, bSynchro);
		}
	}

	UpdateWeight();
	return true;
}
bool CUser::SpendEquipItem(int nSubType, int nNum, bool bSynchro)
{
	CHECKF(nNum > 0);

	CItem* pItem = NULL;
	if (m_pWeaponR && m_pWeaponR->GetItemSubType() == nSubType && m_pWeaponR->GetInt(ITEMDATA_AMOUNT) >= nNum)
		pItem = m_pWeaponR;
	else if (m_pWeaponL && m_pWeaponL->GetItemSubType() == nSubType && m_pWeaponL->GetInt(ITEMDATA_AMOUNT) >= nNum)
		pItem = m_pWeaponL;
	IF_NOT(pItem)
		return false;

	ASSERT(pItem->IsExpend() && pItem->GetInt(ITEMDATA_AMOUNT) >= nNum);

	if(pItem->IsExpend() && pItem->GetInt(ITEMDATA_AMOUNT) > nNum)
	{
		pItem->SetInt(ITEMDATA_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNT) - nNum);

		if(bSynchro)
		{
			CMsgItem	msg;
			IF_OK(msg.Create(pItem->GetID(), ITEMACT_SYNCHRO_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNT)))
				SendMsg(&msg);
		}
	}
	else
	{
		if (pItem->IsNonsuchItem())
		{
			::MyLogSave("gmlog/SpendEquipItem", "%s(%u) Spend item:[id=%u, type=%u], dur=%d, max_dur=%d",
					this->GetName(),
					this->GetID(),
					pItem->GetID(),
					pItem->GetInt(ITEMDATA_TYPE),
					pItem->GetInt(ITEMDATA_AMOUNT),
					pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
		}

		this->EraseEquip(pItem->GetInt(ITEMDATA_POSITION), bSynchro);
	}

	UpdateWeight();
	return true;
}

enum { REPAIR_TYPE_NORMAL = 0, REPAIR_TYPE_SPECIAL, REPAIR_TYPE_THIRD, REPAIR_TYPE_LAST };
bool CUser::RepairItem		(OBJID idItem, int nRepairType, OBJID idOre, bool bSynchro)
{
	CHECKF(idItem);
	CHECKF(nRepairType >= 0 && nRepairType < REPAIR_TYPE_LAST);
	CItemPtr pItem = GetEquipItem(idItem);
	if(!pItem)
		pItem = GetItem(idItem);
	if(!pItem)
		return false;

	if(nRepairType == REPAIR_TYPE_SPECIAL)
	{
		if(!(pItem->GetInt(ITEMDATA_AMOUNT) == 0))
			return false;
	}
	else if(pItem->GetInt(ITEMDATA_AMOUNT) == 0)
		return false;

	if(!( pItem->IsRepairEnable() && pItem->GetInt(ITEMDATA_AMOUNTLIMIT) > pItem->GetInt(ITEMDATA_AMOUNT) ))
	{
		this->SendSysMsg(STR_REPAIR_FAILED);
		return false;
	}

	int nMoney		= pItem->CalcRepairMoney();
	int	nRepair		= pItem->GetInt(ITEMDATA_AMOUNTLIMIT) - pItem->GetInt(ITEMDATA_AMOUNT);
	if(nMoney <= 0 || nRepair <= 0)
		return true;

	float afRate[REPAIR_TYPE_LAST] = { 1.0f, 2.0f, 1.5f };
	nMoney = (int)(nMoney * afRate[nRepairType]);

	if(pItem->IsEquipment()||pItem->IsWeapon())
	{
		int nScale = pItem->GetInt(ITEMDATA_AMOUNT)*100/pItem->GetInt(ITEMDATA_AMOUNTLIMIT);
		if(nScale<=10)
		{
			pItem->WarGhostLevelDec(DEC_WARGHOSTEXP_FORREPAIR);
			CMsgItemInfo msg;
			IF_OK (msg.Create(pItem))
				SendMsg(&msg);
		}
	}

	if(nRepairType == REPAIR_TYPE_SPECIAL)
	{
		if(pItem->GetInt(ITEMDATA_AMOUNT) != 0)
		{
			this->SendSysMsg("Your item doesn't need a special repair.");
			return false;
		}
		if(!pItem->IsEquipment())
		{
			this->SendSysMsg("A special repair only works on equipment.");
			return false;
		}

		int nQuality = pItem->GetQuality();
		if(nQuality == QUALITY_ZERO)
		{
			if (!this->SpendMoney(nMoney, SYNCHRO_TRUE))
			{
				this->SendSysMsg(STR_REPAIR_NO_MONEY_d, nMoney);
				return false;
			}
			pItem->SetInt(ITEMDATA_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNTLIMIT), true);
			if (bSynchro)
			{
				this->SendSysMsg("Congratulations! Your item has been restored!");
				CMsgItemInfo msg;
				CHECKF(msg.Create(pItem, ITEMINFO_UPDATE));
				SendMsg(&msg);
			}
			return true;
		}

		CHECKF(idOre);
		CItemPtr pOre = GetItem(idOre);
		if(!pOre)
			return false;
		int nOreType = pOre->GetInt(ITEMDATA_TYPE);
		if(!CItem::IsType(nOreType, ITEMTYPE_notDirectUse))
			return false;
		int nOreQuality	= pOre->GetQuality() + 1;
		int nOreKind	= (nOreType % 100) / 10 * 10;
		if(nOreQuality < 5)
		{
			this->SendSysMsg("Sorry, the ore must be rated 5 or above!");
			return false;
		}

		if(!(nOreKind == 30 && nOreQuality >= 10))
		{
			switch(nQuality)
			{
			case 1:
				if(nOreKind != 0)
				{
					this->SendSysMsg("A %s ore rated 5 or above is required!", "iron");
					return false;
				}
				break;
			case 2:
				if(nOreKind != 10)
				{
					this->SendSysMsg("A %s ore rated 5 or above is required!", "copper");
					return false;
				}
				break;
			case 3:
				if(nOreKind != 20)
				{
					this->SendSysMsg("A %s ore rated 5 or above is required!", "silver");
					return false;
				}
				break;
			case 4:
				if(nOreKind != 30)
				{
					this->SendSysMsg("A %s ore rated 5 or above is required!", "gold");
					return false;
				}
				break;
			default:
				return false;
			}
		}

		if (!this->SpendMoney(nMoney, SYNCHRO_TRUE))
		{
			this->SendSysMsg(STR_REPAIR_NO_MONEY_d, nMoney);
			return false;
		}

		int nRate = 0;
		switch(nOreQuality)
		{
		case 5:		nRate = 55;		break;
		case 6:		nRate = 65;		break;
		case 7:		nRate = 75;		break;
		case 8:		nRate = 85;		break;
		case 9:		nRate = 95;		break;
		case 10:	nRate = 100;	break;
		}
		if(nRate >= ::RandGet(100))
		{
			pItem->SetInt(ITEMDATA_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNTLIMIT), true);
			if (bSynchro)
			{
				this->SendSysMsg("Congratulations! Your item has been restored!");
				CMsgItemInfo msg;
				CHECKF(msg.Create(pItem, ITEMINFO_UPDATE));
				SendMsg(&msg);
			}
		}
		else
			this->SendSysMsg("Sorry, your item was not repaired!");
		EraseItem(idOre, SYNCHRO_TRUE, false);
		return true;
	}

	if (!this->SpendMoney(nMoney, SYNCHRO_TRUE))
	{
		this->SendSysMsg(STR_REPAIR_NO_MONEY_d, nMoney);
		return false;
	}

	pItem->SetInt(ITEMDATA_AMOUNT, pItem->GetInt(ITEMDATA_AMOUNTLIMIT), true);

	if (bSynchro)
	{
		CMsgItemInfo msg;
		CHECKF(msg.Create(pItem, ITEMINFO_UPDATE));
		SendMsg(&msg);
	}

	return true;
}

bool CUser::RepairAll		(bool bSynchro)
{

	return false;
}

bool CUser::IdentItem		(OBJID idItem, bool bSynchro, int nType)
{
	CHECKF(idItem);
	CItemPtr pItem = GetEquipItem(idItem);
	if(!pItem)
		pItem = GetItem(idItem);
	if(!( pItem && pItem->IsNeedIdent() ))
		return false;

	int  nQuality = pItem->GetQuality();
	int  nRate=0;
	if(nType == 1)
	{
		if(!HasItemByType(810004))
		{
			this->SendSysMsg("You don't have an identification scroll.");
			return false;
		}
		SpendItemByType(810004);
		nRate = 101;
	}
	else
	{
		if(nQuality==QUALITY_ZERO)
			nRate = 80;
		else if(nQuality==QUALITY_ONE||nQuality==QUALITY_TWO)
			nRate = 70;
		else if(nQuality==QUALITY_THREE||nQuality==QUALITY_FOUR)
			nRate = 50;

		int	nMoney	= IDENT_FEE;
		if(nMoney && GetMoney() < nMoney)
			return false;
		if(nMoney)
			this->SpendMoney(nMoney, SYNCHRO_TRUE);
	}

	if(::RandGet(100) < nRate)
	{
		pItem->SetIdent(0, UPDATE_FALSE);

		char szBuff[256] = "";
		if(nQuality==QUALITY_ZERO)
			sprintf(szBuff,STR_IDENT_NORMAL,pItem->GetStr(ITEMDATA_NAME));
		else if(nQuality==QUALITY_ONE)
			sprintf(szBuff,STR_IDENT_QUALITY_ONE, pItem->GetStr(ITEMDATA_NAME));
		else if(nQuality==QUALITY_TWO)
			sprintf(szBuff,STR_IDENT_QUALITY_TWO, pItem->GetStr(ITEMDATA_NAME));
		else if(nQuality==QUALITY_THREE)
			sprintf(szBuff,STR_IDENT_QUALITY_THREE, pItem->GetStr(ITEMDATA_NAME));
		else if(nQuality==QUALITY_FOUR)
			sprintf(szBuff,STR_IDENT_QUALITY_FOUR, pItem->GetStr(ITEMDATA_NAME));

		this->SendSysMsg(szBuff);

		if(bSynchro)
		{
			CMsgItemInfo	msg;
			CHECKF(msg.Create(pItem));
			SendMsg(&msg);
		}
		return true;
	}
	else
	{
		if(nQuality==QUALITY_ZERO)
			nRate = 70;
		else if(nQuality==QUALITY_ONE||nQuality==QUALITY_TWO)
			nRate = 50;
		else if(nQuality==QUALITY_THREE||nQuality==QUALITY_FOUR)
			nRate = 30;
		if(::RandGet(100) < nRate)
		{
			this->EraseItem(idItem,true);
			SendSysMsg(STR_ACTION_IDENT_FAIL_DISAPPEAR);
		}
		else
		{
			SendSysMsg(STR_ACTION_IDENT_FAIL);
		}
		return false;
	}
}

bool CUser::QueryEudemonScore(OBJID idEudemon, int n2, int nType)
{
	CEudemon* pEudemon = NULL;
	IRole* pRole = RoleManager()->QueryRole(idEudemon);
	if(!pRole || !pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
		return false;

	if(nType == 1)
	{
		if(!HasItemByType(810002))
		{
			this->SendSysMsg("You don't have a Eudemon rating scroll.");
			return false;
		}
		SpendItemByType(810002);
	}
	else
	{
		if(HasItemByType(810002))
			SpendItemByType(810002);
		else if(!this->SpendMoney(38000, SYNCHRO_TRUE))
			return false;
	}

	if(!pEudemon->IsRebornOrEvolved())
	{
		if(nType == 1)
			pEudemon->SendAllAttrib(true);
		else
			pEudemon->SendAllAttrib(this, nType, true);
	}

	CMsgEudemonAttrib	msg;
	if(msg.Create(pEudemon->GetItemID(), 0x24, pEudemon->GetInt(EUD_LIFE_GROW_RATE), nType))
	{
		msg.Append(0x25, pEudemon->GetInt(EUD_PHYATK_GROW_RATE));
		msg.Append(0x26, pEudemon->GetInt(EUD_PHYATK_GROW_RATE_MAX));
		msg.Append(0x27, pEudemon->GetInt(EUD_MAGICATK_GROW_RATE));
		msg.Append(0x28, pEudemon->GetInt(EUD_MAGICATK_GROW_RATE_MAX));
		msg.Append(0x29, pEudemon->GetInt(EUD_PHYDEF_GROW_RATE));
		msg.Append(0x2A, pEudemon->GetInt(EUD_MAGICDEF_GROW_RATE));
		this->SendMsg(&msg);
	}

	SCORE_INFO info;
	memset(&info, 0, sizeof(SCORE_INFO));
	pEudemon->CalcStarLev(&info, false);
	CMsg2050	msgScore;
	msgScore.Create(pEudemon->GetID(), &info);
	this->SendMsg(&msgScore);
	return true;
}

#include "ContactPerson.h"
#include "Family.h"
#include "FamilyAttr.h"
#include "Syndicate.h"
#include "G_Common.h"
#include "AuthCoder.h"
#include "UserManager.h"

void CUser::UpdateWeight()
{
	m_bUpdateWeight	= true;
}

CUser* CUser::QueryMateUser()
{
	if(m_idPart102 == ID_NONE)
		return NULL;

	CUser* pMate = UserManager()->GetUser(m_idPart102);
	if(!pMate)
		m_idPart102 = ID_NONE;
	return pMate;
}

bool CUser::Court	(OBJID idTarget)
{
	if (this->IsMarried())
		return false;

	CUser* pTargetUser = this->FindAroundUser(idTarget);
	if (!pTargetUser)
		return false;

	if (this->GetSex() == pTargetUser->GetSex())
		return false;

	this->SetApply(CUser::APPLY_MARRY, idTarget);

	CMsgInteract msg;
	IF_OK (msg.Create(INTERACT_COURT, this->GetID(), idTarget, 0, 0))
		pTargetUser->SendMsg(&msg);

	return true;
}

bool CUser::Marry	(OBJID idTarget)
{
	if (this->IsMarried())
		return false;

	CUser* pTargetUser = this->FindAroundUser(idTarget);
	if (!pTargetUser)
		return false;

	if (pTargetUser->FetchApply(CUser::APPLY_MARRY) != this->GetID())
		return false;

	if (pTargetUser->IsMarried())
		return false;

	this->UpdateMate(pTargetUser->GetName(), true);
	pTargetUser->UpdateMate(this->GetName(), true);

	MSGBUF szMsg;
	sprintf(szMsg, STR_MARRY, this->GetName(), pTargetUser->GetName());

	CMsgTalk msg;
	IF_OK_ (msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xff0000, _TXTATR_GM))
		UserManager()->BroadcastMsg(&msg);

	{
		CMsgItem msg;
		IF_OK (msg.Create(this->GetID(), ITEMACT_FIREWORKS))
			this->BroadcastRoomMsg(&msg, true);
	}

	m_idPart102 = pTargetUser->GetID();
	pTargetUser->m_idPart102 = this->GetID();
	this->AddRelationRecord(pTargetUser->GetID(), (BYTE)pTargetUser->GetNobilityRank(), 1);
	pTargetUser->AddRelationRecord(this->GetID(), (BYTE)this->GetNobilityRank(), 1);

	CFamily* pFamily = NULL;
	if(m_pFamilyAttr && (pFamily = m_pFamilyAttr->QueryFamily()) != NULL)
		pFamily->AddMateMember(this, NULL);
	else if(pTargetUser->m_pFamilyAttr && (pFamily = pTargetUser->m_pFamilyAttr->QueryFamily()) != NULL)
		pFamily->AddMateMember(pTargetUser, NULL);

	if(!this->GetFriend(idTarget))
	{
		if(!QueryContactPerson()->IsContact(idTarget))
		{
			QueryContactPerson()->AddContact(pTargetUser->GetID(), pTargetUser->GetName());
			pTargetUser->QueryContactPerson()->AddContact(this->GetID(), this->GetName());

			CMsgContactPerson msgSelf;
			IF_OK (msgSelf.Create(MSGCONTACTPERSON_ADDSUCC, pTargetUser->GetID(), pTargetUser->GetName()))
			{
				this->SendMsg(&msgSelf);
				this->SendSysMsg("The system has added %s to your contacts.", pTargetUser->GetName());
			}
			CMsgContactPerson msgTarget;
			IF_OK (msgTarget.Create(MSGCONTACTPERSON_ADDSUCC, this->GetID(), this->GetName()))
			{
				pTargetUser->SendMsg(&msgTarget);
				pTargetUser->SendSysMsg("The system has added %s to your contacts.", this->GetName());
			}
		}
	}

	CSyndicate* pSyn = this->GetSyndicate();
	if(pSyn)
		pSyn->SetMemberMate(this->GetID(), pTargetUser->GetName());
	pSyn = pTargetUser->GetSyndicate();
	if(pSyn)
		pSyn->SetMemberMate(pTargetUser->GetID(), this->GetName());

	return true;
}

bool CUser::Divorce	(void)
{
	if (!this->IsMarried())
		return false;

	if(this->GetStatusMask() & 6)
	{
		CMsgTalk msg;
		IF_OK (msg.Create(_TXTATR_MESSAGEBOX, STR_PROTECTED_ACCOUNT_OPERATE_DISABLE))
			this->SendMsg(&msg);
		return false;
	}

	CUser* pMate = UserManager()->GetUser(this->GetMate());
	char szMate[_MAX_NAMESIZE] = { 0 };
	SafeCopy(szMate, this->GetMate(), _MAX_NAMESIZE);

	MSGBUF szMsg;
	sprintf(szMsg, STR_DIVORCE, this->GetName(), this->GetMate());
	this->BroadcastRoomMsg(szMsg, true);

	if (pMate)
		pMate->UpdateMate(NOMATE_NAME, true);
	else
	{
		char szSQL[1024] = "";
		sprintf(szSQL, "UPDATE %s SET mate='%s' WHERE name='%s' LIMIT 1", _TBL_USER, NOMATE_NAME, this->GetMate());
		Database()->ExecuteSQL(szSQL);
	}

	this->UpdateMate(NOMATE_NAME, true);

	if(pMate)
	{
		this->DelRelationRecord(pMate->GetID(), 1);
		pMate->DelRelationRecord(this->GetID(), 1);
	}
	else
		this->DelRelationRecord(ID_NONE, 1);

	CSyndicate* pSyn = this->GetSyndicate();
	if(pSyn)
	{
		int nRank = this->GetSynRank();
		if(nRank == 920 || nRank == 620 || nRank == 520 || nRank == 521 || nRank == 420)
		{
			pSyn->SetMemberRank(this->GetID(), 200, __LINE__, true);
			pSyn->ClrMemberMate(this->GetID());
			pSyn->ClrMemberMateByName(szMate);
		}
		else
		{
			SYNMEMBER_INFO* pInfo = pSyn->QueryMemberSet()->GetByName(szMate);
			if(pInfo && (pInfo->nRank == 920 || pInfo->nRank == 620 || pInfo->nRank == 520 || pInfo->nRank == 521 || pInfo->nRank == 420))
			{
				pSyn->SetMemberRank(pInfo->idUser, 200, __LINE__, true);
				pSyn->ClrMemberMate(this->GetID());
				pSyn->ClrMemberMateByName(szMate);
			}
		}
	}
	if(pMate)
	{
		CSyndicate* pMateSyn = pMate->GetSyndicate();
		if(pMateSyn)
			pMateSyn->ClrMemberMate(pMate->GetID());
	}

	m_idPart102 = ID_NONE;
	if(pMate)
		pMate->m_idPart102 = ID_NONE;

	if(m_pFamilyAttr)
	{
		CFamily* pFamily = m_pFamilyAttr->QueryFamily();
		if(pFamily)
		{
			if(pFamily->IsNormalMember(this->GetID()))
			{
				if(pFamily->MemberLeaveWithMate(this->GetID(), szMate, false) && pMate)
					pMate->SendSysMsg("As you divorced %s, you also left the %s Family.", this->GetName(), pFamily->GetStr(FAMILYDATA_family_name));
			}
			else
			{
				OBJID idMate = pMate ? pMate->GetID() : pFamily->QueryMemberByName(szMate, NULL);
				if(idMate != ID_NONE && pFamily->MemberLeaveWithMate(idMate, this->GetName(), false))
					this->SendSysMsg("As you divorced %s, you also left the %s Family.", szMate, pFamily->GetStr(FAMILYDATA_family_name));
			}
		}
	}
	return true;
}

void CUser::UpdateMate	(const char* pszName, bool bUpdate )
{
	IF_NOT (pszName && strlen(pszName) < _MAX_NAMESIZE)
		return;

	m_data.SetMate(pszName, true);
	if (bUpdate)
	{
		CMsgName msg;
		IF_OK (msg.Create(NAMEACT_MATE, pszName, this->GetID()))
			this->SendMsg(&msg);
	}
}

bool CUser::IsMarried(void)
{
	const char* pszMate = this->GetMate();
	return (0 != strcmp(pszMate, NOMATE_NAME));
}

bool CUser::IsMate(CUser* pUser)
{
	IF_NOT (pUser)
		return false;

	return (0 == strcmp(this->GetMate(), pUser->GetName()));
}

void CUser::AddEquipmentDurability(int nPosition, int nAddValue)
{
	ASSERT(nAddValue < 0);

	CItem* pEquip = this->GetEquipItemByPos(nPosition);
	if (!pEquip || pEquip->IsExpend() || pEquip->IsNeverWear() || pEquip->GetInt(ITEMDATA_AMOUNT) == 0)
		return;

	int nOldDur	= pEquip->GetInt(ITEMDATA_AMOUNT);
	int nDurability = __max(0, pEquip->GetInt(ITEMDATA_AMOUNT)+nAddValue);
	pEquip->SetInt(ITEMDATA_AMOUNT, nDurability);

	if (nDurability < 100)
	{
		if ((nDurability%10) == 0)
			this->SendSysMsg(_TXTATR_GM, STR_DAMAGED_REPAIR, pEquip->GetStr(ITEMDATA_NAME));
	}
	else if (nDurability < 200)
	{
		if ((nDurability%20) == 0)
			this->SendSysMsg(_TXTATR_GM, STR_DURABILITY_REPAIR, pEquip->GetStr(ITEMDATA_NAME));
	}

	if (nOldDur/100 != nDurability/100
			|| nDurability <= 0)
	{
		CMsgItem msg;
		if (msg.Create(nPosition, ITEMACT_DURABILITY, nDurability))
			this->SendMsg(&msg);

		if (nDurability == 0 && !pEquip->IsMount())
			this->SendSysMsg(_TXTATR_GM, "Your equipment %s is worn out and temporarily ineffective; only a special repair can restore it.", pEquip->GetStr(ITEMDATA_NAME));
	}
}

int CUser::GetWeight()
{
	if(m_bUpdateWeight)
	{
		m_nAllWeight = 0;
		if(m_pHelmet)
			m_nAllWeight	+= m_pHelmet->GetWeight();
		if(m_pNecklace)
			m_nAllWeight	+= m_pNecklace->GetWeight();
		if(m_pArmor)
			m_nAllWeight	+= m_pArmor->GetWeight();
		if(m_pWeaponR)
			m_nAllWeight	+= m_pWeaponR->GetWeight();
		if(m_pWeaponL)
			m_nAllWeight	+= m_pWeaponL->GetWeight();
		if(m_pRingR)
			m_nAllWeight	+= m_pRingR->GetWeight();
		if(m_pRingL)
			m_nAllWeight	+= m_pRingL->GetWeight();
		if(m_pShoes)
			m_nAllWeight	+= m_pShoes->GetWeight();
		if(m_pMount)
			m_nAllWeight	+= m_pMount->GetWeight();
		if(m_pSprite)
			m_nAllWeight	+= m_pSprite->GetWeight();
		if(m_pMantle)
			m_nAllWeight	+= m_pMantle->GetWeight();
		if(m_pCoat)
			m_nAllWeight	+= m_pCoat->GetWeight();

		m_nAllWeight	+= m_pPackage->GetWeight();

		m_bUpdateWeight = false;
	}

	return m_nAllWeight;
}

void CUser::IgnoreClientReport(DWORD dwData)
{
}

void CUser::PickItemCheatReport(DWORD dwData)
{
	if((dwData & 0x01) == 1)
	{
		if(++m_nPickCheatCount >= 10)
		{
			::MyLogSave("gmlog/cheater", "Pick item cheater found: %s[%d] |no action.", this->GetName(), this->GetID());
			m_nPickCheatCount = 0;
			if(m_data.m_Info.dwCheat_time == 0)
				m_data.SetCheatTime(::TimeGet(TIME_DAY), true);
		}
	}
	else
		m_nPickCheatCount = 0;
	m_tPickCheat.Clear();
}

void CUser::CheatFound(DWORD dwCode)
{
	if(dwCode == 875603)
	{
		::MyLogSave("gmlog/cheater", "Cheater found: %s[%d] | %u.", this->GetName(), this->GetID(), dwCode);
		if(m_data.m_Info.dwCheat_time == 0)
			m_data.SetCheatTime(::TimeGet(TIME_DAY), true);
	}
	else if((int)dwCode < 1000000)
	{
		if(++m_nSmallCodeCount >= 3)
		{
			::MyLogSave("gmlog/cheater", "Cheater found: %s[%d] | %u.", this->GetName(), this->GetID(), dwCode);
			m_nSmallCodeCount = 0;
			if(m_data.m_Info.dwCheat_time == 0)
				m_data.SetCheatTime(::TimeGet(TIME_DAY), true);
		}
	}
	else
		::MyLogSave("gmlog/cheater", "Cheater found: %s[%d] | %u.", this->GetName(), this->GetID(), dwCode);
}

void CUser::StartCheaterCheck()
{
	m_tClientCheck.Startup(::RandGet(20));
}

void CUser::SendCheatProbe()
{
	if(m_data.m_Info.dwCheat_time != 0)
		return;

	IF_OK (Cheat_CodeIsValid())
	{
		m_tProbeReply.Startup(60);
		CMsgName msg;
		if(msg.Create(25, Cheat_GetCode(), 999999))
			this->SendMsg(&msg);
	}
}

void CUser::CheatProbeAnswer(DWORD dwData)
{
	m_tProbeReply.Clear();
	if(dwData == 1)
		this->CheatFound(875603);
}

void CUser::StartCheckAuthCode(int nSecs)
{
	if(nSecs == 0)
		m_tAuthCheck.Startup(::RandGet(1800) + 120);
	else
		m_tAuthCheck.Startup(nSecs);
}

void CUser::AskAuthCode()
{
	m_tAuthAnswer.Startup(90);
	m_nAuthCodeIndex = AuthCoder()->GetRandKey();
	CMsgItem msg;
	if(msg.Create(this->GetID(), 38, m_nAuthCodeIndex))
		this->SendMsg(&msg);
	m_ucAuthCheck = 0;
}

void CUser::CheckAuthCode(DWORD dwCode)
{
	m_tAuthAnswer.Clear();
	if(m_nAuthCodeIndex >= 0)
	{
		if(AuthCoder()->GetCode(m_nAuthCodeIndex, this->GetID()) != dwCode)
		{
			::MyLogSave("gmlog/cheater", "Cheater found: %s[%u]. Error auth code. index[%d] Server[%u] Client[%u].",
					this->GetName(), this->GetID(), m_nAuthCodeIndex, AuthCoder()->GetCode(m_nAuthCodeIndex, this->GetID()), dwCode);
			this->SetKickTime(::RandGet(600) + 150);
		}
	}
	m_nAuthCodeIndex = -1;
}

void CUser::SetKickTime(int nSecs)
{
	if(this->IsGM() || m_tKick.IsActive())
		return;
	m_tKick.Startup(nSecs);
}

#include "Business.h"
bool CUser::PickMapItem(OBJID idItem)
{
	if(this->GetEquipItemByPos(ITEMPOSITION_MOUNT)) return false; CMapItem* pMapItem = MapManager()->QueryMapItem(idItem); if (!pMapItem) return false;
	if (this->GetDistance(pMapItem->QueryMapThing()) > PICKMAPITEMDIST_LIMIT) { this->SendSysMsg(STR_FAR_CANNOT_PICK); return false; }
	if (!pMapItem->IsMoney() && this->IsItemFull(pMapItem->GetInfo())) { if (CItem::IsType(pMapItem->GetType(), ITEMTYPE_ghostGem)) this->SendSysMsg(STR_GEMBAG_FULL); else if (CItem::IsType(pMapItem->GetType(), ITEMTYPE_eudemon) || CItem::IsType(pMapItem->GetType(), ITEMTYPE_eudemonEgg)) this->SendSysMsg("Your eudemon bag is full. Unable to pick up items."); else this->SendSysMsg(STR_FULL_CANNOT_PICK); return false; }
	CTeam* pTeam = this->GetTeam(); OBJID idOwner = pMapItem->GetPlayerID();
	if (pMapItem->IsPriv() && idOwner != GetID()) { CUser* pOwner = UserManager()->GetUser(idOwner); if (!(pOwner && this->IsMate(pOwner))) { bool bPlain = !CItem::IsType(pMapItem->GetType(), ITEMTYPE_ghostGem) && !CItem::IsEudemonEgg(pMapItem->GetType()) && !pMapItem->IsMoney() && !CItem::IsType(pMapItem->GetType(), ITEMTYPE_equipment);
		if (!(pTeam && pTeam->IsTeamMember(idOwner) && (bPlain && !pTeam->IsCloseItem() || pMapItem->IsMoney() && !pTeam->IsCloseMoney() || CItem::IsType(pMapItem->GetType(), ITEMTYPE_ghostGem) && !pTeam->IsCloseGemAccess() || CItem::IsEudemonEgg(pMapItem->GetType()) && !pTeam->IsCloseEudemonAccess() || CItem::IsType(pMapItem->GetType(), ITEMTYPE_equipment) && !pTeam->IsCloseEquipAccess()) && !(pMapItem->GetType() == TYPE_DRAGONBALL || pMapItem->GetType() == TYPE_SHOOTINGSTAR))) { SendSysMsg(STR_OTHERS_ITEM); return false; } } }
	if (pMapItem->IsMoney()) { int nMoney = pMapItem->GetAmount(); if ((DWORD)nMoney > _MAX_MONEYLIMIT - this->GetMoney()) { SendSysMsg(STR_TOOMUCH_MONEY); return false; }
		bool bPriv = pMapItem->IsPriv(); MapManager()->QueryMapItemSet()->DelObj(pMapItem->GetID());
		__int64 i64Tax = (__int64)((unsigned __int64)((__int64)nMoney * 30) / 100); if (QueryBusiness()->AddBankMoney(i64Tax)) nMoney -= (int)i64Tax;
		CUser* pOwnerUser = UserManager()->GetUser(idOwner); if (pOwnerUser && pOwnerUser->GetID() == this->GetID()) { GainMoney(nMoney, SYNCHRO_TRUE);
			if(nMoney >= PICK_MORE_MONEY) { CMsgAction	msg;
				IF_OK(msg.Create(GetID(), GetPosX(), GetPosY(), GetDir(), actionGetMoney, nMoney))
					SendMsg(&msg);
			}
			this->SendSysMsg(STR_PICK_MONEY, nMoney);
			CMsgMapItem msg;
			IF_OK (msg.Create(this->GetID(), this->GetPosX(), this->GetPosY(), MSGMAPITEM_PICK))
				this->BroadcastRoomMsg(&msg, EXCLUDE_SELF);
			this->AddShadinessMoney(nMoney, false);
			return true;
		}
		if (bPriv && pOwnerUser)
		{
			CTeam* pOwnerTeam = pOwnerUser->GetTeam();
			if (pTeam && pOwnerTeam && pTeam->GetID() == pOwnerTeam->GetID() && pOwnerUser->GetMapID() == this->GetMapID())
			{
				int nMoney1 = ::MulDiv(nMoney, 70, 100);
				if (nMoney1 < 0) nMoney1 = 0;
				int nMoney2 = ::MulDiv(nMoney, 30, 100);
				if (nMoney2 < 0) nMoney2 = 0;
				if (nMoney1 != 0)
				{
					GainMoney(nMoney1, SYNCHRO_TRUE);
					if(nMoney1 >= PICK_MORE_MONEY)
					{
						CMsgAction	msg;
						IF_OK(msg.Create(GetID(), GetPosX(), GetPosY(), GetDir(), actionGetMoney, nMoney1))
							SendMsg(&msg);
					}
					this->SendSysMsg(STR_PICK_MONEY, nMoney1);
					this->AddShadinessMoney(nMoney1, false);
				}
				if (nMoney2 != 0)
				{
					pOwnerUser->GainMoney(nMoney2, SYNCHRO_TRUE);
					if(nMoney2 >= PICK_MORE_MONEY)
					{
						CMsgAction	msg1;
						IF_OK(msg1.Create(pOwnerUser->GetID(), pOwnerUser->GetPosX(), pOwnerUser->GetPosY(), pOwnerUser->GetDir(), actionGetMoney, nMoney2))
							pOwnerUser->SendMsg(&msg1);
					}
					pOwnerUser->SendSysMsg("You got %d gold shared by your team!", nMoney2);
					pOwnerUser->AddShadinessMoney(nMoney2, false);
				}
				CMsgMapItem msg;
				IF_OK (msg.Create(this->GetID(), this->GetPosX(), this->GetPosY(), MSGMAPITEM_PICK))
					this->BroadcastRoomMsg(&msg, EXCLUDE_SELF);
				return true;
			}
		}
		if (pTeam)
		{
			int nAmount = pTeam->GetMemberAmount();
			int nCount = 0;
			for(int i = 0; i < nAmount; i++)
			{
				CUser* pMember = pTeam->GetMember(i);
				if (pMember && this->GetMapID() == pMember->GetMapID() && pMember->GetID() != this->GetID())
					nCount++;
			}
			if (nCount > 0)
			{
				int nMoney2 = ::MulDiv(nMoney, 30, 100); if (nMoney2 < 0) nMoney2 = 0; nMoney2 /= nCount;
				int nMoney1 = ::MulDiv(nMoney, 70, 100);
				if (nMoney1 > 0)
				{
					GainMoney(nMoney1, SYNCHRO_TRUE);
					if(nMoney1 >= PICK_MORE_MONEY)
					{
						CMsgAction	msg;
						IF_OK(msg.Create(GetID(), GetPosX(), GetPosY(), GetDir(), actionGetMoney, nMoney1))
							SendMsg(&msg);
					}
					this->SendSysMsg(STR_PICK_MONEY, nMoney1);
					this->AddShadinessMoney(nMoney1, false);
				}
				if (nMoney2 > 0)
				{
					for(int i = 0; i < nAmount; i++)
					{
						CUser* pMemberUser = pTeam->GetMember(i);
						if (pMemberUser && this->GetMapID() == pMemberUser->GetMapID() && pMemberUser->GetID() != this->GetID())
						{
							pMemberUser->GainMoney(nMoney2, SYNCHRO_TRUE);
							if(nMoney2 >= PICK_MORE_MONEY)
							{
								CMsgAction	msg1;
								IF_OK(msg1.Create(pMemberUser->GetID(), pMemberUser->GetPosX(), pMemberUser->GetPosY(), pMemberUser->GetDir(), actionGetMoney, nMoney2))
									pMemberUser->SendMsg(&msg1);
							}
							pMemberUser->SendSysMsg("You got %d gold shared by your team!", nMoney2);
							pMemberUser->AddShadinessMoney(nMoney2, false);
						}
					}
				}
			}
			else
			{
				GainMoney(nMoney, SYNCHRO_TRUE);
				if(nMoney >= PICK_MORE_MONEY)
				{
					CMsgAction	msg;
					IF_OK(msg.Create(GetID(), GetPosX(), GetPosY(), GetDir(), actionGetMoney, nMoney))
						SendMsg(&msg);
				}
				this->SendSysMsg(STR_PICK_MONEY, nMoney);
				this->AddShadinessMoney(nMoney, false);
			}
		}
		else
		{
			GainMoney(nMoney, SYNCHRO_TRUE);
			if(nMoney >= PICK_MORE_MONEY)
			{
				CMsgAction	msg;
				IF_OK(msg.Create(GetID(), GetPosX(), GetPosY(), GetDir(), actionGetMoney, nMoney))
					SendMsg(&msg);
			}
			this->SendSysMsg(STR_PICK_MONEY, nMoney);
			this->AddShadinessMoney(nMoney, false);
		}
	}
	else
	{
		OBJID idOld = GetID();
		CItem* pItem = pMapItem->DetachItem();
		if (pItem)
		{
			idOld = pItem->GetInt(ITEMDATA_PLAYERID);
			int nPosition = this->QueryPackage()->GetItemPositionByType(pItem->GetInt(ITEMDATA_TYPE));
			pItem->SetInt(ITEMDATA_OWNERID, GetID(), false);
			pItem->SetInt(ITEMDATA_PLAYERID, GetID(), false);
			pItem->SetInt(ITEMDATA_POSITION, nPosition, false);
			DEBUG_TRY{
				MapManager()->QueryMapItemSet()->DelObj(pMapItem->GetID());
				pItem = this->AwardItemByItem(pItem, SYNCHRO_TRUE, true, 1);
			}DEBUG_CATCH("CUser::PickMapItem")
		}
		else
		{
			ItemInfoStruct info;
			memcpy(&info, pMapItem->GetInfo(), sizeof(info));
			info.idOwner	= GetID();
			info.idPlayer	= GetID();
			info.nPosition	= this->QueryPackage()->GetItemPositionByType(info.idType);
			DEBUG_TRY{
				MapManager()->QueryMapItemSet()->DelObj(pMapItem->GetID());
				pItem = this->AwardItem(&info, SYNCHRO_TRUE, true, 1);
			}DEBUG_CATCH("CUser::PickMapItem AwardItem")
		}

		if(pItem)
		{
			bool bPlunder = false;
			if (idOld != GetID() && !this->IsBizPartner(idOld))
			{
				bPlunder = true;
				if (!pItem->IsPlunder())
				{
					pItem->SetPlunder(true, false);
					pItem->SendInfo(this);
				}
			}
			this->ItemLog(pItem, true);
			if (pItem->IsNonsuchItem())
			{
				::MyLogSave(bPlunder ? "gmlog/pick_item_plunder" : "gmlog/pick_item", "%s(%u) pick item:[id=%u, type=%u], dur=%d, max_dur=%d",
						this->GetName(),
						this->GetID(),
						pItem->GetID(),
						pItem->GetInt(ITEMDATA_TYPE),
						pItem->GetInt(ITEMDATA_AMOUNT),
						pItem->GetInt(ITEMDATA_AMOUNTLIMIT));
			}

			if(pItem->IsNeedIdent())
				this->SendSysMsg(STR_GOT_IDENT_ITEM, pItem->GetStr(ITEMDATA_NAME));
			else
				this->SendSysMsg(STR_GOT_ITEM, pItem->GetStr(ITEMDATA_NAME));
		}
	}

	CMsgMapItem msg;
	IF_OK (msg.Create(this->GetID(), this->GetPosX(), this->GetPosY(), MSGMAPITEM_PICK))
		this->BroadcastRoomMsg(&msg, EXCLUDE_SELF);

	return true;
}

bool CUser::CreateSquareDeal(CUser* pTarget)
{
	ISquareDeal* pSquareDeal = CSquareDeal::CreateNew();
	CHECKF(pSquareDeal);

	if (pSquareDeal->Create(m_ifaceSquareDeal, pTarget->m_ifaceSquareDeal))
		return true;

	pSquareDeal->Release();
	return false;
}

void CUser::XUserSquareDeal::CheckDistance()
{
	if(!m_pSquareDeal)
		return ;

	if(m_pSquareDeal->GetTarget()->GetMapID() == m_pParent->GetMapID()
			&& m_pSquareDeal->GetTarget()->GetDistance(m_pParent->GetPosX(), m_pParent->GetPosY()) <= CELLS_PER_VIEW)
		return ;

	m_pSquareDeal->Release();
	return ;
}

bool CUser::XUserSquareDeal::Create(ISquareDeal* pSquareDeal)
{
	if(m_pSquareDeal)
		return false;

	m_pSquareDeal = pSquareDeal;

	CMsgTrade	msg;
	CHECKF(msg.Create(_TRADE_OPEN, m_pSquareDeal->GetTarget()->GetID()));
	m_pParent->SendMsg(&msg);

	return true;
}

ULONG CUser::XUserSquareDeal::Release()
{
	CHECKF(m_pSquareDeal);

	m_pSquareDeal = NULL;
	return 1;
}

CUser::XUserSquareDeal::~XUserSquareDeal()
{
	SAFE_RELEASE(m_pSquareDeal);
}

bool CUser::XUserSquareDeal::AddItem(CItem* pItem, int nAmount, int nAllWeight)
{
	CHECKF(m_pSquareDeal);
	CHECKF (pItem);

	CMsgItemInfo	msg;
	CHECKF(msg.Create(pItem, ITEMINFO_TRADE));
	m_pParent->SendMsg(&msg);

	return true;
}

bool CUser::XUserSquareDeal::AddMoney(int nAllMoney)
{
	CHECKF(m_pSquareDeal);

	if((DWORD)nAllMoney > _MAX_MONEYLIMIT - m_pParent->GetMoney())
		return false;

	CMsgTrade	msg;
	CHECKF(msg.Create(_TRADE_MONEYALL, nAllMoney));
	m_pParent->SendMsg(&msg);

	return true;
}

bool CUser::XUserSquareDeal::AddEmoney(int nAllEmoney)
{
	CHECKF(m_pSquareDeal);

	if((DWORD)nAllEmoney > _MAX_MONEYLIMIT - m_pParent->GetEmoney())
		return false;

	CMsgTrade	msg;
	CHECKF(msg.Create(_TRADE_EMONEYALL, nAllEmoney));
	m_pParent->SendMsg(&msg);

	return true;
}

void CUser::XUserSquareDeal::ClickOK()
{
	CHECK(m_pSquareDeal);

	CMsgTrade	msg;
	CHECK(msg.Create(_TRADE_OK, 0));
	m_pParent->SendMsg(&msg);

	return ;
}
int CUser::GetAuctionPackageAmount(OBJID idNpc,int nPosition )
{
	if(!m_pStorage)
		m_pStorage	= CPackage::CreateNew();
	CHECKF(m_pStorage);
	CHECKF(m_pStorage->Create(nPosition, GetID(), GetID(), Database()));
	int count = 0;
    for(int i = 0;i < m_pStorage->GetAmount();i++)
	{
		if(m_pStorage->GetItemByIndex(i) && m_pStorage->GetItemByIndex(i)->GetInt(ITEMDATA_TYPE)!= AUCTION_CHIP)
			count++;
		if(count >= PACKAGE_AUCTION_LIMIT)
			break;
	}
	return count;
}
bool CUser::SendStorageInfo(OBJID idNpc, int nPosition )
{
	CHECKF(nPosition != ITEMPOSITION_STORAGE);
	if(!m_pStorage)
		m_pStorage	= CPackage::CreateNew();
	CHECKF(m_pStorage);
    if(nPosition == ITEMPOSITION_AUCTION_STORAGE)
		idNpc = GetID();
	else
    	idNpc	= STORAGE_NPC_ID;
	CHECKF(m_pStorage->Create(nPosition, idNpc, GetID(), Database()));
	return m_pStorage->SendInfo(this);
}
bool CUser::AuctionGoodsBackOff(CItem * pItem, int nPosition, bool bWithUser)
{
	if(!m_pStorage)
		m_pStorage	= CPackage::CreateNew();
	CHECKF(m_pStorage);
	CHECKF(m_pStorage->Create(nPosition, GetID(), GetID(), Database()));
	if(bWithUser)
		return m_pStorage->CheckIn(this, pItem, true);
	return m_pStorage->CheckIn(pItem);
}

bool CUser::CheckIn(OBJID idNpc, CItem* pItem, bool bUpdate , int nPosition )
{
	CHECKF(nPosition != ITEMPOSITION_STORAGE);
	if(!m_pStorage)
		m_pStorage	= CPackage::CreateNew();
	CHECKF(m_pStorage);
	idNpc	= STORAGE_NPC_ID;
	CHECKF(m_pStorage->Create(nPosition, idNpc, GetID(), Database()));
	return m_pStorage->CheckIn(this, pItem, bUpdate);
}

CItem* CUser::CheckOut(OBJID idNpc, OBJID idItem, bool bUpdate, int nPosition )
{
	CHECKF(nPosition != ITEMPOSITION_STORAGE);
	CHECKF(m_pStorage);
    if(nPosition == ITEMPOSITION_AUCTION_STORAGE)
		idNpc	= GetID();
	else
		idNpc   = STORAGE_NPC_ID;
	CHECKF(m_pStorage->Create(nPosition, idNpc, GetID(), Database()));
	CItem* pItem = m_pStorage->CheckOut(this, idItem, bUpdate);
	if(nPosition == ITEMPOSITION_AUCTION_STORAGE && pItem && CItem::IsEudemon(pItem->GetInt(ITEMDATA_TYPE)))
	{
		CEudemonData* pData = pItem->QueryEudemonData();
		if(pData && _stricmp("SYSTEM", pData->GetStr(EUDEMONDATA_ORI_OWNER_NAME)) == 0)
		{
			pData->SetStr(EUDEMONDATA_ORI_OWNER_NAME, this->GetName(), _MAX_NAMESIZE);
			pData->Update();
		}
	}
	return pItem;
}
OBJID CUser::ChkUpEqQuality	(CItem* pItem, bool bSendHint )
{
	if (!(pItem && pItem->IsEquipment()))
		return ID_NONE;

	if (pItem->GetInt(ITEMDATA_AMOUNT) < pItem->GetInt(ITEMDATA_AMOUNTLIMIT))
	{
		if (bSendHint)
			this->SendSysMsg(STR_REPAIR_THEN_IMPROVE);

		return ID_NONE;
	}

	int nQuality = pItem->GetQuality();
	if (nQuality < 3 || nQuality >= 9)
	{
		if (bSendHint)
			this->SendSysMsg(STR_SUPERIOR_ALREADY);

		return ID_NONE;
	}

	OBJID idType = pItem->GetInt(ITEMDATA_TYPE);
	if (nQuality < 5)
		idType		= (idType/10)*10+5;

	OBJID idNewType = idType+1;
	if (!ItemType()->QueryItemType(idNewType))
	{
		if (bSendHint)
			this->SendSysMsg(STR_CONNOT_IMPROVE);

		return ID_NONE;
	}

	return idNewType;
}

OBJID CUser::ChkUpEqLevel	(CItem* pItem, bool bSendHint )
{
	if (!(pItem && pItem->IsEquipment()))
		return ID_NONE;

	switch(pItem->GetItemSubType())
	{
	case 112:
	case 135:
	case 136:
	case 137:
	case 138:
	case 139:
		{
			if (bSendHint)
				this->SendSysMsg(STR_UPGRADE_NOMORE);

			return ID_NONE;
		}
		break;
	}

	int nQuality = pItem->GetQuality();
	if (nQuality < 3)
		return ID_NONE;

	if (pItem->GetInt(ITEMDATA_AMOUNT)/100 < pItem->GetInt(ITEMDATA_AMOUNTLIMIT)/100)
	{
		if (bSendHint)
			this->SendSysMsg(STR_REPAIR_THEN_UPGRADE);

		return ID_NONE;
	}

	OBJID idType	= pItem->GetInt(ITEMDATA_TYPE);
	OBJID idNewType = idType;
	if (pItem->IsShield() || pItem->IsArmor() || pItem->IsHelmet())
	{
		if ((idType/10)%10 >= 9)
		{
			if (pItem->IsArmor())
			{
				idNewType += 5000;
			}
			else if (pItem->IsHelmet())
			{
				int nThousand = (idType/1000)%10;
				idNewType -= nThousand*1000;
				idNewType += 2000;

				int nTen = (idType/10)%10;
				idNewType -= nTen*10;
				idNewType += nThousand*10;
			}

			if (idType == idNewType)
			{
				if (bSendHint)
					this->SendSysMsg(STR_UPGRADE_NOMORE);

				return ID_NONE;
			}
			else
			{
				if (ItemType()->QueryItemType(idNewType))
				{
					return idNewType;
				}
				else
				{
					if (bSendHint)
						this->SendSysMsg(STR_UPGRADE_NOMORE);

					return ID_NONE;
				}
			}
		}

		while(true)
		{
			idNewType += 10;
			if (ItemType()->QueryItemType(idNewType))
				break;

			if ((idNewType/10)%10 >= 9)
			{
				if (bSendHint)
					this->SendSysMsg(STR_UPGRADE_NOMORE);

				return ID_NONE;
			}
		}
	}
	else
	{
		if ((idType/10)%100 >= 22)
		{
			if (bSendHint)
				this->SendSysMsg(STR_UPGRADE_NOMORE);

			return ID_NONE;
		}

		while (true)
		{
			idNewType += 10;

			if (ItemType()->QueryItemType(idNewType))
				break;

			if ((idNewType%1000)/10 >= 22)
			{
				if (bSendHint)
					this->SendSysMsg(STR_UPGRADE_NOMORE);

				return ID_NONE;
			}
		}
	}

	return idNewType;
}

bool CUser::GetUpEpQualityInfo	(CItem* pItem, int& nChance, OBJID& idNewType, bool bSendHint )
{
	idNewType = this->ChkUpEqQuality(pItem, bSendHint);
	if (ID_NONE == idNewType)
		return false;

	nChance = 100;
	switch(pItem->GetQuality())
	{
	case 6:
		nChance = 50;
		break;
	case 7:
		nChance = 33;
		break;
	case 8:
		nChance = 20;
		break;
	default:
		nChance = 100;
		break;
	}

	int nFactor = pItem->GetInt(ITEMDATA_REQ_LEVEL);
	if (nFactor > 70 )
		nChance = nChance*(100-(nFactor-70)*1.0)*0.01;

	nChance = __max(1, nChance);
	return true;
}

bool CUser::GetUpEpLevelInfo	(CItem* pItem, int& nChance, OBJID& idNewType, bool bSendHint )
{
	idNewType = this->ChkUpEqLevel(pItem, bSendHint);
	if (ID_NONE == idNewType)
		return false;

	OBJID idType = pItem->GetInt(ITEMDATA_TYPE);

	nChance = 100;
	if (pItem->IsShield() || pItem->IsArmor() || pItem->IsHelmet())
	{
		int nLev = (idType%100)/10;
		switch(nLev)
		{
		case 5:
			nChance = 50;
			break;
		case 6:
			nChance = 40;
			break;
		case 7:
			nChance = 30;
			break;
		case 8:
		case 9:
			nChance = 20;
			break;
		default:
			nChance = 500;
			break;
		}

		int nQuality = idType%10;
		switch(nQuality)
		{
		case 6:
			nChance = nChance*90/100;
			break;
		case 7:
			nChance = nChance*70/100;
			break;
		case 8:
			nChance = nChance*30/100;
			break;
		case 9:
			nChance = nChance*10/100;
			break;
		default:
			break;
		}
	}
	else
	{
		int nLev = (idType%1000)/10;
		switch(nLev)
		{
		case 11:
			nChance = 95;
			break;
		case 12:
			nChance = 90;
			break;
		case 13:
			nChance = 85;
			break;
		case 14:
			nChance = 80;
			break;
		case 15:
			nChance = 75;
			break;
		case 16:
			nChance = 70;
			break;
		case 17:
			nChance = 65;
			break;
		case 18:
			nChance = 60;
			break;
		case 19:
			nChance = 55;
			break;
		case 20:
			nChance = 50;
			break;
		case 21:
			nChance = 45;
			break;
		case 22:
			nChance = 40;
			break;
		default:
			nChance = 500;
			break;
		}

		int nQuality = idType%10;
		switch(nQuality)
		{
		case 6:
			nChance = nChance*90/100;
			break;
		case 7:
			nChance = nChance*70/100;
			break;
		case 8:
			nChance = nChance*30/100;
			break;
		case 9:
			nChance = nChance*10/100;
			break;
		default:
			break;
		}
	}

	nChance = __min(100, __max(1, nChance));
	return true;
}

int	CUser::GetChanceUpEpQuality	(int nPosition, bool bSendHint )
{
	CItem* pItem = GetEquipItemByPos(nPosition);
	if (!pItem)
		return -1;

	OBJID idNewType = ID_NONE;
	int nChance = 0;

	if (this->GetUpEpQualityInfo(pItem, nChance, idNewType, bSendHint))
		return nChance;
	else
		return -1;
}

int CUser::GetChanceUpEpLevel	(int nPosition, bool bSendHint )
{
	CItem* pItem = GetEquipItemByPos(nPosition);
	if (!pItem)
		return -1;

	OBJID idNewType = ID_NONE;
	int nChance = 0;

	if (this->GetUpEpLevelInfo(pItem, nChance, idNewType, bSendHint))
		return nChance;
	else
		return -1;
}

void CUser::UpEquipmentQuality	(OBJID idEquipment, OBJID idTreasure)
{
	ASSERT(!"CUser::UpEquipmentQuality");
}
void CUser::UpEquipmentLevel (OBJID idEquipment, OBJID idTreasure)
{
	Statis()->m_dwPart2++;
	CItem* pTreasure = this->GetItem(idTreasure);
	IF_NOT (pTreasure)
		return;

	if (pTreasure->GetInt(ITEMDATA_TYPE) != TYPE_SHOOTINGSTAR
			&& pTreasure->GetInt(ITEMDATA_TYPE) != TYPE_DIVOICEITEM)
	{
		this->SendSysMsg(STR_METEOR);
		return;
	}

	CItem* pItem = this->GetItem(idEquipment);
	IF_NOT(pItem && pItem->IsEquipment())
		return;

	OBJID idNewType = ID_NONE;
	int nChance = 0;

	if (!this->GetUpEpLevelInfo(pItem, nChance, idNewType, true))
		return;

	if (pTreasure->GetInt(ITEMDATA_TYPE) == TYPE_DIVOICEITEM)
		nChance = nChance*130/100;

	this->EraseItem(idTreasure, SYNCHRO_TRUE);

	ItemInfoStruct infoItem;
	pItem->GetInfo(&infoItem);

	if (::RandGet(100) < nChance)
	{
		this->EraseItem(idEquipment, SYNCHRO_TRUE);

		CItem* pItem = this->AwardItem(idNewType, SYNCHRO_FALSE, IDENT_OK, NO_COMBINE, 0);
		IF_NOT (pItem)
			return;

		pItem->SetInt(ITEMDATA_GEM1, infoItem.nGem1, UPDATE_FALSE);
		pItem->SetInt(ITEMDATA_GEM2, infoItem.nGem2, UPDATE_FALSE);

		pItem->SetInt(ITEMDATA_MAGIC1, infoItem.nMagic1, UPDATE_FALSE);
		pItem->SetInt(ITEMDATA_MAGIC2, infoItem.nMagic2, UPDATE_FALSE);
		pItem->SetInt(ITEMDATA_MAGIC3, infoItem.nMagic3, UPDATE_FALSE);

		pItem->SetInt(ITEMDATA_DATA, infoItem.nData, UPDATE_FALSE);

		int nAmountLimit = pItem->GetInt(ITEMDATA_AMOUNTLIMIT);
		if (::RandGet(100) < 2)
		{
			nAmountLimit += (::RandGet(3)+1)*100;
			pItem->SetInt(ITEMDATA_AMOUNTLIMIT, nAmountLimit, UPDATE_FALSE);
		}

		int nDurEffect = pItem->GetGemDurEffect(700000+pItem->GetInt(ITEMDATA_GEM1));
		nDurEffect += pItem->GetGemDurEffect(700000+pItem->GetInt(ITEMDATA_GEM2));

		if (nDurEffect > 0)
		{
			nAmountLimit = nAmountLimit*(100+nDurEffect)/100;
			pItem->SetInt(ITEMDATA_AMOUNTLIMIT, nAmountLimit, UPDATE_FALSE);
			pItem->SetInt(ITEMDATA_AMOUNT, nAmountLimit, UPDATE_FALSE);
		}

		if (::RandGet(CHANCE_MAKEHOLE) < 1)
		{
			if (GEM_NONE == pItem->GetInt(ITEMDATA_GEM1))
				pItem->SetInt(ITEMDATA_GEM1, GEM_HOLE);
			else if (GEM_NONE == pItem->GetInt(ITEMDATA_GEM2))
				pItem->SetInt(ITEMDATA_GEM2, GEM_HOLE);
		}

		pItem->SaveInfo();

		CMsgItemInfo msg;
		IF_OK (msg.Create(pItem, ITEMINFO_ADDITEM))
			this->SendMsg(&msg);
	}
	else
	{
		CMsgItemInfo msg;
		IF_OK (msg.Create(pItem, ITEMINFO_UPDATE))
			this->SendMsg(&msg);
	}
}
#include "MsgInteract.h"
void CUser::Mine(IRole* pRole)
{
	if (!this->IsAlive())
		return;

	if (m_tMine.IsActive())
		return;

	if (m_pTransformation)
		return;

	if (!m_pWeaponR || !m_pWeaponR->IsType(ITEMTYPE_kind30))
	{
		this->SendSysMsg(STR_MINE_WITH_PECKER);
		return;
	}

	CHECK (pRole);
	CNpc* pTarget = NULL;
	CHECK (pRole->QueryObj(OBJ_NPC, IPP_OF(pTarget)));

	if (GetDistance(pTarget->QueryMapThing()) > _MINE_RANGE)
		return;

	this->QueryRole()->DetachStatus(STATUS_HIDDEN);

	m_tMine.Startup(3000);

	m_pMineTarget	= pTarget;
	m_nMineCount = 0;
}

void CUser::StopMine(void)
{
	m_tMine.Clear();
	m_pMineTarget = NULL;
	m_nMineCount = 0;
}

void CUser::ProcessMineTimer(void)
{
	if (!this->IsAlive())
	{
		this->StopMine();
		return;
	}

	if (!m_pMineTarget || m_pMineTarget->GetType() != _ROLE_MINE_NPC)
	{
		this->StopMine();
		return;
	}

	if (!m_pWeaponR || !m_pWeaponR->IsType(ITEMTYPE_kind30))
	{
		this->SendSysMsg(STR_NEED_PICK);
		this->StopMine();
		return;
	}

	enum { ORE_IRON=1040000, ORE_COPPER=1040010, ORE_SILVER=1040020, ORE_GOLD=1040030 };
	enum {
		NONE	= 0,
		IRON	= 1,
		COPPER	= 2,
		SILVER	= 3,
		GOLD	= 4,
		MAX_TYPE, };

	OBJID	setOreType[MAX_TYPE] = {
		ID_NONE,
		ORE_IRON,
		ORE_COPPER,
		ORE_SILVER,
		ORE_GOLD,
	};

	int nFactor = (500 - __max(0, m_nMineCount-100))/500;

	OBJID idType = ID_NONE;

	::RandGet(100, true);

	int nRand = (10000-1)-::RandGet(10000);

	bool bStopMine = false;
	for (int i=0; i<4; i++)
	{
		DWORD dwData = m_pMineTarget->GetInt((NPCDATA)(NPCDATA_DATA0+i));
		if (dwData == 0)
			continue;

		int nType = dwData / 1000000;
		IF_NOT (nType>0 && nType < MAX_TYPE)
		{
			LOGERROR("Invalid NPC data value [NPC ID=%u, data%d=%u]", m_pMineTarget->GetID(), i, dwData);
			continue;
		}
		int nMinQuality = (dwData / 100000) % 10;
		int nChance = dwData % 100000;

		nChance *= nFactor;
		if (nRand < nChance)
		{

			OBJID idType = setOreType[nType];
			idType += __min(9, (nMinQuality + ::RandGet(10 - nMinQuality)));

			if (!this->AwardItem(idType, SYNCHRO_TRUE, false, true, 0))
			{
				POINT	pos;
				pos.x	= this->GetPosX();
				pos.y	= this->GetPosY();
				const int DROP_MINE_RANGE	= 1;
				if (this->GetMap() && this->GetMap()->FindDropItemCell(DROP_MINE_RANGE, &pos))
				{
					CMapItem* pMapItem = CMapItem::CreateNew();
					if (pMapItem)
					{
						IF_OK(pMapItem->Create(MapManager()->SpawnMapItemID(), GetMap(), pos, idType, this->GetID()))
						{
							MapManager()->QueryMapItemSet()->AddObj(pMapItem);
						}
						else
						{
							pMapItem->ReleaseByOwner();
						}
					}
				}
				else
				{
					bStopMine = true;
				}
			}

			switch (nType)
			{
			case IRON:
				this->SendSysMsg(STR_IRON_ORE);
				break;
			case COPPER:
				this->SendSysMsg(STR_COPPER_ORE);
				break;
			case SILVER:
				this->SendSysMsg(STR_SILVER_ORE);
				break;
			case GOLD:
				this->SendSysMsg(STR_GOLD_ORE);
				break;
			}

			break;
		}
	}

	m_nMineCount++;

	CMsgInteract msg;
	IF_OK (msg.Create(INTERACT_MINE, this->GetID(), m_pMineTarget->GetID(), this->GetPosX(), this->GetPosY(), this->GetDir()))
		this->BroadcastRoomMsg(&msg, INCLUDE_SELF);

	if (bStopMine)
		StopMine();
}

bool CUser::MultiDelItem(OBJID idTypeFirst, OBJID idTypeLast, int nNum, bool bFlag)
{
	CHECKF(m_pPackage);
	int nItems	= m_pPackage->GetAmount();
	if (nItems > 0)
	{
		int nCount = 0;
		OBJID* id = new OBJID[nItems];

		nCount = m_pPackage->MultiGetItem(idTypeFirst, idTypeLast, nNum, id, nItems, bFlag);

		if (nCount >= nNum)
		{
			for (int i=0; i<nCount; i++)
				this->EraseItem(id[i], SYNCHRO_TRUE);

			delete [] id;
			return true;
		}
		else
			delete [] id;
	}
	return false;
}

bool CUser::MultiCheckItem(OBJID idTypeFirst, OBJID idTypeLast, int nNum, bool bFlag)
{
	CHECKF(m_pPackage);
	return m_pPackage->MultiCheckItem(idTypeFirst, idTypeLast, nNum, bFlag);
}

int CUser::CountCard(void)
{
	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT id FROM %s WHERE account_id=%u && used=0 && chk_sum=%u+(ref_id>>1)", _TBL_CARD, this->GetAccountID(), this->GetAccountID()^CARD_FEE_POINT);
	int nCount = Database()->CountRecord(szSQL);
	return __max(0, nCount);
}

int CUser::CountUsedCard(void)
{
	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT id FROM %s WHERE account_id=%u && used=1 && chk_sum=%u+(ref_id>>1)", _TBL_CARD, this->GetAccountID(), this->GetAccountID()^CARD_FEE_POINT);
	int nCount = Database()->CountRecord(szSQL);
	return __max(0, nCount);
}

#include "GameLogicFunc.h"
bool CUser::CheckOutCard(void)
{
	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT * FROM %s WHERE account_id=%u && used=0 && chk_sum=%u+(ref_id>>1)", _TBL_CARD, GetAccountID(), GetAccountID() ^ CARD_FEE_POINT);
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(!pRes)
		return false;
	if(pRes->RecordCount() == 0)
		return false;

	OBJID idRef = pRes->LoadUInt("ref_id");
	pRes->SetUInt("used", 1);
	pRes->SetUInt("time_stamp", ::TimeGet(TIME_MINUTE));
	pRes->UpdateRecord(false);
	this->AddAttrib(_USERATTRIB_EMONEY, ::GetCard2Emoney(), SYNCHRO_TRUE);
	::EmoneyTraceLog(6, idRef, GetID(), ::GetCard2Emoney());
	::MyLogSave("gmlog/card_checkout", "Checkout card1 userid:%u user_name:%s idRef:%u price:%u", GetID(), GetName(), idRef, ::GetCard2Emoney());
	return true;
}
int CUser::CountCard2(void)
{
	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT id FROM %s WHERE account_id=%u && used=0 && chk_sum=%u+(ref_id>>1)", _TBL_CARD2, this->GetAccountID(), this->GetAccountID()^CARD_FEE_POINT2);
	int nCount = Database()->CountRecord(szSQL);
	return __max(0, nCount);
}

int CUser::CountUsedCard2(void)
{
	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT id FROM %s WHERE account_id=%u && used=1 && chk_sum=%u+(ref_id>>1)", _TBL_CARD2, this->GetAccountID(), this->GetAccountID()^CARD_FEE_POINT2);
	int nCount = Database()->CountRecord(szSQL);
	return __max(0, nCount);
}

bool CUser::CheckOutCard2(void)
{
	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT * FROM %s WHERE account_id=%u && used=0 && chk_sum=%u+(ref_id>>1)", _TBL_CARD2, GetAccountID(), GetAccountID() ^ CARD_FEE_POINT2);
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(!pRes)
		return false;
	if(pRes->RecordCount() == 0)
		return false;

	OBJID idRef = pRes->LoadUInt("ref_id");
	pRes->SetUInt("used", 1);
	pRes->SetUInt("time_stamp", ::TimeGet(TIME_MINUTE));
	pRes->UpdateRecord(false);
	this->AddAttrib(_USERATTRIB_EMONEY, ::GetCardEmoney(), SYNCHRO_TRUE);
	::EmoneyTraceLog(8, idRef, GetID(), ::GetCardEmoney());
	::MyLogSave("gmlog/card_checkout", "Checkout card2 userid:%u user_name:%s idRef:%u price:%u", GetID(), GetName(), idRef, ::GetCardEmoney());
	return true;
}
#include "GameMap.h"
#include "GameLogicFunc.h"
#include "EudemonInfo.h"
bool CUser::CheckOutCard2Mul()
{
	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT * FROM %s WHERE account_id=%u && used=0 && chk_sum=%u+(ref_id>>1)", _TBL_CARD2, GetAccountID(), GetAccountID() ^ 0xBE6E1);
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(!pRes)
		return false;

	int nEmoney	= ::GetCardEmoney();
	int nCount	= 0;
	DEBUG_TRY
	for(UINT i = 0; i < pRes->RecordCount(); i++)
	{
		OBJID idRef = pRes->LoadUInt("ref_id");
		pRes->SetUInt("used", 1);
		pRes->SetUInt("time_stamp", ::TimeGet(TIME_MINUTE));
		pRes->UpdateRecord(false);
		this->AddAttrib(_USERATTRIB_EMONEY, nEmoney, SYNCHRO_FALSE);
		::EmoneyTraceLog(8, idRef, GetID(), nEmoney);
		::MyLogSave("gmlog/card_checkout", "Checkout card2 userid:%u user_name:%s idRef:%u price:%u", GetID(), GetName(), idRef, nEmoney);
		nCount++;
		pRes->MoveNext();
	}
	DEBUG_CATCH("CheckOutCard2Mul_for")
	SendTaskDataAttrib(_USERATTRIB_EMONEY, 1);
	if(nCount > 0)
		this->SendMessageBox("You claimed a total worth %d yuan: %d EP in all.", nCount*50, nCount*nEmoney);
	return true;
}

bool CUser::CheckOutAllCard()
{
	SQLBUF	szSQL;
	OBJID	idAccount	= GetAccountID();
	int		nCount1		= 0;
	int		nCount2		= 0;
	sprintf(szSQL, "SELECT * FROM %s WHERE account_id=%u && used=0 && chk_sum=%u+(ref_id>>1)", _TBL_CARD, idAccount, idAccount ^ 0xBE6E0);
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		DEBUG_TRY
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			OBJID idRef = pRes->LoadUInt("ref_id");
			pRes->SetUInt("used", 1);
			pRes->SetUInt("time_stamp", ::TimeGet(TIME_MINUTE));
			pRes->UpdateRecord(false);
			this->AddAttrib(_USERATTRIB_EMONEY, ::GetCard2Emoney(), SYNCHRO_FALSE);
			::EmoneyTraceLog(6, idRef, GetID(), ::GetCard2Emoney());
			::MyLogSave("gmlog/card_checkout", "Checkout card1 userid:%u user_name:%s idRef:%u price:%u", GetID(), GetName(), idRef, ::GetCard2Emoney());
			nCount1++;
			pRes->MoveNext();
		}
		DEBUG_CATCH("CheckOutAllCard")
	}

	memset(szSQL, 0, sizeof(szSQL));
	sprintf(szSQL, "SELECT * FROM %s WHERE account_id=%u && used=0 && chk_sum=%u+(ref_id>>1)", _TBL_CARD2, idAccount, idAccount ^ 0xBE6E1);
	CAutoPtr<IRecordset> pRes2 = Database()->CreateNewRecordset(szSQL, true);
	if(pRes2)
	{
		DEBUG_TRY
		for(UINT i = 0; i < pRes2->RecordCount(); i++)
		{
			OBJID idRef = pRes2->LoadUInt("ref_id");
			pRes2->SetUInt("used", 1);
			pRes2->SetUInt("time_stamp", ::TimeGet(TIME_MINUTE));
			pRes2->UpdateRecord(false);
			this->AddAttrib(_USERATTRIB_EMONEY, ::GetCardEmoney(), SYNCHRO_FALSE);
			::EmoneyTraceLog(8, idRef, GetID(), ::GetCardEmoney());
			::MyLogSave("gmlog/card_checkout", "Checkout card2 userid:%u user_name:%s idRef:%u price:%u", GetID(), GetName(), idRef, ::GetCardEmoney());
			nCount2++;
			pRes2->MoveNext();
		}
		DEBUG_CATCH("CheckOutAllCard2")
	}
	SendTaskDataAttrib(_USERATTRIB_EMONEY, 1);
	if(nCount1 > 0 || nCount2 > 0)
		this->SendMessageBox("You have claimed %d EP!", ::GetCardEmoney()*nCount2 + ::GetCard2Emoney()*nCount1);
	return true;
}

BYTE CUser::IsCardCheckOutAble()
{
	SQLBUF	szSQL;
	OBJID	idAccount	= GetAccountID();
	sprintf(szSQL, "SELECT * FROM %s WHERE account_id=%u && used=0 && chk_sum=%u+(ref_id>>1)", _TBL_CARD, idAccount, idAccount ^ 0xBE6E0);
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes && pRes->RecordCount() > 0)
		return true;

	memset(szSQL, 0, sizeof(szSQL));
	sprintf(szSQL, "SELECT * FROM %s WHERE account_id=%u && used=0 && chk_sum=%u+(ref_id>>1)", _TBL_CARD2, idAccount, idAccount ^ 0xBE6E1);
	CAutoPtr<IRecordset> pRes2 = Database()->CreateNewRecordset(szSQL, true);
	if(pRes2 && pRes2->RecordCount() > 0)
		return true;
	return false;
}

void CUser::CheckEquipDurability()
{
	for(int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		CItem* pEquip = GetEquipItemByPos(i);
		if(pEquip && pEquip->IsDurLow())
			this->SendSysMsg("Your equipment %s has low durability; if worn out it will temporarily lose its effect.", pEquip->GetStr(ITEMDATA_NAME));
	}
}

bool CUser::IsEquipUpLevelLimit(CItem* pEquip)
{
	CHECKF(pEquip);

	OBJID idType = pEquip->GetInt(ITEMDATA_TYPE);
	if(idType % 1000 >= 990)
		return true;
	CItemTypeData* pType = ItemType()->QueryItemType(idType + 10);
	if(!pType)
		return true;
	if(pType->GetInt(ITEMTYPEDATA_REQ_LEVEL) > this->GetLev())
		return true;
	return false;
}

bool CUser::UpdateBroadcastSet(bool bClearSet )
{
	CGameMap* pMap = GetMap();
	CHECKF(pMap);

	typedef std::vector<IRole*>		ROLE_SET;
	typedef std::vector<IMapThing*>	THING_SET;
	ROLE_SET		setNewRole;
	THING_SET		setNewMapItem;
	int nPosX = GetPosX();
	int nPosY = GetPosY();
	int x,y,z;
	IRole*	pRole = NULL;
	FOR_9_BLOCKTHINGS(pMap, nPosX, nPosY)
	{
		IMapThing* pTarget = pMap->QueryThingByIndex(x,y,z);
		if(!pTarget)
			continue;

		if (abs(pTarget->GetPosX() - nPosX) <= CELLS_PER_VIEW
			&& abs(pTarget->GetPosY() - nPosY) <= CELLS_PER_VIEW)
		{
			if (pTarget->QueryRole(IPP_OF(pRole)))
			{
				if (pRole->GetID() != this->GetID())
					setNewRole.push_back(pRole);
			}
			else
			{
				setNewMapItem.push_back(pTarget);
			}
		}
	}

	{
		BROADCAST_SET::iterator it = m_setBCRole.begin();
		for (; it!=m_setBCRole.end(); )
		{
			OBJID id = *it;
			bool  bMatch = false;
			ROLE_SET::iterator iter = setNewRole.begin();
			for (; iter!=setNewRole.end(); iter++)
			{
				IRole* pRole = *iter;
				if (pRole && pRole->GetID() == id)
				{
					bMatch = true;
					setNewRole.erase(iter);
					break;
				}
			}
			BROADCAST_SET::iterator itErase = it;
			++it;
			if (!bMatch)
			{
				m_setBCRole.erase(itErase);

				RemoveFromBCRoleSet(id);

				IRole* pRole = RoleManager()->QueryRole(id);
				if (pRole)
					pRole->RemoveFromBCRoleSet(this->GetID());
			}
		}
		for (it=m_setBCMapItem.begin(); it!=m_setBCMapItem.end(); )
		{
			OBJID id = *it;
			bool bMatch = false;
			THING_SET::iterator iter = setNewMapItem.begin();
			for (; iter!=setNewMapItem.end(); iter++)
			{
				if (*iter && (*iter)->GetID() == id)
				{
					bMatch = true;
					setNewMapItem.erase(iter);
					break;
				}
			}
			BROADCAST_SET::iterator itErase = it;
			++it;
			if (!bMatch)
			{
				m_setBCMapItem.erase(itErase);

				RemoveFromBCMapItemSet(id);
			}
		}
	}

	bool bFirstMonster = true;
	if (!setNewRole.empty())
	{
		ROLE_SET::iterator it=setNewRole.begin();
		for (; it!=setNewRole.end(); it++)
		{
			IRole* pRole = *it;
			if (pRole)
			{
				AddToBCRoleSet(pRole, true);
				if (pRole->IsObjType(OBJ_USER))
					pRole->AddToBCRoleSet(this, true);
				else if (pRole->IsObjType(OBJ_MONSTER) && bFirstMonster)
				{
					pRole->AddToBCRoleSet(this, true);
					bFirstMonster = false;
				}
				else
					pRole->AddToBCRoleSet(this, false);
			}
		}
	}
	if (!setNewMapItem.empty())
	{
		THING_SET::iterator it=setNewMapItem.begin();
		for (; it!=setNewMapItem.end(); it++)
		{
			AddToBCMapItemSet(*it);
		}
	}

	return true;
}

void CUser::SynchroMaxMana()
{
	CMsgUserAttrib	msg;
	if(msg.Create(GetID(), _USERATTRIB_MAXMANA, GetMaxMana()))
		SendMsg(&msg);
}

bool CUser::ExchangeCoat(OBJID idItemCoat, OBJID nItemTypeExchg)
{
	CHECKF(idItemCoat && nItemTypeExchg);
	DEBUG_TRY
	CItem* pItem = GetItem(idItemCoat);
	if(!pItem || !pItem->IsType(ITEMTYPE_kind47))
		return false;

	if(GetStatusMask() & 6)
	{
		CMsgTalk	msg;
		IF_OK(msg.Create(_TXTATR_MESSAGEBOX, STR_PROTECTED_ACCOUNT_PROPERTY_DISABLE))
			SendMsg(&msg);
		return false;
	}
	if(pItem->IsPlunder() || pItem->IsLocked() || pItem->TestStatus(3))
		return false;

	OBJID idCoatType = pItem->GetInt(ITEMDATA_TYPE);
	CItemTypeData* pCoatType = ItemType()->QueryItemType(idCoatType);
	CHECKF(pCoatType);
	if(!CItem::IsType(nItemTypeExchg, ITEMTYPE_kind47))
		return false;
	CItemTypeData* pType = ItemType()->QueryItemType(nItemTypeExchg);
	CHECKF(pType);

	int nCoatPrice = pCoatType->GetInt((ITEMTYPEDATA)38);
	CHECKF(nCoatPrice >=0);
	int nItemPrice = pType->GetInt((ITEMTYPEDATA)38);
	CHECKF(nItemPrice > 0);
	int nCostEmoney = __max(0, nItemPrice - nCoatPrice*70/100);
	if(GetEmoney() < nCostEmoney)
		return false;

	if(nCostEmoney > 0)
	{
		IF_NOT(this->AddAttrib(_USERATTRIB_EMONEY, -1*nCostEmoney, SYNCHRO_TRUE))
			return false;
		::EmoneyTraceLog(25, GetID(), 0, nCostEmoney);
	}

	IF_NOT(this->EraseItem( idItemCoat, SYNCHRO_TRUE ))
		return false;
	if(!AwardItem(nItemTypeExchg, SYNCHRO_TRUE, IDENT_OK, true, 0))
		return false;

	UpdateWeight();
	this->SendSysMsg("You got a new coat in exchange.");
	::EmoneyCostLog(18, GetID(), nCostEmoney, nItemTypeExchg, 0, 0, 0, idCoatType, 0, 0);
	DEBUG_CATCH("CUser::ExchangeCoat()")
	return true;
}
void CUser::SendLostItemAmount()
{
	CPackage* pPackage = QueryLostItemStorage();
	CHECK(pPackage);
	int nAmount = pPackage->GetAmount();
	if(nAmount > 0)
	{
		CMsgName	msg;
		IF_OK(msg.CreateHead(NAMEACT_USER_LOSTITEM_AMOUNT, nAmount))
			SendMsg(&msg);
	}
}

void CUser::CheckOutLostItem(OBJID idItem)
{
	CPackage* pPackage = QueryLostItemStorage();
	CHECK(pPackage);
	CItem* pItem = pPackage->GetItemByID(idItem);
	if(pItem)
		CEudemonInfo(pItem).SendInfo(this, 15, false);
}

void CUser::ProcessEquipUnlock(bool bSend)
{
	vector<CItem*>	vecEquip;
	for(int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		CItem* pItem = GetEquipItemByPos(i);
		if(pItem && (pItem->IsType(ITEMTYPE_equipment) || pItem->IsType(ITEMTYPE_weapon)) && pItem->IsUnlockTimeOut())
		{
			pItem->SetLockStatus(ELOCKSTATUS_NONE);
			vecEquip.push_back(pItem);
		}
	}
	for(int i = 0; i < m_pPackage->GetAmount(); i++)
	{
		CItem* pItem = m_pPackage->GetItemByIndex(ITEMPOSITION_BACKPACK, i);
		if(pItem && (pItem->IsType(ITEMTYPE_equipment) || pItem->IsType(ITEMTYPE_weapon)) && pItem->IsUnlockTimeOut())
		{
			pItem->SetLockStatus(ELOCKSTATUS_NONE);
			vecEquip.push_back(pItem);
		}
	}
	CPackage* pPackage = m_pUserStorage->QueryPackage();
	if(pPackage)
	{
		int nAmount = pPackage->GetAmount();
		for(int i = 0; i < nAmount; i++)
		{
			CItem* pItem = pPackage->GetItemByIndex(i);
			if(pItem && (pItem->IsType(ITEMTYPE_equipment) || pItem->IsType(ITEMTYPE_weapon)) && pItem->IsUnlockTimeOut())
			{
				pItem->SetLockStatus(ELOCKSTATUS_NONE);
				vecEquip.push_back(pItem);
			}
		}
	}
	if(vecEquip.size() == 0)
		return;

	if(bSend)
	{
		for(int k = 0; k < vecEquip.size(); k++)
		{
			CMsgItemInfo	msg;
			IF_OK(msg.Create(vecEquip[k], ITEMINFO_UPDATE))
				SendMsg(&msg);
		}
	}

	CMsgDataArray	msg;
	IF_OK(msg.CreateHead(_DATAARRAY_EQUIPMENT_UNLOCK_END))
	{
		int nCount = 0;
		for(int k = 0; k < vecEquip.size(); k++)
		{
			long idType = vecEquip[k]->GetInt(ITEMDATA_TYPE);
			msg.AppendData(1, &idType);
			if(++nCount >= 20)
			{
				SendMsg(&msg);
				nCount = 0;
				IF_NOT(msg.CreateHead(_DATAARRAY_EQUIPMENT_UNLOCK_END))
					return;
			}
		}
		if(nCount > 0)
			SendMsg(&msg);
	}
}

void CUser::SendUnlockingItems()
{
	CHECK(m_pUserStorage);
	CPackage* pPackage = m_pUserStorage->QueryPackage();

	CHECK(pPackage);
	for(int i = 0; i < pPackage->GetAmount(); i++)
	{
		CItem* pItem = pPackage->GetItemByIndex(i);
		if(pItem && (pItem->IsType(ITEMTYPE_equipment) || pItem->IsType(ITEMTYPE_weapon)) && pItem->IsLockedStatus(ELOCKSTATUS_UNLOCKING))
		{
			CMsgItemInfo	msg;
			IF_OK(msg.Create(pItem, ITEMINFO_QUERY_NULOCK_ITEM))
				SendMsg(&msg);
		}
	}
}

void CUser::ItemLog(CItem* pItem, bool bFlag)
{
}

static const OBJID	s_setEmoney2Refused[]	= { 729014, 729070, 1020070, 1020090 };
static bool IsEmoney2Allowed(OBJID idType)
{
	for(int i = 0; i < sizeof(s_setEmoney2Refused)/sizeof(s_setEmoney2Refused[0]); i++)
	{
		if(idType == s_setEmoney2Refused[i])
			return false;
	}
	return true;
}

bool CUser::CanPay(PAY_INFO* pInfo, int nCost)
{
	CHECKF(pInfo);

	if(pInfo->nKind != 2 && (pInfo->dwPart43 != 1 || IsEmoney2Allowed(pInfo->dwPart32)))
	{
		if((int)GetEmoney2() >= nCost)
		{
			pInfo->nKind = 1;
			return true;
		}
	}
	else if(pInfo->nKind == 1)
		return false;

	if((int)GetEmoney() >= nCost)
	{
		pInfo->nKind = 0;
		return true;
	}
	return false;
}

bool CUser::Pay(PAY_INFO* pInfo)
{
	CHECKF(pInfo);

	bool bFlag = false;
	if(pInfo->nKind == 1)
	{
		bFlag = this->AddAttrib(_USERATTRIB_TOKEN_EMONEY, -1*pInfo->nCost, SYNCHRO_TRUE);
		IF_OK(bFlag)
		{
			::TokenTraceLog(pInfo->nPart15, pInfo->idUser, pInfo->idData, pInfo->nCost);
			::EmoneyCostLog(pInfo->nPart16 + 1000, pInfo->idUser, pInfo->nCost, pInfo->idData, pInfo->idEudType, pInfo->dwPart46, pInfo->dwPart50, 0, 0, 0);
		}
	}
	else
	{
		bFlag = this->AddAttrib(_USERATTRIB_EMONEY, -1*pInfo->nCost, SYNCHRO_TRUE);
		IF_OK(bFlag)
		{
			::EmoneyTraceLog(pInfo->nPart15, pInfo->idUser, pInfo->idData, pInfo->nCost);
			::EmoneyCostLog(pInfo->nPart16, pInfo->idUser, pInfo->nCost, pInfo->idData, pInfo->idEudType, pInfo->dwPart46, pInfo->dwPart50, 0, 0, 0);
		}
	}
	return bFlag;
}
