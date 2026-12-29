#include <windows.h>
#include <stdlib.h>
#include "MD_Lock.h"

LOCK* LockCreate()
{
	LOCK* pLock = (LOCK*)malloc(sizeof(LOCK));
	if(!pLock)
		return NULL;
	pLock->hMutex	= ::CreateMutexA(NULL, FALSE, NULL);
	if(!pLock->hMutex)
	{
		free(pLock);
		return NULL;
	}
	return pLock;
}

void LockDestroy(LOCK* pLock)
{
	if(pLock)
	{
		if(pLock->hMutex)
		{
			::CloseHandle(pLock->hMutex);
			pLock->hMutex	= NULL;
		}
		free(pLock);
	}
}

int LockAcquire(LOCK* pLock)
{
	if(!pLock)
		return -1;
	return ::WaitForSingleObject(pLock->hMutex, INFINITE) == WAIT_FAILED ? -1 : 0;
}

int LockRelease(LOCK* pLock)
{
	if(!pLock)
		return -1;
	return ::ReleaseMutex(pLock->hMutex) ? 0 : -1;
}
