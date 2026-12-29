#include "Item.h"
#include "ItemType.h"
#include "MapGroup.h"
#include "I_mydb.h"
#include "User.h"
#include "GameConfig.h"
#include "MyArray.h"
#include "Eudemon.h"
#include "netmsg.h"
#include "AllMsg.h"
#include "MsgItemInfo.h"

#define WARGHOSTVALUE_LIMIT  1024

MYHEAP_IMPLEMENTATION(CItem,s_heap)

static const OBJID	s_bufEmbedGemType[31] = { 0,
		1038000, 1038010, 1038020, 1038030, 1038040, 1038050, 1038060, 1038070, 1038080, 1038090,
		1038100, 1038110, 1038120, 1038130, 1038140, 1038150, 1038160, 1038170, 1038180, 1038190,
		1038200, 1038210, 1038220, 1038230, 1038240, 1038250, 1038260, 1038270, 1038280, 1038290 };
static const CMyArray<OBJID, 31>	s_setEmbedGemType(s_bufEmbedGemType, 31);
CItem::CItem()
{
	m_link.Init(this);
	m_pData		= NULL;
	m_pType		= NULL;
	m_pAddition	= NULL;
	m_bPart11	= 0;
	m_bPart59	= 0;
	m_bPart8	= 0;

	SetObjType(OBJ_ITEM);
}

CItem::~CItem()
{
	SAFE_RELEASE(m_pData);
}

bool CItem::CreateItemInfo(ItemInfoStruct& info, DWORD dwValue, int nLevel)
{
	memset(&info, 0, sizeof(ItemInfoStruct));

	int nRand = ::RandGet(dwValue*12000);
	if(nRand >= 76 && nRand < 156)
	{
		int nSort = ::RandGet(2);
		int nKind = (nSort == 0) ? 5 : (nSort == 1 ? 1 : 3);
		int nTypeGroup = 0;
		int setLevel[18];
		int nLevelAmount = 10;
		int nRandType = ::RandGet(100);
		if(nRandType <= 4)
		{
			nTypeGroup = 11;	int set[10] = { 25, 30, 40, 45, 50, 60, 65, 75, 80, 85 };	memcpy(setLevel, set, sizeof(set));
		}
		else if(nRandType <= 9)
		{
			nTypeGroup = 12;	int set[10] = { 25, 33, 39, 45, 54, 60, 69, 75, 85, 91 };	memcpy(setLevel, set, sizeof(set));
		}
		else if(nRandType <= 29)
		{
			nTypeGroup = 13;	int set[10] = { 15, 25, 35, 45, 55, 60, 70, 75, 85, 93 };	memcpy(setLevel, set, sizeof(set));
		}
		else if(nRandType <= 49)
		{
			nTypeGroup = 14;	int set[10] = { 28, 32, 43, 48, 53, 63, 68, 78, 83, 88 };	memcpy(setLevel, set, sizeof(set));
		}
		else if(nRandType <= 64)
		{
			nTypeGroup = 16;	int set[10] = { 27, 34, 42, 47, 57, 64, 72, 77, 85, 91 };	memcpy(setLevel, set, sizeof(set));
		}
		else
		{
			nKind = 0;
			if(nSort == 0)
				nTypeGroup = 44;
			else if(nSort == 1)
				nTypeGroup = (::RandGet(100) >= 50) ? 42 : 41;
			else
				nTypeGroup = 49;
			int set[18] = { 14, 18, 21, 25, 31, 36, 41, 45, 51, 56, 60, 66, 71, 75, 81, 85, 90, 92 };	memcpy(setLevel, set, sizeof(set));
			nLevelAmount = 18;
		}

		int nLev = 0;
		while(nLev < nLevelAmount && nLevel >= setLevel[nLev])
			nLev++;
		int nRandLev = ::RandGet(100);
		if(nRandLev < 30)
			nLev--;
		else if(nRandLev >= 90)
			nLev++;
		nLev = __max(0, nLev);
		nLev = __min(nLevelAmount-1, nLev);

		if(::RandGet(2) != 1)
		{
			OBJID idItemType = ((nKind + nTypeGroup*10)*100 + nLev)*10;
			CHECKF(ItemType()->GetInfo(idItemType, &info));
			info.idType		= idItemType;
			info.id			= ID_NONE;
			info.idOwner	= ID_NONE;
			info.idPlayer	= ID_NONE;
			info.nIdent		= _ITEM_STATUS_NOT_IDENT;
			info.nAmount	= (::RandGet(40) + 30) * info.nAmountLimit / 100;
			return true;
		}

		int nQuality = 0;
		int nRandQuality = ::RandGet(2000);
		if(nRandQuality < 3)
			nQuality = 4;
		else if(nRandQuality < 23)
			nQuality = 3;
		else
		{
			int nRandQuality2 = ::RandGet(100);
			if(nRandQuality2 >= 10)
				nQuality = (nRandQuality2 < 20) ? 2 : 1;
		}
		OBJID idItemType = ((nKind + nTypeGroup*10)*100 + nLev)*10 + nQuality;
		CHECKF(ItemType()->GetInfo(idItemType, &info));
		info.idType		= idItemType;
		info.id			= ID_NONE;
		info.idOwner	= ID_NONE;
		info.idPlayer	= ID_NONE;
		info.nIdent		= _ITEM_STATUS_NOT_IDENT;
		info.nAmount	= (::RandGet(40) + 30) * info.nAmountLimit / 100;

		int nRandHole = ::RandGet(1000);
		if(nTypeGroup == 41 || nTypeGroup == 42 || nTypeGroup == 44 || nTypeGroup == 49)
		{
			if(nRandHole < 30)
				info.nGem1 = GEM_HOLE;
		}
		else if(nRandHole < 2)
			info.nGem1 = GEM_HOLE;
		if(info.nGem1 == GEM_HOLE && ::RandGet(100) == 1)
			info.nGem2 = GEM_HOLE;

		if(::RandGet(20) == 1)
		{
			int nAddition = 1;
			while(::RandGet(4) == 1 && ++nAddition < 9)
				;
			info.nMagic3 = nAddition;
		}

		UCHAR* setAttack[4] = { &info.ucEudemonAttack1, &info.ucEudemonAttack2, &info.ucEudemonAttack3, &info.ucEudemonAttack4 };
		for(int i = 0; i < 4; i++)
		{
			if(::RandGet(100) == 1)
			{
				int nRandAttack = ::RandGet(10000);
				if(nRandAttack < 1)
					*setAttack[i] = 8;
				else if(nRandAttack < 101)
					*setAttack[i] = 5;
				else if(nRandAttack < 3101)
					*setAttack[i] = 3;
				else
					*setAttack[i] = 2;
			}
		}
		return true;
	}

	OBJID idItemType = ID_NONE;
	if(nRand < 1)
	{
		if(::RandGet(10) != 7)
			return false;
		idItemType = ITEMTYPE_GHOSTGEM_FORQUALITY;
	}
	else if(nRand < 6)
	{
		if(::RandGet(4) != 1)
			return false;
		idItemType = ITEMTYPE_GHOSTGEM_FORGHOSTLEVEL;
	}
	else if(nRand < 11)		{ if(::RandGet(6) != 1) return false;	idItemType = ITEMTYPE_GHOSTGEM_UPGRADE_EQUIPLEVEL; }
	else if(nRand < 16)		{ if(::RandGet(6) != 1) return false;	idItemType = 1038150; }
	else if(nRand < 21)		{ if(::RandGet(6) != 1) return false;	idItemType = 1038180; }
	else if(nRand < 26)		{ if(::RandGet(6) != 1) return false;	idItemType = 1038210; }
	else if(nRand < 31)		{ if(::RandGet(6) != 1) return false;	idItemType = 1038240; }
	else if(nRand < 36)		{ if(::RandGet(6) != 1) return false;	idItemType = 1038270; }
	else if(nRand < 56)		{ idItemType = (::RandGet(100) > 2) ? 1081020 : 1081000; }
	else if(nRand < 76)
	{
		int nRandType = ::RandGet(100);
		if(nRandType < 3)
			idItemType = 1081200;
		else if(nRandType < 5)
			idItemType = 1081990;
		else
			idItemType = 1081220;
	}
	else
		return false;

	CHECKF(ItemType()->GetInfo(idItemType, &info));
	return true;
}

int	CItem::CalcRepairMoney()
{
	int nRecoverDurability = __max(0, GetInt(ITEMDATA_AMOUNTLIMIT) - GetInt(ITEMDATA_AMOUNT));
	
	if (nRecoverDurability == 0)
		return 0;

	int nRepairCost	= 0;
	if (GetInt(ITEMDATA_AMOUNTLIMIT) > 0)
		nRepairCost	= GetInt(ITEMDATA_PRICE) * nRecoverDurability / GetInt(ITEMDATA_AMOUNTLIMIT) / 2;
	
	return __max(1, nRepairCost);
}

DWORD CItem::GetSellPrice()
{
	if(GetInt(ITEMDATA_AMOUNTLIMIT) == 0)
		return 0;

	int nAmount = this->GetInt(ITEMDATA_AMOUNT);
	if (nAmount > this->GetInt(ITEMDATA_AMOUNTLIMIT))
		nAmount = this->GetInt(ITEMDATA_AMOUNTLIMIT);

	DWORD dwPrice = GetInt(ITEMDATA_PRICE);
	dwPrice	= dwPrice + MulDiv(dwPrice, GetQuality()*5, 100)  + MulDiv(dwPrice, GetInt(ITEMDATA_LUCK)*5, 100);
	dwPrice = MulDiv(dwPrice/3, nAmount, GetInt(ITEMDATA_AMOUNT_ORIGINAL));

	if(IsNeedIdent())
		dwPrice = UNIDENT_SALE_FEE;

	if(IsArrowSort())
		dwPrice = 0;

	return dwPrice;
}

CItem*	CItem::Split(int nNum, IDatabase* pDb)
{
	CHECKF(pDb);
	CHECKF(IsPileEnable());

	int nCurrNum = GetInt(ITEMDATA_AMOUNT);
	CHECKF(nNum > 0 && nNum < nCurrNum);

	DEBUG_TRY
	CItemPtr pItem = Clone(pDb);
	CHECKF(pItem);

	pItem->SetInt(ITEMDATA_AMOUNT, nNum, UPDATE_TRUE);
	this->SetInt(ITEMDATA_AMOUNT, nCurrNum - nNum, UPDATE_TRUE);

	return pItem;
	DEBUG_CATCH("item split")

	return NULL;
}

CItem*	CItem::Clone(IDatabase* pDb)
{
	CHECKF(pDb);
	CItemPtr pItem = CreateNew();
	IF_NOT(pItem)
		return NULL;

	ItemInfoStruct	info;
	GetInfo(&info);
	info.id		= ID_NONE;
	if(IsEudemon())
	{
		ASSERT(this->QueryEudemonData());
	}
	if(pItem->Create(&info))
		return pItem;

	pItem->ReleaseByOwner();
	return NULL;
}

int	CItem::GetItemType(OBJID idType)
{
	if(GetItemSort(idType) == ITEMSORT_WEAPON1 || GetItemSort(idType) == ITEMSORT_WEAPON2)
		return  ((idType%100000)/1000)*1000;
	else
		return  ((idType%100000)/10000)*10000;
}

int CItem::GetItemType100(OBJID idType)		{ return ((idType%100000)/100)*100; }
int CItem::GetItemType1000(OBJID idType)	{ return ((idType%100000)/1000)*1000; }

int	CItem::GetItemSubType()
{
	return (GetInt(ITEMDATA_TYPE)%1000000)/1000;
}

int	CItem::GetLevel(void)
{
	if (this->IsShield() || this->IsArmor() || this->IsHelmet() || this->IsType(ITEMTYPE_kind38))
		return (GetInt(ITEMDATA_TYPE)%100)/10;
	else
		return (GetInt(ITEMDATA_TYPE)%1000)/10;
}

bool CItem::ChangeType	(OBJID idNewType)
{
	CItemTypeData *pType = ItemType()->QueryItemType(idNewType);
	if(!pType)
	{
		LOGERROR("ChangeType: wrong type[%d]!", idNewType);

		return false;
	}
	
	IF_OK(m_pData)
		m_pData->SetType(pType);
	m_pType = pType;
	this->SetInt(ITEMDATA_TYPE, idNewType, false);

	m_pAddition = ItemAddition()->QueryItemAddition(idNewType, GetInt(ITEMDATA_ADDITION));

	return true;
}
bool CItem::ChangeAddition(int nLevel)
{
	CItemAdditionData* pAddition = NULL;
	if (nLevel > 0)
	{
		pAddition = ItemAddition()->QueryItemAddition(this->GetInt(ITEMDATA_TYPE), nLevel);
		if (!pAddition)
		{
			LOGERROR("ChangeAddition: wrong data type[%d] level[%d]!", this->GetInt(ITEMDATA_TYPE), nLevel);
			return false;
		}
	}
	IF_OK(m_pData)
		m_pData->SetAddition(pAddition);
	m_pAddition	= pAddition;
	this->SetInt(ITEMDATA_ADDITION, nLevel, true);
	return true;
}

int	CItem::GetGemMgcExpEffect()
{
	if(GetInt(ITEMDATA_AMOUNT) == 0)
		return 0;

	int nEffect = 0;
	int nGem[2] = { this->GetInt(ITEMDATA_GEM1), this->GetInt(ITEMDATA_GEM2) };

	for (int i=0; i<2; i++)
	{
		if (nGem[i] != GEM_NONE && nGem[i] != GEM_HOLE)
		{
			OBJID idGemType = 700000 + nGem[i];
			switch(idGemType)
			{
			case GEM_MGCEXP_LOW:
				nEffect += 15;
				break;
				
			case GEM_MGCEXP_MID:
				nEffect += 30;
				break;
				
			case GEM_MGCEXP_HGT:
				nEffect += 50;
				break;
			}
		}
	}

	return nEffect;
}

int CItem::GetGemDurEffect(OBJID idGemType)
{
	if(GetInt(ITEMDATA_AMOUNT) == 0)
		return 0;

	int nEffect = 0;

	if (ID_NONE == idGemType)
	{
		int nGem[2] = { this->GetInt(ITEMDATA_GEM1), this->GetInt(ITEMDATA_GEM2) };

		for (int i=0; i<2; i++)
		{
			if (nGem[i] != GEM_NONE && nGem[i] != GEM_HOLE)
			{
				OBJID idGemType = 700000 + nGem[i];
				switch(idGemType)
				{
				case GEM_DUR_LOW:
					nEffect += 50;
					break;
					
				case GEM_DUR_MID:
					nEffect += 100;
					break;
					
				case GEM_DUR_HGT:
					nEffect += 200;
					break;
				}
			}
		}
	}
	else 
	{
		switch(idGemType)
		{
		case GEM_DUR_LOW:
			nEffect += 50;
			break;
			
		case GEM_DUR_MID:
			nEffect += 100;
			break;
			
		case GEM_DUR_HGT:
			nEffect += 200;
			break;
		}
	}

	return nEffect;
}

bool CItem::IsNonsuchType(OBJID idType)
{
	if(idType == 500001 || idType == 1022070 || idType == 1022100)
		return true;
	if(CItem::GetItemSort(idType) == ITEMSORT_EXPEND && (idType%100000) - (idType%1000) == 37000)
		return true;
	if(CItem::IsType(idType, ITEMTYPE_gem) && idType%10 >= 2)
		return true;
	if(CItem::IsType(idType, ITEMTYPE_kind46) || CItem::IsType(idType, ITEMTYPE_gameCard) || CItem::IsType(idType, ITEMTYPE_kind29))
		return true;
	int nQuality = (int)idType % 10;
	if(nQuality >= 8)
		return true;
	if((CItem::IsType(idType, ITEMTYPE_weapon) || CItem::IsType(idType, ITEMTYPE_finery) || CItem::IsType(idType, ITEMTYPE_shield)) && nQuality == 4)
		return true;
	return false;
}

bool CItem::IsNonsuchItem(void)
{
	if(CItem::IsNonsuchType(m_pType->GetID()))
		return true;
	if(IsWeapon() || IsFinery() || IsShield())
	{
		if(GetInt(ITEMDATA_GEM1)%10 != 0 || GetInt(ITEMDATA_GEM2)%10 != 0)
			return true;
	}
	if(GetInt(ITEMDATA_ADDITION) >= 7)
		return true;
	if(GetInt(ITEMDATA_EMONEY) >= 30)
		return true;
	if(!IsType(ITEMTYPE_eudemon))
		return false;
	CEudemonData* pData = QueryEudemonData();
	if(!pData)
		return false;
	if(pData->GetInt(EUDEMONDATA_DAMAGE_TYPE) == 5 || pData->GetInt(EUDEMONDATA_STAR_LEV) >= 1000)
		return true;
	DWORD dwType = m_pType->GetID() % 1000;
	return dwType >= 420 && dwType <= 520;
}

int CItem::GetRecoverDurCost	(void)
{
	int nRealMaxDur = this->GetInt(ITEMDATA_AMOUNTLIMIT)*100/(100+this->GetGemDurEffect());
	if (nRealMaxDur >= this->GetInt(ITEMDATA_AMOUNTLIMIT_ORIGINAL))
		return 0;

	int nRepairDur = this->GetInt(ITEMDATA_AMOUNTLIMIT_ORIGINAL)-nRealMaxDur;
	int nCost = 0;
	CHECKF(this->GetInt(ITEMDATA_AMOUNTLIMIT_ORIGINAL));
	switch(this->GetQuality())
	{
	case 9:
		nCost = ::MulDiv(5000000, nRepairDur, this->GetInt(ITEMDATA_AMOUNTLIMIT_ORIGINAL));
		nCost = __max(nCost, 500000);
		break;

	case 8:
		nCost = ::MulDiv(3500000, nRepairDur, this->GetInt(ITEMDATA_AMOUNTLIMIT_ORIGINAL));
		nCost = __max(nCost, 350000);
		break;

	default:
		nCost = ::MulDiv(1500000, nRepairDur, this->GetInt(ITEMDATA_AMOUNTLIMIT_ORIGINAL));
		nCost = __max(nCost, 150000);
		break;
	}

	return __max(1, nCost);
}
int CItem::GetWeight(OBJID idType, int nAmount )
{
	CItemTypeData* pType = ItemType()->QueryItemType(idType);
	IF_NOT(pType)
		return ERROR_WEIGHT;

	if(!nAmount)
		nAmount	= pType->GetInt(ITEMTYPEDATA_AMOUNT);

	if(IsArrowSort(idType))
		return (pType->GetInt(ITEMTYPEDATA_AMOUNT)-1)*pType->GetInt(ITEMTYPEDATA_WEIGHT)/ARROW_PILE_WEIGHT + 1;

	if(CItem::IsExpend(idType))
		return pType->GetInt(ITEMTYPEDATA_WEIGHT) * nAmount;
	else
		return pType->GetInt(ITEMTYPEDATA_WEIGHT);
}

int	CItem::AwardExp(int nExp, int nLuck )
{
	if (nExp <= 0)
		return nExp;

	if (this->IsSprite())
	{
		int nLevupExp = this->GetInt(ITEMDATA_LEVEXP);
		if (nLevupExp <= 0)
			return 0;

		int nOrgProgress = ::MulDiv(this->GetExp(), 1000, nLevupExp);

		int nNewExp = nExp + this->GetExp();
		if (nNewExp >= nLevupExp)
		{
			int nTypeId = this->GetInt(ITEMDATA_TYPE);
			if (!this->ChangeType(nTypeId + 1))
				return 0;

			this->SetInt(ITEMDATA_EXP, 0);
			this->GrowUp(nLuck);
			this->SaveInfo();
		} else {
			this->SetInt(ITEMDATA_EXP, nNewExp);
			int nCurProgress = ::MulDiv(this->GetExp(), 1000, nLevupExp);
			if (nOrgProgress/200 != nCurProgress/200)
				this->SaveInfo();
		}
		return nNewExp;
	}
	return nExp;
}

void CItem::GrowUp(int nLuck )
{
	int nGrowth = __max(0, this->GetGrowth100() + nLuck);
	if (this->GetSpriteType() == _SPRITE_ADDITION_SOUL)
		nGrowth = __min(nGrowth, MAX_SOUL_SPRITE_GROWTH);
	else
		nGrowth = __min(nGrowth, MAX_SPRITE_GROWTH);

	int nAttrib = this->GetInt(ITEMDATA_ATTRIB);

	this->SetInt(ITEMDATA_ATTRIB, nAttrib + nGrowth);
}

int CItem::AddGrowth(int nGrowth)
{
	int nNewGrowth = __max(0, this->GetGrowth100() + nGrowth);

	if (this->GetSpriteType() == _SPRITE_ADDITION_SOUL)
		nNewGrowth = __min(nNewGrowth, MAX_SOUL_SPRITE_GROWTH);
	else
		nNewGrowth = __min(nNewGrowth, MAX_SPRITE_GROWTH);

	this->SetInt(ITEMDATA_GROWTH, nNewGrowth, true);

	return nNewGrowth;
}

int CItem::AdjustOriginalGrowth()
{
	int nGrowth = 0;
	int nRate = ::RandGet(100);
	if (this->GetSpriteType() == _SPRITE_ADDITION_SOUL)
	{
		if (nRate < 15)
			nGrowth = ::RandGet(20);
		else if (nRate < 35)
			nGrowth = ::RandGet(20) + 20;
		else if (nRate < 75)
			nGrowth = 40;
		else if (nRate < 95)
			nGrowth = ::RandGet(19) + 41;
		else
			nGrowth = ::RandGet(20) + 60;
	}
	else
	{
		if (nRate < 15)
			nGrowth = ::RandGet(50);
		else if (nRate < 35)
			nGrowth = ::RandGet(50) + 50;
		else if (nRate < 75)
			nGrowth = 100;
		else if (nRate < 95)
			nGrowth = ::RandGet(49) + 101;
		else
			nGrowth = ::RandGet(50) + 150;
	}

	this->SetInt(ITEMDATA_GROWTH, nGrowth, true);

	return nGrowth;
}

int CItem::GetAddition(ITEMADDITIONDATA idx)
{
	if (!m_pAddition)
		return 0;

	return m_pAddition->GetInt(idx);
}

bool CItem::WarGhostLevelReset()
{
	if(!IsEquipment() || !HasForgeLev())
		return false;
	if(GetInt(ITEMDATA_WARGHOSTEXP) < WARGHOSTVALUE_LIMIT)
		return false;
	if(GetForgeLev() != GetWarGhostLevel())
		SetForgeLev(GetWarGhostLevel());
	SetInt(ITEMDATA_WARGHOSTEXP, WARGHOSTVALUE_LIMIT, true);
	return true;
}

void CItem::WarGhostLevelUpgrade(CUserPtr pUser)
{
	if(!IsEquipment() || !HasForgeLev())
		return;
	if(GetWarGhostLevel() >= MAX_LEVEL_QUALITYANDADDITION)
		return;

	SetInt(ITEMDATA_WARGHOSTEXP, GetInt(ITEMDATA_WARGHOSTEXP) + 1, true);
	if(GetForgeLev() != GetWarGhostLevel())
		SetForgeLev(GetWarGhostLevel());

	CMsgItemInfo	msg;
	IF_OK(msg.Create(this))
		pUser->SendMsg(&msg);
}

bool CItem::IsGemForUpLevel()				{ return GetInt(ITEMDATA_TYPE) - GetInt(ITEMDATA_TYPE)%10 == ITEMTYPE_GHOSTGEM_UPGRADE_EQUIPLEVEL; }
bool CItem::IsGemForUpQuality()				{ return GetInt(ITEMDATA_TYPE) - GetInt(ITEMDATA_TYPE)%10 == ITEMTYPE_GHOSTGEM_FORQUALITY; }
bool CItem::IsGemForUpSuperAddition()		{ return GetInt(ITEMDATA_TYPE) - GetInt(ITEMDATA_TYPE)%10 == ITEMTYPE_GHOSTGEM_FORGHOSTLEVEL; }
bool CItem::IsGemForEmbedEquip()			{ return IsInGemTable(GetInt(ITEMDATA_TYPE)); }

bool CItem::UpLevel()
{
	if(IsShield() || IsArmor() || IsHelmet() || IsType(ITEMTYPE_kind38))
	{
		if(GetLevel() > MAX_LEVEL_EQUIP1)
			return false;
	}
	else if(GetLevel() > MAX_LEVEL_EQUIP2)
		return false;

	if(!ChangeType(GetInt(ITEMDATA_TYPE) + 10))
		return false;
	SetInt(ITEMDATA_AMOUNT, m_pType->GetInt(ITEMTYPEDATA_AMOUNT), false);
	SetInt(ITEMDATA_AMOUNTLIMIT, m_pType->GetInt(ITEMTYPEDATA_AMOUNT_LIMIT), true);
	return true;
}

bool CItem::UpQuality()
{
	if(!IsEquipment() && !IsWeapon())
		return false;
	if(GetInt(ITEMDATA_TYPE)%10 + 1 > MAX_LEVEL_QUALITYANDADDITION)
		return false;
	if(!ChangeType(GetInt(ITEMDATA_TYPE) + 1))
		return false;
	SaveInfo();
	return true;
}

bool CItem::UpSuperAddition()
{
	if(!IsEquipment() && !IsWeapon())
		return false;
	return ChangeAddition(GetInt(ITEMDATA_ADDITION) + 1);
}

bool CItem::DecSuperAddition()
{
	if(!IsEquipment() && !IsWeapon())
		return false;
	int nAddition = GetInt(ITEMDATA_ADDITION) - 1;
	if(nAddition < 0)
		return false;
	return ChangeAddition(nAddition);
}

int CItem::GetWarGhostLevel()
{
	return (int)pow((double)(DWORD)GetInt(ITEMDATA_WARGHOSTEXP) * 0.5f, (double)(1.0f/3.0f));
}

int CItem::GetSuperAddition()		{ return GetInt(ITEMDATA_ADDITION); }

bool CItem::WarGhostLevelDec(int nDec)
{
	bool bChanged = false;
	if(!IsEquipment() || !HasForgeLev())
		return false;
	int nExp = GetInt(ITEMDATA_WARGHOSTEXP);
	if(nExp <= WARGHOSTVALUE_LIMIT)
		return false;
	nExp -= nDec;
	if(nExp < WARGHOSTVALUE_LIMIT)
		nExp = WARGHOSTVALUE_LIMIT;
	if(GetForgeLev() != GetWarGhostLevel())
	{
		if(SetForgeLev(GetWarGhostLevel()))
			bChanged = true;
	}
	SetInt(ITEMDATA_WARGHOSTEXP, nExp, true);
	return bChanged;
}
bool CItem::IsInGemTable(OBJID idType)
{
	for(int i = 0; i < 31; i++)
	{
		if(s_setEmbedGemType[i] == idType)
			return true;
	}
	return false;
}

int CItem::GetGemTableIndex(OBJID idType)
{
	for(int i = 0; i < 31; i++)
	{
		if(s_setEmbedGemType[i] == idType)
			return i;
	}
	return 0;
}

bool CItem::EmbedGem(OBJID idGemType)
{
	int nIndex = GetGemTableIndex(idGemType);
	if(GetGem1() == GEM_HOLE)
	{
		SetGem1(nIndex);
		return true;
	}
	if(GetGem2() == GEM_HOLE)
	{
		SetGem2(nIndex);
		return true;
	}
	return false;
}

LPCTSTR CItem::GetForgeName()		{ return GetStr(ITEMDATA_FORGENAME); }

void CItem::SetForgeName(LPCTSTR szName)
{
	if(szName)
		SetStr(ITEMDATA_FORGENAME, szName, _MAX_NAMESIZE, true);
}

BYTE CItem::GetGem1()					{ return GetInt(ITEMDATA_GEM1); }
void CItem::SetGem1(BYTE ucGem)			{ SetInt(ITEMDATA_GEM1, ucGem, true); }
BYTE CItem::GetGem2()					{ return GetInt(ITEMDATA_GEM2); }
void CItem::SetGem2(BYTE ucGem)			{ SetInt(ITEMDATA_GEM2, ucGem, true); }

int CItem::GetHoleAmount()
{
	int nAmount = 0;
	if(GetGem1() == GEM_HOLE)
		nAmount = 1;
	if(GetGem2() == GEM_HOLE)
		nAmount++;
	return nAmount;
}

bool CItem::CreateHole()
{
	if(GetGem1() == GEM_NONE)
	{
		SetGem1(GEM_HOLE);
		return true;
	}
	if(GetGem2() == GEM_NONE)
	{
		SetGem2(GEM_HOLE);
		return true;
	}
	return false;
}

int CItem::GetRandAttrLevel()
{
	int nRand = ::RandGet(100);
	if(nRand < 10)
		return ::RandGet(100) >= 50 ? 5 : 1;
	if(nRand < 40)
		return ::RandGet(100) >= 50 ? 4 : 2;
	return 3;
}

int CItem::GetRandAttrStep()
{
	int nRand = ::RandGet(100);
	if(nRand < 10)
		return 1;
	if(nRand < 20)
		return 2;
	if(nRand < 30)
		return 3;
	if(nRand < 40)
		return 4;
	return 0;
}

bool CItem::IsValidForgeLev(int nLev)	{ return nLev > 0 && nLev <= MAX_LEVEL_QUALITYANDADDITION; }
int CItem::GetForgeLev()				{ return GetInt(ITEMDATA_SPECIAL_EFFECT); }
bool CItem::HasForgeLev()				{ return IsValidForgeLev(GetForgeLev()); }

bool CItem::SetForgeLev(int nLev)
{
	if(!IsValidForgeLev(nLev))
		return false;
	SetInt(ITEMDATA_SPECIAL_EFFECT, nLev, true);
	return true;
}

bool CItem::TryForgeLev(int* pResult)
{
	if(::RandGet(100) < 3)
	{
		*pResult = 1;
		return SetForgeLev(1);
	}
	*pResult = -1;
	return false;
}

OBJID CItem::GetGem1Type()
{
	BYTE ucGem = GetGem1();
	if(ucGem == GEM_NONE || ucGem == GEM_HOLE)
		return ID_NONE;
	return (ucGem + 103799) * 10;
}

OBJID CItem::GetGem2Type()
{
	BYTE ucGem = GetGem2();
	if(ucGem == GEM_NONE || ucGem == GEM_HOLE)
		return ID_NONE;
	return (ucGem + 103799) * 10;
}

bool CItem::IsDurGemType(OBJID idType)
{
	return idType == 1038240 || idType == 1038250 || idType == 1038260;
}

int CItem::GetGemAddValue(OBJID idGemType)
{
	switch(idGemType)
	{
	case 1038150:	return 100;
	case 1038160:	return 300;
	case 1038170:	return 500;
	case 1038180:	return 5;
	case 1038190:	return 10;
	case 1038200:	return 20;
	case 1038210:	return -5;
	case 1038220:	return -10;
	case 1038230:	return -15;
	case 1038240:	return 20;
	case 1038250:	return 50;
	case 1038260:	return 100;
	case 1038270:	return 10;
	case 1038280:	return 15;
	case 1038290:	return 25;
	}
	return 0;
}

int CItem::GetGemAttr(int nKind, bool bAlways)
{
	if(!bAlways && GetInt(ITEMDATA_AMOUNT) == 0)
		return 0;

	int nAttr0 = 0, nAttr1 = 0, nAttr2 = 0, nAttr3 = 0, nAttr4 = 0;
	OBJID setGem[2] = { GetGem1Type(), GetGem2Type() };
	for(int i = 0; i < 2; i++)
	{
		switch(setGem[i])
		{
		case 1038150:	nAttr0 += 1;	break;
		case 1038160:	nAttr0 += 3;	break;
		case 1038170:	nAttr0 += 6;	break;
		case 1038180:	nAttr1 += 5;	break;
		case 1038190:	nAttr1 += 10;	break;
		case 1038200:	nAttr1 += 20;	nAttr0 += 1;	break;
		case 1038210:	nAttr2 -= 5;	break;
		case 1038220:	nAttr2 -= 10;	break;
		case 1038230:	nAttr2 -= 15;	nAttr0 += 1;	break;
		case 1038240:	nAttr3 += 20;	break;
		case 1038250:	nAttr3 += 50;	break;
		case 1038260:	nAttr3 += 100;	nAttr0 += 1;	break;
		case 1038270:	nAttr4 += 10;	break;
		case 1038280:	nAttr4 += 15;	break;
		case 1038290:	nAttr4 += 25;	nAttr0 += 1;	break;
		}
	}
	switch(nKind)
	{
	case 0:		return nAttr0;
	case 1:		return nAttr1;
	case 2:		return nAttr2;
	case 3:		return nAttr3;
	case 4:		return nAttr4;
	}
	return 0;
}

int CItem::GetGemAttrEx(int nKind)
{
	if(GetInt(ITEMDATA_AMOUNT) == 0)
		return 0;

	int nAttr1 = 0, nAttr2 = 0, nAttr3 = 0, nAttr4 = 0;
	OBJID setGem[2] = { GetGem1Type(), GetGem2Type() };
	for(int i = 0; i < 2; i++)
	{
		switch(setGem[i])
		{
		case 1038000:	nAttr1 += 3;	break;
		case 1038010:	nAttr1 += 6;	break;
		case 1038020:	nAttr1 += 10;	break;
		case 1038030:	nAttr2 += 3;	break;
		case 1038040:	nAttr2 += 6;	break;
		case 1038050:	nAttr2 += 10;	break;
		case 1038060:	nAttr3 += 3;	break;
		case 1038070:	nAttr3 += 6;	break;
		case 1038080:	nAttr3 += 10;	break;
		case 1038090:	nAttr4 += 3;	break;
		case 1038100:	nAttr4 += 6;	break;
		case 1038110:	nAttr4 += 10;	break;
		}
	}
	if(nKind == 1)
		return nAttr1;
	if(nKind == 2)
		return nAttr2;
	if(nKind == 3)
		return nAttr3;
	return nKind == 4 ? nAttr4 : 0;
}

bool CItem::IsDurLow()
{
	int nLimit = GetInt(ITEMDATA_AMOUNTLIMIT)/10 > 500 ? 500 : GetInt(ITEMDATA_AMOUNTLIMIT)/10;
	return GetInt(ITEMDATA_AMOUNT) > 0 && GetInt(ITEMDATA_AMOUNT) < nLimit;
}

bool CItem::IsNeverDropWhenDead()
{
	return (GetInt(ITEMDATA_MONOPOLY) & NEVER_DROP_WHEN_DEAD_MASK) != 0 || TestStatus(3);
}

void CItem::AddStatus(DWORD dwMask, bool bUpdate)
{
	DWORD dwStatus = GetInt(ITEMDATA_ITEM_MONOPOLY);
	DWORD dwNew = dwStatus | dwMask;
	if(dwNew != dwStatus)
		SetInt(ITEMDATA_ITEM_MONOPOLY, dwNew, bUpdate);
}

void CItem::ClearStatus(DWORD dwMask, bool bUpdate)
{
	DWORD dwStatus = GetInt(ITEMDATA_ITEM_MONOPOLY);
	DWORD dwNew = dwStatus & (~dwMask);
	if(dwNew != dwStatus)
		SetInt(ITEMDATA_ITEM_MONOPOLY, dwNew, bUpdate);
}

int CItem::GetStatus()					{ return GetInt(ITEMDATA_ITEM_MONOPOLY); }
bool CItem::TestStatus(DWORD dwMask)	{ return (GetInt(ITEMDATA_ITEM_MONOPOLY) & dwMask) != 0; }

bool CItem::IsType(OBJID idType, int nKind)
{
	switch(nKind)
	{
	case ITEMTYPE_finery:			return CItem::GetItemSort(idType) == IETMSORT_FINERY;
	case ITEMTYPE_weapon:			return CItem::GetItemSort(idType) == ITEMSORT_WEAPON1 || CItem::GetItemSort(idType) == ITEMSORT_WEAPON2;
	case ITEMTYPE_weapon1:			return CItem::GetItemSort(idType) == ITEMSORT_WEAPON1;
	case ITEMTYPE_weapon2:			return CItem::GetItemSort(idType) == ITEMSORT_WEAPON2;
	case ITEMTYPE_mount:			return CItem::GetItemSort(idType) == ITEMSORT_MOUNT;
	case ITEMTYPE_shield:			return CItem::GetItemSort(idType) == ITEMSORT_SHIELD;
	case ITEMTYPE_other:			return CItem::GetItemSort(idType) == ITEMSORT_OTHER;
	case ITEMTYPE_arrowSort:		return idType == ARROW_TYPE_ID || idType == DART_TYPE_ID;
	case ITEMTYPE_arrow:			return idType == ARROW_TYPE_ID;
	case ITEMTYPE_dart:				return idType == DART_TYPE_ID;
	case ITEMTYPE_bowSort:			return CItem::IsType(idType, ITEMTYPE_bow) || CItem::IsType(idType, ITEMTYPE_crossBow);
	case ITEMTYPE_bow:				return CItem::GetItemSort(idType) == ITEMSORT_WEAPON2 && CItem::GetItemType(idType) == DWEAPON_BOW;
	case ITEMTYPE_crossBow:			return CItem::GetItemSort(idType) == ITEMSORT_WEAPON2 && CItem::GetItemType(idType) == DWEAPON_CROSSBOW;
	case ITEMTYPE_spell:			return CItem::GetItemSort(idType) == ITEMSORT_EXPEND && CItem::GetItemType(idType) == ITEMTYPE_SCROLL;
	case ITEMTYPE_expend:			return CItem::IsType(idType, ITEMTYPE_arrowSort) || (CItem::GetItemSort(idType) == ITEMSORT_EXPEND && CItem::GetItemType(idType) < ITEMTYPE_SPECIAL_USE);
	case ITEMTYPE_helmet:			return CItem::GetItemSort(idType) == IETMSORT_FINERY && CItem::GetItemType(idType) == ITEMTYPE_HELMET;
	case ITEMTYPE_necklace:			return CItem::GetItemSort(idType) == IETMSORT_FINERY && CItem::GetItemType(idType) == ITEMTYPE_NECKLACE;
	case ITEMTYPE_armor:			return CItem::GetItemSort(idType) == IETMSORT_FINERY && CItem::GetItemType(idType) == ITEMTYPE_ARMOR;
	case ITEMTYPE_ring:				return CItem::GetItemSort(idType) == IETMSORT_FINERY && CItem::GetItemType(idType) == ITEMTYPE_RING;
	case ITEMTYPE_bangle:			return CItem::GetItemSort(idType) == IETMSORT_FINERY && CItem::GetItemType(idType) == ITEMTYPE_BANGLE;
	case ITEMTYPE_shoes:			return CItem::GetItemSort(idType) == IETMSORT_FINERY && CItem::GetItemType(idType) == ITEMTYPE_SHOES;
	case ITEMTYPE_equipment:		return !CItem::IsType(idType, ITEMTYPE_arrowSort) && (CItem::GetItemSort(idType) == IETMSORT_FINERY || CItem::GetItemSort(idType) == ITEMSORT_WEAPON1
											|| CItem::GetItemSort(idType) == ITEMSORT_MOUNT || CItem::IsType(idType, ITEMTYPE_shield));
	case ITEMTYPE_actionItem:		return CItem::IsType(idType, ITEMTYPE_spell) || (CItem::GetItemSort(idType) == ITEMSORT_OTHER && CItem::GetItemType(idType) == ITEMTYPE_ACTIONITEM);
	case ITEMTYPE_taskItem:			return CItem::GetItemSort(idType) == ITEMSORT_OTHER && CItem::GetItemType(idType) == ITEMTYPE_TASKITEM;
	case ITEMTYPE_gem:				return CItem::GetItemSort(idType) == ITEMSORT_OTHER && CItem::GetItemType(idType) == ITEMTYPE_GEM;
	case ITEMTYPE_nonsuch:			return ((int)idType) % 10 == 9;
	case ITEMTYPE_medicine:			return CItem::GetItemSort(idType) == ITEMSORT_EXPEND && CItem::GetItemType(idType) == ITEMTYPE_PHYSIC;
	case ITEMTYPE_ghostGem:			return CItem::GetItemSort(idType) == ITEMSORT_EXPEND && CItem::GetItemType(idType) == ITEMTYPE_GHOSTGEM;
	case ITEMTYPE_kind29:			return idType >= 1070000 && idType <= 1070002;
	case ITEMTYPE_kind30:			return CItem::GetItemSort(idType) == ITEMSORT_WEAPON1 && CItem::GetItemType(idType) == 70000;
	case ITEMTYPE_mantle:			return CItem::GetItemSort(idType) == IETMSORT_FINERY && CItem::GetItemType(idType) == ITEMTYPE_MANTLE;
	case ITEMTYPE_kind32:			return CItem::GetItemSort(idType) == ITEMSORT_OTHER && CItem::GetItemType(idType) == 30000;
	case ITEMTYPE_gameCard:			return idType == CARD_FEE_POINT || idType == CARD_FEE_POINT2;
	case ITEMTYPE_countable:		return CItem::IsType(idType, ITEMTYPE_arrowSort)
											|| (CItem::GetItemSort(idType) == ITEMSORT_EXPEND && !CItem::IsType(idType, ITEMTYPE_eudemon) && !CItem::IsType(idType, ITEMTYPE_eudemonEgg))
											|| CItem::IsType(idType, ITEMTYPE_kind45);
	case ITEMTYPE_eudemon:			return CItem::GetItemSort(idType) == ITEMSORT_EXPEND && CItem::GetItemType(idType) == ITEMTYPE_EUDEMON;
	case ITEMTYPE_eudemonEgg:		return CItem::GetItemSort(idType) == ITEMSORT_EXPEND && CItem::GetItemType(idType) == ITEMTYPE_EUDEMON_EGG;
	case ITEMTYPE_kind37:			return CItem::GetItemSort(idType) == IETMSORT_FINERY && CItem::GetItemType(idType) == 70000;
	case ITEMTYPE_kind38:			return CItem::GetItemSort(idType) == ITEMSORT_EXPEND && CItem::GetItemType(idType) == 39000;
	case ITEMTYPE_timeLimit:		return CItem::GetItemSort(idType) == ITEMSORT_EXPEND && CItem::GetItemType(idType) == 62000;
	case ITEMTYPE_kind40:			return idType == 500001 || idType == 830000;
	case ITEMTYPE_kind41:			return idType == 830000;
	case ITEMTYPE_kind42:			return idType == 500002;
	case ITEMTYPE_kind43:			return idType == 810011;
	case ITEMTYPE_notDirectUse:		return CItem::GetItemSort(idType) == ITEMSORT_EXPEND && CItem::GetItemType(idType) == ITEMTYPE_NOT_DIRECTUSE;
	case ITEMTYPE_kind45:			return CItem::GetItemSort(idType) == 8 && CItem::GetItemType(idType) == 10000;
	case ITEMTYPE_kind46:			return CItem::GetItemSort(idType) == 8;
	case ITEMTYPE_kind47:			return CItem::GetItemSort(idType) == IETMSORT_FINERY && CItem::GetItemType(idType) == 90000;
	case ITEMTYPE_kind48:			return CItem::GetItemSort(idType) == 8 && CItem::GetItemType(idType) == 20000;
	case ITEMTYPE_kind49:			return CItem::GetItemSort(idType) == 8 && CItem::GetItemType100(idType) == 20100;
	case ITEMTYPE_kind50:			return CItem::GetItemSort(idType) == 8 && CItem::GetItemType100(idType) == 20200;
	case ITEMTYPE_kind51:			return CItem::GetItemSort(idType) == 8 && CItem::GetItemType(idType) == 30000;
	case ITEMTYPE_kind52:			return CItem::GetItemSort(idType) == 8 && CItem::GetItemType1000(idType) == 31000;
	case ITEMTYPE_kind53:			return CItem::GetItemSort(idType) == 8 && CItem::GetItemType1000(idType) == 32000;
	case ITEMTYPE_gemForUpQuality:	return idType - idType%10 == ITEMTYPE_GHOSTGEM_FORQUALITY;
	case ITEMTYPE_gemForUpSuperAddition:	return idType - idType%10 == ITEMTYPE_GHOSTGEM_FORGHOSTLEVEL;
	case ITEMTYPE_gemForUpLevel:	return idType - idType%10 == ITEMTYPE_GHOSTGEM_UPGRADE_EQUIPLEVEL;
	case ITEMTYPE_kind57:			return CItem::GetItemSort(idType) == 8 && CItem::GetItemType100(idType) == 10100;
	case ITEMTYPE_kind58:			return CItem::GetItemSort(idType) == 8 && CItem::GetItemType100(idType) == 10300;
	case ITEMTYPE_kind59:			return idType >= 820600 && idType < 820700;
	case ITEMTYPE_kind60:			return idType == 729011;
	case ITEMTYPE_kind61:			return idType == 723003;
	case ITEMTYPE_kind62:			return idType == 729032;
	case ITEMTYPE_kind63:			return idType == 810030;
	case ITEMTYPE_kind64:			return idType == 500003;
	case ITEMTYPE_kind65:			return idType == 810600;
	case ITEMTYPE_kind66:			return idType == 810601;
	case ITEMTYPE_kind67:			return idType == 810602;
	case ITEMTYPE_kind68:			return idType == 810603;
	}
	return false;
}

int CItem::GetMaxAtk()		{ if(GetInt(ITEMDATA_AMOUNT) == 0) return 0; return GetAddition(ITEMADDITIONDATA_ATTACK_MAX) + GetInt(ITEMDATA_ATTACK_MAX_); }
int CItem::GetMinAtk()		{ if(GetInt(ITEMDATA_AMOUNT) == 0) return 0; return GetAddition(ITEMADDITIONDATA_ATTACK_MIN) + GetInt(ITEMDATA_ATTACK_MIN_); }
int CItem::GetMgcMaxAtk()	{ if(GetInt(ITEMDATA_AMOUNT) == 0) return 0; return GetAddition(ITEMADDITIONDATA_MGCATK_MAX) + GetInt(ITEMDATA_MAGICATK_MAX_); }
int CItem::GetMgcMinAtk()	{ if(GetInt(ITEMDATA_AMOUNT) == 0) return 0; return GetAddition(ITEMADDITIONDATA_MGCATK_MIN) + GetInt(ITEMDATA_MAGICATK_MIN_); }
int CItem::GetDef()			{ if(GetInt(ITEMDATA_AMOUNT) == 0) return 0; return GetAddition(ITEMADDITIONDATA_DEFENSE) + GetInt(ITEMDATA_DEFENSE_); }
int CItem::GetMgcDef()		{ if(GetInt(ITEMDATA_AMOUNT) == 0) return 0; return GetAddition(ITEMADDITIONDATA_MAGICDEF) + GetInt(ITEMDATA_MAGICDEF_); }
int CItem::GetDexteriy()	{ if(GetInt(ITEMDATA_AMOUNT) == 0) return 0; return GetAddition(ITEMADDITIONDATA_DEXTERITY); }
int CItem::GetDodge()		{ if(GetInt(ITEMDATA_AMOUNT) == 0) return 0; return GetAddition(ITEMADDITIONDATA_DODGE) + GetInt(ITEMDATA_DODGE); }
int CItem::GetLife()		{ if(GetInt(ITEMDATA_AMOUNT) == 0) return 0; return GetAddition(ITEMADDITIONDATA_LIFE) + GetInt(ITEMDATA_LIFE); }
int CItem::GetMana()		{ if(GetInt(ITEMDATA_AMOUNT) == 0) return 0; return GetInt(ITEMDATA_MANA); }
int CItem::GetHitRate()		{ if(GetInt(ITEMDATA_AMOUNT) == 0) return 0; return GetInt(ITEMDATA_HITRATE); }
int CItem::GetLuck()		{ if(GetInt(ITEMDATA_AMOUNT) == 0) return 0; return GetInt(ITEMDATA_LUCK); }
int CItem::GetAtkSpeed()	{ if(GetInt(ITEMDATA_AMOUNT) == 0) return 0; return GetInt(ITEMDATA_ATKSPEED); }
int CItem::GetAtkRange()	{ if(GetInt(ITEMDATA_AMOUNT) == 0) return 0; return GetInt(ITEMDATA_ATKRANGE); }
CItem* CItem::CreateItemObj(ItemInfoStruct* pInfo)
{
	try{
	CItem* pItem = CItem::CreateNew();
	CHECKF(pItem);

	if(pItem->Create(pInfo))
		return pItem;

	SAFE_RELEASE(pItem);
	LOGERROR("CreateItemObj failed:%d.", pInfo->idType);
	}catch(_EXCEPTION_POINTERS e){ ::LogSaveException(&e, "CATCH: *** %s %d { CreateItemObj } crash! ***", __FILE__, __LINE__); }
	catch(...){ char szCatchStack[1024]; ::LogSave("CATCH(...): *** %s %d { CreateItemObj } crash! %s***", __FILE__, __LINE__, ::DumpCallStack(6, szCatchStack, NULL)); }
	return NULL;
}

bool CItem::Create(const ItemInfoStruct* pInfo)
{
	CHECKF(!m_pData);
	if(CItem::IsType(pInfo->idType, ITEMTYPE_eudemon) || CItem::IsType(pInfo->idType, ITEMTYPE_eudemonEgg))
	{
		m_pData = CVirEudItemData::CreateNew();
		CHECKF(m_pData);
	}
	else
	{
		m_pData = CItemData::CreateNew();
		CHECKF(m_pData);
	}
	if(!m_pData->Create(pInfo))
		return false;

	m_pType		= m_pData->QueryType();
	m_pAddition	= m_pData->QueryAddition();
	InitAmount(true);
	return true;
}

bool CItem::CreateByEudemonRes(IRecordset* pRes)
{
	m_pData = CVirEudItemData::CreateNew();
	CHECKF(m_pData);
	if(!m_pData->CreateByEudemonRes(pRes))
		return false;

	m_pType		= m_pData->QueryType();
	m_pAddition	= m_pData->QueryAddition();
	CheckPlunder();
	return true;
}

bool CItem::CreateByRes(IRecordset* pRes)
{
	CHECKF(!m_pData);
	CHECKF(pRes);

	OBJID idType = pRes->GetInt(ITEMDATA_TYPE);
	if(CItem::IsType(idType, ITEMTYPE_eudemon) || CItem::IsType(idType, ITEMTYPE_eudemonEgg))
	{
		ASSERT(!"CItem::Create(pRes) eudemon||eudemon_egg");
		return false;
	}

	m_pData = CItemData::CreateNew();
	CHECKF(m_pData);
	if(!m_pData->CreateByRes(pRes))
		return false;

	m_pType		= m_pData->QueryType();
	m_pAddition	= m_pData->QueryAddition();
	InitAmount(true);
	CheckPlunder();
	return true;
}

bool CItem::CreateByType(OBJID idType, OBJID idUser, int nPosition)
{
	CHECKF(!m_pData);

	if(CItem::IsType(idType, ITEMTYPE_eudemon) || CItem::IsType(idType, ITEMTYPE_eudemonEgg))
	{
		m_pData = CVirEudItemData::CreateNew();
		CHECKF(m_pData);
	}
	else
	{
		m_pData = CItemData::CreateNew();
		CHECKF(m_pData);
	}
	if(!m_pData->CreateByType(idType, idUser, nPosition))
		return false;

	m_pType		= m_pData->QueryType();
	m_pAddition	= m_pData->QueryAddition();
	InitAmount(true);
	return true;
}

int CItem::GetInt(ITEMDATA idx)
{
	CHECKF(m_pData);

	if(idx < ITEMTYPEDATA_OFFSET)
		return m_pData->GetInt(idx);
	return m_pType->GetInt((ITEMTYPEDATA)(idx-ITEMTYPEDATA_OFFSET));
}

LPCTSTR CItem::GetStr(ITEMDATA idx)
{
	CHECKF(m_pData);

	if(IsEudemon() && idx == ITEMDATA_NAME)
	{
		CEudemonData* pData = QueryEudemonData();
		CHECKF(pData);
		return pData->GetStr(EUDEMONDATA_NAME);
	}
	if(idx < ITEMTYPEDATA_OFFSET)
		return m_pData->GetStr(idx);
	return m_pType->GetStr((ITEMTYPEDATA)(idx-ITEMTYPEDATA_OFFSET));
}

int CItem::GetGemEffectType(OBJID idGemType)
{
	switch(idGemType)
	{
	case 1038170:	return 12;
	case 1038200:	return 13;
	case 1038230:	return 14;
	case 1038290:	return 15;
	}
	return 0;
}

void CItem::CheckPlunder()
{
	if(IsPlunder())
	{
		if(::MonthDayDiff(::DateStamp(0)%10000, GetInt(ITEMDATA_PLUNDER)) > 3)
			SetInt(ITEMDATA_PLUNDER, 0, false);
	}
}

void CItem::SetPlunder(bool bCheck, bool bUpdate)
{
	int nToday = ::DateStamp(0)%10000;
	if(!bCheck || GetItemValue() >= 500)
		SetInt(ITEMDATA_PLUNDER, nToday, bUpdate);
}

bool CItem::IsPlunder()			{ return GetInt(ITEMDATA_PLUNDER) != 0; }

int CItem::GetItemValue()
{
	int nValue = 0;
	if(IsEudemon())
	{
		CEudemonData* pData = QueryEudemonData();
		if(pData)
		{
			if(pData->GetInt(EUDEMONDATA_DAMAGE_TYPE) == 5)
				nValue = CConfigSet::GetValueType6();
			nValue += CConfigSet::GetValueTypeEx(GetInt(ITEMDATA_TYPE), pData->GetInt(EUDEMONDATA_STAR_LEV)/100);
		}
		return nValue;
	}

	if(IsNeedIdent())
		return 0;

	int nGem1 = GetGem1();
	int nGem2 = GetGem2();
	if(nGem1)
		nValue = CConfigSet::GetValueType2(nGem1);
	if(nGem2)
		nValue += CConfigSet::GetValueType3(nGem2);
	nValue += CConfigSet::GetValueType4(GetInt(ITEMDATA_ADDITION));
	nValue += CConfigSet::GetValueType5(GetInt(ITEMDATA_TYPE));
	return nValue;
}

int CItem::GetValueForOwner(CUser* pOwner)
{
	CHECKF(pOwner);
	CHECKF(pOwner->GetID() == this->GetInt(ITEMDATA_PLAYERID));

	int nValue = GetItemValue();
	if(IsEudemon())
	{
		CEudemon* pEudemon = pOwner->QueryEudemonByItemID(GetID());
		if(pEudemon && pEudemon->GetBestChartRank() >= 1 && pEudemon->GetBestChartRank() <= 10)
			nValue += CConfigSet::GetValueType7(pEudemon->GetItemType(), pEudemon->GetBestChartRank());
	}
	return nValue;
}

void CItem::SendInfo(CUser* pUser)
{
	CHECK(pUser);

	CMsgItemInfo	msg;
	if(msg.Create(this, ITEMINFO_UPDATE, 0, 0))
		pUser->SendMsg(&msg);
}

void CItem::GetGemCounts(int* pCount1, int* pCount2, int* pCount3, int* pCount4)
{
	if(GetInt(ITEMDATA_AMOUNT) == 0)
		return;

	OBJID setGem[2] = { GetGem1Type(), GetGem2Type() };
	for(int i = 0; i < 2; i++)
	{
		switch(setGem[i])
		{
		case 1038150:
			(*pCount1)++;	(*pCount2)++;
			break;
		case 1038160:
			(*pCount1)++;	(*pCount2) += 3;
			break;
		case 1038170:
			(*pCount1)++;	(*pCount2) += 5;
		case 1038200:
		case 1038230:
		case 1038260:
		case 1038290:
			(*pCount3)++;	(*pCount4)++;
			break;
		}
	}
}

#include "EudemonSyn.h"
#include "EudemonOfficial.h"
bool CItem::IncRebuildTimesByEMoney(CUser* pUser)
{
	CHECKF(pUser);
	CHECKF(this->IsEudemon());

	CEudemonData* pEudData = QueryEudemonData();
	CHECKF(pEudData);

	int nDay = ::TimeGet(TIME_DAY, 0) % 100;
	if(pEudData->GetInt(EUDEMONDATA_REBORN_DAY) == nDay)
	{
		CMsgAction msgFail;
		IF_OK(msgFail.Create(pUser->GetID(), 0, 0, 0, actionIncRebuildTimesByEMoney, pEudData->GetID()))
			pUser->SendMsg(&msgFail);
		return false;
	}

	EUDGROW_INFO	info;
	info.idEudemon	= pEudData->GetID();
	info.dwType		= pEudData->GetInt(EUDEMONDATA_ITEM_TYPE);
	info.nOldValue	= pEudData->GetInt(EUDEMONDATA_STAR_LEV);

	CUser::PAY_INFO	payInfo;
	memset(&payInfo, 0, sizeof(payInfo));
	if(!pUser->CanPay(&payInfo, 380))
		return false;

	int nRebornLimit = pEudData->GetRebornLimit();
	int nRebornTimes = pEudData->GetInt(EUDEMONDATA_REBORN_TIMES) + 10;
	if(nRebornTimes > nRebornLimit)
	{
		CMsgAction msgFail;
		IF_OK(msgFail.Create(pUser->GetID(), 0, 0, 2, actionIncRebuildTimesByEMoney, pEudData->GetID()))
			pUser->SendMsg(&msgFail);
		return false;
	}

	payInfo.idUser	= pUser->GetID();
	payInfo.idData	= pEudData->GetID();
	payInfo.nCost	= 380;
	payInfo.nPart15	= 28;
	payInfo.nPart16	= 22;
	IF_OK(pUser->Pay(&payInfo))
	{
		pEudData->GetInt(EUDEMONDATA_STAR_LEV);
		pEudData->SetInt(EUDEMONDATA_REBORN_DAY, nDay);
		pEudData->SetInt(EUDEMONDATA_REBORN_TIMES, nRebornTimes);
		CEudemonSyn syn(this);
		int nStarLev = syn.CalcScore(NULL);
		pEudData->SetInt(EUDEMONDATA_STAR_LEV, nStarLev);
		pEudData->Update();

		CMsgEudemonAttrib msg;
		if(msg.Create(pEudData->GetID(), 20, nRebornTimes, EUDATTRI_QUERY_SELF))
		{
			msg.Append(24, nStarLev);
			pUser->SendMsg(&msg);
		}
		CMsgAction msgSucc;
		IF_OK(msgSucc.Create(pUser->GetID(), 0, 0, 1, actionIncRebuildTimesByEMoney, pEudData->GetID()))
			pUser->SendMsg(&msgSucc);
		pUser->QueryEudemonOfficial()->SetEudStarAndReborn(pEudData->GetID(), nStarLev, nRebornTimes);
		info.nNewValue	= nStarLev;
		::EudemonGrowNotice(pUser, &info);
	}
	return true;
}
void CItem::InitAmount(bool bUpdate)
{
	CHECK(m_pData);

	if(GetInt(ITEMDATA_AMOUNTLIMIT) != 0)
		return;
	if(!(IsHelmet() || IsNecklace() || IsArmor() || IsWeapon() || IsWeapon1() || IsWeapon2() || IsType(ITEMTYPE_arrow) || IsType(ITEMTYPE_dart)
			|| IsRing() || IsBangle() || IsShoes() || IsShield() || IsFinery()))
		return;

	CItemTypeData* pType = ItemType()->QueryItemType(GetInt(ITEMDATA_TYPE));
	CHECK(pType);
	int nLimit = pType->GetInt(ITEMTYPEDATA_AMOUNT_LIMIT);
	int nAttr = GetGemAttr(3, true);
	if(nAttr > 0)
	{
		int nTypeLimit = pType->GetInt(ITEMTYPEDATA_AMOUNT_LIMIT);
		nLimit = __max(0, nTypeLimit + __max(0, ::MulDiv(nTypeLimit, nAttr, 100)));
	}
	SetInt(ITEMDATA_AMOUNTLIMIT, nLimit, false);
	SetInt(ITEMDATA_AMOUNT, nLimit, bUpdate);
}

bool CItem::IsLocked()		{ return GetInt(ITEMDATA_LOCKED) != 0; }

bool CItem::IsLockedStatus(int nStatus)
{
	switch(nStatus)
	{
	case ELOCKSTATUS_NONE:		return GetInt(ITEMDATA_LOCKED) == 0;
	case ELOCKSTATUS_LOCKED:	return GetInt(ITEMDATA_LOCKED) == 1;
	case ELOCKSTATUS_UNLOCKING:	return GetInt(ITEMDATA_LOCKED)%100 == 2;
	}
	return false;
}

bool CItem::SetLockStatus(int nStatus)
{
	switch(nStatus)
	{
	case ELOCKSTATUS_NONE:
		SetInt(ITEMDATA_LOCKED, 0, true);
		return true;
	case ELOCKSTATUS_LOCKED:
		CHECKF(!this->IsLockedStatus(ELOCKSTATUS_LOCKED));
		SetInt(ITEMDATA_LOCKED, ELOCKSTATUS_LOCKED, true);
		return true;
	case ELOCKSTATUS_UNLOCKING:
		CHECKF(this->IsLockedStatus(ELOCKSTATUS_LOCKED));
		SetInt(ITEMDATA_LOCKED, ::TimeGet(TIME_MINUTE, 5*24*60*60)/10000*10000 + ELOCKSTATUS_UNLOCKING, true);
		return true;
	}
	return false;
}

bool CItem::IsUnlockTimeOut()
{
	if(!IsLockedStatus(ELOCKSTATUS_UNLOCKING))
		return false;
	return (DWORD)(GetInt(ITEMDATA_LOCKED)/10000) <= ::TimeGet(TIME_MINUTE, 0)/10000;
}
