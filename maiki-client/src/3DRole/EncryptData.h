#if !defined(AFX_ENCRYPTDATA_H__F5417883_9631_4AF1_8829_1A4ABD409790__INCLUDED_)
#define AFX_ENCRYPTDATA_H__F5417883_9631_4AF1_8829_1A4ABD409790__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"

class CEncryptData
{
	friend struct EncryptDataProbe;
public:
	CEncryptData();
	virtual ~CEncryptData();
public:
	DWORD	*set_key(const DWORD in_key[], const DWORD key_len);

public:
	void	SetValue(int nData);
	int		GetValue(void);

	operator int() { return GetValue(); }
	CEncryptData& operator=(int nData) { SetValue(nData); return *this; }
private:
	DWORD  l_key[44];
	inline void	encrypt(const DWORD in_blk[4], DWORD out_blk[4]);
	inline void	decrypt(const DWORD in_blk[4], DWORD out_blk[4]);

private:
	DWORD	m_dwValue[4];
};

class CRc5_321216;
const int ESTRINGPASLENGTH = 64;
const int MAXESTR = 256;
class CEncryptString
{
	friend struct EncryptStringProbe;
public:
	CEncryptString();
	virtual ~CEncryptString();
public:
	void	SetKey(const DWORD* pKey, DWORD dwLen);
	void	SetString(const char* pszString);
	char*	GetString(void);
	char*	GetString(char* pszBuf, DWORD dwSize);
	void	GetRc5String(CRc5_321216* pRc5, char* pszBuf, DWORD dwSize);
	void	Copy(CEncryptString& str);
	DWORD	Random(int nMax, BOOL bReset = false);
	void	SetData208(DWORD dwData);
	DWORD	GetLength(void)	{ return m_dwLength; }
	char	GetAt(int nIndex)
	{
		if(nIndex >= 0 && (DWORD)nIndex < MAXESTR)
		{
			char szBuf[MAXESTR];
			memcpy(szBuf, m_szBuffer, MAXESTR);
			return (char)(((nIndex - 0x29) * nIndex * 0x67) ^ ((const BYTE*)m_dwKey)[nIndex & 0xFF] ^ ((nIndex >> 4) * 0x66) ^ szBuf[nIndex]);
		}
		return 0;
	}
	void	SetAt(int nIndex, char cChar)
	{
		if(nIndex >= 0 && (DWORD)nIndex < MAXESTR)
		{
			m_szBuffer[nIndex] = cChar;
			m_szBuffer[nIndex] = (char)(((nIndex - 0x29) * nIndex * 0x67) ^ ((const BYTE*)m_dwKey)[nIndex & 0xFF] ^ ((nIndex >> 4) * 0x66) ^ cChar);
			if(nIndex >= (int)m_dwLength && cChar)
				m_dwLength = nIndex + 1;
			if(nIndex < (int)m_dwLength && !cChar)
				m_dwLength = nIndex;
		}
	}
private:
	void	ClassEnd(void);
private:
	DWORD	m_dwKey[ESTRINGPASLENGTH];
	char	m_szBuffer[MAXESTR];
	DWORD	m_dwLength;
	DWORD	m_dwData208;
};

extern CRc5_321216*	g_pEncryptRc5;
void	ResetEncryptRc5(void);

#endif
