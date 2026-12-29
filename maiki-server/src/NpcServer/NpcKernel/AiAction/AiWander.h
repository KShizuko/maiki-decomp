#if !defined(AIWANDER_H)
#define AIWANDER_H

#include "I_AiAction.h"

class CAiWander : public IAiAction
{
public:
	static CAiWander*	CreateNew()		{ return new CAiWander; }

public:
	virtual bool	Create(CNpc* pOwner, void* pInfo);
	virtual int		OnTimer();

protected:
	CTimeOut		m_tStep;
	int				m_nUnknown1C;
	int				m_nUnknown20;
};

#endif
