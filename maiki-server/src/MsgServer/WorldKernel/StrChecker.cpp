#include "define.h"
#include "windows.h"
#include "I_mydb.h"
#include "StrChecker.h"

MYHEAP_IMPLEMENTATION(CStrChecker,s_heap)
CStrChecker::CStrChecker()
{

}

CStrChecker::~CStrChecker()
{
	for(UINT i = 0; i < m_setWord.size(); i++)
		m_setWord[i].clear();
	m_setWord.clear();
}

bool CStrChecker::Create(IDatabase* pDb)
{
	CHECKF(pDb);

	char szSQL[1024];
	sprintf(szSQL, "SELECT word FROM %s LIMIT 1000", "cq_unlawful_name");
	IRecordset* pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		int nCount = pRes->RecordCount();
		for(int i = 0; i < nCount; i++)
		{
			char szWord[256] = "";
			pRes->LoadString(szWord, "word", 256);
			AddWord(szWord);
			pRes->MoveNext();
		}
		pRes->Release();
	}

	return true;
}

bool CStrChecker::AddWord(const char* lpcszWord)
{
	CHECKF(lpcszWord && strlen(lpcszWord) > 0);

	WORD_SET	setWord;
	const char* pWord	= lpcszWord;
	const char* pFind	= strchr(lpcszWord, '_');
	int		nLen		= strlen(lpcszWord);
	int		nCount		= 0;
	while(pFind && pFind - lpcszWord < nLen)
	{
		int	nSize = pFind - pWord;
		if(nSize > 0)
		{
			char	szBuf[16] = "";
			strncpy(szBuf, pWord, nSize);
			setWord.push_back(string(szBuf));
		}

		pWord	= pFind + 1;
		pFind	= strchr(pWord, '_');
		DEAD_LOOP_BREAK(nCount, 20);
	}

	if(pWord - lpcszWord < nLen)
		setWord.push_back(string(pWord));

	if(setWord.size())
		m_setWord.push_back(setWord);

	return true;
}

bool CStrChecker::IsLegal(const char* lpcszText)
{
	for(UINT i = 0; i < m_setWord.size(); i++)
	{
		WORD_SET&	setWord = m_setWord[i];
		UINT j = 0;
		for(j = 0; j < setWord.size(); j++)
		{
			string	str = setWord[j];
			if(!strstr(lpcszText, str.c_str()))
				break;
		}

		if(j >= setWord.size())
			return false;
	}

	return true;
}
