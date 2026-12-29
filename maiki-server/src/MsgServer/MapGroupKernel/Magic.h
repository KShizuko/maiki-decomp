#if !defined(AFX_MAGIC_H__B2689767_419D_487F_B0F9_FBB04C4619AA__INCLUDED_)
#define AFX_MAGIC_H__B2689767_419D_487F_B0F9_FBB04C4619AA__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "define.h"
#include "GameObj.h"
#include "GameData.h"
#include "UserTable.h"
#include "MagicType.h"
#include "T_SingleObjSet2.h"
#include "Myheap.h"
#include "MagicData.h"
#include "ItemData.h"
#pragma warning(disable:4786)
#include <vector>
#include <set>
#include "MsgMagicIntone.h"

char	szMagicTable[];

enum {
		MAGICSORT_ATTACK			= 1,
		MAGICSORT_RECRUIT			= 2,
		MAGICSORT_CROSS				= 3,
		MAGICSORT_FAN				= 4,
		MAGICSORT_BOMB				= 5,
		MAGICSORT_ATTACHSTATUS		= 6,
		MAGICSORT_DETACHSTATUS		= 7,
		MAGICSORT_SQUARE			= 8,
		MAGICSORT_JUMPATTACK		= 9,
		MAGICSORT_RANDOMTRANS		= 10,
		MAGICSORT_DISPATCHXP		= 11,
		MAGICSORT_COLLIDE			= 12,
		MAGICSORT_SERIALCUT			= 13,
		MAGICSORT_LINE				= 14,
		MAGICSORT_ATKRANGE			= 15,
		MAGICSORT_ATKSTATUS			= 16,
		MAGICSORT_CALLTEAMMEMBER	= 17,
		MAGICSORT_RECORDTRANSSPELL	= 18,
		MAGICSORT_TRANSFORM			= 19,
		MAGICSORT_ADDMANA			= 20,
		MAGICSORT_LAYTRAP			= 21,
		MAGICSORT_DANCE				= 22,
		MAGICSORT_CALLPET			= 23,
		MAGICSORT_VAMPIRE			= 24,
		MAGICSORT_INSTEAD			= 25,
		MAGICSORT_DECLIFE			= 26,
		MAGICSORT_GROUNDSTING		= 27,
		MAGICSORT_REBORN			= 28,
		MAGICSORT_TEAM_MAGIC		= 29,
		MAGICSORT_BOMB_LOCKALL		= 30,
		MAGICSORT_SORB_SOUL			= 31,
		MAGICSORT_STEAL				= 32,
		MAGICSORT_LINE_PENETRABLE	= 33,

		MAGICSORT_BLAST_THUNDER			= 34,
		MAGICSORT_MULTI_ATTACHSTATUS	= 35,
		MAGICSORT_MULTI_DETACHSTATUS	= 36,
		MAGICSORT_MULTI_CURE			= 37,
		MAGICSORT_STEAL_MONEY			= 38,
		MAGICSORT_KO					= 39,
		MAGICSORT_ESCAPE				= 40,
};
enum { MAGICSORT_SELF_STATUS = 42, MAGICSORT_DASH_ATTACK = 43, MAGICSORT_ATTACK_DEF = 60, MAGICSORT_LIFE_LINE = 61, MAGICSORT_TRANS_NEAR = 62, MAGICSORT_SOUL_GHOST = 63, MAGICSORT_MULTI_HIT = 65, MAGICSORT_COMBINE_ATTACK = 66, MAGICSORT_BITE = 67, MAGICSORT_PROF_ATTACH = 69, MAGICSORT_REBORN_ALL = 70, MAGICSORT_OFFICIAL_SEAL = 71, MAGICSORT_OFFICIAL_ATTACH = 72, MAGICSORT_OFFICIAL_UNMOUNT = 73, MAGICSORT_RECT = 74, MAGICSORT_OFFICIAL_LIMIT = 75, MAGICSORT_OFFICIAL_DELAY = 76, MAGICSORT_EVOCATOR = 77 };

const int	WEAPONMAGIC_OFFSET				= 10000;
const int	WEAPONMAGIC_MIN					= WEAPONMAGIC_OFFSET;
const int	WEAPONMAGIC_MAX					= WEAPONMAGIC_OFFSET+256;
const int	WEAPONMAGIC_LEVEL	= 0;
const int	WEAPONR_MAGICID		= 4200000001;
const int	WEAPONL_MAGICID		= 4200000002;

const int	MAGICDAMAGE_ALT					= 26;
const int	AUTOLEVELUP_EXP					= -1;
const int	DISABLELEVELUP_EXP				= 0;
const int	AUTOMAGICLEVEL_PER_USERLEVEL	= 10;
const int	USERLEVELS_PER_MAGICLEVEL		= 10;

const int	KILLBONUS_PERCENT				= 5;
const int	HAVETUTORBONUS_PERCENT			= 10;
const int	WITHTUTORBONUS_PERCENT			= 20;

const int	MAGIC_DELAY						= 1000;
const int	MAGIC_DECDELAY_PER_LEVEL		= 100;
const int	RANDOMTRANS_TRY_TIMES			= 10;
const int	DISPATCHXP_NUMBER				= 20;
const int	COLLIDE_POWER_PERCENT			= 80;
const int	COLLIDE_SHIELD_DURABILITY		= 3;
const int	LINE_WEAPON_DURABILITY			= 2;
const int	MAX_SERIALCUTSIZE				= 10;
const int	AWARDEXP_BY_TIMES				= 1;
const int	AUTO_MAGIC_DELAY_PERCENT		= 150;
const int	BOW_SUBTYPE						= 500;
const int	POISON_MAGIC_TYPE				= 1501;	const int MAGICTYPE_POISON = 1501;	const int MAGICTYPE_HEAL = 1502;	const int MAGICTYPE_DETACH_BADLY_STATUS = 1503;
const int	DEFAULT_MAGIC_FAN				= 120;

const int	MAGIC_KO_LIFE_PERCENT			= 15;
const int	MAGIC_ESCAPE_LIFE_PERCENT		= 15;

typedef	CGameData<MAGICDATA, szMagicTable, szID>	CMagicDataBase;
class	CMagicData : public IMagicData
{
protected:
	CMagicData()			{ m_pData = NULL; }
	virtual ~CMagicData();
public:
	static IMagicData* CreateNew()		{ return new CMagicData; }
	virtual void	ReleaseByOwner()	{ delete this; }
	virtual bool	Create(IRecordset* pRecordset);
	virtual bool	Create(IRecordset* pDefaultRecord, OBJID idNewKey);
	virtual bool	Create(ST_MAGIC_DATA* pMagicData);
	virtual int		GetInt(MAGICDATA nDataName);
	virtual void	SetInt(MAGICDATA idx, int nData);
	virtual bool	FindType();

	virtual OBJID	GetID()				{ CHECKF(m_pData); return m_pData->GetID(); }
	virtual bool	Update()			{ CHECKF(m_pData); return m_pData->Update(); }
	virtual void	ClearUpdateFlags()	{ CHECK(m_pData); m_pData->ClearUpdateFlags(); }
	virtual OBJID	InsertRecord()		{ CHECKF(m_pData); return m_pData->InsertRecord(); }
	virtual bool	DeleteRecord()		{ CHECKF(m_pData); return m_pData->DeleteRecord(); }
		
protected:
	CMagicDataBase*	m_pData;

protected:
	MYHEAP_DECLARATION(s_heap)
};

typedef	ISingleObjSet2<IMagicData>		IMagicSet;
typedef	CSingleObjSet2<IMagicData>		CMagicSet;

struct MagicInfoStruct
{
	OBJID	id;
	OBJID	idOwner;
	int		nType;
	int		nLevel;
	DWORD	dwExp;
};

enum
{
	TYPE_MAGIC		= 0,
	TYPE_XPSKILL	= 1,
	TYPE_KONGFU		= 2,
};

enum
{
	MAGICSTATE_NONE		= 0,
	MAGICSTATE_INTONE	= 1,
	MAGICSTATE_LAUNCH	= 2,
	MAGICSTATE_DELAY	= 3,
};

enum AUTO_ACTIVE{
	AUTOACTIVE_KILL			= 0x01,
	AUTOACTIVE_FOREVER		= 0x02,
	AUTOACTIVE_RANDOM		= 0x04,
	AUTOACTIVE_HIDDEN		= 0x08,
	AUTOACTIVE_EXPDISABLE	= 0x10,
};

enum THROW_WEAPON{
	THROW_WERPONR_TARGET			= 1,
};

inline bool		IsWeaponMagic(int nType)			{ return nType >= WEAPONMAGIC_MIN && nType < WEAPONMAGIC_MAX; }
inline int		MagicType(int idx)					{ int nType = idx + WEAPONMAGIC_OFFSET; CHECKF(IsWeaponMagic(nType)); return nType; }
inline OBJID	POSITION2MAGIC_ID(int nPosition)	{ if(nPosition == ITEMPOSITION_WEAPONR) return WEAPONR_MAGICID; else return WEAPONL_MAGICID; }
void	DDALine(int x0, int y0, int x1, int y1, int nRange, vector<POINT>& vctPoint);
class CUser;	struct DAMAGE_INFO;
class CMagic
{
protected:
	CMagic(PROCESS_ID idProcess, IRole* pRole);
	virtual ~CMagic();

private:
	CMagic() { m_bAutoAttack = false;}

public:
	static CMagic* CreateNew(PROCESS_ID idProcess, IRole* pRole);
	ULONG	ReleaseByOwner()	{ delete this; return 0; }
	void	OnTimer(DWORD tCurr);

public:
	bool	CreateAll();	bool	CreateAll(IRecordset* pRes);
	bool	SendInfoToClient(IRole* pTarget);	bool	SendInfoToClient()	{ return SendInfoToClient(m_pOwner); }

public:
	bool	SaveInfo();
	bool	GetInfoByIndex(MagicInfoStruct* pInfo, int idx);
	bool	AppendMagic(const MagicInfoStruct* pInfo);

public:
	IMagicSet*	QuerySet()		{ CHECKF(m_setData); return m_setData; }
	bool		MagicAttack(int nType, OBJID idTarget, int x, int y, UCHAR ucAutoActive = 0, BOOL bByOwnerUser = false, bool bTemp = false);
	bool		AbortMagic(bool bSynchro=false);
	void		OwnerUpLevel(int nOwnerLev);

	bool		AutoLearnMagic();

	bool		UserKillTarget(IRole* pTarget);
	bool		AutoAttackTarget(IRole* pTarget, bool bAutoActive20 = false);
	IMagicData*	FindMagic(int nType);
	int			GetExtendAtkRange	(CItem* pWeaponR, CItem* pWeaponL);
	bool		AwardExp(int nType, int nBattleExp, int nExp);
	bool		AwardExp(int nExp, bool bIgnoreFlag=false);
	void		BreakAutoAttack();
	void		DebugReloadAll(){
					for(int i = 0; i < m_setData->GetAmount(); i++)
						m_setData->GetObjByIndex(i)->FindType();
				}

	bool		IsIntone()		{ return m_nMagicState == MAGICSTATE_INTONE; }
	bool		IsInLaunch()	{ return m_nMagicState == MAGICSTATE_LAUNCH; }
	bool		IsActive()		{ return (m_nMagicState != MAGICSTATE_NONE); }

public:
	static CMagicTypeData*	FindMagicType(int nType, int nLevel);
	static int	GetMaxMagicLevel(int nType);

public:
	static bool	UnionMagicAttack(CUser* pUser, int nType, int nMagic1, int nMagic2, int nMagic3, OBJID idTarget, int x, int y, bool bLaunch);
protected:
	bool		ProcessGroupAttack(int nType, OBJID idTarget, int x, int y, UCHAR ucAutoActive);
	bool		UnionIntone(CUser* pUser, int nType);
	bool		UnionIntonePos(CUser* pUser, int nType);
	static POINT	DecodeUnionPos(DWORD dwInfo);
	bool		UnionAttackRandom(CUser* pUser, int nType);
	IRole*		GetUnionRandomTarget(POINT& pos);
	bool		UnionAttackEach(CUser* pUser, int nType);
	bool		UnionAttackTarget(CUser* pUser, int nType, OBJID idTarget, int x, int y, UCHAR ucAutoActive);

protected:
	bool		AwardExpOfLife(IRole* pRole, int nLoseLife, BOOL bMagicRecruit=false);
	bool		IsExpTarget(IRole* pAtker, IRole* pTarget);
	void		ProcessTargetDie(IRole* pTarget);
	bool		AwardUplevtime(int nUplevtime);
	void		ShowMiss();
	bool		IsAreaMagic(IMagicData* pData);
	int			Attack(int nType, IRole* pRole);
	int			Attack(int nType, int x, int y);
	int			Launch();
	bool		UpLevel(bool bSynchro = true);
	bool		CheckCondition(IMagicData* pData, OBJID idTarget, int x, int y);
	bool		CheckCrime(const vector<IRole*>* pSet);
	bool		CheckCrime(IRole* pRole);

	bool		LockTarget(bool bLock);
	void		SetTraceTarget(IRole* pTarget);
	bool		AdjustPosByTrack(int nStepIndex, bool bAtkerPenetrable=false, bool bTargetPenetrable=false);

	bool		CheckProfession(DWORD dwProf, DWORD dwNeedProf);

public:
	bool		AwardSkillUplevtime(int nType, int nUplevtime);
	IMagicData*	FindTempMagic(int nType);
	OBJID		AddTempMagic(int nType, int nLevel);
	bool		DelTempMagic(int nType);
	DAMAGE_INFO*	GetDmgInfo(DAMAGE_INFO* pInfo);
	int			GetMgcAtkDistance(IMagicData* pData);
	bool		IsMagicFlag(IMagicData* pData, int nIndex);
	bool		HaveFlag1Magic();
	int			GetMagicKindMask(int nUseXp, int nTrackID);
	int			GetLevDiffPercent(CUser* pUser, IRole* pTarget);

protected:
	int			CheckAwardExpEnable(DWORD dwProf);

public:
	enum { HIT_BY_MAGIC, HIT_BY_WEAPON, HIT_BY_ITEM };
	bool		IsImmunity(IRole* pRole, int nData);
	int			HitByMagic();
	bool		HitByWeapon();
	int			GetDieMode();
	bool		IsKeepBow()						{ return false; }
	int			GetPower(int nStepIndex = -1);

public:
	bool		CheckType(int nType);
	bool		CheckLevel(int nType, int nLevel);
	bool		UpLevelByTask(int nType);

public:
	void		ResetDelay();
	OBJID		LearnMagic(int nType, int nLevel=0, bool bSaveMagic=true, bool bSynchro=true);
	bool		UnlearnMagic(int nType, bool bDrop, bool bSynchro=true);
	bool		EquipWeaponMagic(OBJID idMagic, int nType, int nLevel);
	bool		UnequipWeaponMagic(OBJID idMagic);

public:
	bool		AddOwnTrap(OBJID idTrap);
	bool		DelOwnTrap(OBJID idTrap);

protected:
	bool		ProcessAttack(bool bFlag);
	bool		ProcessAtkStatus();
	bool		ProcessRecruit();
	bool		ProcessCross();
	bool		ProcessLine();
	bool		ProcessFan();
	bool		ProcessBomb();
	bool		ProcessBombLockAll();
	bool		ProcessSquare();
	bool		ProcessAttach();
	bool		ProcessDetach();
	bool		ProcessJumpAttackFaild(int x, int y);
	bool		ProcessJumpAtk();
	bool		ProcessRandomTrans();
	bool		ProcessDispatchXP();
	bool		ProcessCollideFail(int x, int y, int nDir);
	bool		ProcessCollide();
	bool		ProcessSerialCut();
	bool		ProcessCallTeamMember();
	bool		ProcessRecordTransSpell();
	bool		ProcessTransform();
	bool		ProcessAddMana();
	bool		ProcessLayTrap();
	bool		ProcessCallPet();
	bool		ProcessDecLife();
	bool		ProcessGroundSting();
	bool		ProcessReborn();
	bool		ProcessSorbSoul();
	bool		ProcessSteal();

	bool		ProcessBlastThunder();
	bool		ProcessMultiAttach();
	bool		ProcessMultiDetach();
	bool		ProcessMultiCure();
	bool		ProcessStealMoney();
	bool		ProcessKO();
	bool		ProcessEscape();
	bool		ProcessSelfStatus();	bool ProcessDashAttack();	bool ProcessLifeLine();	bool ProcessTransNear();	bool ProcessSoulGhost();	bool ProcessMultiHit();	bool ProcessCombineAttack();	bool ProcessBite();	bool ProcessProfAttach();
	bool		ProcessRebornAll();	bool ProcessOfficialSeal();	bool ProcessOfficialAttach();	bool ProcessOfficialUnmount();	bool ProcessRect();	bool ProcessOfficialLimit();	bool ProcessOfficialDelay();	bool ProcessEvocator();
	bool		AttackMonster(IRole* pTarget);	bool AttackCombineUser(CUser* pAtkUser, CUser* pTarUser, IRole* pOriTarget);

	typedef std::vector<IRole*>	ROLE_SET;
	enum { LOCK_NONE, LOCK_ONE, LOCK_ALL };
	bool		CollectTargetSet_Bomb(ROLE_SET& setRole, POINT& pos, int nLockType=LOCK_NONE);
	bool		CollectTargetSet_Team(ROLE_SET& setRole);
	bool		CollectTargetSet_Bomb6(ROLE_SET& setRole, POINT& pos);
	void		ExpandCombine(ROLE_SET& setOut, ROLE_SET* pSetIn, int nCombine);
	void		AddRoleAt(ROLE_SET& setRole, int x, int y);	CUser* GetXpFullUser(IRole* pRole);	void CountMonsterKill(IRole* pTarget, int nPower, int* pKillCount, int* pFullKillCount);	void SendXpKillCount(CUser* pUser, int nKillCount, int nFullKillCount);
	bool		CollectRect(ROLE_SET* pSetRole, POINT* pFrom, POINT* pTo, int nRange, int nHalfWidth);
public:	static void	Rotate(LONG* pX, LONG* pY, double dAngle);
protected:

protected:
	static OBJID	SpawnMagicID()						{ return InterlockedIncrement(&m_lockNextID); }

protected:
	bool			m_bTempMagic;
	IMagicSet*		m_setTempMagic;
	IMagicSet*		m_setData;

protected:
	IMagicData*		m_pMagic;
	OBJID			m_idTarget;
	POINT			m_pos;
	int				m_nData;
	bool			m_bAutoAttack;
	int				m_nRawDelay;
	int				m_nDelay;

	int				m_nMagicState;

	CTimeOutMS		m_tIntone;
	CTimeOutMS		m_tApply;
	int				m_nApplyTimes;
	CTimeOutMS		m_tDelay;

	vector<OBJID>	m_setTargetLocked;
	bool			m_bTargetLocked;
	vector<EudemonPos_ST>	m_setUnionPos;

private:
	OBJID			m_cheatTargetID;
	int				m_cheatCount;

public:
	BOOL HaveXpMagic();

protected:
	PROCESS_ID		m_idProcess;
	IRole*			m_pOwner;
	set<OBJID>		m_setOwnTrap;
	DWORD			m_dwAcupointTime;
	static long		m_lockNextID;
	MYHEAP_DECLARATION(s_heap)
};

#endif
