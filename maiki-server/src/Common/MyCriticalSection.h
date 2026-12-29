#ifndef	MYCRITICALSECTION_H
#define	MYCRITICALSECTION_H

#include <windows.h>

class CMyCriticalSection
{
public:
	CMyCriticalSection();
	virtual void	Unlock();
	virtual void	Lock();
	virtual ~CMyCriticalSection();

protected:
	CRITICAL_SECTION	m_xCritSect;
};

#endif
