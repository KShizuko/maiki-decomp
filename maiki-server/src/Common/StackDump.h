#ifndef	STACKDUMP_H
#define	STACKDUMP_H

#include <windows.h>
#include <eh.h>

const char*	DumpCallStack	(int nDepth, char* szBuf, _EXCEPTION_POINTERS* pException);

class CSeTranslator
{
public:
	CSeTranslator() : m_pOld(0)		{}
	~CSeTranslator()				{ if(m_pOld) _set_se_translator(m_pOld); }
	void	Install();

protected:
	_se_translator_function	m_pOld;
};

#endif
