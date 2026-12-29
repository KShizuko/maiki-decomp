#include <windows.h>
#include "MyCriticalSection.h"

CMyCriticalSection::CMyCriticalSection()
{
	::InitializeCriticalSection(&m_xCritSect);
}

CMyCriticalSection::~CMyCriticalSection()
{
	::DeleteCriticalSection(&m_xCritSect);
}

void CMyCriticalSection::Lock()
{
	::EnterCriticalSection(&m_xCritSect);
}

void CMyCriticalSection::Unlock()
{
	::LeaveCriticalSection(&m_xCritSect);
}
