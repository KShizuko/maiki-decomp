#if !defined(AFX_SHELLEXECUTETHREAD_H__INCLUDED_)
#define AFX_SHELLEXECUTETHREAD_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

class CShellExecuteThread
{
public:
	void	Execute	(HWND hwnd, LPCSTR lpOperation, LPCSTR lpFile, LPCSTR lpParameters, LPCSTR lpDirectory, INT nShowCmd);

private:
	typedef struct
	{
		HWND	hwnd;
		char*	pszOperation;
		char*	pszFile;
		char*	pszParameters;
		char*	pszDirectory;
		INT		nShowCmd;
	}SHELLEXECUTE_PARAM;

	static void			CopyText		(char** ppszDest, const char* pszSrc);
	static unsigned int __stdcall	ExecuteThread	(void* pParam);
};

#endif
