#if !defined(MK_COMBINEROLE_H)
#define MK_COMBINEROLE_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "AutoLinkSet.h"

class IRole;
class CEudemon;

const OBJID	OBJ_COMBINEROLE		= 0x1000000;

class CCombineRole
{
public:
	CCombineRole() : m_idProcess(ID_NONE), m_pOwner(NULL) {}
	static CCombineRole*	CreateNew()		{ return new CCombineRole; }
	~CCombineRole() {}

public:
	virtual void	Release()					{ delete this; }
	virtual bool	Create(PROCESS_ID idProcess, IRole* pOwner);
	virtual bool	AddMember(IRole* pRole);
	virtual void	DelMember(OBJID idRole);
	virtual int		GetMemberAmount()			{ return m_setMember.Size(); }
	virtual IRole*	GetMainRole();
	virtual IRole*	GetMemberByIndex(int nIndex);
	virtual IRole*	QueryMember(OBJID idRole);
	virtual IRole*	GetLeaderRole()				{ return m_pOwner; }

protected:
	PROCESS_ID				m_idProcess;
	IRole*					m_pOwner;
	CAutoLinkSet<CEudemon>	m_setMember;
};

#endif
