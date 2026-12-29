#if !defined(AFX_AINPC_H__52682938_5D82_4101_B888_6A4A3F30EB51__INCLUDED_)
#define AFX_AINPC_H__52682938_5D82_4101_B888_6A4A3F30EB51__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif
#include <set>
#include "define.h"
#include "gameobj.h"
#include "GameBlock.h"
#include "Timeout.h"
#include "Item.h"
#include "battlesystem.h"
#include "Myheap.h"
#include "GameMap.h"
#include "StatusMore.h"
#include "protocol.h"
#include "UserTable.h"
#include "autolink.h"
#include "maptrap.h"
#include "Role.h"
#include "Magic.h"
enum {	ATKUSER_LEAVEONLY				= 0,
		ATKUSER_PASSIVE					= 0x01,
		ATKUSER_ACTIVE					= 0x02,
		ATKUSER_RIGHTEOUS				= 0x04,
		ATKUSER_GUARD					= 0x08,
		ATKUSER_PPKER					= 0x10,
		ATKUSER_JUMP					= 0x20,
		ATKUSER_FIXED					= 0x40,
		ATKUSER_FASTBACK				= 0x0080,
		ATKUSER_LOCKUSER				= 0x0100,
		ATKUSER_LOCKONE					= 0x0200,
		ATKUSER_ADDLIFE					= 0x0400,
		ATKUSER_EVIL_KILLER				= 0x0800,
		ATKUSER_WING					= 0x1000,
		ATKUSER_NEUTRAL					= 0x2000,
		ATKUSER_ROAR					= 0x4000,
		ATKUSER_NOESCAPE				= 0x8000,
		ATKUSER_EQUALITY				= 0x00010000,
};
const int	MONSTERDROPITEM_RANGE		= 2;
const int	NPCDIEDELAY_SECS			= 10;
const int	SIMPLEMAGIC_RECRUIT			= 1005;
const OBJID	TYPE_TASK_MONSTER			= 3000;
const bool	DEL_NOW						= true;
const int	DEFAULT_EUDEMON_POTENTIAL	= 50;
const int	MAX_EUDEMON_POTENTIAL		= 100;
const int	ADD_POTENTIAL_KILLNUM		= 100;
const int	ADD_POTENTIAL_PER_KILLNUM	= 1;
const int	ADD_POTENTIAL_LEVUP			= 5;
const int	ADD_RELATIONSHIP_KILLNUM	= 100;
const int	ADD_RELATIONSHIP_PER_TIME	= 1;
enum EATK_MODE {
	EATK_MODE_NONE	= 0,
	EATK_MODE_ATK,
	EATK_MODE_ATKDEF,
	EATK_MODE_DEF,
	EATK_MODE_LIMIT,
};
enum PETDATA{
		PETDATA_OWNERID=1,
		PETDATA_OWNERTYPE,
		PETDATA_GENID,
		PETDATA_TYPE,
		PETDATA_NAME,
		PETDATA_LIFE,
		PETDATA_MANA,
		PETDATA_MAPID,
		PETDATA_RECORD_X,
		PETDATA_RECORD_Y,
		PETDATA_DATA,
};
enum MONSTER_NAME_TYPE{
	NAME_GREEN,
	NAME_WHITE,
	NAME_RED,
	NAME_BLACK,
};
enum MONSTER_MASKDATA {
	MASK_NONE				= 0,
	MASK_DISABLE_SORB_SOUL	= 1,
	MASK_DISABLE_STEAL_MONEY= 2,
};
char	szPetTable[];
typedef		CGameData<PETDATA, szPetTable, szID>	CPetData;
class CDropRule_1;
class CUser;
class CMonster : public CGameObj, public CRole
{
protected:
	CMonster();
	virtual ~CMonster();
public:
	static CMonster*	CreateNew();	static void	PoolGiveBack(CMonster* pMonster);	static void	PoolDestroy();
	bool	Create(PROCESS_ID idProcess, CNpcType* pType, const struct ST_CREATENEWNPC* pInfo, LPCTSTR pszName=NULL);
	bool	Create(PROCESS_ID idProcess, CNpcType* pType, const struct ST_CREATENEWNPC* pInfo, CUser* pUser, OBJID idItem=ID_NONE);
	void	ReleaseByOwner()	{ this->~CMonster(); PoolGiveBack(this); }
	virtual		bool		FindAroundObj	(OBJID idObjType, OBJID idObj, void** pp)		{ return GetMap()->QueryObj(GetPosX(), GetPosY(), idObjType, idObj, pp); }
	virtual		IRole*		FindAroundRole	(OBJID id)		{ return GetMap()->QueryRole(GetPosX(), GetPosY(), id); }
	virtual CUser*		QueryOwnerUser		()				{ if(IsCallPet() || IsEudemon()) return m_pOwner; return NULL; }
protected:
	virtual bool		QueryRole(void** ppv)	{ return *ppv=(IRole*)this,true; }
	virtual bool		QueryObj(OBJID idObjType, void** ppv)			{ if(idObjType == OBJ_MONSTER) return *ppv=this,true; return *ppv=NULL,false; }
public:
	virtual IMapThing*	QueryMapThing()			{ return (IMapThing*)this; }
	IRole*				QueryRole()				{ return (IRole*)this; }
public:
	virtual LPCTSTR	GetName();
	LPCTSTR	GetTitle()							{ return TITILE_NONE; }
	virtual DWORD 	GetHair				()				{ return 0; }
	virtual int 	GetPosX				()				{ return m_nPosX; }
	virtual int 	GetPosY				()				{ return m_nPosY; }
	virtual int 	GetDir				()				{ return m_nDir; }
	virtual int 	GetPose				()				{ return m_nPose; }
	virtual DWORD	GetLev				()				{ return m_pType->GetInt(NPCTYPEDATA_LEVEL); }	virtual DWORD GetLevTotal(DWORD dwFlags) { return GetLev(); }	virtual DWORD GetLevAddition(DWORD dwFlags) { return m_pType->GetInt(NPCTYPEDATA_EXTRA_BATTLELEV); }
	virtual	DWORD	GetLife				();
	virtual DWORD	GetMaxLife			(DWORD dwFlag);
	virtual DWORD	GetMinAtk			();
	virtual DWORD	GetMaxAtk			();
	virtual DWORD	GetMgcMinAtk			();
	virtual DWORD	GetMgcMaxAtk			();
	virtual DWORD	GetAttack			()				{ return (GetMaxAtk()+GetMinAtk())/2; }
	virtual DWORD	GetAtkHitRate		()				{ return (m_pType->GetInt(NPCTYPEDATA_ATK_HITRATE)); }
	virtual DWORD	GetDef				();
	virtual DWORD	GetDefence			()				{ return m_pType->GetInt(NPCTYPEDATA_DEFENCE); }
	virtual DWORD	GetDefence2			()				{ return m_pType->GetInt(NPCTYPEDATA_DEFENCE2); }
	virtual DWORD	GetDex				();
	virtual DWORD	GetDexterity		()				{ return m_pType->GetInt(NPCTYPEDATA_DEXTERITY); }
	virtual DWORD	GetDdg				();
	virtual DWORD	GetDodge			()				{ return m_pType->GetInt(NPCTYPEDATA_DODGE); }
	virtual DWORD	GetMagicDef			();
	virtual	DWORD	GetInterAtkRate		();
	virtual	DWORD	GetIntervalAtkRate	()				{ return m_pType->GetInt(NPCTYPEDATA_ATKSPEED); }
	virtual DWORD	GetPotential		()				{ return (int)m_fPO; }
	virtual int		AdjustExp(IRole* pTarget, int nRawExp, bool bNewbieBonusMsg=false);
	virtual void	AwardBattleExp		(__int64 i64Exp, bool bGemEffect=true, DWORD dwData=0);
	virtual int 	AdjustHitRate		(int nHitRate)	{ IStatus* pStatus = QueryStatus(69); if(pStatus) return ::CutTrail(0, AdjustData(nHitRate, pStatus->GetPower(), 0)); return nHitRate; }
	virtual int 	AdjustAttack		(int nAtk);
	virtual int 	AdjustDefence		(int nDef);
	virtual int 	AdjustMagicAtk		(int nAtk);
	virtual int 	AdjustMagicDef		(int nDef);
	virtual int 	AdjustBowDefence	(int nDef)		{  return nDef; }
	virtual int 	AdjustWeaponDamage	(int nDamage);
	virtual void	SetFightPause		(int nInterval)			{ m_nFightPause = nInterval; }
	void			AdjustFrenzy2Dmg	(int* pPercent);	CNpcType* QueryNpcType() { return m_pType; }
	virtual DWORD	GetLookFace()						{ return m_pType->GetInt(NPCTYPEDATA_LOOKFACE); }
	virtual char	GetLength			()				{ return m_pType->GetInt(NPCTYPEDATA_LENGTH); }
	virtual char	GetFat				()				{ return m_pType->GetInt(NPCTYPEDATA_FAT); }
	virtual int		GetHelmetTypeID		()				{ if(m_pEquip[0]) return m_pEquip[0]->GetInt(ITEMDATA_TYPE); return m_pType->GetInt(NPCTYPEDATA_HELMET_TYPE); }
	virtual int		GetArmorTypeID		()				{ if(m_pEquip[2]) return m_pEquip[2]->GetInt(ITEMDATA_TYPE); return m_pType->GetInt(NPCTYPEDATA_ARMOR_TYPE); }
	virtual int 	GetWeaponRTypeID	()				{ if(m_pEquip[3]) return m_pEquip[3]->GetInt(ITEMDATA_TYPE); return m_pType->GetInt(NPCTYPEDATA_WEAPONR_TYPE); }
	virtual int 	GetWeaponLTypeID	()				{ return m_pType->GetInt(NPCTYPEDATA_WEAPONL_TYPE); }	virtual int GetNecklaceTypeID()	{ if(m_pEquip[1]) return m_pEquip[1]->GetInt(ITEMDATA_TYPE); return 0; }	virtual int GetRingLTypeID()	{ if(m_pEquip[4]) return m_pEquip[4]->GetInt(ITEMDATA_TYPE); return 0; }	virtual int GetShoesTypeID()	{ if(m_pEquip[5]) return m_pEquip[5]->GetInt(ITEMDATA_TYPE); return 0; }
	virtual void	BroadcastRoomMsg(CNetMsg* pMsg, bool bSendSelf = false);
	virtual void	BroadcastRoomMsg(LPCTSTR szMsg, bool bSendSelf = false);
	virtual void	BroadcastMapMsg(CNetMsg* pMsg, bool bSendSelf = false);
	virtual void	BroadcastMapMsg(LPCTSTR szMsg, bool bSendSelf = false);
	virtual bool	SendMsg(CNetMsg* pMsg);
	virtual bool	SendSysMsg(const char* fmt, ...);
	virtual void	OnTimer(time_t tCurr, int* pTimerState);
	virtual DWORD	GetSynID			()				{ return m_pData && m_pData->GetInt(PETDATA_OWNERTYPE)==OWNER_SYN ? m_pData->GetInt(PETDATA_OWNERID) : ID_NONE; }
	virtual DWORD	GetSynRank			()				{ return RANK_NONE; }
	virtual DWORD	GetSynRankShow		()				{ return RANK_NONE; }
	virtual bool	IsSimpleMagicAtk	()				{ return m_pType->GetInt(NPCTYPEDATA_MAGIC_TYPE) != ID_NONE && m_pType->GetInt(NPCTYPEDATA_MAGIC_TYPE) != SIMPLEMAGIC_RECRUIT && m_pType->GetInt(NPCTYPEDATA_MAGIC_HITRATE) !=0; }
	virtual int 	GetSimpleMagicHitRate()				{ return m_pType->GetInt(NPCTYPEDATA_MAGIC_HITRATE); }
	int 			GetRecruitMagicPercent()			{ return m_pType->GetInt(NPCTYPEDATA_MAGIC_HITRATE); }
	virtual CMagic*	QueryMagic()						{ return m_pMagic; }
	virtual DWORD	GetProfession()						{ return m_pType->GetInt(NPCTYPEDATA_PROFESSION); }
public:
	bool	EnterMapGroup();
	bool	LeaveMapGroup();
	virtual bool	SendSelfToBlock();
	bool	SendLeaveFromBlock();
	bool	KickBack();
public:
	void	GetFootPrint	(int& nPosX, int& nPosY);
protected:
	DWORD	m_tFootPrint;
	POINT	m_posFootPrint;
public:
	virtual OBJID	GetID()			{ return m_idNpc; }
	virtual int		GetObjType()	{ return CGameObj::GetObjType(); }
	virtual void	SendShow(IRole* pRole);
public:
	virtual int		GetType			()		{ return m_pType->GetID(); }	virtual int GetMonsterType() { return m_pType->GetInt(NPCTYPEDATA_TYPE); }	virtual void AddCurrLife(int nAddLife, DWORD dwData);	virtual DWORD GetStatus() { return m_dwStatus; }
	virtual bool	IsAlive			();	virtual bool IsDead() { return TestEffect(2); }
	virtual bool	IsTalkEnable	()		{ return m_dwStatus == STATUS_NORMAL; }
	virtual bool	IsMonster		()		{ return IsMonsterID(GetID()) && !IsGuard() && !IsPkKiller(); }
	virtual bool	IsDelThis		()		{ return IsDeleted() && m_tDie.IsTimeOut(); }
	virtual bool	IsVirtuous()			{ return IsGuard() || IsPkKiller(); }
	virtual bool	IsEvil()				{ return ((m_pType->GetInt(NPCTYPEDATA_ATKUSER)&ATKUSER_RIGHTEOUS) == 0 || QueryStatus(STATUS_CRIME)); }
	virtual bool	IsBowman()				{ return CItem::IsBowSort(GetWeaponRTypeID()); }
	virtual bool	IsShieldEquip()			{ return CItem::IsShield(GetWeaponLTypeID()); }
	virtual bool	IsWing()				{ return (m_pType->GetInt(NPCTYPEDATA_ATKUSER)&ATKUSER_WING) != 0; }
	virtual bool	IsSendBlockInfo()		{ return (!IsCallPet() && !IsEudemon()); }
	static	bool	IsMonsterID(OBJID id)	{ return id>=MONSTERID_FIRST && id<=MONSTERID_LAST; }
	bool		IsGuard()			{ return (m_pType->GetInt(NPCTYPEDATA_ATKUSER)&ATKUSER_GUARD) != 0; }	virtual bool IsMonsterTypeFlag() { return ((m_pType->GetInt(NPCTYPEDATA_ATKUSER)>>3)&1) != 0; }
	bool		IsPkKiller()		{ return (m_pType->GetInt(NPCTYPEDATA_ATKUSER)&ATKUSER_PPKER) != 0; }
	bool		IsDeleted()			{ return m_tDie.IsActive(); }
	void		DelMonster(bool bNow=false);
	bool		IsSynPet()				{ return m_idNpc >= PETID_FIRST && m_idNpc <= PETID_LAST; }
	bool		IsSynMonster()			{ return (m_idNpc >= PETID_FIRST && m_idNpc <= PETID_LAST) && !m_pData; }
	bool		IsCallPet()				{ return m_idNpc >= CALLPETID_FIRST && m_idNpc <= CALLPETID_LAST; }
	OBJID		GetMasterID();
	int			GetData()			{ CHECKF(m_pData); return m_pData->GetInt(PETDATA_DATA); }
	OBJID		GetGenID()			{ return m_idGen; }
	bool		IsTaskMonster()		{ return this->GetType() >= TYPE_TASK_MONSTER; }
	bool		IsMagicAtk()			{ return m_pType->GetInt(NPCTYPEDATA_MAGIC_TYPE) != ID_NONE && m_pType->GetInt(NPCTYPEDATA_MAGIC_HITRATE) ==0; } 
	OBJID		GetMagicType()			{ return m_pType->GetInt(NPCTYPEDATA_MAGIC_TYPE); }
	bool		IsMapRoar()				{ return (m_pType->GetInt(NPCTYPEDATA_ATKUSER)&ATKUSER_ROAR) != 0; }
	bool		IsEquality()			{ return (m_pType->GetInt(NPCTYPEDATA_ATKUSER)&ATKUSER_EQUALITY) != 0; }
	bool		IsEudemon()				{ return (m_idNpc >= EUDEMON_ID_FIRST && m_idNpc <= EUDEMON_ID_LAST); }
	static int	GetNameType(int nAtkerLev, int nMonsterLev);	bool	ReleaseLure(OBJID idTrap);	bool	SetLure(OBJID idTrap);	IRole*	QueryGhostRole(IRole* pOwner);	bool ChooseNextLure();	void SetCurrentTrapKill(OBJID idTrap);

public:
	virtual void	SetDir(int nDir)			{ m_nDir = nDir%8; }
	virtual void	SetPose(int nPose)			{ m_nPose=nPose;}

	virtual	void	SetStatus(int nStatus, bool bSynchro=true);
	virtual	void	ClsStatus(int nStatus, bool bSynchro=true);

	virtual bool	AddAttrib(int idxAttr, __int64 i64Data, int nSynchro);
	virtual	void	ProcessOnMove(int nMoveMode);
	virtual void	ProcessAfterMove();
public:

public:
	virtual void	ClrAttackTarget		()									{ SetAttackTarget(NULL); }
	virtual bool	SetAttackTarget(IRole* pTarget);
	virtual bool	AutoSkillAttack(IRole* pTarget, bool bFlag);
	virtual bool	AdditionMagic(int nLifeLost, int nDamage);
	virtual int		Attack(IRole* pTarget, DAMAGE_INFO* pInfo);
	virtual bool	BeAttack(bool bMagic, IRole* pTarget, int nPower, bool bReflectEnable=true);
	virtual bool	MagicAttack(int nType, OBJID idTarget, int x, int y)	{ if (m_pMagic) return m_pMagic->MagicAttack(nType, idTarget, x, y); return false; }
	virtual void	Kill(IRole* pTarget, DWORD dwDieWay);
	virtual void	BeKill(IRole* pRole = NULL);
	virtual bool	IsAtkable(IRole* pTarget, bool bSendHint=false, DWORD dwData=0);
	virtual bool	IsBeAtkable(DWORD dwData);
	virtual int		GetAttackRange(int nTargetSizeAdd)		{ return m_pType->GetInt(NPCTYPEDATA_ATKRANGE)+(GetSizeAdd()+nTargetSizeAdd+1)/2; }
	virtual int		GetSizeAdd()							{ return m_pType->GetInt(NPCTYPEDATA_SIZEADD); }
	virtual	int		GetLuck				()					{ return 0; }
	virtual void	SendDamageMsg(OBJID idTarget, int nDamage, DAMAGE_INFO* pInfo);
	void	ProcessBomb();
	int 	GetDieMode();
	bool	IsInsteadMagic();
	bool	IsImmunity			(IRole* pRole);		

public:
	virtual bool	Freeze(int nSecs);	virtual DWORD GetFidelity() { return 0; }
	virtual int		GetTypeDataByIndex(int nType)	{ CHECKF(nType >= DAMAGE_EARTH && nType <= DAMAGE_WIND); return m_pType->GetInt((NPCTYPEDATA)(nType + NPCTYPEDATA_EARTH_DEF - DAMAGE_EARTH)); }

public:

public:
public:
	void		ClearAllStatus	();
protected:

public:

public:
	bool	Create(PROCESS_ID idProcess, IRecordset* pRes);
	void	SaveInfo();

public:
	CAutoLink<CMonster>&	QueryLink()			{ return m_link; }
protected:
	CAutoLink<CUser>	m_pOwner;
	CAutoLink<CMonster>	m_link;
	CMagicTypeData*		m_pMagicType;
	CTimeOut			m_tMagic;

	CMagic*				m_pMagic;

public:
	DWORD	GetDropMoneyAvg();
	bool	DropMoney	(DWORD dwMoney, OBJID idOwner);
	bool	DropItem	(OBJID idItemType, OBJID idOwner, int nMagic2 = 0, int nMagic3 = 0, int nUserLuck = 0,bool bIsAllowDropUnident=false);	void	DropMoneyByKill(IRole* pAtker);	void	DropExplodeItem(IRole* pKiller, FILE* fpLog);	virtual bool	DropItem(OBJID idItem, int x, int y);

protected:
	CPetData*	m_pData;

protected:
	public:	bool	CanEquipItem(CItem* pItem, int nPos);	bool	EquipItem(CItem* pItem, int nPos, bool bSynchro);	CItem*	UnEquip(int nPos);	CItem**	GetEquipPtr(int nPos);	CItem**	QueryEquipPtr(int nPos);	virtual CItem*	GetEquipItemByPos(int nPosition);	protected:

protected:
	OBJID		m_idNpc;
	DWORD		m_dwStatus;
	DWORD		m_dwPart7[3];
	int			m_nPose;

	int			m_nCurrLife;
	int			m_nCurrMana;

	float		m_fPO;
	DWORD		m_dwMaskData;
	OBJID		m_idBeauty;	DWORD	m_dwBeautyInterval;	DWORD	m_tBeautyStart;
public:
	DWORD	GetMaskData()		{ return m_dwMaskData; }
	void	SetMaskData(DWORD dwMask)		{ m_dwMaskData = dwMask; }
	void	AddMaskData(DWORD dwMask)		{ m_dwMaskData |= dwMask; }
	void	ClsMaskData(DWORD dwMask)		{ m_dwMaskData &= ~dwMask; }

public:
	bool DropTrap(TRAP_INFO &trapInfo, UINT ulLifePeriod, DWORD dwData);

protected:

protected:

	CItem*		m_pEquip[6];

protected:
	CBattleSystem*		m_pBattleSystem;
	CTimeOutMS			m_tFight;
	int					m_nFightPause;

	CTimeOut			m_tSorbReflect;
	int					m_nTotalDamage;

	int					m_nKillNum;
	int					m_nKillNum4Potential;

protected:
	CNpcType*	m_pType;

protected:
	CTimeOut	m_tDie;
	auto_long	m_bLeaveMap;
	bool		m_bDecRole;

protected:
	CTimeOut	m_tAddLife;
	CTimeOut	m_tIncLife;
	OBJID		m_idGen;
	typedef std::set<OBJID>	SET_LURETRAP;	SET_LURETRAP	m_setLureTrap;
	OBJID		m_idCurrentTrapKill;
public:
	CDropRule_1*	QueryDropRule1()		{ CHECKF(m_pDropRule1); return m_pDropRule1; }
protected:
	CDropRule_1*	m_pDropRule1;

	MYHEAP_DECLARATION(s_heap)
};

#endif
