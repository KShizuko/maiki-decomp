#include "AllMsg.h"
#include "User.h"
#include "MapGroup.h"
#include "ItemType.h"
#include "RoleManager.h"
#include "MsgItemInfo.h"
#include "MsgTalk.h"
#include "MsgEffect.h"
static int GetAddHoleChance(CItem* pEquip)
{
	CHECKF(pEquip);
	if(CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_weapon) || CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_helmet))
		return 10;
	if(CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_necklace) || CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_bangle))
		return 6;
	if(CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_armor) || CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_shoes))
		return 5;
	return 0;
}

static int GetUpSuperAdditionChance(CItem* pEquip)
{
	CHECKF(pEquip);
	int nChance = 50;
	switch(pEquip->GetInt(ITEMDATA_ADDITION))
	{
	case 7:
		nChance = 40;
		break;
	case 8:
		nChance = 30;
		break;
	}
	return nChance;
}

static int GetUpQualityChance(CItem* pEquip)
{
	switch(CItem::GetQuality(pEquip->GetInt(ITEMDATA_TYPE)))
	{
	case 0:
		return 30;
	case 1:
		return 12;
	case 2:
		return 6;
	case 3:
		return 4;
	}
	return 0;
}

static int GetUpLevelChance(CItem* pEquip)
{
	CHECKF(pEquip);
	int nLevel = pEquip->GetLevel();
	if(CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_shield) || CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_armor) || CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_helmet))
	{
		if(nLevel >= 0 && nLevel < 2)	return 100;		if(nLevel >= 2 && nLevel < 4)	return 50;		if(nLevel >= 4 && nLevel < 6)	return 35;
		if(nLevel >= 6 && nLevel < 7)	return 25;		if(nLevel >= 7 && nLevel < 8)	return 20;		if(nLevel >= 8 && nLevel < 9)	return 15;
		if(nLevel >= 9)					return 8;
		return 0;
	}
	if(nLevel >= 0 && nLevel < 4)	return 100;		if(nLevel >= 4 && nLevel < 7)	return 50;		if(nLevel >= 7 && nLevel < 10)	return 35;
	if(nLevel >= 10 && nLevel < 13)	return 25;		if(nLevel >= 13 && nLevel < 16)	return 20;		if(nLevel >= 16 && nLevel < 19)	return 15;
	if(nLevel >= 19 && nLevel < 22)	return 8;
	return 0;
}

bool CUser::RandEquipAttrib(CItem* pEquip, int* pAttr, int* pValue)
{
	CHECKF(pEquip);

	*pValue	= pEquip->GetRandAttrLevel();
	*pAttr	= pEquip->GetRandAttrStep();
	switch(*pAttr)
	{
	case 1:
		pEquip->SetInt(ITEMDATA_EUDEMON_ATTACK1, pEquip->GetInt(ITEMDATA_EUDEMON_ATTACK1) + *pValue);
		if(CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_finery))
			SendSysMsg("★ Congratulations! Your %s gained an extra attribute: %s +%d! ★", "garment", "Earth Attack", *pValue);
		else
			SendSysMsg("★ Congratulations! Your %s gained an extra attribute: %s +%d! ★", "weapon", "Earth Attack", *pValue);
		return true;
	case 2:
		pEquip->SetInt(ITEMDATA_EUDEMON_ATTACK2, pEquip->GetInt(ITEMDATA_EUDEMON_ATTACK2) + *pValue);
		if(CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_finery))
			SendSysMsg("★ Congratulations! Your %s gained an extra attribute: %s +%d! ★", "garment", "Water Attack", *pValue);
		else
			SendSysMsg("★ Congratulations! Your %s gained an extra attribute: %s +%d! ★", "weapon", "Water Attack", *pValue);
		return true;
	case 3:
		pEquip->SetInt(ITEMDATA_EUDEMON_ATTACK3, pEquip->GetInt(ITEMDATA_EUDEMON_ATTACK3) + *pValue);
		if(CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_finery))
			SendSysMsg("★ Congratulations! Your %s gained an extra attribute: %s +%d! ★", "garment", "Fire Attack", *pValue);
		else
			SendSysMsg("★ Congratulations! Your %s gained an extra attribute: %s +%d! ★", "weapon", "Fire Attack", *pValue);
		return true;
	case 4:
		pEquip->SetInt(ITEMDATA_EUDEMON_ATTACK4, pEquip->GetInt(ITEMDATA_EUDEMON_ATTACK4) + *pValue);
		if(CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_finery))
			SendSysMsg("★ Congratulations! Your %s gained an extra attribute: %s +%d! ★", "garment", "Air Attack", *pValue);
		else
			SendSysMsg("★ Congratulations! Your %s gained an extra attribute: %s +%d! ★", "weapon", "Air Attack", *pValue);
		return true;
	}
	*pAttr = 0;
	return false;
}

bool CUser::RandAddHole(CItem* pEquip)
{
	CHECKF(pEquip);

	if(::RandGet(1000) >= 10)
		return false;
	if(!pEquip->CreateHole())
		return false;

	int nHole = pEquip->GetHoleAmount();
	if(nHole == 1)
		SendSysMsg("★ Congratulations! Your equipment gained a socket that can hold a gem! ★");
	else if(nHole == 2)
	{
		char szMsg[1024];
		::wsprintf(szMsg, "★ Congratulations to %s: forging %s opened a second socket. ★", GetName(), pEquip->GetTypeName());
		RoleManager()->BroadcastMapGroupMsg(szMsg, NULL);
	}
	ItemLog(pEquip, true);
	return true;
}

bool CUser::UpEquipQuality(OBJID idEquipment, OBJID idGem, bool bFlag)
{
	CItem* pEquip	= GetItem(idEquipment);
	CItem* pGem		= GetItem(idGem);
	CHECKF(pGem && pEquip && pGem->IsGemForUpQuality());

	if(pGem->IsPlunder())
		return false;
	if(pEquip->IsNeedIdent())
		return false;
	if(CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind47))
		return false;
	if(!CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_equipment) && !CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_weapon))
		return false;
	if(CItem::GetQuality(pEquip->GetInt(ITEMDATA_TYPE)) >= 9)
		return false;

	DEBUG_TRY
	int nChance = GetUpQualityChance(pEquip);
	if(nChance == 0)
	{
		SendSysMsg("★ Failed to upgrade the quality: your equipment already has the highest quality! ★");
		return false;
	}

	int nAttr = 0, nValue = 0, nForgeLev = -1;
	if(CItem::GetQuality(pGem->GetInt(ITEMDATA_TYPE)) == 9)
		nChance = 100;

	if(::RandGet(100) >= nChance)
	{
		EraseItem(idGem, true, true);
		SendSysMsg("★ Failed to upgrade the quality. Luck was not with you this time; please try again! ★");
		return false;
	}

	if(!pEquip->UpQuality())
	{
		SendSysMsg("★ Failed to upgrade the quality: no matching type! ★");
		return false;
	}

	EraseItem(idGem, true, true);
	RandAddHole(pEquip);
	RandEquipAttrib(pEquip, &nAttr, &nValue);
	if(CItem::GetQuality(pEquip->GetInt(ITEMDATA_TYPE)) == 4)
		pEquip->TryForgeLev(&nForgeLev);
	pEquip->SetForgeName(GetName());

	CMsgItemInfo	msg;
	if(msg.Create(pEquip, ITEMINFO_FORGE_UPDATE))
		SendMsg(&msg);
	SendSysMsg("★ The quality was upgraded. Congratulations! Keep up the good work! ★");
	ItemLog(pEquip, true);
	return true;
	DEBUG_CATCH("bool CUser::UpEquipQuality()")
	return false;
}

bool CUser::UpEquipAdvancedAddition(OBJID idEquipment, OBJID idGem)
{
	DEBUG_TRY
	CItem* pEquipItem	= GetItem(idEquipment);
	CItem* pGem			= GetItem(idGem);
	CHECKF(pGem && pEquipItem);

	if(pGem->IsPlunder())
		return false;
	if(pEquipItem->IsNeedIdent())
		return false;
	if(!pGem->IsGemForUpSuperAddition())
	{
		SendSysMsg("Please put in a yellow stone!");
		return false;
	}
	if(!CItem::IsType(pEquipItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_weapon) && !CItem::IsType(pEquipItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_armor)
		&& !CItem::IsType(pEquipItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_shoes) && !CItem::IsType(pEquipItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_helmet)
		&& !CItem::IsType(pEquipItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_necklace) && !CItem::IsType(pEquipItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_bangle))
	{
		SendSysMsg("This item's bonus level cannot be raised.");
		return false;
	}

	CItemTypeData* pType = ItemType()->QueryItemType(pEquipItem->GetInt(ITEMDATA_TYPE));
	if(!pType)
		return false;
	if(pType->GetInt(ITEMTYPEDATA_REQ_LEVEL) < 85)
	{
		SendSysMsg("Your equipment's level is too low. We only forge high-grade equipment of level 85 or above.");
		return false;
	}

	int nAddition = pEquipItem->GetInt(ITEMDATA_ADDITION);
	if(nAddition < 9)
	{
		SendSysMsg("This equipment's bonus level is too low. We only forge equipment of (+9) or above.");
		return false;
	}
	if(nAddition > 11)
	{
		SendSysMsg("This equipment's bonus level has reached the limit of what we can do. It cannot be raised any further.");
		return false;
	}
	if(pEquipItem->GetInt(ITEMDATA_AMOUNT) < pEquipItem->GetInt(ITEMDATA_AMOUNTLIMIT))
	{
		SendSysMsg("Only the items with full durability can be improved.");
		return false;
	}

	if(!EraseItem(idGem, true, true))
		return false;

	int nChance = 0;
	switch(nAddition)
	{
	case 9:		nChance = 20;	break;
	case 10:	nChance = 33;	break;
	case 11:	nChance = 20;	break;
	}
	if(::RandGet(100) < nChance)
	{
		if(!pEquipItem->UpSuperAddition())
		{
			SendSysMsg("Failed to raise the bonus level.");
			return false;
		}
		SendSysMsg("The bonus level was raised.");

		if(pEquipItem->GetInt(ITEMDATA_ADDITION) == 12)
		{
			CMsgEffect msgEffect;
			IF_OK(msgEffect.Create(EFFECT_EquipAddition12, this->GetID()))
				BroadcastRoomMsg(&msgEffect, true);

			char szMsg[1024];
			::wsprintf(szMsg, "Fortune favors the bold! %s raised the bonus level of %s to 12. Let's cheer for %s!~", GetName(), pEquipItem->GetTypeName(), GetName());
			CMsgTalk msg;
			if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xFFFFFF, _TXTATR_GM, _TXT_NORMAL, 0))
				RoleManager()->BroadcastMsg(&msg, NULL);
		}
		ItemLog(pEquipItem, false);
	}
	else
	{
		if(nAddition == 10 || nAddition == 11)
			pEquipItem->DecSuperAddition();
		SendSysMsg("Failed to raise the bonus level.");
	}

	CMsgItemInfo	msgInfo;
	if(msgInfo.Create(pEquipItem, ITEMINFO_UPDATE))
		SendMsg(&msgInfo);
	DEBUG_CATCH("bool CUser::UpEquipAdvancedAddition()")
	return false;
}

bool CUser::UpEquipSuperAddition(OBJID idEquipment, OBJID idGem, bool bFlag)
{
	DEBUG_TRY
	CItem* pEquipItem	= GetItem(idEquipment);
	CItem* pGem			= GetItem(idGem);
	CHECKF(pGem && pEquipItem);

	if(pGem->IsPlunder())
		return false;
	if(pEquipItem->IsNeedIdent())
		return false;
	if(!pGem->IsGemForUpSuperAddition())
		return false;
	if(!CItem::IsType(pEquipItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_equipment) && !CItem::IsType(pEquipItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_weapon))
		return false;
	if(pEquipItem->GetInt(ITEMDATA_ADDITION) >= 9)
		return false;

	int nChance = GetUpSuperAdditionChance(pEquipItem);
	if(CItem::GetQuality(pGem->GetInt(ITEMDATA_TYPE)) == 9)
		nChance = 100;

	if(::RandGet(100) < nChance)
	{
		if(!pEquipItem->UpSuperAddition())
		{
			SendSysMsg("★ No matching data! ★");
			return false;
		}

		if(pEquipItem->GetInt(ITEMDATA_ADDITION) == 1)
		{
			CMsgEffect msg;
			IF_OK(msg.Create(EFFECT_EquipAddition1, this->GetID()))
				SendMsg(&msg);
		}
		else if(pEquipItem->GetInt(ITEMDATA_ADDITION) == 9)
		{
			CMsgEffect msg;
			IF_OK(msg.Create(EFFECT_EquipAddition9, this->GetID()))
				BroadcastRoomMsg(&msg, true);
		}

		if(!bFlag)
		{
			EraseItem(idGem, true, true);
			ItemLog(pEquipItem, false);
			CMsgItemInfo	msgInfo;
			if(msgInfo.Create(pEquipItem, ITEMINFO_UPDATE))
				SendMsg(&msgInfo);
			SendSysMsg("★ The equipment's bonus level was upgraded. Congratulations! Keep up the good work! ★");
		}
		return true;
	}
	else
	{
		if(bFlag)
			return false;
		if(pEquipItem->DecSuperAddition())
		{
			CMsgItemInfo	msgInfo;
			if(msgInfo.Create(pEquipItem, ITEMINFO_UPDATE))
				SendMsg(&msgInfo);
		}
		EraseItem(idGem, true, true);
		SendSysMsg("★ Failed to upgrade the equipment's bonus level. Luck was not with you this time; please try again! ★");
		return false;
	}
	DEBUG_CATCH("bool CUser::UpEquipSuperAddition()")
	return false;
}

bool CUser::UpEquipLevel(OBJID idEquipment, OBJID idGem, bool bFlag)
{
	DEBUG_TRY
	CItem* pEquipItem	= GetItem(idEquipment);
	CItem* pGem			= GetItem(idGem);
	IF_NOT(pGem && pEquipItem && pGem->IsGemForUpLevel())
		return false;

	if(pGem->IsPlunder())
		return false;
	if(pEquipItem->IsNeedIdent())
		return false;
	if(!CItem::IsType(pEquipItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_equipment) && !CItem::IsType(pEquipItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_weapon))
		return false;
	if(pEquipItem->GetLevel() > 23)
		return false;

	int nChance = GetUpLevelChance(pEquipItem);
	if(CItem::GetQuality(pGem->GetInt(ITEMDATA_TYPE)) == 9)
		nChance = 100;

	if(::RandGet(100) < nChance)
	{
		IF_NOT(pEquipItem->UpLevel())
		{
			SendSysMsg("★ Failed to upgrade the equipment's level! No matching equipment! ★");
			return false;
		}
		if(bFlag)
			return true;

		EraseItem(idGem, true, true);
		int nRand = ::RandGet(1000);
		if(nRand < GetAddHoleChance(pEquipItem) && pEquipItem->CreateHole())
		{
			SendSysMsg("★ Congratulations! Your equipment gained a socket that can hold a gem! ★");
			ItemLog(pEquipItem, false);
		}
		CMsgItemInfo	msgInfo;
		if(msgInfo.Create(pEquipItem, ITEMINFO_UPDATE))
			SendMsg(&msgInfo);
		SendSysMsg("★ The equipment's level was upgraded! ★");
		return true;
	}
	else
	{
		if(bFlag)
			return false;
		EraseItem(idGem, true, true);
		SendSysMsg("★ Failed to upgrade the equipment's level! ★");
		return false;
	}
	DEBUG_CATCH("bool CUser::UpEquipLevel()")
	return false;
}

static bool CanEmbed(CItem* pEquip, CItem* pGem)
{
	CHECKF(pEquip && pGem);
	if(pGem->IsPlunder())
		return false;
	if(CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_helmet) && (pGem->GetInt(ITEMDATA_GEM1) & 1))			return true;
	if(CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_necklace) && ((pGem->GetInt(ITEMDATA_GEM1) >> 1) & 1))	return true;
	if(CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_bangle) && ((pGem->GetInt(ITEMDATA_GEM1) >> 2) & 1))	return true;
	if(CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_armor) && ((pGem->GetInt(ITEMDATA_GEM1) >> 3) & 1))		return true;
	if(CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_shoes) && ((pGem->GetInt(ITEMDATA_GEM1) >> 4) & 1))		return true;
	if(CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_weapon) && ((pGem->GetInt(ITEMDATA_GEM1) >> 5) & 1))	return true;
	return false;
}

bool CUser::EmbedGemToEquip1(OBJID idEquipment, OBJID idGem)
{
	CItem* pEquip	= GetItem(idEquipment);
	CItem* pGem		= GetItem(idGem);
	CHECKF(pGem && pEquip && pEquip->IsExistEmptyHole() && pGem->IsGemForEmbedEquip());

	if(!CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_equipment) && !CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_weapon))
		return false;
	if(!CanEmbed(pEquip, pGem))
		return false;

	OBJID idGemType = pGem->GetInt(ITEMDATA_TYPE);
	EraseItem(idGem, true, true);
	pEquip->EmbedGem(idGemType);
	if(CItem::IsDurGemType(idGemType))
	{
		int nAddValue = pEquip->GetGemAddValue(idGemType);
		if(nAddValue > 0)
		{
			int nAmountLimit = ::MulDiv(pEquip->GetInt(ITEMDATA_AMOUNTLIMIT), nAddValue + 100, 100);
			pEquip->SetInt(ITEMDATA_AMOUNTLIMIT, (nAmountLimit < 0) ? 0 : nAmountLimit);
			if(pEquip->GetInt(ITEMDATA_AMOUNT))
			{
				int nAmount = ::MulDiv(pEquip->GetInt(ITEMDATA_AMOUNT), nAddValue + 100, 100);
				pEquip->SetInt(ITEMDATA_AMOUNT, (nAmount <= 0) ? 0 : nAmount);
			}
		}
	}
	pEquip->SaveInfo();
	pEquip->SendInfo(this);
	SendSysMsg("The gem was embedded!");
	return true;
}

bool CUser::EmbedGemToEquip2(OBJID idEquipment, OBJID idGem1, OBJID idGem2)
{
	if(idGem1 == idGem2)
		return false;

	CItem* pEquip	= GetItem(idEquipment);
	CItem* pGem1	= GetItem(idGem1);
	CItem* pGem2	= GetItem(idGem2);
	if(pGem1 && pGem2)
	{
		if(GetMoney() < 200000)
			return false;
	}
	else if(pGem1 || pGem2)
	{
		if(GetMoney() < 100000)
			return false;
	}
	else
		return false;
	IF_NOT(pEquip && ((pGem1 && pGem1->IsGemForEmbedEquip()) || (pGem2 && pGem2->IsGemForEmbedEquip())))
		return false;
	if(!CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_equipment) && !CItem::IsType(pEquip->GetInt(ITEMDATA_TYPE), ITEMTYPE_weapon))
		return false;
	IF_NOT(pEquip->IsExistEmptyHole())
		return false;
	if(pGem1 && !CanEmbed(pEquip, pGem1))
		return false;
	if(pGem2 && !CanEmbed(pEquip, pGem2))
		return false;

	int nAddValue = 0;
	if(pGem1)
	{
		SpendMoney(100000, true);
		OBJID idGemType = pGem1->GetInt(ITEMDATA_TYPE);
		EraseItem(idGem1, true, true);
		pEquip->EmbedGem(idGemType);
		if(CItem::IsDurGemType(idGemType))
			nAddValue = pEquip->GetGemAddValue(idGemType);
	}
	if(pGem2 && pEquip->IsExistEmptyHole())
	{
		SpendMoney(100000, true);
		OBJID idGemType = pGem2->GetInt(ITEMDATA_TYPE);
		EraseItem(idGem2, true, true);
		pEquip->EmbedGem(idGemType);
		if(CItem::IsDurGemType(idGemType))
			nAddValue += pEquip->GetGemAddValue(idGemType);
	}

	CItemTypeData* pType = ItemType()->QueryItemType(pEquip->GetInt(ITEMDATA_TYPE));
	CHECKF(pType);
	if(nAddValue > 0)
	{
		int nAdd = ::MulDiv(pType->GetInt(ITEMTYPEDATA_AMOUNT_LIMIT), nAddValue, 100);
		nAdd = (nAdd <= 0) ? 0 : nAdd;
		int nAmountLimit = pEquip->GetInt(ITEMDATA_AMOUNTLIMIT) + nAdd;
		pEquip->SetInt(ITEMDATA_AMOUNTLIMIT, (nAmountLimit < 0) ? 0 : nAmountLimit);
		if(pEquip->GetInt(ITEMDATA_AMOUNT))
			pEquip->SetInt(ITEMDATA_AMOUNT, pEquip->GetInt(ITEMDATA_AMOUNT) + nAdd);
	}
	pEquip->SaveInfo();
	pEquip->SendInfo(this);
	return true;
}

bool CUser::BackOutGemFromEquip(OBJID idEquipment, OBJID idGem1, OBJID idGem2)
{
	CItem* pEquip = GetItem(idEquipment);
	if(!pEquip)
		return false;
	if(pEquip->IsPlunder())
		return false;

	int nGem1 = pEquip->GetGem1();
	int nGem2 = pEquip->GetGem2();
	OBJID idGemType1 = ID_NONE, idGemType2 = ID_NONE;
	if(nGem1 == idGem1 && nGem1 != GEM_NONE && nGem1 != GEM_HOLE)
		idGemType1 = pEquip->GetGem1Type();
	if(nGem2 == idGem2 && nGem2 != GEM_NONE && nGem2 != GEM_HOLE)
		idGemType2 = pEquip->GetGem2Type();

	if(idGemType1 == ID_NONE && idGemType2 == ID_NONE)
		return false;
	if(idGemType1 > 0 && idGemType2 > 0)
	{
		if(GetMoney() < 200000)
			return false;
	}
	else
	{
		if(GetMoney() < 100000)
			return false;
	}

	int nAddValue = 0;
	if(idGemType1)
	{
		SpendMoney(100000, true);
		pEquip->SetGem1(GEM_HOLE);
		if(CItem::IsDurGemType(idGemType1))
			nAddValue = pEquip->GetGemAddValue(idGemType1);
	}
	if(idGemType2)
	{
		SpendMoney(100000, true);
		pEquip->SetGem2(GEM_HOLE);
		if(CItem::IsDurGemType(idGemType2))
			nAddValue += pEquip->GetGemAddValue(idGemType2);
	}
	if(nAddValue > 0)
	{
		CItemTypeData* pType = ItemType()->QueryItemType(pEquip->GetInt(ITEMDATA_TYPE));
		CHECKF(pType);
		int nDec = ::MulDiv(pType->GetInt(ITEMTYPEDATA_AMOUNT_LIMIT), nAddValue, 100);
		int nAmountLimit = pEquip->GetInt(ITEMDATA_AMOUNTLIMIT) - ((nDec < 0) ? 0 : nDec);
		nAmountLimit = (nAmountLimit < 0) ? 0 : nAmountLimit;
		int nAmount = __min(pEquip->GetInt(ITEMDATA_AMOUNT), nAmountLimit);
		pEquip->SetInt(ITEMDATA_AMOUNTLIMIT, nAmountLimit);
		pEquip->SetInt(ITEMDATA_AMOUNT, nAmount, true);
	}
	pEquip->SendInfo(this);
	SendSysMsg("Gem removal from %s is complete.", pEquip->GetTypeName());
	::MyLogSave("gmlog/BackOutGemFromEquip", "User[id=%u, name=%s], Equip[id=%u, itemtype=%u], Gem[GemType1=%u, GemType2=%u], Time[%u]",
					GetID(), GetName(), pEquip->GetID(), pEquip->GetInt(ITEMDATA_TYPE), idGemType1, idGemType2, ::TimeGet(TIME_MINUTE));
	return true;
}
