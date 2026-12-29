#ifndef LINKCIPHER_H
#define LINKCIPHER_H

#include <windows.h>

class CLinkCipher
{
public:
	static CLinkCipher*	CreateNew(unsigned char a1, unsigned char b1, unsigned char c1, unsigned char fst1,
							unsigned char a2, unsigned char b2, unsigned char c2, unsigned char fst2);
	static CLinkCipher*	CreateNew(DWORD dwKey1, DWORD dwKey2);

public:
	virtual void		Reset();
	virtual long		Release();
	virtual void		Encrypt(unsigned char* bufMsg, int nLen);
	virtual void		Decrypt(unsigned char* bufMsg, int nLen);
	virtual void		Encrypt2(unsigned char* bufMsg, int nLen);
	virtual void		Empty5(DWORD dwData);
	virtual void		ChangeCode(DWORD dwData);
	virtual CLinkCipher*	Clone();

protected:
	CLinkCipher()		{}
	void		BuildTables();

protected:
	unsigned char	m_bufCode1[256];
	unsigned char	m_bufCode2[256];
	unsigned char	m_bufCode3[256];
	unsigned char	m_bufCode4[256];
	unsigned char	m_nEncryptPos1;
	unsigned char	m_nEncryptPos2;
	unsigned char	m_nDecryptPos1;
	unsigned char	m_nDecryptPos2;
	unsigned char	m_key[8];
	DWORD			m_dwKey1;
	DWORD			m_dwKey2;
	long			m_nRef;
};

#endif
