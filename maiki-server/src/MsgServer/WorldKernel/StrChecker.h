#if !defined(STRCHECKER_H_HEADFILE)
#define STRCHECKER_H_HEADFILE

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include <vector>
#include <string>
using namespace std;

class IDatabase;
class CStrChecker
{
public:
	CStrChecker();
	virtual ~CStrChecker();
	ULONG	Release()			{ delete this; return 0; }

public:
	bool	Create(IDatabase* pDb);
	bool	IsLegal(const char* lpcszText);
protected:
	bool	AddWord(const char* lpcszWord);

protected:
	typedef	vector<string>		WORD_SET;
	typedef	vector<WORD_SET>	WORDSET_SET;
	WORDSET_SET		m_setWord;

public:
	MYHEAP_DECLARATION(s_heap)
};

#endif
