#if !defined(MK_STACKWALK_H__INCLUDED_)
#define MK_STACKWALK_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <windows.h>

BOOL WINAPI	GetModuleByAddress	(DWORD dwAddress, char* pszModule, DWORD* pdwBase);

DWORD		GetCallStack		(int nDepth, char* pszBuf, EXCEPTION_POINTERS* pInfo);

#endif
