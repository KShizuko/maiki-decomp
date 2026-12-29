#include "basefunc.H"
#include "hero.H"
#include "gamemsg.H"
#include "allmsg.H"
#include "GamePlayerSet.h"
#include "Shop.h"
#include "3DGameMap.h"
#include "GameDataSet.h"
#include "3DRoleData.h"
#include "NDsound.h"
#include "FeatureHub.h"
#include "SynTotem.h"
#include "CastleManager.h"
#include "Instruct.h"
#include "CorpsWar.h"
#include <time.h>

CItem* CHero::GetItem(OBJID id, BOOL bExcludeEquipment)
{
	if(m_pPackageNormal && m_pPackageNormal->QueryItemByID(id))
		return (CItem*)m_pPackageNormal->QueryItemByID(id);

	if(m_pPackageEgg && m_pPackageEgg->QueryItemByID(id))
		return (CItem*)m_pPackageEgg->QueryItemByID(id);

	if(m_pPackagePet && m_pPackagePet->QueryItemByID(id))
		return (CItem*)m_pPackagePet->QueryItemByID(id);

	if(m_pPackageSoul && m_pPackageSoul->QueryItemByID(id))
		return (CItem*)m_pPackageSoul->QueryItemByID(id);

	if(!bExcludeEquipment)
	{
		for (int i=0; i<_MAX_EQUIPMENT; i++)
		{
			if(m_pEquipment[i] && m_pEquipment[i]->GetID() == id)
				return m_pEquipment[i];
		}
	}
	return NULL;
}
int	CHero::GetItemAmount(int nPackageType)
{
	switch(nPackageType)
	{
	case PACKAGE_BAG:
		return this->QueryPackageBag()->GetItemAmount();
	case PACKAGE_PET:
		return this->QueryPackagePet()->GetItemAmount();
	case PACKAGE_EGG:
		return this->QueryPackageEgg()->GetItemAmount();
	default:
		return 0;
	}
}
BOOL CHero::AddItem(CItem* pItem, BOOL bToHub)
{
	if (!pItem)
		return false;
	int nPackageType = pItem->GetPackageType();

	BOOL bAdd = false;
	switch(nPackageType)
	{
	case PACKAGE_BAG:
		if (pItem->IsGuardBaby() && this->GetData126C() == 0)
			this->SetData126C(::SysTimeGet());
		if (pItem->TestKillCounting())
		{
			this->AddItem6288(pItem);
			::PostCmd(CMD_NORMAL + 606, 1);
		}
		bAdd = this->QueryPackageBag()->AddItem(pItem);
		break;
	case PACKAGE_PET:
		bAdd = this->QueryPackagePet()->AddItem(pItem);
		{
			DWORD dwPair[2];
			dwPair[1] = 0;
			dwPair[0] = pItem->GetID();
			this->QuerySynTotem()->Empty9((DWORD)dwPair);
		}
		::PostCmd(CMD_NORMAL + 3, 1);
		break;
	case PACKAGE_EGG:
		bAdd = this->QueryPackageEgg()->AddItem(pItem);
		break;
	default:
		return false;
	}
	if (g_objHero.m_bData12BC)
		::PostCmd(CMD_NORMAL + 311, pItem->GetID());
	if (FeatureHubQuery()->GetData30C() && bToHub)
		FeatureHubQuery()->UpdateEntry2F8(pItem);
	return bAdd;
}
CItem* CHero::GetItemByIndex(UINT uIndex, int nPackageType)
{
	switch(nPackageType)
	{
	case PACKAGE_BAG:
		return (CItem*)this->QueryPackageBag()->QueryItemByIndex(uIndex);
	case PACKAGE_PET:
		return (CItem*)this->QueryPackagePet()->QueryItemByIndex(uIndex);
	case PACKAGE_EGG:
		return (CItem*)this->QueryPackageEgg()->QueryItemByIndex(uIndex);
	default:
		return NULL;
	}
}
void CHero::SortPackage(ITEM_SORT_FUNC pfnCompare, int nPackageType)
{
	switch(nPackageType)
	{
	case PACKAGE_BAG:
		this->QueryPackageBag()->Sort(pfnCompare);
		break;
	case PACKAGE_PET:
		this->QueryPackagePet()->Sort(pfnCompare);
		break;
	case PACKAGE_EGG:
		this->QueryPackageEgg()->Sort(pfnCompare);
		break;
	}
}

BOOL CHero::DelItem(OBJID id, BOOL bDelete)
{
	if (bDelete)
	{
		CPet* pPet = g_objHero.GetPetByItem(id, 0);
		if (pPet)
			g_objHero.DelPetRole(pPet->GetID(), 0);
		CItem* pItem1C00 = g_objHero.GetItem1C00();
		if (pItem1C00 && pItem1C00->GetID() == id)
			this->DelItem1C00();
	}
	if (FeatureHubQuery()->GetData30C())
		FeatureHubQuery()->DelEntry2F8(id);
	BOOL bStamp = false;
	CItem* pBagItem = (CItem*)m_pPackageNormal->QueryItemByID(id);
	if (pBagItem)
	{
		if (pBagItem->IsGuardBaby())
			bStamp = true;
		else if (pBagItem->TestKillCounting())
		{
			this->DelItem6288(pBagItem->GetID());
			::PostCmd(CMD_NORMAL + 606, 0);
		}
		if (g_objGameMap.IsMapTypeFlag400000())
			CastleManagerQuery()->DelTaskByData(pBagItem->GetID());
	}
	if(this->QueryPackageBag()->DeleteItemByID(id, bDelete))
	{
		if (bStamp)
		{
			UINT i = 0;
			for (; i < m_pPackageNormal->GetItemAmount(); i++)
			{
				CItem* pItem = (CItem*)m_pPackageNormal->QueryItemByIndex(i);
				if (pItem && pItem->IsGuardBaby())
					break;
			}
			if (i != m_pPackageNormal->GetItemAmount())
				this->SetData126C(::SysTimeGet());
			else
				this->SetData126C(0);
		}
		return true;
	}
	if(this->QueryPackagePet()->DeleteItemByID(id, bDelete))
	{
		::PostCmd(CMD_NORMAL + 3, 1);
		return true;
	}
	if(this->QueryPackageEgg()->DeleteItemByID(id, bDelete))
		return true;
	if(this->QueryPackageSoul()->DeleteItemByID(id, bDelete))
		return true;

	int nItemCount = g_objHero.m_objBoothManager.GetItemAmount();
	for(int i = 0; i < nItemCount; i ++)
	{
		CItem* pItem = g_objHero.m_objBoothManager.GetItemByIndex(i);
		if(pItem && pItem->GetID() == id)
		{
			if(bDelete)
				SAFE_DELETE(pItem);
			g_objHero.m_objBoothManager.m_dequeItem.erase(g_objHero.m_objBoothManager.m_dequeItem.begin() + i);
			return false;
		}
	}
	return false;
}

void CHero::ClearItem(void)
{
	m_objBoothManager.ClearItem();

	this->QueryPackageBag()->Clear(true);
	this->QueryPackagePet()->Clear(true);
	this->QueryPackageEgg()->Clear(true);
	this->QueryPackageSoul()->Clear(true);

	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		SAFE_DELETE(m_pEquipment[i]);
	}

	SAFE_DELETE(m_pAuctionItem);
}

BOOL CHero::DropItem(OBJID id, int x, int y)
{
	CItem* pDropItem = g_objHero.GetItem(id, false);
	if (!pDropItem)
		return false;
	if (pDropItem->IsEquipment() && pDropItem->TestData340(2))
	{
		::PostCmd(CMD_NORMAL + 197, 0x27697);
		return false;
	}
	if ((pDropItem->GetTypeID() % 10000000) / 10000 == 107)
	{
		if ((int)pDropItem->GetData2B0() / 100 >= 20)
		{
			::PostCmd(CMD_NORMAL + 197, 0x27304);
			return false;
		}
	}
	if(g_objGameMap.GetType() & MAPTYPE_FAMILY)
	{
		OBJID idCanNotDrop = 100146;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idCanNotDrop));
		return false;
	}
	if (!this->GetItem(id))
	{
		OBJID idItemError = 100044;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idItemError));
		return false;
	}

	CMyPos posCell;
	g_objGameMap.Screen2Cell(x, y, posCell.x, posCell.y);

	CMyPos posHero;
	g_objHero.GetPos(posHero);
	int nDir = g_objGameMap.GetDirection(posHero.x, posHero.y, posCell.x, posCell.y);

	posCell.x = posHero.x+_DELTA_X[nDir];
	posCell.y = posHero.y+_DELTA_Y[nDir];

	g_objGameMap.Get3DMapItem(posCell);
	if(g_objGameMap.Get3DMapItem(posCell) || g_objGameMap.GetGroundMask(posCell.x, posCell.y) != 0)
	{
		int nX[8]={1, -1, 0, 1, 1, -1, -1, 0};
		int nY[8]={1, -1, 1, 0, -1, 1, 0, -1};
		int i;
		for(i = 0; i < 8; i ++)
		{
			CMyPos posItem;
			posItem.x = posHero.x + nX[i];
			posItem.y = posHero.y + nY[i];
			unsigned short* pInfo = g_objGameMap.GetCell(posItem.x, posItem.y);
			if(pInfo)
			{
				if(!g_objGameMap.Get3DMapItem(posItem) && g_objGameMap.GetGroundMask(posItem.x, posItem.y) == 0 && !g_objPlayerSet.GetPlayer(posItem.x, posItem.y))
				{
					posCell = posItem;
					break;
				}
			}
		}

		if (i >= 8)
			return false;
	}

	if (this->m_dwData62CC == 1)
	{
		::PostCmd(CMD_NORMAL + 1002, 0);
		return false;
	}
	CMsgItem msg;
	if(msg.Create(id, (USHORT)posCell.x, (USHORT)posCell.y, ITEMACT_DROP))
		msg.Send();
	::PostCmd(CMD_NORMAL + 313, id);

	return true;
}

void CHero::PickUpItem(OBJID id, int x, int y)
{
	if(this->IsRoleLock())
		return;

	if (id == ID_NONE)
		return;

	if(m_objBoothManager.IsActive())
		return;

	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(x, y);
	if (pPlayer && !pPlayer->IsDead())
		return;

	CCommand cmd;
	cmd.iType		=_COMMAND_PICKUP;
	cmd.iStatus		=_CMDSTATUS_BEGIN;
	cmd.idTarget	=id;
	cmd.posTarget.x =x;
	cmd.posTarget.y =y;

	if (RoleDataQuery()->IsTqLocal())
		g_objHero.Talk("CHECK", "HERO CALL PICK UP ITEM!", NULL, 0xffffff, _TXTATR_NORMAL, 0);
	g_objHero.SetCommand(&cmd);
}

void CHero::BuyItem(OBJID idType)
{
	int nSubType = CItem::ItemGetSubType(idType);
	int nSort = CItem::ItemGetSort(idType);
	if((nSubType/10000)*10000 == ITEMTYPE_EUDEMON && nSort == 0)
	{
		if (g_objHero.GetItemAmount (PACKAGE_PET) >= g_objHero.GetPackageLimit (PACKAGE_PET))
		{
			g_objGameMsg.AddMsg ( (char*)GameDataSetQuery()->GetStr(10698) ) ;
			return;
		}
	}
	else if ((nSubType/10000)*10000 == ITEMTYPE_EUDEMONEGG && nSort == 0)
	{
		if (g_objHero.GetItemAmount (PACKAGE_EGG) >= g_objHero.GetPackageLimit (PACKAGE_EGG))
		{
			g_objGameMsg.AddMsg ( (char*)GameDataSetQuery()->GetStr(10699) ) ;
			return;
		}
	}
	else if (idType%1000 != 73 && idType%1000 != 74)
	{
		bool bCanBuy = FALSE;
		if (g_objHero.GetItemAmount (PACKAGE_BAG) < g_objHero.GetPackageLimit (PACKAGE_BAG))
			bCanBuy = TRUE;
		else
		{
			int nAmount = g_objHero.GetItemAmount(PACKAGE_BAG);
			for(int i =0 ;i< nAmount ;i++)
			{
				CItem* pOldItem = g_objHero.GetItemByIndex(i,PACKAGE_BAG);
				if (pOldItem && pOldItem->GetTypeID() == idType
					&& pOldItem->GetAmount() < pOldItem->GetAmountLimit())
				{
					bCanBuy = TRUE;
					break;
				}
			}
		}
		if (!bCanBuy)
		{
			OBJID idPackageFull = 100045 ;
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idPackageFull));
			return;
		}
	}
	if ((g_objShop.GetShopType() & 4) && g_objHero.m_dwData62CC == 1)
	{
		::PostCmd(CMD_NORMAL + 1002, 0);
		return;
	}
	CMsgItem msg;
	if (msg.Create(g_objShop.GetShopID(), idType, ITEMACT_BUY, 0, 0))
		msg.Send();
}

void CHero::BuyItem(OBJID idType, DWORD dwData, OBJID idShop, UCHAR ucData13)
{
	CMsgItem msg;
	if (idShop == 99999)
	{
		if (msg.Create(0, idType, ITEMACT_BUY, (USHORT)dwData, 1))
			msg.Send();
	}
	else if (idShop != 0)
	{
		if (msg.Create(idShop, idType, ITEMACT_BUY, (USHORT)dwData, 0))
			msg.Send();
	}
	else
	{
		if ((g_objShop.GetShopType() & 4) && g_objHero.m_dwData62CC == 1)
		{
			::PostCmd(CMD_NORMAL + 1002, 0);
			return;
		}
		if (msg.Create(g_objShop.GetShopID(), idType, ITEMACT_BUY, (USHORT)dwData, 0, ucData13))
			msg.Send();
	}
}

void CHero::SellItem(OBJID id)
{
	if (!this->GetItem(id))
	{
		OBJID idItemError = 100044;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idItemError), _TXTATR_SHOP);
		return;
	}
	if (this->m_dwData62CC == 1)
	{
		::PostCmd(CMD_NORMAL + 1002, 0);
		::PostCmd(CMD_NORMAL + 3, 0);
		return;
	}

	CMsgItem msg;
	if(msg.Create(g_objShop.GetShopID(), id, ITEMACT_SELL))
		msg.Send();
}

void CHero::RepairItem(OBJID id, DWORD dwData, DWORD dwData2)
{
	if (id == ID_NONE)
		return;

	CMsgItem msg;
	if(msg.CreateEx(id, dwData, ITEMACT_REPAIR, dwData2))
		msg.Send();
}

void CHero::SendItemAction35(OBJID id, DWORD dwData, DWORD dwData2)
{
	if (id == ID_NONE)
		return;

	CMsgItem msg;
	if(msg.CreateEx(id, dwData, 0x35, dwData2))
		msg.Send();
}

void CHero::UseItem(OBJID id, OBJID idTarget)
{
	CItem* pItem = this->GetItem(id);
	if (!pItem)
	{
		OBJID idItemError = 100044;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idItemError));
		return;
	}

	if (this->IsDead() && !pItem->IsSynWarRebornItem())
	{
		if (pItem->GetTypeID() == 0xC5C1A)
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(120127));
		return;
	}

	if (this->TestStatus((__int64)1 << 32) && (pItem->GetTypeID() == 0xF906A || pItem->GetTypeID() == 0xF9074))
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(127011));
		return;
	}

	if (!this->TryItem(pItem))
		return;
	if (pItem->IsEquipment() && g_objHero.m_dwData62CC == 1)
	{
		::PostCmd(CMD_NORMAL + 1002, 0);
		return;
	}
	BOOL bIsMed = false;
	if( pItem->GetSort() == ITEMSORT_EXPEND && ( pItem->GetLife() > 0 || pItem->GetMana() > 0 ))
		bIsMed = true;
	if((this->TestStatus(USERSTATUS_CANNOTMOVE) || this->QueryInstruct()->GetData71()) && !bIsMed)
	{
		return;
	}

	int nPosition = 0;
	if(pItem->GetTypeID() == _ARROW && this->GetRWeapon()/1000%1000 != 500)
		return;
	else if (pItem->GetTypeID() == _ARROW && this->GetRWeapon()/1000%1000 == 500)
	{
		nPosition = ITEMPOSITION_WEAPONL;
		CMsgItem msg;
		if(msg.CreateEx(id, nPosition, ITEMACT_USE, idTarget))
			msg.Send();
		return;
	}

	if(pItem->GetTypeID() == _DART && this->GetRWeapon()/1000%1000 != 501)
		return;
	else if (pItem->GetTypeID() == _DART && this->GetRWeapon()/1000%1000 == 501)
	{
		nPosition = ITEMPOSITION_WEAPONL;
		CMsgItem msg;
		if(msg.CreateEx(id, nPosition, ITEMACT_USE, idTarget))
			msg.Send();
		return;
	}

	if (pItem->IsExpball())
	{
		if ((int)pItem->GetData318() >= 1000000)
		{
			if (this->GetLev() < 50)
				::PostCmd(CMD_NORMAL + 197, 0x22BB8);
			else
			{
				::PostCmd(CMD_NORMAL + 202, 0x10001);
				if (pItem->IsSpecialExpball())
					::PostCmd(CMD_NORMAL + 323, 1);
				else
					::PostCmd(CMD_NORMAL + 323, 0);
			}
			return;
		}
		CMsgItem msg;
		if(msg.CreateEx(id, 12, ITEMACT_USE, idTarget))
			msg.Send();
		return;
	}
	if (pItem->GetTypeID() == 0xC5C1A)
	{
		CMsgItem msg;
		if(msg.CreateEx(id, 0, ITEMACT_USE, idTarget))
			msg.Send();
		return;
	}

	switch(pItem->GetSort())
	{
	case ITEMSORT_EXPEND:
		if (!this->TryItemTarget(pItem, idTarget))
		{
			g_objGameMsg.AddMsg((char*)GameDataSetQuery()->GetStr(100060));
			return;
		}
 		if(pItem->GetLife() > 0)
		{
			m_objCheck.AddLife();
			this->GetMaxLife();
			m_dwLifeForeCast += pItem->GetLife();
			m_dwLastLifeSync = ::TimeGet();
		}
		else if (pItem->GetMana() > 0)
			m_objCheck.AddMana();
		break;
	case ITEMSORT_HELMET:
		nPosition = ITEMPOSITION_HELMET;
		break;

	case ITEMSORT_NECKLACE:
		nPosition = ITEMPOSITION_NECKLACE;
		break;

	case ITEMSORT_ARMOR:
		nPosition = ITEMPOSITION_ARMOR;
		break;

	case ITEMSORT_WEAPON_SINGLE_HAND:
		nPosition = ITEMPOSITION_WEAPONR;
		break;

	case ITEMSORT_WEAPON_DOUBLE_HAND:
		nPosition = ITEMPOSITION_WEAPONR;
		break;
	case ITEMSORT_TREASURE:
		nPosition = ITEMPOSITION_TREASURE;
		break;
	case ITEMSORT_SHIELD:
		{
			CItem* pItem = this->GetEquipment(ITEMPOSITION_WEAPONR);
			if(!pItem)
				return;
			if (pItem && ITEMSORT_WEAPON_DOUBLE_HAND == pItem->GetSort())
			{
				const OBJID idEqumipError = 100048;
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idEqumipError));
				return;
			}
		}

		nPosition = ITEMPOSITION_WEAPONL;
		break;

	case ITEMSORT_RING:
		nPosition = ITEMPOSITION_RINGR;
		break;

	case ITEMSORT_SHOES:
		nPosition = ITEMPOSITION_SHOES;
		break;

	case ITEMSORT_MOUNT:
		{
			if (!g_objHero.IsStandBy())
				return;
			if (g_objHero.m_Info.iActType == 0x154 || g_objHero.m_Info.iActType == 0x131)
				return;
			if (!g_objGameMap.IsRegionFlag40())
			{
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100191));
				return;
			}
			if ((int)g_objHero.GetNobilityRank() < (int)(pItem->GetTypeID()%10))
			{
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100190));
				return;
			}
			int nHeroX = g_objHero.m_Info.posMap.x;
			int nHeroY = g_objHero.m_Info.posMap.y;
			unsigned short* pCell = g_objGameMap.GetCell(nHeroX, nHeroY);
			unsigned short* pFront = g_objGameMap.GetCell(nHeroX + _DELTA_X[g_objHero.m_Info.iDirection], nHeroY + _DELTA_Y[g_objHero.m_Info.iDirection]);
			unsigned short* pBack = g_objGameMap.GetCell(nHeroX - _DELTA_X[g_objHero.m_Info.iDirection], nHeroY - _DELTA_Y[g_objHero.m_Info.iDirection]);
			if (!pCell || g_objGameMap.GetGroundMask(nHeroX, nHeroY) == 1
				|| !pFront || g_objGameMap.GetGroundMask(nHeroX + _DELTA_X[g_objHero.m_Info.iDirection], nHeroY + _DELTA_Y[g_objHero.m_Info.iDirection]) == 1
				|| !pBack || g_objGameMap.GetGroundMask(nHeroX - _DELTA_X[g_objHero.m_Info.iDirection], nHeroY - _DELTA_Y[g_objHero.m_Info.iDirection]) == 1)
			{
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100192));
				return;
			}
			nPosition = ITEMPOSITION_MOUNT;
		}
		break;

	case 14:
		nPosition = 12;
		break;

	default:
		break;
	}

	if (pItem->IsSynWarRebornItem())
	{
		CorpsWarQuery()->Revive();
		return;
	}
	CMsgItem msg;
	if(msg.CreateEx(id, nPosition, ITEMACT_USE, idTarget))
		msg.Send();
}

BOOL CHero::TryItemTarget(CItem* pItem, OBJID idTarget)
{
	if (!pItem)
		return false;

	if (pItem->TestTarget(TARGET_NONE))
		return true;

	if (pItem->TestTarget(TARGET_FORBIDDEN))
		return false;

	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idTarget,true);
	if (!pPlayer)
		pPlayer = g_objHero.GetPet(idTarget);
	if (!pPlayer)
		return false;
	else
	{
		if (pItem->TestTarget(TARGET_SELF))
		{
			if (pPlayer->GetID() != g_objHero.GetID()
				&& !pPlayer->IsMyPet())
				return false;
		}
		if (pItem->TestTarget(TARGET_OTHERS))
		{
			if (pPlayer->GetID() == g_objHero.GetID()
				|| pPlayer->IsMyPet())
				return false;
		}
		if (pItem->TestTarget(TARGET_BODY))
		{
			if (!pPlayer->IsDead())
				return false;
		}
		if (pItem->TestTarget(TARGET_CHK_PKMODE))
		{
			if (pPlayer->GetID() == g_objHero.GetID()
				&& pPlayer->IsMyPet())
				return false;
			if (g_objHero.GetPkMode() == PKMODE_MONSTERONLY)
			{
				if (pPlayer->IsPlayer() || pPlayer->IsPet())
					return false;
			}
			else if (g_objHero.GetPkMode() == PKMODE_TMEXCLUDE)
			{
				if(pPlayer->IsPlayer())
				{
					if(g_objHero.GetTeamMemberInfoByID(pPlayer->GetID()))
						return false;
					if(g_objHero.GetFriend(pPlayer->GetID(), 0))
						return false;
					if (strcmp(pPlayer->GetName(),g_objHero.GetMate()) == 0)
						return false;
					if (pPlayer->GetSydicateID() == g_objHero.GetSydicateID())
						return false;
				}
				else if (pPlayer->IsPet())
				{
					if(g_objHero.GetTeamMemberInfoByID(pPlayer->GetPetOwnerId()))
						return false;
					if(g_objHero.GetFriend(pPlayer->GetPetOwnerId(), 0))
						return false;
					CPlayer* pOwnerPlayer = g_objPlayerSet.GetPlayer(pPlayer->GetPetOwnerId());
					if (pOwnerPlayer && pOwnerPlayer->GetSydicateID() == g_objHero.GetSydicateID())
						return false;
					if (pOwnerPlayer && strcmp(pPlayer->GetName(),g_objHero.GetMate()) == 0)
						return false;
				}
			}
			else if (g_objHero.GetPkMode() == PKMODE_ARRESTMENT)
			{
				if (pPlayer->IsPlayer())
				{
					if (!pPlayer->TestStatus(USERSTATUS_CRIME)
						&& !pPlayer->TestStatus(USERSTATUS_DARKRED))
					return false;
				}
				else if (pPlayer->IsPet())
				{
					CPlayer* pOwnerPlayer = g_objPlayerSet.GetPlayer(pPlayer->GetPetOwnerId());
					if (pOwnerPlayer
						&& !pOwnerPlayer->TestStatus(USERSTATUS_CRIME)
						&& !pOwnerPlayer->TestStatus(USERSTATUS_DARKRED))
						return false;
				}
			}
		}
		if (!pItem->TestTarget(TARGET_USER)
			&& pPlayer->IsPlayer())
			return false;
		if (!pItem->TestTarget(TARGET_MONSTER)
			&& pPlayer->IsMonster())
			return false;
		if (!pItem->TestTarget(TARGET_EUDEMON)
			&& pPlayer->IsPet())
			return false;
	}
	return true;
}

BOOL CHero::TryItem(CItem* pItem)
{
	if (!pItem)
		return false;

	if (pItem->IsTaskItem())
		return false;

	if (pItem->GetLevelRequired() != 0 &&
			this->GetLev() < pItem->GetLevelRequired())
		return false;

	if (pItem->GetForceRequired() != 0 &&
			this->GetForce() < pItem->GetForceRequired())
		return false;

	if (pItem->GetSpeedRequired() != 0 &&
			this->GetSpeed() < pItem->GetSpeedRequired())
		return false;

	if (pItem->GetHealthRequired() != 0 &&
			this->GetHealth() < pItem->GetHealthRequired())
		return false;

	if (pItem->GetSoulRequired() != 0 &&
			this->CPlayer::GetSoul() < pItem->GetSoulRequired())
		return false;

	if(pItem->GetSexRequried() == SEX_MALE || pItem->GetSexRequried() == SEX_FEMALE)
		if(this->GetSex() != pItem->GetSexRequried())
			return false;
	if(pItem->TestStatus(_ITEM_STATUS_NOT_IDENT))
		return false;
	int nReqProfession = pItem->GetProfessionRequired ();
	int nProfession = this->GetProfession();
	if ( nReqProfession != 0 )
	{
		int nRequireProfSort	= nReqProfession/10;
		int nRequireProfLevel	= nReqProfession%10;

		if (nRequireProfSort != (nProfession%1000)/10)
			return false;
		if (nProfession%10 < nRequireProfLevel)
			return false;
	}


	return true;
}
BOOL	CHero::TryItem(OBJID idItem, int nPosition)
{
	CItem* pItem = g_objHero.GetItem(idItem);
	if(!pItem)
		return false;
	if(!this->TryItem(pItem))
		return false;

	if(pItem->GetTypeID() == _ARROW)
	{
		if(this->GetRWeapon()/1000%1000 == 500 && nPosition == ITEMPOSITION_WEAPONL)
			return true;
		else
			return false;
	}


	if(pItem->GetTypeID() == _DART)
	{
		if(this->GetRWeapon()/1000%1000 == 501 && nPosition == ITEMPOSITION_WEAPONL)
			return true;
		else
			return false;
	}

	switch(pItem->GetSort())
	{
	case ITEMSORT_EXPEND:
		return false;
		break;
	case ITEMSORT_TREASURE:
		return (nPosition == ITEMPOSITION_TREASURE);

	case ITEMSORT_HELMET:
		return (nPosition == ITEMPOSITION_HELMET);

	case ITEMSORT_NECKLACE:
		return (nPosition == ITEMPOSITION_NECKLACE);

	case ITEMSORT_ARMOR:
		return (nPosition == ITEMPOSITION_ARMOR);

	case ITEMSORT_WEAPON_SINGLE_HAND:
		return (nPosition == ITEMPOSITION_WEAPONR);

	case ITEMSORT_WEAPON_DOUBLE_HAND:
		{
			if (this->GetEquipment(ITEMPOSITION_WEAPONL))
				return false;
			else
				return true;
		}

	case ITEMSORT_SHIELD:
		{
			CItem* pItem = this->GetEquipment(ITEMPOSITION_WEAPONR);
			if(!pItem)
				return false;
			if (pItem && ITEMSORT_WEAPON_DOUBLE_HAND == pItem->GetSort())
				return false;
			else
				return true;
		}

	case ITEMSORT_RING:
		return (nPosition == ITEMPOSITION_RINGR);

	case ITEMSORT_SHOES:
		return (nPosition == ITEMPOSITION_SHOES);

	case 14:
		return (nPosition == 12);
	default:
		return false;
	}
}
void CHero::SetEquipment (int nPosition, CItem* pItem)
{
	if (nPosition-1 < 0 || nPosition-1 >= _MAX_EQUIPMENT)
		return;

	int nType = nPosition-1;
	switch(nPosition)
	{
	case ITEMPOSITION_HELMET:
		m_pEquipment[nType] = pItem;
		break;

	case ITEMPOSITION_NECKLACE:
		m_pEquipment[nType] = pItem;
		break;

	case ITEMPOSITION_ARMOR:
		m_pEquipment[nType] = pItem;
		if (m_pEquipment[11] && m_pEquipment[11]->GetSort() == 14)
			break;
		if (pItem)
			this->SetArmor(pItem->GetTypeID());
		else
			this->SetArmor(ID_NONE);
		break;

	case ITEMPOSITION_WEAPONR:
		m_pEquipment[nType] = pItem;
		if (pItem)
		{
			this->SetRWeapon(pItem->GetTypeID());
		}
		else
		{
			this->SetRWeapon(ID_NONE);
		}
		break;

	case ITEMPOSITION_WEAPONL:
		m_pEquipment[nType] = pItem;
		if (pItem)
			this->SetLWeapon(pItem->GetTypeID());
		else
			this->SetLWeapon(ID_NONE);
		break;

	case ITEMPOSITION_RINGR:
		m_pEquipment[nType] = pItem;
		break;

	case ITEMPOSITION_TREASURE:
		m_pEquipment[nType] = pItem;
		break;

	case ITEMPOSITION_SHOES:
		m_pEquipment[nType] = pItem;
		break;

	case ITEMPOSITION_MOUNT:
		m_pEquipment[nType] = pItem;
		this->SetHeroMount(pItem ? pItem->GetTypeID() : ID_NONE);
		break;

	case ITEMPOSITION_SPRITE:
		m_pEquipment[nType] = pItem;
		break;

	case ITEMPOSITION_MANTLE:
		break;

	case 12:
		if (!pItem)
		{
			this->SetArmor(m_pEquipment[2] ? m_pEquipment[2]->GetTypeID() : ID_NONE);
		}
		else if (pItem->GetSort() == 14)
		{
			this->SetArmor(pItem->GetTypeID());
		}
		else if (pItem->IsExpball())
		{
			this->SetArmor(m_pEquipment[2] ? m_pEquipment[2]->GetTypeID() : ID_NONE);
		}
		m_pEquipment[nType] = pItem;
		break;
	}
	::PostCmd(CMD_FLASHEQUIPMENT);
}

int CHero::GetPackageLimit(int nPackageType)
{
	switch(nPackageType)
	{
	case PACKAGE_BAG:
		return 40;
	case PACKAGE_PET:
		return 12;
	case PACKAGE_EGG:
		return 6;
	default:
		return 0;
	}
}

BOOL CHero::EquipItem (int nPosition, OBJID id)
{
	if (this->IsDead())
		return false;

	CCommand* pCmd = &m_Info.cmdProc;
	if (pCmd && pCmd->iType != _COMMAND_STANDBY && pCmd->iType != _COMMAND_WALK && pCmd->iType != _COMMAND_RUN)
		return false;

	CItem* pItem	=this->GetItem(id);
	if (!pItem)
		return false;

	if (!this->TryItem(pItem))
		return false;
	if (pItem->IsEquipment() && g_objHero.m_dwData62CC == 1)
	{
		::PostCmd(CMD_NORMAL + 1002, 0);
		return false;
	}

	OBJID idType = pItem->GetTypeID();
	if (idType == 170001 && idType == 171001)
	{
		if (idType == 170001)
		{
			if (this->GetRWeapon()/1000%1000 != 500)
				return false;
			if (nPosition == ITEMPOSITION_WEAPONL)
			{
				CMsgItem msg;
				if (msg.Create(id, nPosition, ITEMACT_USE))
					msg.Send();
				return true;
			}
		}
		if (idType != 171001)
			return false;
		if (this->GetRWeapon()/1000%1000 != 501)
			return false;
		if (nPosition != ITEMPOSITION_WEAPONL)
			return false;
		CMsgItem msg;
		if (msg.Create(id, nPosition, ITEMACT_USE))
			msg.Send();
		return true;
	}

	if (pItem->IsExpball())
	{
		if ((int)pItem->GetData318() >= 1000000)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(0x22412));
			return false;
		}
		CMsgItem msg;
		if (msg.Create(id, nPosition, ITEMACT_USE))
			msg.Send();
		return true;
	}

	switch(pItem->GetSort())
	{
	case ITEMSORT_HELMET:
		if (nPosition != ITEMPOSITION_HELMET)
			return false;
		break;
	case ITEMSORT_NECKLACE:
		if (nPosition != ITEMPOSITION_NECKLACE)
			return false;
		break;
	case ITEMSORT_ARMOR:
		if (nPosition != ITEMPOSITION_ARMOR)
			return false;
		break;
	case ITEMSORT_WEAPON_SINGLE_HAND:
		if (nPosition != ITEMPOSITION_WEAPONR)
			return false;
		break;
	case ITEMSORT_WEAPON_DOUBLE_HAND:
		if (nPosition != ITEMPOSITION_WEAPONR)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100049));
			return false;
		}
		if (m_pEquipment[ITEMPOSITION_WEAPONL-1])
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100047));
			return false;
		}
		break;
	case ITEMSORT_SHIELD:
		{
			if (nPosition != ITEMPOSITION_WEAPONL)
				return false;
			CItem* pEquipment = m_pEquipment[ITEMPOSITION_WEAPONR-1];
			if (!pEquipment)
				return false;
			if (ITEMSORT_WEAPON_DOUBLE_HAND == pEquipment->GetSort())
			{
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100048));
				return false;
			}
		}
		break;
	case ITEMSORT_RING:
		if (nPosition != ITEMPOSITION_RINGR)
			return false;
		break;
	case ITEMSORT_SHOES:
		if (nPosition != ITEMPOSITION_SHOES)
			return false;
		break;
	case 14:
		if (nPosition != 12)
			return false;
		break;
	default:
		break;
	}

	CMsgItem msg;
	if (msg.Create(id, nPosition, ITEMACT_USE))
		msg.Send();

	return true;
}
BOOL CHero::UnequipItem(int nPosition)
{
	if (this->IsDead())
		return false;

	if (nPosition == ITEMPOSITION_WEAPONR && m_pEquipment[ITEMPOSITION_WEAPONL-1])
	{
		const OBJID idUnequipLeftWeaponFirst = 100053;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idUnequipLeftWeaponFirst));
		return false;
	}

	CItem* pItem = this->GetEquipment(nPosition);
	if (!pItem)
		return false;
	if (pItem->IsEquipment() && g_objHero.m_dwData62CC == 1)
	{
		::PostCmd(CMD_NORMAL + 1002, 0);
		return false;
	}

	CMsgItem msg;
	if(msg.Create(pItem->GetID(), nPosition, ITEMACT_UNEQUIP))
		msg.Send();

	return true;
}
CItem* CHero::SearchEquipment(OBJID idItem)
{
	if (ID_NONE == idItem)
		return NULL;

	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		CItem* pEquip = m_pEquipment[i];
		if (pEquip && pEquip->GetID() == idItem)
			return pEquip;
	}

	return NULL;
}

int CHero::GetAtkRange()
{
	if (this->IsTransform())
		return 1;

	int nRange = 1, nRangeR = 0, nRangeL = 0;
	CItem* pRWeapon = this->GetEquipment(ITEMPOSITION_WEAPONR);
	if (pRWeapon)
		nRangeR = pRWeapon->GetAtkRange();

	CItem* pLWeapon = this->GetEquipment(ITEMPOSITION_WEAPONL);
	if (pLWeapon)
		nRangeL = pLWeapon->GetAtkRange();

	if(nRangeR && nRangeL)
		nRange = (nRangeR + nRangeL) / 2;
	else if(nRangeR)
		nRange = nRangeR;
	else if(nRangeL)
		nRange = nRangeL;

	int nAmount = m_setMagic.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CMagic* pMagic = m_setMagic[i];
		if (pMagic && (MAGICSORT_ATKRANGE == pMagic->m_infoMagicType.dwActionSort))
		{
			CItem* pWeaponR = this->GetEquipment(ITEMPOSITION_WEAPONR);
			CItem* pWeaponL = this->GetEquipment(ITEMPOSITION_WEAPONL);

			if ((pWeaponR && pWeaponR->GetWeaponSkillType() == pMagic->GetWeaponRequired())
					|| (pWeaponL && pWeaponL->GetWeaponSkillType() == pMagic->GetWeaponRequired()))
			{
				nRange += pMagic->GetPower();
			}
		}
	}

	return nRange;
}

void CHero::UpLevelItem(OBJID idItem, OBJID idTreasure)
{
	CItem* pTreasure = this->GetItem(idTreasure);
	if (!pTreasure || (!pTreasure->IsShootingStar() && !pTreasure->IsDragonHeart()))
		return;
	CItem* pItem = this->GetItem(idItem);
	if (!pItem || pItem->GetAmount() < pItem->GetAmountLimit())
		return;
	CMsgDataArray msgDataArray;
	DWORD id[2];
	id[0] = idItem;
	id[1] = idTreasure;
	if (msgDataArray.Create(_DATAARRAY_ACTION_UPGRADE_EQUIPLEVEL, 2, id))
		msgDataArray.Send();
}
BOOL CHero::IsMiner(void)
{
	CItem* pWeapon = this->GetEquipment(ITEMPOSITION_WEAPONR);
	if (!pWeapon)
		return false;

	OBJID idType = pWeapon->GetTypeID();
	if (ID_NONE == idType || 562 != (idType/1000)%1000)
		return false;

	return true;
}

void CHero::Mine(void)
{
	if(this->IsTransform())
	{
		return;
	}
	CItem* pWeapon = this->GetEquipment(ITEMPOSITION_WEAPONR);
	if (!pWeapon)
	{
		OBJID idMineToolError = 100054;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idMineToolError));
		return;
	}

	OBJID idType = pWeapon->GetTypeID();
	if (ID_NONE == idType || 562 != (idType/1000)%1000)
	{
		OBJID idMineToolError = 100054;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idMineToolError));
		return;
	}

	if (_COMMAND_MINE == this->GetCommandType())
		return;

	CCommand cmd;
	cmd.iType	= _COMMAND_MINE;
	cmd.iStatus	= _CMDSTATUS_BEGIN;

	this->SetCommand(&cmd);

	CMsgAction msg;
	IF_SUC (msg.Create(this->GetID(), 0, 0, this->GetDir(), actionMine))
		msg.Send();
}

BOOL CHero::IsAllEquipmentNonsuch()
{
	BOOL bReturn = true;
	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		if(!m_pEquipment[i] || !CItem::IsNonsuchItem(m_pEquipment[i]->GetTypeID()))
			bReturn = false;
	}
	return bReturn;
}
BOOL CHero::SplitItem	(OBJID idItem, int nAmount)
{
	CItem* pItem = g_objHero.GetItem(idItem);
	if(!pItem)
		return false;
	if(nAmount <= 0)
		return false;
	if(pItem->GetSort() != ITEMSORT_EXPEND)
		return false;
	if(pItem->GetAmount() <= nAmount)
		return false;
	CMsgItem msg;
	if(msg.Create(idItem, nAmount, ITEMACT_SPLITITEM))
		msg.Send();
	return true;
}
BOOL CHero::CombinItem	(OBJID idItemSource, OBJID idItemTarget)
{
	CMsgItem msg;
	if(msg.Create(idItemSource, idItemTarget, ITEMACT_COMBINEITEM))
		msg.Send();
	return true;
}
void CHero::IdentItem(OBJID idItem, DWORD dwData)
{
	CItem* pItem = this->GetItem(idItem);
	if(pItem)
	{
		if(pItem->TestStatus(_ITEM_STATUS_NOT_IDENT))
		{
			CMsgItem msgItem;
			if(msgItem.Create(idItem, dwData, ITEMACT_IDENT))
				msgItem.Send();
		}
		else
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(10025));
	}
	else if(dwData)
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(140809));
}
void CHero::ImproveQuality(OBJID idItem, OBJID idGem)
{
	CMsgDataArray msgDataArray;
	DWORD id[2];
	id[0] = idItem;
	id[1] = idGem;
	if(msgDataArray.Create(_DATAARRAY_ACTION_UPGRADE_QUALITY, 2, id))
		msgDataArray.Send();
}
void CHero::ImproveSoulDegree(OBJID idItem, OBJID idGem)
{
	CMsgDataArray msgDataArray;
	DWORD id[2];
	id[0] = idItem;
	id[1] = idGem;
	if(msgDataArray.Create(_DATAARRAY_ACTION_UPGRADE_SUPERADDITION, 2, id))
		msgDataArray.Send();
}
void CHero::ImproveMagic(OBJID idItem, OBJID idGem)
{
	CMsgDataArray msgDataArray;
	DWORD id[2];
	id[0] = idItem;
	id[1] = idGem;
	if(msgDataArray.Create(_DATAARRAY_ACTION_EMBEDGEM, 2, id))
		msgDataArray.Send();
}
void CHero::UpgradeEquip6(OBJID idItem, OBJID idGem)
{
	CMsgDataArray msgDataArray;
	DWORD id[2];
	id[0] = idItem;
	id[1] = idGem;
	if(msgDataArray.Create(6, 2, id))
		msgDataArray.Send();
}
void CHero::CompletePlayerTaskForItem(OBJID idTask, OBJID idItem)
{
	if (idTask)
	{
		CMsgItem msgItem;
		if(msgItem.Create(idTask, idItem, ITEMACT_COMPLETE_TASK))
			msgItem.Send();
	}
}
void CHero::AuctionAddItem(OBJID idNpc, OBJID idItem, int dwValue)
{
	if (idNpc != ID_NONE && idItem != ID_NONE)
	{
		if (this->m_dwData62CC == 1)
		{
			::PostCmd(CMD_NORMAL + 1002, 0);
			return;
		}
		CMsgAuction msg;
		if (msg.Create(idNpc, idItem, dwValue, AUCTION_ADD))
			msg.Send();
	}
}
void CHero::AuctionBid(OBJID idNpc, OBJID idItem, int dwValue)
{
	if (idNpc != ID_NONE && idItem != ID_NONE)
	{
		if (g_objHero.m_dwData62CC == 1)
		{
			::PostCmd(CMD_NORMAL + 1002, 0);
			return;
		}
		CMsgAuction msg;
		if (msg.Create(idNpc, idItem, dwValue, AUCTION_BID))
			msg.Send();
	}
}
void CHero::AuctionItemInfo(OBJID idNpc, OBJID idItem)
{
	if (idNpc != ID_NONE && idItem != ID_NONE)
	{
		CMsgAuction msg;
		if (msg.Create(idNpc, idItem, AUCTION_ITEM_INFO))
			msg.Send();
	}
}
void CHero::AuctionAction6(OBJID idNpc, OBJID idItem)
{
	if (idNpc != ID_NONE && idItem != ID_NONE)
	{
		CMsgAuction msg;
		if (msg.Create(idNpc, idItem, 6))
			msg.Send();
	}
}
void CHero::AuctionAction7(OBJID idNpc, OBJID idItem)
{
	if (idNpc != ID_NONE && idItem != ID_NONE)
	{
		CMsgAuction msg;
		if (msg.Create(idNpc, idItem, 7))
			msg.Send();
	}
}

void CHero::DelItem1BFC()
{
	if (m_pItem1BFC)
		delete m_pItem1BFC;
	m_pItem1BFC = NULL;
	m_rec1C04.dwData10 = 0;
}
void CHero::DelItem1C00()
{
	if (m_pItem1C00)
		delete m_pItem1C00;
	m_pItem1C00 = NULL;
}
void CHero::SendEudPackage9(OBJID id)
{
	if (id)
	{
		CMsgEudPackage msg;
		if (msg.Create(9, 0x78, 1, id, 0))
			msg.Send();
	}
}
void CHero::SendEudPackageA()
{
	CMsgEudPackage msg;
	if (msg.Create(0x0A, 0x78, 1, 1, 0))
		msg.Send();
}
void CHero::SetItem1BF8(CItem* pItem, const HERO_RECORD1C04* pRecord)
{
	if (pItem)
		m_pItem1BF8 = pItem;
	if (pRecord)
		memcpy(&m_rec1C04, pRecord, sizeof(HERO_RECORD1C04));
	::PostCmd(CMD_NORMAL + 430, 0);
}
void CHero::DelItem1BF8()
{
	if (m_pItem1BF8)
		delete m_pItem1BF8;
	m_pItem1BF8 = NULL;
	m_rec1C04.bData00 = 0;
	m_rec1C04.dwData04 = 0;
}

void CHero::DelAuctionItem ()
{
	m_idAuctionItem = 0;
	m_dwAuctionMoney = 0;
	strcpy(m_szAuctionName,"");
	strcpy(m_szAuctionOwner,"");
	if (m_pAuctionItem) delete m_pAuctionItem; m_pAuctionItem = NULL;
}

BOOL CHero::GetChatEffect(int& nEffect, OBJID& idItem)
{
	CItem* pItem = this->GetItem(m_idData6264, true);
	if (pItem && pItem->IsChatEffect() && !pItem->IsChatEffectExpired())
	{
		nEffect = pItem->GetTypeID() % 100;
		idItem = pItem->GetID();
		return true;
	}

	vector<CItem*> setItem;
	int nAmount = g_objHero.GetItemAmount(PACKAGE_BAG);
	for (int i = 0; i < nAmount; i++)
	{
		CItem* pBagItem = g_objHero.GetItemByIndex(i, PACKAGE_BAG);
		if (pBagItem && pBagItem->IsChatEffect())
			setItem.push_back(pBagItem);
	}
	if (setItem.empty())
		return false;
	vector<CItem*>::iterator it = setItem.begin();
	while (it != setItem.end())
	{
		if (*it && (*it)->IsChatEffectExpired())
			it = setItem.erase(it);
		else
			++it;
	}
	if (setItem.empty())
		return false;
	srand((unsigned)time(NULL));
	CItem* pChosen = setItem[(unsigned)rand() % setItem.size()];
	if (pChosen)
	{
		nEffect = pChosen->GetTypeID() % 100;
		idItem = pChosen->GetID();
	}
	return true;
}

static bool HeroItemCompareLimit(IItem* pItem1, IItem* pItem2)
{
	return ((CItem*)pItem2)->GetAmountLimit() < ((CItem*)pItem1)->GetAmountLimit();
}
static bool HeroItemCompareRank(IItem* pItem1, IItem* pItem2)
{
	CItem* p1 = (CItem*)pItem1;
	CItem* p2 = (CItem*)pItem2;
	if ((int)p1->GetData2B0() > (int)p2->GetData2B0())
		return true;
	if ((int)p1->GetData2B0() != (int)p2->GetData2B0())
		return false;
	if (p1->GetData2AC() != 0 && p2->GetData2AC() != 0)
		return p1->GetData2AC() < p2->GetData2AC();
	if (p1->GetData2AC() != 0)
		return true;
	return false;
}
static bool HeroItemCompareID(IItem* pItem1, IItem* pItem2)
{
	OBJID id1 = pItem1->GetID();
	return pItem2->GetID() < id1;
}
void CHero::SortPetPackage(int nMode)
{
	switch (nMode)
	{
	case 0:
		this->SortPackage(HeroItemCompareID, PACKAGE_PET);
		break;
	case 1:
		this->SortPackage(HeroItemCompareRank, PACKAGE_PET);
		break;
	case 2:
		this->SortPackage(HeroItemCompareLimit, PACKAGE_PET);
		break;
	}
}
