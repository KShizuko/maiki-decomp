#ifndef	VC6CLOCK_H
#define	VC6CLOCK_H

#include <time.h>
#include <stdlib.h>

struct _FILETIME;
extern "C" __declspec(dllimport) void __stdcall	GetSystemTimeAsFileTime(struct _FILETIME*);
extern "C" __declspec(dllimport) void* __stdcall	GetCurrentProcess(void);
extern "C" __declspec(dllimport) int __stdcall	GetProcessTimes(void*, struct _FILETIME*, struct _FILETIME*, struct _FILETIME*, struct _FILETIME*);

inline clock_t MkVc6ClockFromMs(unsigned __int64 ullMs)
{
	return (clock_t)(long)(unsigned long)ullMs;
}

inline unsigned __int64 MkVc6ClockStart()
{
	static unsigned __int64	s_ullStart = 0;
	static volatile long	s_bSet = 0;
	if(!s_bSet)
	{
		unsigned __int64 ullCreate = 0, ullExit = 0, ullKernel = 0, ullUser = 0;
		if(!::GetProcessTimes(::GetCurrentProcess(), (struct _FILETIME*)&ullCreate, (struct _FILETIME*)&ullExit, (struct _FILETIME*)&ullKernel, (struct _FILETIME*)&ullUser))
			return 0;
#ifdef	_DEBUG
		const char* pszAhead = getenv("MK_CLOCK_AHEAD_MS");
		if(pszAhead)
			ullCreate -= strtoul(pszAhead, NULL, 10) * 10000ui64;
#endif
		s_ullStart = ullCreate;
		s_bSet = 1;
	}
	return s_ullStart;
}

inline clock_t MkVc6Clock()
{
	unsigned __int64 ullStart = MkVc6ClockStart();
	if(ullStart == 0)
		return (clock_t)-1;
	unsigned __int64 ullNow = 0;
	::GetSystemTimeAsFileTime((struct _FILETIME*)&ullNow);
	return MkVc6ClockFromMs((ullNow - ullStart) / 10000);
}

#define	clock	MkVc6Clock

#endif
