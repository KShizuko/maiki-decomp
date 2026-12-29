#if !defined(AIBEAST_H)
#define AIBEAST_H

#include "define.h"
#include "I_AiAction.h"

class CAiBeast : public IAiAction
{
public:
	CAiBeast();
	static CAiBeast*	CreateNew()		{ return new CAiBeast; }

public:
	virtual bool	Create(CNpc* pOwner, void* pInfo);
	virtual int		OnTimer();
	virtual void	BeAttack(IRole* pRole);

protected:
	void			Attack(OBJID idTarget);

protected:
	enum { STATE_ATTACK = 1, STATE_FOLLOW = 2 };
	OBJID			m_idMaster;
	OBJID			m_idTarget;
	int				m_nState;
	CTimeOut		m_tFollow;
};

#endif
