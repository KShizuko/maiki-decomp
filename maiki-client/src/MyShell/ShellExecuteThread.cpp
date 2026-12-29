#include "stdafx.h"
#include "ShellExecuteThread.h"
#include <process.h>
#include <string.h>

void CShellExecuteThread::CopyText(char** ppszDest, const char* pszSrc)
{
	if (pszSrc)
	{
		*ppszDest = new char[max(260, strlen(pszSrc) + 1)];
		strcpy(*ppszDest, pszSrc);
	}
	else
		*ppszDest = NULL;
}

void CShellExecuteThread::Execute(HWND hwnd, LPCSTR lpOperation, LPCSTR lpFile, LPCSTR lpParameters, LPCSTR lpDirectory, INT nShowCmd)
{
	SHELLEXECUTE_PARAM* pParam = new SHELLEXECUTE_PARAM;
	pParam->hwnd		=hwnd;
	pParam->nShowCmd	=nShowCmd;
	CopyText(&pParam->pszOperation, lpOperation);
	CopyText(&pParam->pszFile, lpFile);
	CopyText(&pParam->pszParameters, lpParameters);
	CopyText(&pParam->pszDirectory, lpDirectory);
	unsigned int uThreadID = 0;
	_beginthreadex(NULL, 0, ExecuteThread, pParam, 0, &uThreadID);
}

unsigned int __stdcall CShellExecuteThread::ExecuteThread(void* pParam)
{
	SHELLEXECUTE_PARAM* p = (SHELLEXECUTE_PARAM*)pParam;
	::ShellExecuteA(p->hwnd, p->pszOperation, p->pszFile, p->pszParameters, p->pszDirectory, p->nShowCmd);

	if (p->pszDirectory)
		delete[] p->pszDirectory;
	p->pszDirectory = NULL;
	if (p->pszFile)
		delete[] p->pszFile;
	p->pszFile = NULL;
	if (p->pszOperation)
		delete[] p->pszOperation;
	p->pszOperation = NULL;
	if (p->pszParameters)
		delete[] p->pszParameters;
	p->pszParameters = NULL;
	if (p)
		delete p;
	return 0;
}
