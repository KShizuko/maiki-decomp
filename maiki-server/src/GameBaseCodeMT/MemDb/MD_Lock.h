#ifndef	MD_LOCK_H
#define	MD_LOCK_H

#include <windows.h>

struct LOCK
{
	HANDLE	hMutex;
};

LOCK*	LockCreate		();
void	LockDestroy		(LOCK* pLock);
int		LockAcquire		(LOCK* pLock);
int		LockRelease		(LOCK* pLock);

#endif
