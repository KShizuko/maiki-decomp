#include <windows.h>
#include <stdio.h>
#include <eh.h>
#include "common.h"
#include "StackDump.h"

struct STACK_FRAME
{
	DWORD	dwPrevEbp;
	DWORD	dwRet;
};

#pragma optimize("y", off)
const char*	DumpCallStack(int nDepth, char* szBuf, _EXCEPTION_POINTERS* pException)
{
	STACK_FRAME	xFirst = { 0, 0 };
	STACK_FRAME* pFrame;
	if(pException)
	{
		xFirst.dwPrevEbp	= pException->ContextRecord->Ebp;
		xFirst.dwRet		= (DWORD)pException->ExceptionRecord->ExceptionAddress;
		pFrame	= &xFirst;
	}
	else
	{
		pFrame	= (STACK_FRAME*)((char*)&nDepth - sizeof(STACK_FRAME));
	}

	char* pWrite = szBuf;
	if(szBuf)
		*szBuf	= 0;
	bool	bOk	= false;
	if(nDepth < 0)
		return NULL;

	for(int i = 0; i <= nDepth; i++)
	{
		if(::IsBadReadPtr(pFrame, 4))
			break;
		if(::IsBadCodePtr((FARPROC)pFrame->dwRet))
			break;
		if(szBuf)
		{
			sprintf(pWrite, "%p:%i ", (void*)pFrame->dwRet, i);
			pWrite	+= 11;
			bOk		= true;
		}
		if(i == nDepth)
			return szBuf ? szBuf : (const char*)pFrame->dwRet;
		pFrame	= (STACK_FRAME*)pFrame->dwPrevEbp;
	}

	if(!bOk)
		return NULL;
	return szBuf ? szBuf : (const char*)pFrame->dwRet;
}
#pragma optimize("", on)

static void	SeTranslator(unsigned int nCode, _EXCEPTION_POINTERS* pException)
{
	throw *pException;
}

void	CSeTranslator::Install()
{
	m_pOld	= _set_se_translator(SeTranslator);
}
