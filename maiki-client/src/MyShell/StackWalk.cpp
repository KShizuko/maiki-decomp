#include "StackWalk.h"
#include <tlhelp32.h>
#include <stdio.h>

typedef HANDLE	(WINAPI* PFN_CREATETOOLHELP32SNAPSHOT)	(DWORD dwFlags, DWORD th32ProcessID);
typedef BOOL	(WINAPI* PFN_MODULE32FIRST)				(HANDLE hSnapshot, LPMODULEENTRY32 lpme);
typedef BOOL	(WINAPI* PFN_MODULE32NEXT)				(HANDLE hSnapshot, LPMODULEENTRY32 lpme);

static PFN_CREATETOOLHELP32SNAPSHOT	s_pfnCreateToolhelp32Snapshot	=NULL;
static PFN_MODULE32FIRST			s_pfnModule32First				=NULL;
static PFN_MODULE32NEXT				s_pfnModule32Next				=NULL;

BOOL WINAPI GetModuleByAddress(DWORD dwAddress, char* pszModule, DWORD* pdwBase)
{
	MODULEENTRY32 me;
	me.dwSize = sizeof(MODULEENTRY32);
	memset((char*)&me + sizeof(me.dwSize), 0, sizeof(me) - sizeof(me.dwSize));
	pszModule[0] = 0;

	HMODULE hKernel = ::GetModuleHandleA("KERNEL32");
	if (!s_pfnCreateToolhelp32Snapshot)
		s_pfnCreateToolhelp32Snapshot = (PFN_CREATETOOLHELP32SNAPSHOT)::GetProcAddress(hKernel, "CreateToolhelp32Snapshot");
	if (!s_pfnModule32First)
		s_pfnModule32First = (PFN_MODULE32FIRST)::GetProcAddress(hKernel, "Module32First");
	if (!s_pfnModule32Next)
		s_pfnModule32Next = (PFN_MODULE32NEXT)::GetProcAddress(hKernel, "Module32Next");

	if (s_pfnCreateToolhelp32Snapshot)
	{
		HANDLE hSnapshot = s_pfnCreateToolhelp32Snapshot(TH32CS_SNAPMODULE, 0);
		if (hSnapshot != INVALID_HANDLE_VALUE && s_pfnModule32First(hSnapshot, &me))
		{
			do
			{
				if (dwAddress - (DWORD)me.modBaseAddr < me.modBaseSize)
				{
					::lstrcpynA(pszModule, me.szModule, MAX_PATH);
					*pdwBase = (DWORD)me.modBaseAddr;
					break;
				}
			}
			while (s_pfnModule32Next(hSnapshot, &me));
		}
		::CloseHandle(hSnapshot);
	}
	return pszModule[0] != 0;
}

#pragma optimize("y", off)
DWORD GetCallStack(int nDepth, char* pszBuf, EXCEPTION_POINTERS* pInfo)
{
	DWORD dwFrame[2] = { 0, 0 };
	int nLen = 0;
	DWORD* pFrame;
	if (pInfo)
	{
		dwFrame[0] = pInfo->ContextRecord->Ebp;
		dwFrame[1] = (DWORD)pInfo->ExceptionRecord->ExceptionAddress;
		pFrame = dwFrame;
	}
	else
		pFrame = (DWORD*)&nDepth - 2;

	if (pszBuf)
		pszBuf[0] = 0;
	DWORD dwLastBase = 0;
	bool bWritten = false;
	if (nDepth < 0)
		return 0;

	for (int i = 0; i <= nDepth; i++)
	{
		if (::IsBadReadPtr(pFrame, 4))
			break;
		if (::IsBadCodePtr((FARPROC)pFrame[1]))
			break;
		if (pszBuf)
		{
			char szModule[MAX_PATH];
			DWORD dwBase;
			int nWritten;
			if (GetModuleByAddress(pFrame[1], szModule, &dwBase))
			{
				if (dwBase != dwLastBase)
				{
					dwLastBase = dwBase;
					nWritten = sprintf(pszBuf + nLen, "(%s %p:%i) ", szModule, (void*)(pFrame[1] - dwBase), i);
				}
				else
					nWritten = sprintf(pszBuf + nLen, "(%p:%i) ", (void*)(pFrame[1] - dwLastBase), i);
			}
			else
				nWritten = sprintf(pszBuf + nLen, "(%s %p:%i) ", "unknown", (void*)(pFrame[1] - dwLastBase), i);
			bWritten = true;
			nLen += nWritten;
		}
		if (i == nDepth)
			return pszBuf ? (DWORD)pszBuf : pFrame[1];
		pFrame = (DWORD*)pFrame[0];
	}
	if (!bWritten)
		return 0;
	return pszBuf ? (DWORD)pszBuf : pFrame[1];
}
#pragma optimize("", on)
