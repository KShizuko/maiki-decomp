#if !defined(AFX_ITEMDATA_H__28794933_A926_4C9A_AACF_1A95340DA94B__INCLUDED_)
#define AFX_ITEMDATA_H__28794933_A926_4C9A_AACF_1A95340DA94B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "GameObj.h"
#include "ItemType.h"

const int MAX_INTIMACY		= 255;

enum
{
	_SPRITE_ADDITION_PATK = 0,
	_SPRITE_ADDITION_PDEF = 1,
	_SPRITE_ADDITION_MATK = 2,
	_SPRITE_ADDITION_MDEF = 3,
	_SPRITE_ADDITION_SOUL = 4,
};

enum ITEMDATA{
		ITEMDATA_ID_=0,
		ITEMDATA_TYPE=1,
		ITEMDATA_OWNERID,
		ITEMDATA_PLAYERID,
		ITEMDATA_AMOUNT,
		ITEMDATA_AMOUNTLIMIT,
		ITEMDATA_IDENT,
		ITEMDATA_POSITION,

		ITEMDATA_GEM1,
		ITEMDATA_GEM2,
		ITEMDATA_MAGIC1,

		ITEMDATA_MAGIC2,			ITEMDATA_LUCK = ITEMDATA_MAGIC2,
		ITEMDATA_MAGIC3,			ITEMDATA_ADDITION = ITEMDATA_MAGIC3,
		ITEMDATA_DATA,

		ITEMDATA_WARGHOSTEXP,
		ITEMDATA_GEMTYPE,
		ITEMDATA_AVAILABLETIME,
		ITEMDATA_EUDEMON_ATTACK1,
		ITEMDATA_EUDEMON_ATTACK2,
		ITEMDATA_EUDEMON_ATTACK3,
		ITEMDATA_EUDEMON_ATTACK4,
		ITEMDATA_SPECIAL_EFFECT,
		ITEMDATA_FORGENAME,
		ITEMDATA_CHKSUM,
		ITEMDATA_LOCKED,
		ITEMDATA_PLUNDER,
		ITEMDATA_ITEM_MONOPOLY,

		ITEMDATA_INTIMACY=80,

		ITEMDATA_EXP	= 90,
		ITEMDATA_ATTRIB	= 91,		ITEMDATA_EUDEMON_LEVEL = 91,
		ITEMDATA_GROWTH	= 92,
		ITEMDATA_EUDEMON_LIFE	= 93,
		ITEMDATA_FIDELITY		= 94,

		ITEMTYPEDATA_OFFSET=100,
		ITEMDATA_NAME=101,
		ITEMDATA_REQ_PROF,
		ITEMDATA_LEVEL,
		ITEMDATA_REQ_LEVEL,
		ITEMDATA_REQ_SEX,
		ITEMDATA_REQ_FORCE,
		ITEMDATA_REQ_DEX,
		ITEMDATA_REQ_HEALTH,
		ITEMDATA_REQ_SOUL,
		ITEMDATA_MONOPOLY,
		ITEMDATA_WEIGHT_,
		ITEMDATA_PRICE,
		ITEMDATA_ACTION,
		ITEMDATA_ATTACK_MAX_,
		ITEMDATA_ATTACK_MIN_,
		ITEMDATA_DEFENSE_,
		ITEMDATA_MAGICATK_MIN_,
		ITEMDATA_DODGE,
		ITEMDATA_LIFE,
		ITEMDATA_MANA,
		ITEMDATA_AMOUNT_ORIGINAL,
		ITEMDATA_AMOUNTLIMIT_ORIGINAL,
		ITEMDATA_IDENT_ORIGINAL,
		ITEMDATA_GEM1_ORIGINAL,
		ITEMDATA_GEM2_ORIGINAL,
		ITEMDATA_MAGIC1_ORIGINAL,
		ITEMDATA_MAGIC2_ORIGINAL,
		ITEMDATA_MAGIC3_ORIGINAL,
		ITEMDATA_MAGICATK_MAX_,
		ITEMDATA_MAGICDEF_,
		ITEMDATA_ATKRANGE,
		ITEMDATA_ATKSPEED,
		ITEMDATA_HITRATE,
		ITEMDATA_MONSTERTYPE,
		ITEMDATA_TARGET,
		ITEMDATA_ABLE_MASK,
		ITEMDATA_EXP_TYPE,
		ITEMDATA_EMONEY,	ITEMDATA_SOUL_VALUE = 150,

		ITEMDATA_SPRITE_LEVEL = 200,
		ITEMDATA_GROWTH_ORIGINAL = 201,
		ITEMDATA_LEVEXP = 202,
};

const DWORD	MONOPOLY_MASK				= 0x01;
const DWORD	STORAGE_MASK				= 0x02;
const DWORD	DROP_HINT_MASK				= 0x04;
const DWORD	SELL_HINT_MASK				= 0x08;
const DWORD	NEVER_DROP_WHEN_DEAD_MASK	= 0x10;
const DWORD	SELL_DISABLE_MASK			= 0x20;

const int	MAGIC_NONE				= 0;
const int	GEM_NONE				= 0;
const int	GEM_HOLE				= 255;

char	szItemTable[];
typedef	CGameData<ITEMDATA,szItemTable,szID>		CGameItemData;

enum EUDEMONDATA{
	EUDEMONDATA_ID = 0,				EUDEMONDATA_ITEMID,				EUDEMONDATA_ORI_OWNER_NAME,		EUDEMONDATA_NAME,
	EUDEMONDATA_RELATIONSHIP,		EUDEMONDATA_PHYATK_GROW_RATE,	EUDEMONDATA_MAGICATK_GROW_RATE,	EUDEMONDATA_LIFE_GROW_RATE,
	EUDEMONDATA_PHYATK_GROW_RATE_MAX,	EUDEMONDATA_MAGICATK_GROW_RATE_MAX,	EUDEMONDATA_AVAILABLETIME,	EUDEMONDATA_LIFE,
	EUDEMONDATA_STAR_LEV,			EUDEMONDATA_PHY_ATK_MIN,		EUDEMONDATA_PHY_ATK_MAX,		EUDEMONDATA_MAGIC_ATK_MIN,
	EUDEMONDATA_MAGIC_ATK_MAX,		EUDEMONDATA_CONTRACT_TIME,		EUDEMONDATA_MAGIC_DEFENCE,		EUDEMONDATA_LUCK,
	EUDEMONDATA_DAMAGE_TYPE,		EUDEMONDATA_LEVEL,				EUDEMONDATA_EXP,				EUDEMONDATA_FIDELITY,
	EUDEMONDATA_TALENT1,			EUDEMONDATA_TALENT2,			EUDEMONDATA_TALENT3,			EUDEMONDATA_SKILL_NUM_LIMIT,
	EUDEMONDATA_REBORN_TIMES,		EUDEMONDATA_CARD_ID,			EUDEMONDATA_TALENT4,			EUDEMONDATA_TALENT5,
	EUDEMONDATA_INITIAL_PHY,		EUDEMONDATA_INITIAL_MAGIC,		EUDEMONDATA_INITIAL_DEF,		EUDEMONDATA_INITIAL_LIFE,
	EUDEMONDATA_PHYDEF_GROW_RATE,	EUDEMONDATA_MAGICDEF_GROW_RATE,	EUDEMONDATA_METE_LEV,			EUDEMONDATA_CHKSUM,
	EUDEMONDATA_ITEM_TYPE,			EUDEMONDATA_OWNERID,			EUDEMONDATA_PLAYERID,			EUDEMONDATA_POSITION,
	EUDEMONDATA_SYNDICATE_ID,		EUDEMONDATA_PLUNDER,			EUDEMONDATA_REBORN_DAY,			EUDEMONDATA_REBORN_LIMIT_ADD,
	EUDEMONDATA_CINNABAR,
};

char	szEudemonTable[];
typedef		CGameData<EUDEMONDATA, szEudemonTable, szID>	CGameEudemonData;

#include "ItemAddition.h"
#include "MyHeap.h"

class CEudemonData
{
protected:
	CEudemonData()		{ m_bPart2 = 0; m_pData = CGameEudemonData::CreateNew(); ASSERT(m_pData); }
	virtual ~CEudemonData();
public:
	static CEudemonData*	CreateNew()		{ return new CEudemonData; }
	virtual void	Release()				{ delete this; }
public:
	int			GetInt(EUDEMONDATA idx)							{ return m_pData->GetInt(idx); }
	__int64		GetInt64(EUDEMONDATA idx)						{ return m_pData->GetInt64(idx); }
	LPCTSTR		GetStr(EUDEMONDATA idx)							{ return m_pData->GetStr(idx); }
	void		SetStr(EUDEMONDATA idx, LPCTSTR szData, int nSize)	{ m_pData->SetStr(idx, szData, nSize); }
	void		SetInt(int idx, int nData);
	int			CalcChksum();	OBJID	GetID()	{ return m_pData->GetID(); }	void	SetInt64(EUDEMONDATA idx, __int64 i64Data)	{ m_pData->SetInt64(idx, i64Data); }	void	SetPart2(BYTE ucData)	{ m_bPart2 = ucData; }	bool	IsNeedUpdate()	{ return m_bPart2 != 0; }
	int			GetRebornLimit();

public:
	bool	Create(IRecordset* pRes)			{ CHECKF(m_pData); return m_pData->Create(pRes); }
	bool	Create(IDatabase* pDb, OBJID id)	{ CHECKF(m_pData); return m_pData->Create(pDb, id); }
	bool	Update()							{ CHECKF(m_pData); m_bPart2 = 0; return m_pData->Update(); }
	bool	InsertRecord()						{ CHECKF(m_pData); return m_pData->InsertRecord() != ID_NONE; }
	bool	DeleteRecord()						{ CHECKF(m_pData); return m_pData->DeleteRecord(); }

protected:
	BYTE				m_bPart2;
	CGameEudemonData*	m_pData;

	MYHEAP_DECLARATION(s_heap)
};

class IDatabase;
class IRecord;
class IRecordset;
class IItemData
{
public:
	virtual void		Release()									= 0;
	virtual bool		Create(const ItemInfoStruct* pInfo)			= 0;
	virtual bool		CreateByRes(IRecordset* pRes)				= 0;
	virtual bool		CreateByEudemonRes(IRecordset* pRes)		= 0;
	virtual bool		CreateByType(OBJID idType, OBJID idUser, int nPosition)	= 0;
	virtual bool		DeleteRecord()								= 0;
	virtual bool		DeleteToCache()								= 0;
	virtual bool		GetInfo(ItemInfoStruct* pInfo)				= 0;
	virtual bool		SaveInfo()									= 0;
	virtual OBJID		GetID()										= 0;
	virtual int			GetInt(ITEMDATA idx)						= 0;
	virtual LPCTSTR		GetStr(ITEMDATA idx)						= 0;
	virtual void		SetInt(ITEMDATA idx, int nData, bool bUpdate)	= 0;
	virtual void		SetStr(ITEMDATA idx, LPCTSTR szData, int nSize, bool bUpdate)	= 0;
	virtual void		SetType(CItemTypeData* pType)				= 0;
	virtual void		SetAddition(CItemAdditionData* pAddition)	= 0;
	virtual CEudemonData*	QueryEudemonData()						= 0;
	virtual CItemTypeData*	QueryType()								= 0;
	virtual CItemAdditionData*	QueryAddition()						= 0;
	virtual ~IItemData()	{}
};

class CItemData : public IItemData
{
protected:
	CItemData();
	virtual ~CItemData();
public:
	static CItemData*	CreateNew()		{ return new CItemData; }
	virtual void		Release()		{ delete this; }

public:
	virtual bool	Create			(const ItemInfoStruct* pInfo);
	virtual bool	CreateByRes		(IRecordset* pRes);
	virtual bool	CreateByEudemonRes	(IRecordset* pRes)		{ ASSERT(!"Not support."); return false; }
	virtual bool	CreateByType	(OBJID idType, OBJID idUser, int nPosition);
	virtual bool	DeleteRecord	();
	virtual bool	DeleteToCache	();

public:
	virtual bool	GetInfo	(ItemInfoStruct* pInfo);
	virtual bool	SaveInfo		(void);

public:
	virtual OBJID		GetID()					{ return m_pData->GetKey(); }

	virtual int		GetInt(ITEMDATA idx);
	virtual LPCTSTR	GetStr(ITEMDATA idx);
	virtual void	SetInt(ITEMDATA idx, int nData, bool bUpdate = false);
	virtual void	SetStr(ITEMDATA idx, LPCTSTR szData, int nSize, bool bUpdate = false);
	virtual void	SetType(CItemTypeData* pType)			{ CHECK(pType); m_pType = pType; }
	virtual void	SetAddition(CItemAdditionData* pAddition)	{ m_pAddition = pAddition; }
	virtual CEudemonData*		QueryEudemonData()		{ return NULL; }
	virtual CItemTypeData*		QueryType()				{ return m_pType; }
	virtual CItemAdditionData*	QueryAddition()			{ return m_pAddition; }
protected:
	bool	IsMount();
	bool	IsSprite();
	bool	IsEudemon();
	bool	IsEudemonEgg();

protected:
	CGameItemData*		m_pData;
	CItemTypeData*		m_pType;
	CItemAdditionData*	m_pAddition;
	MYHEAP_DECLARATION(s_heap)
};

class CVirEudItemData : public IItemData
{
protected:
	CVirEudItemData();
	virtual ~CVirEudItemData();
public:
	static CVirEudItemData*	CreateNew()		{ return new CVirEudItemData; }
	virtual void		Release()		{ delete this; }

public:
	virtual bool	Create			(const ItemInfoStruct* pInfo);
	virtual bool	CreateByRes		(IRecordset* pRes)		{ ASSERT(!"Not support."); return false; }
	virtual bool	CreateByEudemonRes	(IRecordset* pRes);
	virtual bool	CreateByType	(OBJID idType, OBJID idUser, int nPosition);
	virtual bool	DeleteRecord	();
	virtual bool	DeleteToCache	()		{ return DeleteRecord(); }

public:
	virtual bool	GetInfo			(ItemInfoStruct* pInfo);
	virtual bool	SaveInfo		();
public:
	virtual OBJID	GetID			()		{ return m_id; }
	virtual int		GetInt(ITEMDATA idx);
	virtual LPCTSTR	GetStr(ITEMDATA idx);
	virtual void	SetInt(ITEMDATA idx, int nData, bool bUpdate = false);
	virtual void	SetStr(ITEMDATA idx, LPCTSTR szData, int nSize, bool bUpdate = false);
	virtual void	SetType(CItemTypeData* pType)			{ CHECK(pType); m_pType = pType; }
	virtual void	SetAddition(CItemAdditionData* pAddition)	{}
	virtual CEudemonData*		QueryEudemonData()		{ return m_pEudemonData; }
	virtual CItemTypeData*		QueryType()				{ return m_pType; }
	virtual CItemAdditionData*	QueryAddition()			{ return NULL; }

protected:
	OBJID			m_id;
	CItemTypeData*	m_pType;
	CEudemonData*	m_pEudemonData;

	MYHEAP_DECLARATION(s_heap)
};

const int	ITEMSORT_INVALID				=	-1;
const int	ITEMSORT_EXPEND					=	10;
const int	IETMSORT_FINERY					=	1;
const int	ITEMSORT_WEAPON1				=	4;
const int	ITEMSORT_MOUNT					=	6;
const int	ITEMSORT_OTHER					=	7;

	const int	ITEMSORT_WEAPON2				=	-1;
	const int	ITEMSORT_SHIELD					=	-1;

const int	ITEMTYPE_HELMET				=	10000;
const int	ITEMTYPE_NECKLACE			=	20000;
const int	ITEMTYPE_ARMOR				=	30000;
const int	ITEMTYPE_BANGLE				=	40000;
const int	ITEMTYPE_MANTLE				=	50000;
const int	ITEMTYPE_SHOES				=	60000;

	const int	ITEMTYPE_RING				=	-1;

const int	ITEMTYPE_INVALID			=	-1;

const int	ITEMTYPE_PHYSIC				=	10000;
const int	ITEMTYPE_MEDICINE_HP			=	10000;
const int	ITEMTYPE_MEDICINE_MP			=	11000;
const int	ITEMTYPE_POISON					=	12000;
const int	ITEMTYPE_SCROLL				=	20000;
const int	ITEMTYPE_SCROLL_SPECIAL			=	20000;
const int	ITEMTYPE_SCROLL_MSKILL			=	21000;
const int	ITEMTYPE_SCROLL_SSKILL			=	22000;
const int	ITEMTYPE_SCROLL_BSKILL			=	23000;

const int	ITEMTYPE_GHOSTGEM			=	30000;
const int	ITEMTYPE_GHOSTGEM_ACTIVE_ATK	=	31000;
const int	ITEMTYPE_GHOSTGEM_PASSIVE_ATK	=	32000;
const int	ITEMTYPE_GHOSTGEM_EUDEMON		=	33000;
const int	ITEMTYPE_GHOSTGEM_RELEASE		=	34000;
const int	ITEMTYPE_GHOSTGEM_TRACE			=	35000;
const int	ITEMTYPE_GHOSTGEM_PROTECTIVE	=	36000;
const int	ITEMTYPE_GHOSTGEM_SPECIAL		=	37000;
const int   ITEMTYPE_GHOSTGEM_EMBEDEQUIP	=	38000;
const int   ITEMTYPE_GHOSTGEM_FORQUALITY = 1037160;
const int   ITEMTYPE_GHOSTGEM_FORGHOSTLEVEL = 1037150;
const int   ITEMTYPE_GHOSTGEM_UPGRADE_EQUIPLEVEL = 1037170;

const int	ITEMTYPE_NOT_DIRECTUSE		=	40000;

const int	ITEMTYPE_SPECIAL_USE		=	50000;

const int	ITEMTYPE_SPRITE				=	50000;
const int	ITEMTYPE_SPRITE_PATK		=		50000;
const int	ITEMTYPE_SPRITE_PDEF		=		51000;
const int	ITEMTYPE_SPRITE_MATK		=		52000;
const int	ITEMTYPE_SPRITE_MDEF		=		53000;
const int	ITEMTYPE_SPRITE_SOUL		=		54000;

const int	ITEMTYPE_SPECIAL			=	60000;
const int	ITEMTYPE_SPECIAL_VALUABLES		=	60000;
const int	ITEMTYPE_SPECIAL_UNREPAIRABLE	=	61000;

const int	ITEMTYPE_EUDEMON			=	70000;
const int	ITEMTYPE_EUDEMON_SPEED			=	71000;
const int	ITEMTYPE_EUDEMON_PATK			=	72000;
const int	ITEMTYPE_EUDEMON_DEF			=	73000;
const int	ITEMTYPE_EUDEMON_MATK			=	74000;
const int	ITEMTYPE_EUDEMON_BOMB			=	75000;
const int	ITEMTYPE_EUDEMON_PROTECTIVE		=	76000;
const int	ITEMTYPE_EUDEMON_ATTACH			=	77000;
const int	ITEMTYPE_EUDEMON_VARIATIONAL	=	78000;

const int	ITEMTYPE_EUDEMON_EGG		=	80000;

const int	ITEMTYPE_GEM				=	00000;
const int	ITEMTYPE_TASKITEM			=	10000;
const int	ITEMTYPE_ACTIONITEM			=	20000;
const int	ITEMTYPE_GAMECARD			=	80000;

const int	DWEAPON_BOW					=	00000;
const int	DWEAPON_CROSSBOW			=	 1000;
const int	DWEAPON_BLADE				=	10000;
const int	DWEAPON_AXE					=	20000;
const int	DWEAPON_HAMMER				=	30000;
const int	DWEAPON_HOOK				=	40000;
const int	DWEAPON_STAFF				=	50000;
const int	DWEAPON_SHOVEL				=	60000;
const int	DWEAPON_HALBERD				=	70000;
const int	DWEAPON_FORK				=	80000;
const int	DWEAPON_SPEAR				=	90000;

const int	MAX_SPRITE_GROWTH		= 500;
const int	MAX_SOUL_SPRITE_GROWTH	= 200;

const int	EUDEMON_DEC_FIDELITY_WHEN_DIE		= 10;
const int	EUDEMON_DEC_FIDELITY_WHEN_DEAL		= 1000;

const int	ITEMPOSITION_EQUIPBEGIN		= 1;
const int	ITEMPOSITION_HELMET		= 1;
const int	ITEMPOSITION_NECKLACE	= 2;
const int	ITEMPOSITION_ARMOR		= 3;
const int	ITEMPOSITION_WEAPONR	= 4;
const int	ITEMPOSITION_WEAPONL	= 5;
const int	ITEMPOSITION_RINGR		= 6;
const int	ITEMPOSITION_RINGL		= 7;
const int	ITEMPOSITION_SHOES		= 8;
const int	ITEMPOSITION_MOUNT		= 9;
const int	ITEMPOSITION_SPRITE		= 10;
const int	ITEMPOSITION_MANTLE		= 11;
const int	ITEMPOSITION_EQUIPEND		= 13;

const int	ITEMPOSITION_PACK_BEGIN				= 50;
const int	ITEMPOSITION_BACKPACK			= 50;
const int	ITEMPOSITION_GHOSTGEM_PACK		= 51;
const int	ITEMPOSITION_EUDEMONEGG_PACK	= 52;
const int	ITEMPOSITION_EUDEMON_PACK		= 53;
const int	ITEMPOSITION_FACE_PACK			= 54;
const int	ITEMPOSITION_PACK_END				= 55;
const int	ITEMPOSITION_PACK_LIMIT			= 70;

const int	ITEMPOSITION_USER_LIMIT	= 199;
const int	ITEMPOSITION_STORAGE	= 201;
const int	ITEMPOSITION_TRUNK		= 202;
const int	ITEMPOSITION_CHEST		= 203;
const int	ITEMPOSITION_PLAYERTASK	= 204;
const int	ITEMPOSITION_EUDEMON_BROODER	= 205;
const int	ITEMPOSITION_EUDEMON_STORAGE	= 206;
const int	ITEMPOSITION_AUCTION_STORAGE    = 207;
const int   ITEMPOSITION_AUCTION_SYS_STORAGE= 208;
const int	ITEMPOSITION_EUDEMON_BROODER_VIP	= 210;
const int	ITEMPOSITION_EUDEMON_TRUSTEESHIP	= 211;
const int	ITEMPOSITION_EUDEMON_BROODER_BATCH	= 212;
const int	ITEMPOSITION_EUDEMON_STORAGE_VIP	= 213;
const int	ITEMPOSITION_USERLOSTITEM_STORAGE	= 216;
const int	ITEMPOSITION_CACHE		= 253;
const int	ITEMPOSITION_GROUND		= 254;
const int	ITEMPOSITION_NONE		= 255;
const int	ITEMTYPE_GIVEBACK_MONEY		= 729998;	const int	ITEMTYPE_GIVEBACK_EMONEY	= 729999;
const OBJID	EUD_ITEM_ID_BEGIN		= 2000000000;
const int	ITEM_CHKSUM_STAMP		= 12345678;
const int	EUDEMON_REBORN_LIMIT_DEFAULT	= 1500;

inline bool	CItemData::IsMount()		{ return ((m_pData->GetInt(ITEMDATA_TYPE)%10000000)/100000) == ITEMSORT_MOUNT; }
inline bool	CItemData::IsSprite()		{ return ((m_pData->GetInt(ITEMDATA_TYPE)%10000000)/100000) == ITEMSORT_EXPEND && ((m_pData->GetInt(ITEMDATA_TYPE)%100000)/10000)*10000 == ITEMTYPE_SPRITE; }
inline bool	CItemData::IsEudemon()		{ return ((m_pData->GetInt(ITEMDATA_TYPE)%10000000)/100000) == ITEMSORT_EXPEND && ((m_pData->GetInt(ITEMDATA_TYPE)%100000)/10000)*10000 == ITEMTYPE_EUDEMON; }
inline bool	CItemData::IsEudemonEgg()	{ return ((m_pData->GetInt(ITEMDATA_TYPE)%10000000)/100000) == ITEMSORT_EXPEND && ((m_pData->GetInt(ITEMDATA_TYPE)%100000)/10000)*10000 == ITEMTYPE_EUDEMON_EGG; }

#endif
