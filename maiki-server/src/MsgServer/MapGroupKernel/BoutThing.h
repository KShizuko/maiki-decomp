#if !defined(MK_BOUTTHING_H)
#define MK_BOUTTHING_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "I_Role.h"
#include "MyHeap.h"

const OBJID	OBJ_BOUTTHING	= 0x101000;

class CGameMap;
class CBoutThing : public IMapThing
{
public:
	CBoutThing();
	virtual ~CBoutThing();

public:
	bool	Create(PROCESS_ID idProcess, CGameMap* pMap, int nPosX, int nPosY, int nPosX1, int nPosY1);
	void	EnterMap(int nPosX, int nPosY, int nPosX1, int nPosY1);
	void	LeaveMap();

public:
	virtual void	ReleaseByOwner()							{ delete this; }
	virtual OBJID	GetID()										{ return m_id; }
	virtual int 	GetObjType()								{ return OBJ_BOUTTHING; }
	virtual int		GetPosX()									{ return m_nPosX; }
	virtual int		GetPosY()									{ return m_nPosY; }
	virtual void	SendShow(IRole* pRole);
	virtual bool	QueryObj(OBJID idObjType, void** ppv)		{ *ppv = NULL; if(idObjType == OBJ_BOUTTHING) return *ppv=this,true; return false; }
	virtual bool	QueryRole(void** ppv)						{ *ppv = NULL; return false; }

protected:
	CGameMap*		m_pMap;
	PROCESS_ID		m_idProcess;
	OBJID			m_id;
	int				m_nPosX;
	int				m_nPosY;
	int				m_nPosX1;
	int				m_nPosY1;
	bool			m_bInMap;

public:
	MYHEAP_DECLARATION(s_heap)
};

#endif
