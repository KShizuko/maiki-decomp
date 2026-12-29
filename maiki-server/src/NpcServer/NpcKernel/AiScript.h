#if !defined(AISCRIPT_H)
#define AISCRIPT_H

#include "I_AiAction.h"

class CAiScript
{
public:
	CAiScript();
	~CAiScript();
	static CAiScript*	CreateNew()		{ return new CAiScript; }

public:
	virtual void	Release();
	virtual bool	Create(CNpc* pOwner, int nType, void* pInfo);
	virtual void	OnTimer();
	virtual void	BeAttack(IRole* pRole);

protected:
	int				m_nUnknown04;
	CNpc*			m_pOwner;
	IAiAction*		m_pCurrAction;
	IAiAction*		m_pAction;
};

#endif
