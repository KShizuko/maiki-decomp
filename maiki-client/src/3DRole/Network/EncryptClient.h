#ifndef	ENCRYPTCLIENT_H
#define ENCRYPTCLIENT_H

#include <stdlib.h>
#include "gamemsg.h"

#include <new>

class CEncryptClientEx
{
public:
	CEncryptClientEx(unsigned char a1, unsigned char b1, unsigned char c1, unsigned char fst1,
					unsigned char a2, unsigned char b2, unsigned char c2, unsigned char fst2)
	{
		m_ucKey[0] = a1; m_ucKey[2] = b1; m_ucKey[1] = fst1; m_ucKey[3] = c1;
		m_ucKey[4] = a2; m_ucKey[6] = b2; m_ucKey[7] = c2; m_ucKey[5] = fst2;
		m_dwKey410 = *(DWORD*)m_ucKey;
		m_dwKey414 = *(DWORD*)m_ucKey;
		m_dwData418 = 1;
		memset(m_bufEncrypt1, 0, sizeof(m_bufEncrypt1));
		memset(m_bufEncrypt2, 0, sizeof(m_bufEncrypt2));
		for(int nTable = 0; nTable < 2; nTable++)
		{
			const unsigned char* pKey = &m_ucKey[nTable * 4];
			unsigned char* pBuf = (nTable == 0) ? m_bufEncrypt1 : m_bufEncrypt2;
			unsigned char nCode = pKey[1];
			for(int i = 0; i < 256; i++)
			{
				pBuf[i] = nCode;
				nCode = (unsigned char)((((int)pKey[0] * nCode + pKey[2]) * nCode + pKey[3]) % 256);
			}
		}
		memset(m_bufXor, 0, sizeof(m_bufXor));
		memset(m_bufAnd, 0, sizeof(m_bufAnd));
		for(int j = 0; j < 64; j++)
		{
			((DWORD*)m_bufXor)[j] = ((DWORD*)m_bufEncrypt1)[j] ^ ((DWORD*)m_bufEncrypt2)[j];
			((DWORD*)m_bufAnd)[j] = ((DWORD*)m_bufEncrypt1)[j] & ((DWORD*)m_bufEncrypt2)[j];
		}
		m_usPosDecrypt = 0;
		m_usPosEncrypt = 0;
	}

public:
	virtual void Reset() { m_usPosDecrypt = 0; m_usPosEncrypt = 0; }
	virtual BOOL Release() { delete this; return 1; }
	virtual void Encrypt(unsigned char* bufMsg, int nLen)
	{
		for(int i = 0; i < nLen; i++)
		{
			unsigned char ucLow = (unsigned char)m_usPosEncrypt, ucHigh = (unsigned char)(m_usPosEncrypt >> 8);
			unsigned char c = bufMsg[i] ^ m_bufEncrypt1[ucLow];
			c = m_bufXor[ucLow] + c;
			c = m_bufEncrypt2[ucHigh] ^ c;
			c = m_bufAnd[ucHigh] + c;
			bufMsg[i] = (unsigned char)((c >> 4) | (c << 4));
			m_usPosEncrypt++;
		}
	}
	virtual void Decrypt(unsigned char* bufMsg, int nLen)
	{
		for(int i = 0; i < nLen; i++)
		{
			unsigned char c = (unsigned char)((bufMsg[i] >> 4) | (bufMsg[i] << 4));
			unsigned char ucHigh = (unsigned char)(m_usPosDecrypt >> 8);
			c = c - m_bufAnd[ucHigh];
			c = m_bufEncrypt2[ucHigh] ^ c;
			unsigned char ucLow = (unsigned char)m_usPosDecrypt;
			c = c - m_bufXor[ucLow];
			bufMsg[i] = m_bufEncrypt1[ucLow] ^ c;
			m_usPosDecrypt++;
		}
	}
	virtual void EncryptSend(unsigned char* bufMsg, int nLen) { this->Encrypt(bufMsg, nLen); }
	virtual void SetParam(DWORD dwParam) {}
	virtual void ChangeKey(DWORD dwKey)
	{
		DWORD dwLow = dwKey & 0xFFFF, dwHigh = (dwKey >> 16) & 0xFFFF;
		DWORD dwLow2 = dwLow * dwLow, dwHigh2 = dwHigh * dwHigh;
		for(int i = 0; i < 64; i++)
		{
			((DWORD*)m_bufEncrypt1)[i] ^= dwLow2;
			((DWORD*)m_bufEncrypt2)[i] ^= dwHigh2;
			((DWORD*)m_bufXor)[i] = ((DWORD*)m_bufEncrypt1)[i] ^ ((DWORD*)m_bufEncrypt2)[i];
			((DWORD*)m_bufAnd)[i] = ((DWORD*)m_bufEncrypt1)[i] & ((DWORD*)m_bufEncrypt2)[i];
		}
	}
	virtual CEncryptClientEx* Clone()
	{
		CEncryptClientEx* pNew = new (std::nothrow) CEncryptClientEx(m_ucKey[0], m_ucKey[2], m_ucKey[3], m_ucKey[1],
																	m_ucKey[4], m_ucKey[6], m_ucKey[7], m_ucKey[5]);
		if(!pNew)
			return NULL;
		*pNew = *this;
		return pNew;
	}

public:
	unsigned char	m_bufEncrypt1[256];
	unsigned char	m_bufEncrypt2[256];
	unsigned char	m_bufXor[256];
	unsigned char	m_bufAnd[256];
	WORD			m_usPosEncrypt;
	WORD			m_usPosDecrypt;
	unsigned char	m_ucKey[8];
	DWORD			m_dwKey410;
	DWORD			m_dwKey414;
	DWORD			m_dwData418;
};

inline CEncryptClientEx* EncryptClientExCreate(unsigned char a1, unsigned char b1, unsigned char c1, unsigned char fst1,
												unsigned char a2, unsigned char b2, unsigned char c2, unsigned char fst2)
{
	return new (std::nothrow) CEncryptClientEx(a1, b1, c1, fst1, a2, b2, c2, fst2);
}

#endif
