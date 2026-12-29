#if !defined(INTERFACE_ROLE_HEAD_FILE)
#define INTERFACE_ROLE_HEAD_FILE

#include "I_MapData.h"
#include "AutoLink.h"

struct EFFECT_SET	{ DWORD	setBit[4]; };

class CUser;	class CNetMsg;
class CNpc;
class CAgent;
class IRole : public IRoleAttr
{
protected:
	IRole(){}
	virtual ~IRole(){}
public:
	template<TYPENAME T>
		T*				QueryInterface(T** ppT)					{ return (T*)QueryInterface(GUID_OF(T), (void**)ppT); }
	virtual void*		QueryInterface(int idObjType, void** ppT)		PURE_VIRTUAL_FUNCTION_0
	virtual IRoleAttr*	QueryRoleAttr()							PURE_VIRTUAL_FUNCTION_0
	virtual CAutoLink<IRole>&	QueryLink(const CAutoLink<IRole>&)				=0;

public:
	virtual OBJID		GetID()									PURE_VIRTUAL_FUNCTION_0

	virtual OBJID		GetMapID()								PURE_VIRTUAL_FUNCTION_0
	virtual CGameMap*	GetMap()								PURE_VIRTUAL_FUNCTION_0
	virtual int			GetPosX()								PURE_VIRTUAL_FUNCTION_0
	virtual int			GetPosY()								PURE_VIRTUAL_FUNCTION_0
	virtual int			GetDir()								PURE_VIRTUAL_FUNCTION_0
	virtual int			GetAttackRange(int nSizeAdd)			PURE_VIRTUAL_FUNCTION_0
	virtual int			GetSizeAdd()							PURE_VIRTUAL_FUNCTION_0

public:
	virtual bool		IsAlive()								PURE_VIRTUAL_FUNCTION_0
	virtual bool		IsFarWeapen()							PURE_VIRTUAL_FUNCTION_0
	virtual bool		IsEvil()								PURE_VIRTUAL_FUNCTION_0
	virtual bool		IsRighteous()							PURE_VIRTUAL_FUNCTION_0
	virtual bool		IsLurker()								PURE_VIRTUAL_FUNCTION_0
	virtual bool		IsWing()								PURE_VIRTUAL_FUNCTION_0
	virtual bool	IsEffectState()								PURE_VIRTUAL_FUNCTION_0

	virtual void		SetLife(int nData)							PURE_VIRTUAL_FUNCTION
	virtual void		SetPower(int nData)							PURE_VIRTUAL_FUNCTION
	virtual void		SetSizeAdd(int nData)						PURE_VIRTUAL_FUNCTION
	virtual EFFECT_SET*	GetEffect(EFFECT_SET* pOut)				PURE_VIRTUAL_FUNCTION_0
	virtual void	SetEffect(const EFFECT_SET& setEffect)		PURE_VIRTUAL_FUNCTION
	virtual bool	TestEffect(int nEffect)						PURE_VIRTUAL_FUNCTION_0
public:
	virtual int			Distance(int x, int y)						PURE_VIRTUAL_FUNCTION_0

};

class CNpc;
class CAgent;
class INpc : public IRole
{
public:
	virtual void		ReleaseByOwner()							PURE_VIRTUAL_FUNCTION
	virtual void		OnTimer()									PURE_VIRTUAL_FUNCTION
	virtual IRole*		QueryRole()									PURE_VIRTUAL_FUNCTION_0
	template<TYPENAME T>
		T*				QueryInterface(T** ppT)						{ return (T*)QueryInterface(GUID_OF(T), (void**)ppT); }
	virtual void*		QueryInterface(int id, void** ppT)			PURE_VIRTUAL_FUNCTION_0
	IRole*				QueryInterface(IRole** ppT)					{ if(ppT) *ppT=static_cast<IRole*>(this); return static_cast<IRole*>(this); }

public:
	virtual void		SetDie()									PURE_VIRTUAL_FUNCTION
	virtual void		BeAttack(IRole* pRole)						PURE_VIRTUAL_FUNCTION
	virtual void		BeKill(IRole* pRole)						PURE_VIRTUAL_FUNCTION
	virtual void		AttackOnce()								PURE_VIRTUAL_FUNCTION

public:
	virtual bool		SynchroPos(int nSourX, int nSourY, int nTargX, int nTargY)			PURE_VIRTUAL_FUNCTION_0
	virtual bool		KickBack(int nTargX, int nTargY)			PURE_VIRTUAL_FUNCTION_0
	virtual OBJID		GetMapID()									PURE_VIRTUAL_FUNCTION_0
	virtual bool		IsBlockNpc()								PURE_VIRTUAL_FUNCTION_0
	
public:
	virtual bool		IsActive()									PURE_VIRTUAL_FUNCTION_0
	virtual bool		Lock(bool bLock)							PURE_VIRTUAL_FUNCTION_0
	virtual bool		IsLocked()									PURE_VIRTUAL_FUNCTION_0
	virtual bool	SendMsg(CNetMsg* pMsg)						PURE_VIRTUAL_FUNCTION_0
	virtual bool	SendMsg(LPCTSTR szMsg)						PURE_VIRTUAL_FUNCTION_0
};

inline int	Distance(int x0, int y0, int x1, int y1)			{ return __max(abs(x0-x1), abs(y0-y1)); }

#endif
