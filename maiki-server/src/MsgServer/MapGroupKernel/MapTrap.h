#if !defined(AFX_MAPTRAP_H__1A117AC2_A313_4179_8F93_3D308C29F0EB__INCLUDED_)
#define AFX_MAPTRAP_H__1A117AC2_A313_4179_8F93_3D308C29F0EB__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <windows.h>
#include "common.h"
#include "gameObj.h"
#include "define.h"
#include "Role.h"
#include "mycom.h"
#include "i_mydb.h"
#include "timeout.h"
#include "GameData.h"
#include "T_SingleMap2.h"
#include "gameMap.h"
#include "UserTable.h"
#include "autolink.h"

struct TRAP_INFO
{
	OBJID		id;
	USHORT		usType;
	USHORT		usLook;
	OBJID		idOwner;
	OBJID		idMap;
	USHORT		usPosX;
	USHORT		usPosY;
	DWORD		dwPart4;
};
enum TRAPDATA
{
	TRAPDATA_ID_=0,
	TRAPDATA_TYPE=1,
	TRAPDATA_LOOK,
	TRAPDATA_OWNERID,
	TRAPDATA_MAPID,
	TRAPDATA_POS_X,
	TRAPDATA_POS_Y,
	TRAPDATA_DATA,
};

enum TRAP_SORT
{
	TRAPSORT_SYSTRAP	=1,
	TRAPSORT_TRAPSORT_	=10,

	TRAPSORT_FIREWALL	=10,	TRAPSORT_DOMAIN		=11,
};

enum ATK_MODE
{
	ATKMODE_USER		= 1,
	ATKMODE_MONSTER		= 2,
	ATKMODE_NOATTACK	= 4,
};

class CMapTrap : public CGameObj, public CRole
{
	COM_STYLE(CMapTrap)
protected:
	CMapTrap();
	virtual ~CMapTrap();
	bool	Init(PROCESS_ID idProcess);

public:	bool	IsTeamSort();	DWORD	GetLifePeriod()	{ return m_dwLifePeriod; }	void	SetBlastRange(DWORD dwRange)	{ m_dwBlastRange = dwRange; }
	static CMapTrap* CreateNew(PROCESS_ID idProcess, TRAP_INFO* pInfo, IRole* pUser=NULL);	DWORD GetOwnerLev() { return m_dwOwnerLev; }	void StartPart6(int nMilliSecs) { m_tPart6.Startup(nMilliSecs); }
	static CMapTrap* CreateNew(PROCESS_ID idProcess, IRecord* pRes);

	IRole*			QueryRole()									{ return (IRole*)this; }
	virtual		bool		FindAroundObj	(OBJID idObjType, OBJID idObj, void** pp)
																{ return GetMap()->QueryObj(GetPosX(), GetPosY(), idObjType, idObj, pp); }
public:
	virtual OBJID	GetID()										{ return m_info.id; }
	virtual int 	GetObjType()								{ return CGameObj::GetObjType(); }
	virtual int		GetPosX()									{ return m_info.usPosX; }
	virtual int		GetPosY()									{ return m_info.usPosY; }
	virtual void	SendShow(IRole* pRole);

public:
	virtual LPCTSTR	GetName				()						{ return "trap"; }

	virtual DWORD	GetLookFace			()						{ return m_info.usLook; }
	virtual DWORD	GetHair				()						{ return 0; }
	virtual int 	GetDir				()						{ return GetLookFace() % MAX_DIRSIZE; }
	virtual int 	GetPose				()						{ return 0; }
	virtual DWORD	GetLev				()						{ return m_pType->GetInt(TRAPTYPEDATA_LEVEL); }
	virtual DWORD	GetLevTotal			(DWORD dwFlags)			{ return GetLev(); }
	virtual DWORD	GetMinAtk			();
	virtual DWORD	GetMaxAtk			();
	virtual DWORD	GetMgcMinAtk			()						{ return m_pType->GetInt(TRAPTYPEDATA_ATK_MIN); }
	virtual DWORD	GetMgcMaxAtk			()						{ return m_pType->GetInt(TRAPTYPEDATA_ATK_MAX); }
	virtual DWORD	GetAttack			()						{ return GetMinAtk() + ::RandGet(GetMaxAtk()-GetMinAtk()); }
	virtual DWORD	GetAtkHitRate		()						{ return 100; }

	virtual DWORD	GetDex				()						{ return m_pType->GetInt(TRAPTYPEDATA_DEX); }
	virtual DWORD	GetDexterity		()						{ return m_pType->GetInt(TRAPTYPEDATA_DEX); }

	virtual	DWORD	GetInterAtkRate		()						{ return m_pType->GetInt(TRAPTYPEDATA_SPEED); }
	virtual DWORD	GetIntervalAtkRate	()						{ return m_pType->GetInt(TRAPTYPEDATA_SPEED); }

	virtual bool	IsSimpleMagicAtk	()						{ return m_pType->GetInt(TRAPTYPEDATA_MAGICTYPE) != 0; }
	virtual int 	GetSimpleMagicHitRate()						{ return m_pType->GetInt(TRAPTYPEDATA_MAGICHITRATE); }

public:
	virtual bool	IsAlive				()						{ return !m_bDie; }
	virtual bool	IsDelThis			()						{ return m_bDie; }

	virtual bool	QueryObj(OBJID idObjType, void** ppv)		{ if(idObjType==OBJ_TRAP) return *ppv=this,true; return *ppv=NULL,false; }
	virtual bool	QueryRole(void** ppv)						{ return *ppv=QueryRole(),true; }
	virtual CUser*	QueryOwnerUser		()						{ return NULL; }

public:
	virtual void	SetDir				(int nDir)							{}
	virtual void	SetPose				(int nPose)							{}
	virtual	void	SetStatus			(int nStatus, bool bSynchro=true)	{}
	virtual	void	ClsStatus			(int nStatus, bool bSynchro=true)	{}
	virtual bool	AddAttrib			(int idxAttr, __int64 i64Data, int bSynchro, DWORD* pdwDirty = NULL)	{ return false; }
	virtual void	ProcessOnMove		(int nMoveMode)						{ ASSERT(!"move"); }

	virtual	IStatus*	QueryStatus(OBJID idType)							{ return NULL; }

	virtual int 	AdjustDodge			(int nDodge)						{ return nDodge; }

	virtual void	SaveInfo	();
	
public:
	virtual void	BroadcastRoomMsg(CNetMsg* pMsg, bool bSendSelf = false);
	virtual void	BroadcastRoomMsg(LPCTSTR szMsg, bool bSendSelf = false);
	virtual void	OnTimer(time_t tCurr, int* pTimerState);

public:
	virtual bool	MoveToward(int nDir)									{ return 0; }
	virtual void	TransPos(int nPosX, int nPosY)							{ ASSERT(!"error"); }
	virtual void	JumpPos(int nPosX, int nPosY)							{ ASSERT(!"error"); }
	virtual bool	SyncTrackTo(int nPosX, int nPosY, int nDir, DWORD dwAction)		{ return 0; }
	virtual void	GetFootPrint	(int& nPosX, int& nPosY)				{ nPosX = GetPosX(); nPosY = GetPosY(); }

public:
	virtual void	ClrAttackTarget		()									{}
	virtual bool	SetAttackTarget(IRole* pTarget)							{ return true; }
	virtual bool	AutoSkillAttack(IRole* pTarget, bool bFlag)							{ return false; }
	virtual bool	AdditionMagic(int nLifeLost, int nDamage)				{ return false; }
	virtual int		Attack(IRole* pTarget, DAMAGE_INFO* pInfo);
	virtual bool	BeAttack(bool bMagic, IRole* pTarget, int nPower, bool bReflectEnable=true);
	virtual bool	MagicAttack(int nType, OBJID idTarget, int x, int y);
	virtual void	Kill(IRole* pTarget, DWORD dwDieWay);
	virtual void	BeKill(IRole* pTarget = NULL)							{ ASSERT(!"error"); }
	virtual bool	IsAtkable(IRole* pTarget, bool bSendHint=false, DWORD dwData=0);
	virtual bool	IsBeAtkable(DWORD dwData)											{ return false; }
	virtual int		GetAttackRange(int nTargetSizeAdd)						{ return 999; }
	virtual int		GetSizeAdd()											{ return 0; }
	virtual	int		GetLuck()												{ return 0; }
	virtual void	SendDamageMsg(OBJID idTarget, int nDamage, DAMAGE_INFO* pInfo);

public:
	bool			IsDeleted()							{ return m_bDie; }
	bool			IsTrapSort()						{ return m_pType->GetInt(TRAPTYPEDATA_SORT) < TRAPSORT_TRAPSORT_; }
	bool			IsAutoSort()						{ return !IsTrapSort(); }		int		GetSort()		{ return m_pType->GetInt(TRAPTYPEDATA_SORT); }
	static bool		IsDynaTrapID(OBJID id)				{ return id>=MAGICTRAPID_FIRST && id<=MAGICTRAPID_LAST; }
	int				GetType()							{ return m_info.usType; }

public:
	void SetLifePeriod(UINT ulLifePeriod);
	bool	DelTrap();
	void	TrapAttack(IRole* pTarget);
protected:
	int		ProcessDomain();	int		ProcessLure();

protected:
	int		ProcessFireWall();	bool	IsFriendRole(IRole* pRole);	bool	IsEnemyRole(IRole* pRole);	bool	IsMagicTarget(IRole* pRole);
public:	virtual CMagic*	QueryMagic()									{ CHECKF(m_pMagic); return m_pMagic; }
protected:
	TRAP_INFO		m_info;
	CTimeOutMS		m_tFight;
	CTimeOut		m_tLifePeriod;
	CTimeOutMS		m_tPart6;
	bool			m_bDie;
	int				m_nTimes;

	OBJID			m_idUser;
	CTrapTypeData*	m_pType;
	CMagicTypeData*	m_pMagicType;
	CBattleSystem*	m_pBattleSystem;
	std::vector<OBJID>	m_setRole;
	CMagic*			m_pMagic;
	DWORD			m_dwLifePeriod;
	DWORD			m_dwPower;
	DWORD			m_dwBlastRange;
	DWORD			m_dwOwnerLev;

	MYHEAP_DECLARATION(s_heap)
};

#endif
