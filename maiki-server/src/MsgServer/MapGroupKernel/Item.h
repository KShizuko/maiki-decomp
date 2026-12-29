#if !defined(AFX_ITEM_H__CA7CE885_1DCF_4B96_B308_FB7F40CCF4BA__INCLUDED_)
#define AFX_ITEM_H__CA7CE885_1DCF_4B96_B308_FB7F40CCF4BA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "ItemData.h"
#include "MyHeap.h"
#include "T_SingleObjSet2.h"
#include "T_SingleMap2.h"
#include "UserTable.h"
#include "AutoLink.h"

const int	ITEMREPAIR_PERCENT		= 200;
const int	ITEMIDENT_PERCENT		= 10;
const int	ERROR_WEIGHT			= 123456789;
const int	QUALITY_ZERO		= 0;
const int	QUALITY_ONE			= 1;
const int	QUALITY_TWO			= 2;
const int	QUALITY_THREE		= 3;
const int	QUALITY_FOUR		= 4;
const int	EUDEMON_EVOLVE_LEVEL1	= 20;
const int	EUDEMON_EVOLVE_LEVEL2	= 40;
const int	EUDEMON_EVOLVE_MAXTYPE	= 2;

const int	EUDEMON_GROUP_SAINT		= 1;
const int	EUDEMON_GROUP_EVIL		= 2;

const int	MIN_DIVINE_ID	= 1;
const int	MAX_DIVINE_ID	= 8;

const int	EUDEMON_HATCH_SECS		= 24*60*60;

const OBJID TYPE_CHEST_SPACE3	= 1070000;
const OBJID TYPE_CHEST_SPACE6	= 1070001;
const OBJID TYPE_CHEST_SPACE9	= 1070002;

const OBJID TYPE_DRAGONBALL		= 1088000;
const OBJID TYPE_SHOOTINGSTAR	= 1088001;
const OBJID TYPE_DIVOICEITEM	= 1088002;

const OBJID GEM_WPNEXP_LOW	= 700051;
const OBJID GEM_WPNEXP_MID	= 700052;
const OBJID GEM_WPNEXP_HGT	= 700053;

const OBJID GEM_MGCEXP_LOW	= 700061;
const OBJID GEM_MGCEXP_MID	= 700062;
const OBJID GEM_MGCEXP_HGT	= 700063;

const OBJID GEM_EXP_LOW	= 700031;
const OBJID GEM_EXP_MID	= 700032;
const OBJID GEM_EXP_HGT	= 700033;

const OBJID GEM_DUR_LOW	= 700041;
const OBJID GEM_DUR_MID	= 700042;
const OBJID GEM_DUR_HGT	= 700043;

const OBJID GEM_DMG_LOW	= 700011;
const OBJID GEM_DMG_MID	= 700012;
const OBJID GEM_DMG_HGT	= 700013;

const OBJID GEM_HIT_LOW	= 700021;
const OBJID GEM_HIT_MID	= 700022;
const OBJID GEM_HIT_HGT	= 700023;

const OBJID GEM_MATK_LOW	= 700001;
const OBJID GEM_MATK_MID	= 700002;
const OBJID GEM_MATK_HGT	= 700003;

const OBJID GEM_EUDEMON_REBORN	= 1033020;
const OBJID GEM_EUDEMON_ENHANCE	= 1033030;

const OBJID	NORMAL_ARROW_TYPE	= 1050000;
const OBJID	ARROW_SUBTYPE		= 50;

const OBJID	CARD_FEE_POINT		= 780000;
const OBJID	CARD_FEE_POINT2		= 780001;

const OBJID ARROW_TYPE_ID		= 170001;
const OBJID DART_TYPE_ID		= 171001;

const int   AUCTION_CHIP                   = 720000;

const OBJID ARROW_PILE_WEIGHT	= 100;
const int MAX_LEVEL_EQUIP1 = 10;
const int MAX_LEVEL_EQUIP2 = 23;
const int MAX_LEVEL_QUALITYANDADDITION = 9;
const OBJID GHOST_GEM_AVOID_DEATH	= 1033040;
const OBJID GHOST_GEM_AMULET		= 1036000;
const OBJID GHOST_GEM_SCAPEGOAT		= 1036030;
const OBJID GHOST_GEM_REBORN		= 1036020;
const OBJID GHOST_GEM_AVOID_STEAL	= 1034020;

enum ITEM_IDENT
{
	_ITEM_STATUS_NONE			= 0,
	_ITEM_STATUS_NOT_IDENT		= 1,
	_ITEM_STATUS_CANNOT_REPAIR	= 2,
	_ITEM_STATUS_NEVER_DAMAGE	= 4,
};

enum TARGET_MASK
{
	TARGET_NONE			= 0x0000,

	TARGET_USER			= 0x0001,
	TARGET_MONSTER		= 0x0002,
	TARGET_EUDEMON		= 0x0004,

	TARGET_SELF			= 0x0010,
	TARGET_OTHERS		= 0x0020,
	TARGET_BODY			= 0x0040,

	TARGET_CHK_PKMODE	= 0x0100,
	TARGET_FORBIDDEN	= 0x0200,
};

enum ITEMTYPE_KIND
{
	ITEMTYPE_finery = 0, 	ITEMTYPE_weapon, 	ITEMTYPE_weapon1,
	ITEMTYPE_weapon2, 	ITEMTYPE_mount, 	ITEMTYPE_shield,
	ITEMTYPE_other, 	ITEMTYPE_arrowSort, 	ITEMTYPE_arrow,
	ITEMTYPE_dart, 	ITEMTYPE_bowSort, 	ITEMTYPE_bow,
	ITEMTYPE_crossBow, 	ITEMTYPE_spell, 	ITEMTYPE_expend,
	ITEMTYPE_helmet, 	ITEMTYPE_necklace, 	ITEMTYPE_armor,
	ITEMTYPE_ring, 	ITEMTYPE_bangle, 	ITEMTYPE_shoes,
	ITEMTYPE_equipment, 	ITEMTYPE_kind22, 	ITEMTYPE_actionItem,
	ITEMTYPE_taskItem, 	ITEMTYPE_gem, 	ITEMTYPE_nonsuch,
	ITEMTYPE_medicine, 	ITEMTYPE_ghostGem, 	ITEMTYPE_kind29,
	ITEMTYPE_kind30, 	ITEMTYPE_mantle, 	ITEMTYPE_kind32,
	ITEMTYPE_gameCard, 	ITEMTYPE_countable, 	ITEMTYPE_eudemon,
	ITEMTYPE_eudemonEgg, 	ITEMTYPE_kind37, 	ITEMTYPE_kind38,
	ITEMTYPE_timeLimit, 	ITEMTYPE_kind40, 	ITEMTYPE_kind41,
	ITEMTYPE_kind42, 	ITEMTYPE_kind43, 	ITEMTYPE_notDirectUse,
	ITEMTYPE_kind45, 	ITEMTYPE_kind46, 	ITEMTYPE_kind47,
	ITEMTYPE_kind48, 	ITEMTYPE_kind49, 	ITEMTYPE_kind50,
	ITEMTYPE_kind51, 	ITEMTYPE_kind52, 	ITEMTYPE_kind53,
	ITEMTYPE_gemForUpQuality, 	ITEMTYPE_gemForUpSuperAddition, 	ITEMTYPE_gemForUpLevel,
	ITEMTYPE_kind57, 	ITEMTYPE_kind58, 	ITEMTYPE_kind59,
	ITEMTYPE_kind60, 	ITEMTYPE_kind61, 	ITEMTYPE_kind62,
	ITEMTYPE_kind63, 	ITEMTYPE_kind64, 	ITEMTYPE_kind65,
	ITEMTYPE_kind66, 	ITEMTYPE_kind67, 	ITEMTYPE_kind68,
};

enum
{
	ELOCKSTATUS_NONE		= 0,
	ELOCKSTATUS_LOCKED		= 1,
	ELOCKSTATUS_UNLOCKING	= 2,
};

class CItem : public CGameObj
{
protected:
	CItem();
	virtual ~CItem();
public:
	static CItem* CreateNew()		{ return (new CItem); }
	UINT	ReleaseByOwner()		{ delete this; return 0; }
	virtual void	Release()		{ delete this; }
	CAutoLink<CItem>&	QueryLink	(const CAutoLink<CItem>&)	{ return m_link; }

	static bool	CreateItemInfo(ItemInfoStruct& info, DWORD dwValue, int nLevel);
	static CItem*	CreateItemObj(ItemInfoStruct* pInfo);

public:
	virtual bool	Create				(const ItemInfoStruct* pInfo);
	virtual bool	CreateByRes			(IRecordset* pRes);
	virtual bool	CreateByEudemonRes	(IRecordset* pRes);
	virtual bool	CreateByType		(OBJID idType, OBJID idUser, int nPosition);

public:
	virtual bool	DeleteRecord	()						{ CHECKF(m_pData); return m_pData->DeleteRecord(); }
	virtual bool	DeleteToCache	()						{ CHECKF(m_pData); return m_pData->DeleteToCache(); }

	virtual bool	GetInfo			(ItemInfoStruct* pInfo)	{ CHECKF(m_pData); return m_pData->GetInfo(pInfo); }
	virtual bool	SaveInfo		()						{ CHECKF(m_pData); return m_pData->SaveInfo(); }

	virtual OBJID	GetID			()						{ CHECKF(m_pData); return m_pData->GetID(); }
	virtual int		GetInt			(ITEMDATA idx);
	virtual LPCTSTR	GetStr			(ITEMDATA idx);
	virtual void	SetInt			(ITEMDATA idx, int nData, bool bUpdate = false)	{ CHECK(m_pData); m_pData->SetInt(idx, nData, bUpdate); }
	virtual void	SetStr			(ITEMDATA idx, LPCTSTR szData, int nSize, bool bUpdate = false)	{ CHECK(m_pData); m_pData->SetStr(idx, szData, nSize, bUpdate); }

	virtual CEudemonData*	QueryEudemonData()				{ CHECKF(m_pData); return m_pData->QueryEudemonData(); }

public:
	bool	IsType(int nKind)	{ return CItem::IsType(GetInt(ITEMDATA_TYPE), nKind); }
	bool	IsNormal()		{ return GetItemSort() == ITEMSORT_EXPEND; }
	bool	IsWeapon1()		{ return IsType(ITEMTYPE_weapon1); }
	bool	IsWeapon2()		{ return IsType(ITEMTYPE_weapon2); }
	bool	IsWeapon()		{ return IsType(ITEMTYPE_weapon); }
	bool	IsMount()		{ return CItem::IsMount(GetInt(ITEMDATA_TYPE)); }
	bool	IsShield()		{ return CItem::IsShield(GetInt(ITEMDATA_TYPE)); }
	bool	IsOther()		{ return IsType(ITEMTYPE_other); }
	bool	IsFinery()		{ return IsType(ITEMTYPE_finery); }
	bool	IsArrowSort()	{ return CItem::IsArrowSort(GetInt(ITEMDATA_TYPE)); }
	bool	IsArrow()		{ return CItem::IsArrow(GetInt(ITEMDATA_TYPE)); }
	bool	IsDart()		{ return CItem::IsDart(GetInt(ITEMDATA_TYPE)); }
	bool	IsSpell()		{ return CItem::IsSpell(GetInt(ITEMDATA_TYPE)); }
	bool	IsExpend()		{ return CItem::IsExpend(GetInt(ITEMDATA_TYPE)); }
	bool	IsHelmet()		{ return IsType(ITEMTYPE_helmet); }
	bool	IsNecklace()	{ return IsType(ITEMTYPE_necklace); }
	bool	IsArmor()		{ return IsType(ITEMTYPE_armor); }
	bool	IsRing()		{ return IsType(ITEMTYPE_ring); }
	bool	IsBangle()		{ return IsType(ITEMTYPE_bangle); }
	bool	IsShoes()		{ return IsType(ITEMTYPE_shoes); }
	bool	IsEquipment()	{ return CItem::IsEquipment(GetInt(ITEMDATA_TYPE)); }
	bool	IsTransSpell()	{ return false; }
	bool	IsBowSort()		{ return CItem::IsBowSort(GetInt(ITEMDATA_TYPE)); }
	bool	IsBow()			{ return CItem::IsBow(GetInt(ITEMDATA_TYPE)); }
	bool	IsCrossBow()	{ return CItem::IsCrossBow(GetInt(ITEMDATA_TYPE)); }
	bool	IsActionItem()	{ return GetInt(ITEMDATA_ACTION) != 0 || IsType(ITEMTYPE_actionItem); }
	bool	IsTaskItem()	{ return IsType(ITEMTYPE_taskItem); }
	bool	IsGem()			{ return IsType(ITEMTYPE_gem); }
	bool	IsNonsuch()		{ return IsType(ITEMTYPE_nonsuch); }
	bool	IsGameCard()	{ return CItem::IsGameCard(GetInt(ITEMDATA_TYPE)); }
	bool	IsMedicine()	{ return CItem::IsMedicine(GetInt(ITEMDATA_TYPE)); }

	bool	IsGhostGem()	{ return CItem::IsGhostGem(GetInt(ITEMDATA_TYPE)); }
	bool	IsChestItem()	{ return (GetInt(ITEMDATA_TYPE) >= TYPE_CHEST_SPACE3) && (GetInt(ITEMDATA_TYPE) <= TYPE_CHEST_SPACE9); }
	bool	IsPick()		{ return 470 == (GetInt(ITEMDATA_TYPE)/1000)%1000; }
	bool	IsMantle()		{ return IsType(ITEMTYPE_mantle); }

public:
	static bool	IsType(OBJID idType, int nKind);
	static bool	IsBowSort(int nType)	{ return CItem::IsType(nType, ITEMTYPE_bowSort); }
	static bool	IsBow(int nType)		{ return CItem::IsType(nType, ITEMTYPE_bow); }
	static bool	IsCrossBow(int nType)	{ return CItem::IsType(nType, ITEMTYPE_crossBow); }
	static bool	IsShield(int nType)		{ return CItem::IsType(nType, ITEMTYPE_shield); }
	static bool IsGameCard(int nType)	{ return CItem::IsType(nType, ITEMTYPE_gameCard); }
	static bool IsExpend(int nType)		{ return CItem::IsType(nType, ITEMTYPE_expend); }
	static bool IsCountable(int nType)	{ return CItem::IsType(nType, ITEMTYPE_countable); }
	static bool	IsMount(int nType)		{ return CItem::IsType(nType, ITEMTYPE_mount); }
	static bool	IsEquipment(int nType)	{ return CItem::IsType(nType, ITEMTYPE_equipment); }
	static bool IsArrowSort(int nType)	{ return CItem::IsType(nType, ITEMTYPE_arrowSort); }
	static bool IsArrow(int nType)		{ return CItem::IsType(nType, ITEMTYPE_arrow); }
	static bool IsDart(int nType)		{ return CItem::IsType(nType, ITEMTYPE_dart); }
	static int  GetQuality(int nType)	{ return nType%10; }
	static bool IsMedicine(int nType)	{ return CItem::IsType(nType, ITEMTYPE_medicine); }

	static bool	IsSpell(int nType)		{ return CItem::IsType(nType, ITEMTYPE_spell); }
	static bool	IsWPGBadge(int nType)	{ return nType/100 == 10600 && (nType/10)%10 >= 1 && (nType/10)%10 <= 5 && (nType%10) >= 1 && (nType%10) <= 5; }
	static bool	IsGhostGem(int nType)	{ return CItem::IsType(nType, ITEMTYPE_ghostGem); }

	static bool	IsNeedIdent(int nIdent)	{ return (nIdent & _ITEM_STATUS_NOT_IDENT) != 0; }
	static int	HideTypeUnident(OBJID idType)	{ if(CItem::IsEquipment(idType)) return ((idType/10)*10)%10000000; if(CItem::IsSpell(idType)) return ((idType/100)*100)%10000000; return idType; }
	static int	HideTypeQuality(OBJID idType)	{ if(CItem::IsEquipment(idType)) return ((idType/10)*10)%10000000; return idType; }

public:

	bool ChangeAddition(int nLevel);

	bool	IsHoldEnable()		{ return IsWeapon1() || IsWeapon2() || IsShield() || IsArrowSort(); }
	bool	IsEquipEnable()		{ return IsEquipment() || IsArrowSort() || IsSprite(); }
	bool	IsEatEnable()		{ return IsMedicine(); }
	bool	IsPileEnable()		{ return CItem::IsCountable(GetInt(ITEMDATA_TYPE)) && GetInt(ITEMDATA_AMOUNTLIMIT) > 1; }
	bool	IsRepairEnable()	{ return !IsExpend() && !IsNeedIdent() && GetInt(ITEMDATA_AMOUNTLIMIT) >= 100 && !IsCannotRepair(); }
	bool	IsExchangeEnable()	{ return (GetInt(ITEMDATA_MONOPOLY) & MONOPOLY_MASK) == 0; }
	bool	IsStorageEnable()	{ return (GetInt(ITEMDATA_MONOPOLY) & STORAGE_MASK) == 0 && !IsChestItem(); }
	bool	IsSellEnable()		{ return ((GetInt(ITEMDATA_MONOPOLY) & SELL_DISABLE_MASK) == 0 &&!IsGameCard() && !IsChestItem()); }
	bool	IsNeverDropWhenDead();
	bool	IsNonsuchItem();
	bool	IsNormalArrow()		{ return GetInt(ITEMDATA_TYPE) == NORMAL_ARROW_TYPE; }
	bool	IsDiscardable()		{ return (!IsGameCard() && !IsChestItem()); }
	bool	IsNeedIdent()		{ return IsNeedIdent(GetInt(ITEMDATA_IDENT)); }
	bool	IsCannotRepair()	{ return (GetInt(ITEMDATA_IDENT) & _ITEM_STATUS_CANNOT_REPAIR) != 0; }
	bool	IsNeverWear()		{ return (GetInt(ITEMDATA_IDENT) & _ITEM_STATUS_NEVER_DAMAGE) != 0; }
	bool	IsExistEmptyHole()	{ return GetHoleAmount() > 0; }
public:
	static bool	IsEudemon(OBJID idType)			{ return CItem::GetItemSort(idType) == ITEMSORT_EXPEND && CItem::GetItemType(idType) == ITEMTYPE_EUDEMON; }
	static bool	IsEudemonEgg(OBJID idType)		{ return CItem::GetItemSort(idType) == ITEMSORT_EXPEND && CItem::GetItemType(idType) == ITEMTYPE_EUDEMON_EGG; }
	static int	GetEudemonType(OBJID idType)	{ return (idType/1000)%10; }
	bool	IsEudemon()			{ return CItem::IsEudemon(GetInt(ITEMDATA_TYPE)); }
	bool	IsEudemonEgg()		{ return CItem::IsEudemonEgg(GetInt(ITEMDATA_TYPE)); }
	bool	IsEvilEudemon()		{ return (IsEudemon() && (GetInt(ITEMDATA_TYPE)%10)==EUDEMON_GROUP_EVIL); }

	bool	IsAliveEudemon()	{ return (IsEudemon() && GetInt(ITEMDATA_EUDEMON_LIFE) > 0); }

	int		GetEudemonType()	{ return CItem::GetEudemonType(GetInt(ITEMDATA_TYPE)); }
	int		GetEudemonLevel()	{ return GetInt(ITEMDATA_EUDEMON_LEVEL); }

	OBJID	GetDivineID()		{ return (GetInt(ITEMDATA_TYPE)/10%10); }

public:
	static bool	IsSprite(OBJID idType)		{ return CItem::GetItemSort(idType) == ITEMSORT_EXPEND && CItem::GetItemType(idType) == ITEMTYPE_SPRITE; }
	static int	GetSpriteType(OBJID idType)	{ return (idType/1000)%10; }
	bool	IsSprite()			{ return CItem::IsSprite(GetInt(ITEMDATA_TYPE)); }
	int		GetSpriteType()		{ return CItem::GetSpriteType(GetInt(ITEMDATA_TYPE)); }
	int		GetSpriteLevel()	{ return GetInt(ITEMDATA_SPRITE_LEVEL); }

	int		AwardExp(int nExp, int nLuck = 0);
	int		AddGrowth(int nGrowth);

	int		AdjustOriginalGrowth();
protected:
	void	GrowUp(int nLuck = 0);
	int		GetExp()			{ return GetInt(ITEMDATA_EXP); }
	int		GetGrowth100()		{ return GetInt(ITEMDATA_GROWTH); }

public:
	int		GetAddition(ITEMADDITIONDATA idx);
	int		GetMaxAtk();		int		GetMinAtk();
	int		GetMgcMaxAtk();		int		GetMgcMinAtk();
	int		GetDef();			int		GetMgcDef();
	int		GetDexteriy();		int		GetDodge();
	int		GetLife();			int		GetMana();
	int		GetHitRate();		int		GetLuck();
	int		GetAtkSpeed();		int		GetAtkRange();

	LPCTSTR	GetTypeName()		{ CHECKF(m_pType); return m_pType->GetStr(ITEMTYPEDATA_NAME); }

public:
	int		CalcRepairMoney();
	DWORD	GetSellPrice();
	int		GetItemCount()			{ if(IsExpend()) return GetInt(ITEMDATA_AMOUNT); return 1; }
	int		GetWeight()			{ if(IsArrowSort()) return (GetInt(ITEMDATA_AMOUNT)-1)*GetInt(ITEMDATA_WEIGHT_)/ARROW_PILE_WEIGHT + 1; return GetItemCount() * GetInt(ITEMDATA_WEIGHT_); }
	static 	int		GetWeight(OBJID idType, int nAmount=0);

public:
	void	SetIdent(bool bNeedIdent, bool bUpdate)	{
				if(bNeedIdent) SetInt(ITEMDATA_IDENT, GetInt(ITEMDATA_IDENT)|_ITEM_STATUS_NOT_IDENT, bUpdate);
				else SetInt(ITEMDATA_IDENT, GetInt(ITEMDATA_IDENT)&(~_ITEM_STATUS_NOT_IDENT), bUpdate); }
	void	SetStatus(DWORD dwData, bool bUpdate) { SetInt(ITEMDATA_IDENT, dwData, bUpdate); }

public:
	int		GetGemMgcExpEffect	(void);
	int		GetGemDurEffect		(OBJID idGemType=ID_NONE);

public:
	CItem*	Split(int nNum, IDatabase* pDb);

public:

	void WarGhostLevelUpgrade(CUserPtr pUser);
	bool WarGhostLevelReset();

	int		GetItemSubType();

	int		GetLevel	(void);
	int		GetQuality	(void)	{ return GetQuality(GetInt(ITEMDATA_TYPE)); }

	bool	ChangeType	(OBJID idNewType);

	int		GetRecoverDurCost	(void);

protected:
	int		GetItemSort()			{ return CItem::GetItemSort(GetInt(ITEMDATA_TYPE)); }
	int		GetItemType()			{ return CItem::GetItemType(GetInt(ITEMDATA_TYPE)); }
public:
	static int	GetItemSort(OBJID idType)			{ return (idType%10000000)/100000; }
	static int	GetItemType(OBJID idType);
	static int	GetItemType100(OBJID idType);
	static int	GetItemType1000(OBJID idType);
public:

	bool WarGhostLevelDec(int nDec);
	int GetSuperAddition();
	int GetWarGhostLevel();

	bool DecSuperAddition();

	bool UpSuperAddition();
	bool UpQuality();
	bool UpLevel();

	bool IsGemForEmbedEquip();
	bool IsGemForUpSuperAddition();
	bool IsGemForUpQuality();
	bool IsGemForUpLevel();
	static int	GetSubType(OBJID idType)			{ return (idType%1000000)/1000; }

public:
	static bool	IsNonsuchType(OBJID idType);
	LPCTSTR	GetForgeName();
	void	SetForgeName(LPCTSTR szName);
	BYTE	GetGem1();
	void	SetGem1(BYTE ucGem);
	BYTE	GetGem2();
	void	SetGem2(BYTE ucGem);
	int		GetHoleAmount();
	bool	CreateHole();
	bool	IsInGemTable(OBJID idType);
	int		GetGemTableIndex(OBJID idType);
	bool	EmbedGem(OBJID idGemType);
	static int	GetRandAttrLevel();
	static int	GetRandAttrStep();
	bool	IsValidForgeLev(int nLev);
	int		GetForgeLev();
	bool	HasForgeLev();
	bool	SetForgeLev(int nLev);
	bool	TryForgeLev(int* pResult);
	OBJID	GetGem1Type();
	OBJID	GetGem2Type();
	static bool	IsDurGemType(OBJID idType);
	int		GetGemAddValue(OBJID idGemType);
	int		GetGemAttr(int nKind, bool bAlways);
	int		GetGemAttrEx(int nKind);
	bool	IsDurLow();
	void	AddStatus(DWORD dwMask, bool bUpdate);
	void	ClearStatus(DWORD dwMask, bool bUpdate);
	int		GetStatus();
	bool	TestStatus(DWORD dwMask);
	int		GetGemEffectType(OBJID idGemType);
	void	CheckPlunder();
	void	SetPlunder(bool bCheck, bool bUpdate);
	bool	IsPlunder();
	int		GetItemValue();
	int		GetValueForOwner(CUser* pOwner);
	void	SendInfo(CUser* pUser);
	void	GetGemCounts(int* pCount1, int* pCount2, int* pCount3, int* pCount4);
	bool	IncRebuildTimesByEMoney(CUser* pUser);
	void	InitAmount(bool bUpdate);
	bool	IsLocked();
	bool	IsLockedStatus(int nStatus);
	bool	SetLockStatus(int nStatus);
	bool	IsUnlockTimeOut();
	bool	IsMarked()		{ return m_bPart11 || m_bPart59 || m_bPart8; }

protected:
	CItem*	Clone(IDatabase* pDb);

protected:
	BYTE				m_bPart11;		friend class CBooth;
	BYTE				m_bPart59;		friend class CSquareDeal;
	BYTE				m_bPart8;		friend class CAuction;
	IItemData*			m_pData;
	CItemTypeData*		m_pType;
	CItemAdditionData*	m_pAddition;
	CAutoLink<CItem>	m_link;

	MYHEAP_DECLARATION(s_heap)
};

#endif
