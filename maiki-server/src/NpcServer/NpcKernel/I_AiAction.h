#if !defined(I_AIACTION_H)
#define I_AIACTION_H

#include "common.h"
#include "TimeOut.h"
class CNpc;
class IRole;
class IAiAction
{
public:
	virtual bool	Create(CNpc* pOwner, void* pInfo)	PURE_VIRTUAL_FUNCTION_0
	virtual void	Release()					{ delete this; }
	virtual int		OnTimer()					{ return 1; }
	virtual void	BeAttack(IRole* pRole)		{}
	virtual ~IAiAction()						{}
	virtual bool	SetOwner(CNpc* pOwner)		{ m_pOwner = pOwner; return true; }

public:
	IAiAction() : m_pOwner(NULL), m_nUnknown10(0)	{}

protected:
	CTimeOut	m_tLife;
	CNpc*		m_pOwner;
	int			m_nUnknown10;
};

#endif
