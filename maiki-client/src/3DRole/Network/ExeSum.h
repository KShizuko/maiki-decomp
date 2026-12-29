#if !defined(AFX_EXESUM_H__INCLUDED_)
#define AFX_EXESUM_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <windows.h>

class CExeSum
{
public:
	CExeSum();
	virtual ~CExeSum();
	int				FileSum(const char* pszFile);

	static CExeSum*	GetInstance();
	static WORD		DestroyInstance();

private:
	void			InitTable();

	unsigned long	m_table[256];
	unsigned long	m_dwPoly;

	static CExeSum*	s_pInstance;
};

int	ExeSum(const char* pszFile);

#endif
