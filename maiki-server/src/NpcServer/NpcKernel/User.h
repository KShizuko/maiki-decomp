#if !defined(AFX_USER_H__0B50AF5C_138D_4DE4_A117_D461318A495B__INCLUDED_)
#define AFX_USER_H__0B50AF5C_138D_4DE4_A117_D461318A495B__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "GameObj.h"
#include "define.h"
#include "Npc.h"
#include "I_Role.h"
#include "TimeOut.h"
#include "MyHeap.h"
#include "GameLogicFunc.h"

const int	PLAYERACTIVE_SECS		= 30;
const int	MASK_CHANGELOOK			= 10000000;

struct ST_USERINFO
{
		OBJID			id;
		NAMESTR			szName;
		DWORD			dwLookFace;
		USHORT			usHair;
		EFFECT_SET		setEffect;

		DWORD			dwHelmetType;
		DWORD			dwArmorType;
		DWORD			dwWeaponRType;
		DWORD			dwWeaponLType;
		DWORD			dwMountType;
		DWORD			dwMantleType;

		DWORD			dwMedalSelect;
		OBJID			idSyn;
		UCHAR			nRank;

		USHORT			usPosX, usPosY;
		UCHAR			ucDir;
		UCHAR			ucPose;

		UCHAR			ucSizeAdd;
};

enum { POSE_STAND=0, };
class CUser : public CGameObj, IRole
{
public:
	CUser();
	virtual ~CUser();
	static CUser*	CreateNew()		{ return new CUser; }
	bool	Create(ST_USERINFO* pInfo, OBJID idMap);
	void	UpdateInfo(ST_USERINFO* pInfo, OBJID idMap);
	ULONG	ReleaseByOwner()		{ delete this; return 0; }
	IRole*	QueryRole()				{ return (IRole*)this; }
	IRoleAttr*	QueryRoleAttr()		{ return static_cast<IRoleAttr*>(this); }
	virtual CAutoLink<IRole>&	QueryLink(const CAutoLink<IRole>&)				{ return m_lnkThis; }
	template<TYPENAME T>
		T*		QueryInterface(T** ppT)								{ if(ppT) *ppT = this; return this; }
	virtual void*	QueryInterface(int id, void** ppT)				{ void* p=NULL; if(id==GUID_OF(CUser)) p=this; if(ppT) *ppT=p; return p; }
	void		OnTimer();

public:
	OBJID		GetID()			{ return m_Info.id; }
	LPCTSTR		GetName()		{ return m_Info.szName; }
	DWORD		GetLookFace()	{ return m_Info.dwLookFace; }
	virtual EFFECT_SET*	GetEffect(EFFECT_SET* pOut)	{ if(pOut) *pOut = m_Info.setEffect; return &m_Info.setEffect; }
	virtual bool	TestEffect(int nEffect)		{ return ::TestEffect(m_Info.setEffect, nEffect); }

	DWORD		GetHelmetType()	{ return m_Info.dwHelmetType; }
	DWORD		GetArmorType()	{ return m_Info.dwArmorType; }
	DWORD		GetWeaponRType()	{ return m_Info.dwWeaponRType; }
	DWORD		GetWeaponLType()	{ return m_Info.dwWeaponLType; }
	DWORD		GetMountType()	{ return m_Info.dwMountType; }

	DWORD		GetMedalSelect()	{ return m_Info.dwMedalSelect; }
	OBJID		GetSynID()		{ return m_Info.idSyn; }

	OBJID		GetMapID();
	int			GetPosX()		{ return m_Info.usPosX; }
	int			GetPosY()		{ return m_Info.usPosY; }
	int			GetHair()		{ return m_Info.usHair; }
	int			GetDir()		{ return m_Info.ucDir; }
	int			GetPose()		{ return m_Info.ucPose; }
	int			GetAttackRange(int nSizeAdd); 
	int			GetSizeAdd()	{ return m_Info.ucSizeAdd; }
	bool		IsInvalidPos()	{ return m_bInvalidPos; }

public:
	bool		IsAlive()		{ return !TestEffect(KEEPEFFECT_DIE); }
	bool		IsFarWeapen()	{ return GetWeaponLType() != ID_NONE; }
	bool		IsVirtuous()	{ return !TestEffect(KEEPEFFECT_DEEPRED); }
	bool		IsPker()		{ return TestEffect(KEEPEFFECT_DEEPRED); }
	bool		IsEvil()		{ return TestEffect(KEEPEFFECT_DEEPRED) || TestEffect(KEEPEFFECT_CRIME); }
	bool		IsRighteous()	{ return !TestEffect(KEEPEFFECT_DEEPRED); }
	bool		IsCrime()		{ return TestEffect(KEEPEFFECT_CRIME); }
	bool		IsLurker()		{ return TestEffect(KEEPEFFECT_LURKER) || TestEffect(KEEPEFFECT_HIDDEN); }
	bool		IsEffectState()	{ return TestEffect(KEEPEFFECT_SLOWDONE2) || TestEffect(KEEPEFFECT_EFFECT70); }
	bool		IsBlockNpc()	{ return !TestEffect(KEEPEFFECT_NOT_BLOCKNPC); }
	bool		IsWing()		{ return false; }
	bool		IsTeamLeader()	{ return TestEffect(KEEPEFFECT_TEAMLEADER); }
	CGameMap*	GetMap()		{ return m_pMap; }

public:
	void		SetEffect(const EFFECT_SET& setEffect);
	void		SetDir(int nDir)			{ m_Info.ucDir	= nDir; }
	void		SetPose(int nPose)			{ m_Info.ucPose	= nPose; }
	bool		SetPos(int uPosX, int nPosY);
	void		FlyMap(OBJID idMap, int nPosX, int nPosY);
	bool		MoveForward(int nDir);
	void		JumpPos(int nPosX, int nPosY, int nDir);
	void		SetSizeAdd(int nSizeAdd);

public:
	void		SetLife(int nLife)				{}
	void		SetPower(int nPower)			{}

public:
	int			Distance(int x, int y)		{ return __max(abs(x-GetPosX()), abs(y-GetPosY())); }

protected:
	bool		m_bInvalidPos;
	CGameMap*	m_pMap;
	ST_USERINFO	m_Info;
	CTimeOut	m_tActive;
	CAutoLink<IRole>	m_lnkThis;

	MYHEAP_DECLARATION(s_heap)
};

#endif
