#ifndef _ITEM_H
#define _ITEM_H

#include "basefunc.h"
#include "ItemData.h"
#include "2DMapItem.h"
#include "IItemPackage.h"

const int _ARROW	=	170001;
const int _DART		=	171001;

const int _NOT_MONOPOLY_NOT_DISAPPEAR	=	0;
const int _NOT_MONOPOLY_DISAPPEAR		=	1;
const int _MONOPOLY_NOT_DISAPPEAR		=	2;
const int _MONOPOLY_DISAPPEAR			=	3;
const int _MONOPOLY_DROPCONFIRM			=   4;
const int _MONOPOLY_SELLCONFIRM			=   8;
const int _MONOPOLY_NOTDROP				=  16;
const int _MONOPOLY_NOT_SELL			=  32;

const int _MAX_EQUIPMENT				=	12;

const unsigned char _MAN_USEABLE		=	0x01;
const unsigned char _WOMAN_USEABLE		=	0x02;
const unsigned char _EUNUCH_USEABLE		=	0x04;

const int	ITEMPOSITION_HELMET		=	1;
const int	ITEMPOSITION_NECKLACE	=	2;
const int	ITEMPOSITION_ARMOR		=	3;
const int	ITEMPOSITION_WEAPONR	=	4;
const int	ITEMPOSITION_WEAPONL	=	5;
const int	ITEMPOSITION_RINGR		=	6;
const int	ITEMPOSITION_TREASURE	=	7;
const int	ITEMPOSITION_SHOES		=	8;
const int	ITEMPOSITION_MOUNT		=	9;
const int	ITEMPOSITION_SPRITE		=	10;
const int ITEMPOSITION_MANTLE		=	11;

const int ITEMPOSITION_BACKPACK			=	50;
const int ITEMPOSITION_GHOSTGEM_PACK	=	51;
const int ITEMPOSITION_EUDEMONEGG_PACK	=	52;
const int ITEMPOSITION_EUDEMON_PACK		=	53;

const int	ITEMPOSITION_USER_LIMIT	=	199;
const int	ITEMPOSITION_STORAGE	=	201;
const int	ITEMPOSITION_TRUNK		=	202;
const int	ITEMPOSITION_CHEST		=	203;
const int   ITEMPOSITION_AUCTION_STORAGE = 207;

const int	ITEMPOSITION_GROUND		=	254;
const int	ITEMPOSITION_NONE		=	255;

const int	ITEMSORT_INVALID				=	-1;
const int	ITEMSORT_EXPEND					=	0;
const int	ITEMSORT_HELMET					=	1;
const int	ITEMSORT_NECKLACE				=	2;
const int	ITEMSORT_ARMOR					=	3;
const int	ITEMSORT_WEAPON_SINGLE_HAND		=	4;
const int	ITEMSORT_WEAPON_DOUBLE_HAND		=	5;
const int	ITEMSORT_SHIELD					=	6;
const int	ITEMSORT_RING					=	7;
const int	ITEMSORT_SHOES					=	8;
const int	ITEMSORT_OTHER					=	9;
const int	ITEMSORT_MOUNT					=	10;
const int	ITEMSORT_SPRITE					=	11;
const int	ITEMSORT_TREASURE				=	12;

const int	ITEMTYPEMONEY_MIN			= 1090000;
const int	ITEMTYPEMONEY_MAX			= 1091020;

const int	SMALLHEAPMONEY_LIMIT		= 10;
const int	SMALLHEAPMONEY_TYPE			= 1090000;
const int	MIDDLEHEAPMONEY_LIMIT		= 100;
const int	MIDDLEHEAPMONEY_TYPE		= 1090010;
const int	BIGHEAPMONEY_LIMIT			= 1000;
const int	BIGHEAPMONEY_TYPE			= 1090020;

const int	SMALLHEAPGOLD_LIMIT			= 2000;
const int	SMALLHEAPGOLD_TYPE			= 1091000;
const int	MIDDLEHEAPGOLD_LIMIT		= 5000;
const int	MIDDLEHEAPGOLD_TYPE			= 1091010;
const int	BIGHEAPGOLD_LIMIT			= 10000;
const int	BIGHEAPGOLD_TYPE			= 1091020;

const int	ITEMTYPE_SPRITE		=	50000;

const int	OTHER_GEM					=	00000;
const int	OTHER_TASKITEM				=	10000;
const int	OTHER_ACTIONITEM			=	20000;

const int	EXPEND_INVALID				=	-1;
const int	EXPEND_MEDICINE				=	00000;
const int	EXPEND_POISON				=	10000;
const int	EXPEND_DART					=	20000;
const int	EXPEND_BOOK					=	30000;
const int	EXPEND_NOTUSE				=	40000;
const int	EXPEND_ARROW				=	50000;
const int	EXPEND_SPELL				=	60000;
const int	EXPEND_NOT_DIRECTUSE		=	70000;

const int	NECKLACE_NECKLACE			=	00000;
const int	NECKLACE_SACHET				=	10000;
const int	NECKLACE_AMULET				=	20000;

const int	RING_RING				=	00000;
const int	RING_THUMB_RING			=	10000;
const int	RING_BANGLE				=	20000;

const int	SWEAPON_NONE				=	00000;
const int	SWEAPON_BLADE				=	10000;
const int	SWEAPON_AXE					=	20000;
const int	SWEAPON_HAMMER				=	30000;
const int	SWEAPON_HOOK				=	40000;
const int	SWEAPON_CLUB				=	50000;
const int	SWEAPON_SWORD				=	60000;
const int	SWEAPON_CRUTCH				=	70000;
const int	SWEAPON_SCOURGE				=	80000;
const int	SWEAPON_SHORT				=	90000;

const int	DWEAPON_BOW					=	00000;
const int	DWEAPON_BLADE				=	10000;
const int	DWEAPON_AXE					=	20000;
const int	DWEAPON_HAMMER				=	30000;
const int	DWEAPON_HOOK				=	40000;
const int	DWEAPON_STAFF				=	50000;
const int	DWEAPON_SHOVEL				=	60000;
const int	DWEAPON_HALBERD				=	70000;
const int	DWEAPON_FORK				=	80000;
const int	DWEAPON_SPEAR				=	90000;

const int ITEMTYPE_GHOSTGEM = 30000;
const int ITEMTYPE_GHOSTGEM_ACTIVE_ATK = 31000;
const int ITEMTYPE_GHOSTGEM_PASSIVE_ATK = 32000;
const int ITEMTYPE_GHOSTGEM_EUDEMON = 33000;
const int ITEMTYPE_GHOSTGEM_RELEASE = 34000;
const int ITEMTYPE_GHOSTGEM_TRACE = 35000;
const int ITEMTYPE_GHOSTGEM_PROTECTIVE = 36000;
const int ITEMTYPE_GHOSTGEM_SPECIAL = 37000;
const int ITEMTYPE_GHOSTGEM_INVITE = 38000;

const int ITEMTYPE_EUDEMON = 70000;
const int ITEMTYPE_EUDEMONEGG = 80000;

enum
{
	_ITEM_STATUS_NONE			=	0,
	_ITEM_STATUS_NOT_IDENT		=	1,
	_ITEM_STATUS_CANNOT_REPAIR	=	2,
	_ITEM_STATUS_NEVER_DAMAGE	=	4,
	_ITEM_STATUS_MAGIC_ADD		=	8,

};

const unsigned short TARGET_NONE = 0x0000;
const unsigned short TARGET_USER = 0x0001;
const unsigned short TARGET_MONSTER = 0x0002;
const unsigned short TARGET_EUDEMON = 0x0004;
const unsigned short TARGET_SELF = 0x0010;
const unsigned short TARGET_OTHERS = 0x0020;
const unsigned short TARGET_BODY = 0x0040;
const unsigned short TARGET_CHK_PKMODE = 0x0100;
const unsigned short TARGET_FORBIDDEN = 0x0200;

const OBJID MONEYITEM_TYPE = 720000;

class CItem	:	public IItem
{
	friend struct ItemProbe;
	friend class CMyShellDlg ;
	friend class CMsgEudemonAttrib;
	friend class CMsgEudPackage;
	friend class CMsgItemInfo;
	friend class CMsgItemInfoEx;
	friend class CMsgPackage;
	friend class CDlgAddAuction;
	friend class CMsgItem;
	friend class CMsgDataArray;
	friend class CDlgEudemonOrb;
	friend class CDlgEggExchange;
	friend class CDlgCoatTrade;
	friend class CDlgShopAmount;
	friend class CMsgAction;
	friend class CFeatureHub;
	friend class CMyShellDlg;
	friend class CDlgSellToken;
	friend class CDlgMonsterMorphResult;
	friend class CDlgMonsterExpCrystal;
	friend class CDlgEudPurchaseAsk;
	friend class CMsg1142;	friend class CDlgMonsterMorph;
public:
	CItem();
	virtual ~CItem();

	static	CItemData s_ItemData;
	struct PetDescribeInfo
	{
		OBJID				idType;
		std::vector<char*>	setLine;
	};
	static	std::vector<PetDescribeInfo> s_setPetDescribe;
	static  int ItemGetSort		(OBJID idType);
	static  int ItemGetSubType	(OBJID idTyep);

public:
	struct EudemonInfo
	{
		DWORD			m_dwData00;
		unsigned char	m_ucData04;
		unsigned char	m_ucData05;
		unsigned short	m_usData06;
		BOOL			m_bMonsterDie;
		unsigned short	m_usData270;
		DWORD			m_dwData274;
		DWORD			m_dwData14;
		DWORD			m_dwData18;
		unsigned short	m_usData278;
		DWORD			m_dwData27C;
		DWORD			m_dwData24;
		DWORD			m_dwData28;
		DWORD			m_dwData2C;
		DWORD			m_dwData30;
		DWORD			m_dwData34;
		DWORD			m_dwData2AC;
		DWORD			m_dwData2B0;
		unsigned char	m_ucData2B4;
		unsigned char	m_ucData2B5;
		DWORD			m_dwData2B8[4];
		unsigned short	m_usData2C8[7];
		unsigned short	m_usData2D6[7];
		unsigned short	m_usData2E4[8];
		DWORD			m_dwData80;
		unsigned short	m_usData2F4[18];
		void*			m_pData0A8;
		DWORD			m_dwData0AC;
		DWORD			m_dwData31C;
		DWORD			m_dwData0B4;
	};

protected:
	OBJID			m_idItem;
	OBJID			m_idOwner;
	ItemTypeInfo	m_infoType;
	unsigned char	m_ucPosition;
	DWORD			m_dwSellPrice;
	DWORD			m_dwData220;
	int				m_nMaxAttackModify;
	int				m_nMinAttackModify;
	int				m_nDefenceModify;
	int				m_nDexterityModify;
	int				m_nDodgeModify;
	int				m_nMagicAttackModify;
	int				m_nMagicDefenceModify;
	int				m_nFrameIndex;
	unsigned short	m_usPercent;
	unsigned short  m_usOriginalAmount;
	unsigned short  m_usOriginalAmountLimit;
	DWORD			m_dwWarGhostExp;
	DWORD			m_dwGemAtkType;
	DWORD			m_dwAvailabeTime;
	DWORD			m_dwGrow;
	DWORD			m_dwData340;
	DWORD			m_dwData290;
	char			m_szData294[16];
	DWORD			m_dwData2A4;
	DWORD			m_dwData320;
	DWORD			m_dwData324;
	DWORD			m_dwData2A8;
	char			m_szMonsterName[16];
	DWORD			m_dwData280[4];
	EudemonInfo*	m_pEudemonInfo;
	DWORD			m_dwData318;
	DWORD			m_dwData390;
	DWORD			m_dwShopList;
public:
	CItem(const CItem& item);
public:
	DWORD&			RefData280(int nIndex){return nIndex < 4 ? m_dwData280[nIndex] : m_dwData290;}
	EudemonInfo*	QueryEudemonInfo(){return m_pEudemonInfo;}
	DWORD			GetData390(){return m_dwData390;}
	BOOL			IsMonsterDie(){return m_pEudemonInfo ? m_pEudemonInfo->m_bMonsterDie : 0;}
	DWORD			GetData274(){return m_pEudemonInfo ? m_pEudemonInfo->m_dwData274 : 0;}
	DWORD			GetData2B0(){return m_pEudemonInfo ? m_pEudemonInfo->m_dwData2B0 : 0;}
	DWORD			GetData2AC(){return m_pEudemonInfo ? m_pEudemonInfo->m_dwData2AC : 0;}
	DWORD			GetData2C0(){return m_pEudemonInfo ? m_pEudemonInfo->m_dwData2B8[2] : 0;}
	DWORD			GetData2A8(){return m_dwData2A8;}
	DWORD			GetData2B8(){return m_pEudemonInfo ? m_pEudemonInfo->m_dwData2B8[0] : 0;}
	DWORD			GetData2BC(){return m_pEudemonInfo ? m_pEudemonInfo->m_dwData2B8[1] : 0;}
	DWORD			GetData2C4(){return m_pEudemonInfo ? m_pEudemonInfo->m_dwData2B8[3] : 0;}
	int				GetTypeLuck(){return m_infoType.uLuck;}
	unsigned short	GetTypeMagicDefence(){return m_infoType.usMagicDefence;}
	void			SetMonsterDie(BOOL bDie);

	DWORD			GetWarGhostExp(){return m_dwWarGhostExp;}
	int				GetWarGhostLevel(){return (int)pow((double)m_dwWarGhostExp * 0.5, (double)(1.0f/3.0f));}
	void			SetMonsterGrow(DWORD dwGrow){m_dwGrow = dwGrow;}
	int				GetMonsterGrow(){return m_dwGrow;}
	void			SetWarGhostExp(DWORD dwWarGhostExp){m_dwWarGhostExp = dwWarGhostExp;}
	DWORD			GetGemAtkType(){return m_dwGemAtkType;}
	void			SetGemAtkType(DWORD dwGemAtkType){m_dwGemAtkType = dwGemAtkType;}
	DWORD			GetData2A4(){return m_dwData2A4;}
	DWORD			GetData320(){return m_dwData320;}
	void			SetData320(DWORD dwData){m_dwData320 = dwData;}
	DWORD			GetData324(){return m_dwData324;}
	DWORD			GetAvailabeTime(){return m_dwAvailabeTime;}
	void			SetAvailabeTime(DWORD dwAvailabeTime){m_dwAvailabeTime = dwAvailabeTime;}
	void			SetMonsterName(char* szName) {strcpy(m_szMonsterName,szName);}
	char*			GetMonsterName();
	unsigned short	GetPercent(){return m_usPercent;}

	BOOL			Create(OBJID idItem, OBJID idItemType);
	void			InitEudemonInfo();
	void			SetAmount(unsigned short usAmount){m_infoType.usAmount = usAmount;}
	void			SetAmountLimit(unsigned short usAmountLimit){m_infoType.usAmountLimit = usAmountLimit;}
	void			SetGem1(unsigned char ucGem1){m_infoType.ucGem1 = ucGem1;}
	void			SetGem2(unsigned char ucGem2){m_infoType.ucGem2 = ucGem2;}
	void			SetMagic1(unsigned char ucMagic1){m_infoType.ucMagic1 = ucMagic1;}
	void			SetMagic2(unsigned char ucMagic2){m_infoType.ucMagic2 = ucMagic2;}
	void			SetMagic3(unsigned char ucMagic3){m_infoType.ucMagic3 = ucMagic3;}
	void			SetPosition(unsigned char ucPosition){m_ucPosition = ucPosition;}

	void			SetStatus(unsigned char ucStatus);
	unsigned char	GetStatus(){return m_infoType.ucStatus;}
	BOOL			TestStatus(unsigned char ucStatus);
	BOOL			TestData270(unsigned short usMask);

	OBJID			GetID(){return m_idItem;}
	unsigned long	Release(){delete this; return 0;}
	int				GetSort();
	int				GetSubType();
	OBJID			GetTypeID(){return m_infoType.uID;}
	char*			GetName(){return m_infoType.szName.GetString();}
	unsigned char	GetProfessionRequired(){return m_infoType.ucRequiredProfession;}
	unsigned char	GetWeaponSkillRequired(){return m_infoType.ucRequiredWeaponSkill;}
	unsigned char	GetLevelRequired(){return m_infoType.ucRequiredLevel;}
	unsigned char	GetSexRequried(){return m_infoType.ucRequiredSex;}
	unsigned short	GetForceRequired(){return m_infoType.usRequiredForce;}
	unsigned short	GetSpeedRequired(){return m_infoType.usRequiredSpeed;}
	unsigned short	GetHealthRequired(){return m_infoType.usRequiredHealth;}
	unsigned short	GetSoulRequired(){return m_infoType.usRequiredSoul;}
	unsigned char	GetMonopoly(){return m_infoType.ucMonopoly;}
	unsigned int	GetPrice(){return m_infoType.uPrice;}
	unsigned short	GetMaxAttack(){return m_infoType.usMaxAttack;}
	unsigned short	GetMinAttack(){return m_infoType.usMinAttack;}
	short			GetDefense(){return m_infoType.usDefense;}
	short			GetDexterity(){return m_infoType.usDexterity;}
	short			GetDodge(){return m_infoType.usDodge;}
	short			GetLife(){return m_infoType.sLife;}
	short			GetMana(){return m_infoType.sMana;}
	unsigned short	GetAmount(){return m_infoType.usAmount;}
	unsigned short	GetOriginalAmountLimit(){return m_usOriginalAmountLimit;}
	unsigned short	GetOriginalAmount(){return m_usOriginalAmount;}

	unsigned short	GetAmountLimit(){return m_infoType.usAmountLimit;}
	unsigned char	GetGem1(){return m_infoType.ucGem1;}
	unsigned char	GetGem2(){return m_infoType.ucGem2;}
	unsigned char	GetMagic1(){return m_infoType.ucMagic1;}
	unsigned char	GetMagic2(){return m_infoType.ucMagic2;}
	unsigned char	GetMagic3(){return m_infoType.ucMagic3;}
	unsigned char	GetData2B4(){return m_pEudemonInfo ? m_pEudemonInfo->m_ucData2B4 : 0;}
	unsigned char	GetData2B5(){return m_pEudemonInfo ? m_pEudemonInfo->m_ucData2B5 : 0;}
	DWORD			GetData318(){return m_dwData318;}
	DWORD			GetData31C(){return m_pEudemonInfo ? m_pEudemonInfo->m_dwData31C : 0;}
	unsigned short	GetData2C8(int nIndex){return m_pEudemonInfo ? m_pEudemonInfo->m_usData2C8[nIndex] : 0;}
	void			SetData2C8(int nIndex, unsigned short usData){if(m_pEudemonInfo) m_pEudemonInfo->m_usData2C8[nIndex] = usData;}
	unsigned short	GetData2E4(int nIndex){return m_pEudemonInfo ? m_pEudemonInfo->m_usData2E4[nIndex] : 0;}
	void			SetData2E4(int nIndex, unsigned short usData){if(m_pEudemonInfo) m_pEudemonInfo->m_usData2E4[nIndex] = usData;}
	unsigned short	GetData2D6(int nIndex){return m_pEudemonInfo ? m_pEudemonInfo->m_usData2D6[nIndex] : 0;}
	unsigned char	GetLucky(){return m_infoType.ucMagic2;}
	unsigned char	GetAddition(){return m_infoType.ucMagic3;}
	unsigned char	GetPosition(){return m_ucPosition;}
	DWORD			GetSellPrice();
	DWORD			GetRepairCost();

	DWORD			GetWeaponSkillType();

	int				GetAtkRange () { return m_infoType.usRange; }
	int				GetHitarte(){return m_infoType.nHitarte;}

	unsigned short  GetTarget() {return m_infoType.usTarget;}
	BOOL			TestTarget(unsigned short usTarget) ;

	unsigned short	GetMinMagicAttack(){return m_infoType.usDexterity;}
	unsigned short	GetMaxMagicAttack(){return m_infoType.usMagicAttack;}
	unsigned short	GetSoul(){return m_infoType.usDodge;}
	unsigned short	GetMagicDefence();
	unsigned short  GetAttackSpeed(){return m_infoType.usAttackSpeed;}

	enum {TREASURE_SOULSTONE=1037150};

	BOOL	IsSoulStone(void)		{return (TREASURE_SOULSTONE == GetTypeID()); }

	enum {SOULSTONE_ALIVE=1033020,SOULSTONE_IMPROVE=1033030};
	BOOL	IsAliveSoulStone(void)   {return (SOULSTONE_ALIVE == GetTypeID()); }
	BOOL	IsImproveSoulStone(void) {return (SOULSTONE_IMPROVE == GetTypeID()); }

	char*	GetDesc();

	BOOL	IsActionItem(void)	{ return ITEMSORT_OTHER == GetSort() && OTHER_ACTIONITEM == GetSubType(); }
	BOOL	IsTaskItem	(void)	{ return ITEMSORT_OTHER == GetSort() && OTHER_TASKITEM == GetSubType(); }
	BOOL	IsMonopolyItem(void) {return this->GetMonopoly() == _MONOPOLY_NOT_DISAPPEAR || this->GetMonopoly() == _MONOPOLY_DISAPPEAR; }
	BOOL	TestMonopolyItem(unsigned char ucMonopoly);
	BOOL	IsGem		(void)	{ return ITEMSORT_OTHER == GetSort() && OTHER_GEM == GetSubType(); }
	BOOL	IsArrow		(void)	{ return ITEMSORT_EXPEND == GetSort() && EXPEND_ARROW == GetSubType(); }
	BOOL	IsBow		(void)	{ return ITEMSORT_WEAPON_DOUBLE_HAND == GetSort() && DWEAPON_BOW == GetSubType(); }

	BOOL    IsMoneyItem(){ return GetTypeID () == MONEYITEM_TYPE;}
	DWORD   GetMoneyItemPrice() {return m_dwGrow;}

	void	SetBoothSellPrice(DWORD dwPrice);
	DWORD	GetBoothSellPrice();
	void	SetBoothSellEmoneyPrice(DWORD dwPrice){m_dwData220 = dwPrice;}
	DWORD	GetBoothSellEmoneyPrice(){return m_dwData220;}
	void	SetOwnerID(OBJID idOwner);
	OBJID	GetOwnerID(){return m_idOwner;}

	int		GetMaxAttackModify(){return m_nMaxAttackModify;}
	int		GetMinAttackModify(){return m_nMinAttackModify;}
	int		GetDefenceModify(){return m_nDefenceModify;}
	int		GetDexterityModify(){return m_nDexterityModify;}
	int		GetDodgeModify(){return m_nDodgeModify;}
	int		GetMagicAttackModify(){return m_nMagicAttackModify;}
	int		GetMagicDefenceModify(){return m_nMagicDefenceModify;}
	void	ShowMiniItem(int nX, int nY ,BOOL bScale = true, int nSize = -1, unsigned short usFixSize = 50);
	static	BOOL	IsNonsuchItem(OBJID idItemType);
	int		GetQuality(void);
	int		GetPackageType();
	bool	HasMagicSlot();
	bool	TestSlot(unsigned short usValue);
	void	SetData278(unsigned short usData){if(m_pEudemonInfo) m_pEudemonInfo->m_usData278 = usData;}
	unsigned short	GetData278(){return m_pEudemonInfo ? m_pEudemonInfo->m_usData278 : 0;}
	void	SetData27C(DWORD dwData){if(m_pEudemonInfo) m_pEudemonInfo->m_dwData27C = dwData;}
	DWORD	GetData27C(){return m_pEudemonInfo ? m_pEudemonInfo->m_dwData27C : 0;}
	void	SetData0AC(DWORD dwData){if(m_pEudemonInfo) m_pEudemonInfo->m_dwData0AC = dwData;}
	void	SetData0B4(DWORD dwData){if(m_pEudemonInfo) m_pEudemonInfo->m_dwData0B4 = dwData;}
	DWORD	GetData0AC(){return m_pEudemonInfo ? m_pEudemonInfo->m_dwData0AC : 0;}
	DWORD	GetData0B4(){return m_pEudemonInfo ? m_pEudemonInfo->m_dwData0B4 : 0;}
	void	SetData28(DWORD dwData){if(m_pEudemonInfo) m_pEudemonInfo->m_dwData28 = dwData;}
	DWORD	GetData28(){return m_pEudemonInfo ? m_pEudemonInfo->m_dwData28 : 0;}
	void	SetData05(unsigned char ucData){if(m_pEudemonInfo) m_pEudemonInfo->m_ucData05 = ucData;}
	unsigned char	GetData05(){return m_pEudemonInfo ? m_pEudemonInfo->m_ucData05 : 0;}
	void	SetRecord0A8(const void* pRecord);
	void*	GetRecord0A8();
	void	FreeRecord0A8();
	BOOL	TestData390(DWORD dwMask);
	BOOL	HasData390();
	const char*	GetMaskText(int nIndex);
	int		GetPlantbookType();
	BOOL	IsChatEffectExpired();
	int		GetAdditionAttackMax();
	int		GetAdditionMAttackMax();
	int		GetAdditionDefense();
	int		GetAdditionMDef();
	BOOL	IsListedType();
	int		GetPriceValue();
	BOOL	TestKillCounting();
	BOOL	IsType9899();
	BOOL	IsType7071();
	BOOL	IsType7073();
	static	BOOL	TypeIs9899(OBJID idType);
	static	BOOL	TypeIs7071(OBJID idType);
	static	BOOL	TypeIs7073(OBJID idType);
	unsigned short	GetData7EIndex();
	bool	TestData340(int nMode);
	void	GetDate340(DWORD* pdwYear, DWORD* pdwMonth, DWORD* pdwDay);
	BOOL	IsRecommendEquipment();
	BOOL	IsBestEquipment();
	int		Level0B4(int nValue);
	int		GetLevel0B4();
	int		GetRankLevel();
	BOOL	TestRankLevel();
	void	GetPetLevelText(int nType, char* pszBuffer);
	DWORD	GetTypeData26C();
	BOOL	IsUseToPlayer();
	void	SetData7EBit(int nBit, bool bSet);
	static	void	ShowControlAni(int nX, int nY, const char* pszTitle, BOOL bHalf = true, int nSize = -1, unsigned short usFixSize = 50);
	void	SetShopList(DWORD dwList);
	DWORD	GetShopList();
	void	ShowSeminar(int nX, int nY, int nWidth, int nHeight);
	BOOL	IsExpball();			BOOL	IsSpecialExpball();		BOOL	IsExpBallGift();		BOOL	IsExpcrystal();
	BOOL	IsExpcrystalGift();		BOOL	IsMedicaEudStar();		BOOL	IsMoonBoxCommon();		BOOL	IsMoonBoxEx();
	BOOL	IsMedicaAttribute();	BOOL	IsMedicaEletric();		BOOL	IsMedicaEudRelive();	BOOL	IsPlantEudSminar();
	BOOL	IsSpecialExpBallGift();	BOOL	IsEudLock();			BOOL	IsEudBinder();			BOOL	IsReleaseEudBinder();
	BOOL	IsDragonBall();			BOOL	IsShootingStar();		BOOL	IsSoulStoneClass();		BOOL	IsDragonHeart();
	BOOL	IsSoulking();			BOOL	IsMagicSoulHeart();		BOOL	IsAddEudRebornTimes();	BOOL	IsMemoryStone();
	BOOL	IsMagicWafer();			BOOL	IsGuardBaby();			BOOL	IsRebuildCurseGrass();	BOOL	IsRebuildLuckGrass();
	BOOL	IsKillCounting();		BOOL	IsSpellEudScore();		BOOL	IsSpellEquipIdenty();	BOOL	IsSpellQueryTrade();
	BOOL	Is2ExpDrug();			BOOL	Is3ExpDrug();			BOOL	IsSynWarRebornItem();	BOOL	IsAliveSoulStoneClass();
	BOOL	IsImproveSoulStoneClass();	BOOL	IsChipItem();		BOOL	IsFlower();				BOOL	IsFirework();
	BOOL	IsKnowledgeGained();	BOOL	IsMoneyBag();			BOOL	IsEquipBinder();		BOOL	IsChatEffect();
	BOOL	IsEquipReleaseBind();	BOOL	IsSoulDrug();
	void	SetData2B8(DWORD dwData){if(m_pEudemonInfo) m_pEudemonInfo->m_dwData2B8[0] = dwData;}
	void	SetData2BC(DWORD dwData){if(m_pEudemonInfo) m_pEudemonInfo->m_dwData2B8[1] = dwData;}
	void	SetData2C0(DWORD dwData){if(m_pEudemonInfo) m_pEudemonInfo->m_dwData2B8[2] = dwData;}
	void	SetData2C4(DWORD dwData){if(m_pEudemonInfo) m_pEudemonInfo->m_dwData2B8[3] = dwData;}
	void	SetData2D6(int nIndex, unsigned short usData){if(m_pEudemonInfo) m_pEudemonInfo->m_usData2D6[nIndex] = usData;}
	void	SetTypeLuck(int nLuck){m_infoType.uLuck = nLuck;}
	const char*	GetRankName();
	char*	GetPetDescribe(unsigned char ucIndex, char* pszBuffer);
	int		GetSoulPackageType();
	BOOL	IsEquipment();
	static	BOOL	IsEquipmentSort(int nSort);
	const char*	GetRequiredText();
	BOOL	IsType(OBJID idType){return m_infoType.uID == idType;}
	BOOL	IsExpendOr13();
	BOOL	IsSpecialType(){return m_infoType.uID >= 820400 && m_infoType.uID <= 820499;}
	BOOL	HasRank(){return m_pEudemonInfo && (int)m_pEudemonInfo->m_dwData2B0 >= 100 && (m_infoType.uID%10 != 0 || m_pEudemonInfo->m_dwData274 != 0);}
	void	ShowExpBall(int nX, int nY, int nWidth, int nHeight);
#define ITEM_WORD(n)	unsigned short GetWord##n(){return m_pEudemonInfo ? m_pEudemonInfo->m_usData2F4[n] : 0;} void SetWord##n(unsigned short usData){if(m_pEudemonInfo) m_pEudemonInfo->m_usData2F4[n] = usData;}
	ITEM_WORD(0) ITEM_WORD(1) ITEM_WORD(2) ITEM_WORD(3) ITEM_WORD(4) ITEM_WORD(5) ITEM_WORD(6) ITEM_WORD(7) ITEM_WORD(8)
	ITEM_WORD(9) ITEM_WORD(10) ITEM_WORD(11) ITEM_WORD(12) ITEM_WORD(13) ITEM_WORD(14) ITEM_WORD(15)
	void SetWord16(unsigned short usData){if(m_pEudemonInfo) m_pEudemonInfo->m_usData2F4[16] = usData;}
	ITEM_WORD(17)
#undef ITEM_WORD
};

#include <deque>
using namespace std;
typedef deque<CItem*>DEQUE_ITEM;

#endif
