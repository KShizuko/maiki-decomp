#include <string.h>
#include "LinkCipher.h"

CLinkCipher* CLinkCipher::CreateNew(unsigned char a1, unsigned char b1, unsigned char c1, unsigned char fst1,
							unsigned char a2, unsigned char b2, unsigned char c2, unsigned char fst2)
{
	CLinkCipher* pCipher = new CLinkCipher;
	if(!pCipher)
		return NULL;

	pCipher->m_key[0]	= a1;
	pCipher->m_key[1]	= fst1;
	pCipher->m_key[2]	= b1;
	pCipher->m_key[3]	= c1;
	pCipher->m_key[4]	= a2;
	pCipher->m_key[5]	= fst2;
	pCipher->m_key[6]	= b2;
	pCipher->m_key[7]	= c2;
	pCipher->m_dwKey1	= *(DWORD*)&pCipher->m_key[0];
	pCipher->m_dwKey2	= *(DWORD*)&pCipher->m_key[0];
	pCipher->m_nRef		= 1;
	pCipher->BuildTables();
	pCipher->m_nDecryptPos1 = pCipher->m_nDecryptPos2 = 0;
	pCipher->m_nEncryptPos1 = pCipher->m_nEncryptPos2 = 0;
	return pCipher;
}

CLinkCipher* CLinkCipher::CreateNew(DWORD dwKey1, DWORD dwKey2)
{
	CLinkCipher* pCipher = new CLinkCipher;
	if(!pCipher)
		return NULL;

	*(DWORD*)&pCipher->m_key[0]	= dwKey1;
	*(DWORD*)&pCipher->m_key[4]	= dwKey2;
	pCipher->m_dwKey1	= dwKey1;
	pCipher->m_dwKey2	= dwKey2;
	pCipher->m_nRef		= 1;
	for(int i = 0; i < 8; i += 4)
	{
		pCipher->m_key[i]	^= 0xDE;
		pCipher->m_key[i+1]	^= 0xAF;
		pCipher->m_key[i+2]	^= 0xAD;
		pCipher->m_key[i+3]	^= 0xBE;
	}
	pCipher->BuildTables();
	pCipher->m_nDecryptPos1 = pCipher->m_nDecryptPos2 = 0;
	pCipher->m_nEncryptPos1 = pCipher->m_nEncryptPos2 = 0;
	return pCipher;
}

void CLinkCipher::BuildTables()
{
	memset(m_bufCode1, 0, sizeof(m_bufCode1) + sizeof(m_bufCode2));
	unsigned char* setCode[2] = { m_bufCode1, m_bufCode2 };
	for(int t = 0; t < 2; t++)
	{
		int a = m_key[4*t], fst = m_key[4*t+1], b = m_key[4*t+2], c = m_key[4*t+3];
		int nCode = fst;
		for(int i = 0; i < 256; i++)
		{
			setCode[t][i] = (unsigned char)nCode;
			nCode = (a*nCode*nCode + b*nCode + c) % 256;
		}
	}

	memset(m_bufCode3, 0, sizeof(m_bufCode3) + sizeof(m_bufCode4));
	for(int j = 0; j < 256; j += 4)
	{
		*(DWORD*)&m_bufCode3[j] = *(DWORD*)&m_bufCode1[j] ^ *(DWORD*)&m_bufCode2[j];
		*(DWORD*)&m_bufCode4[j] = *(DWORD*)&m_bufCode1[j] & *(DWORD*)&m_bufCode2[j];
	}
}

void CLinkCipher::Reset()
{
	m_nDecryptPos1 = m_nDecryptPos2 = 0;
	m_nEncryptPos1 = m_nEncryptPos2 = 0;
}

long CLinkCipher::Release()
{
	long nRef = --m_nRef;
	delete this;
	return nRef;
}

void CLinkCipher::Encrypt(unsigned char* bufMsg, int nLen)
{
	if(nLen > 0)
	{
		for(int i = 0; i < nLen; i++)
		{
			bufMsg[i] ^= m_bufCode1[m_nEncryptPos1];
			bufMsg[i] += m_bufCode3[m_nEncryptPos1];
			bufMsg[i] ^= m_bufCode2[m_nEncryptPos2];
			unsigned char c = bufMsg[i] + m_bufCode4[m_nEncryptPos2];
			bufMsg[i] = (c >> 4) | (c << 4);
			if(++m_nEncryptPos1 == 0)
				m_nEncryptPos2++;
		}
	}
}

void CLinkCipher::Decrypt(unsigned char* bufMsg, int nLen)
{
	if(nLen > 0)
	{
		for(int i = 0; i < nLen; i++)
		{
			unsigned char c = bufMsg[i];
			bufMsg[i] = (c >> 4) | (c << 4);
			bufMsg[i] -= m_bufCode4[m_nDecryptPos2];
			bufMsg[i] ^= m_bufCode2[m_nDecryptPos2];
			bufMsg[i] -= m_bufCode3[m_nDecryptPos1];
			bufMsg[i] ^= m_bufCode1[m_nDecryptPos1];
			if(++m_nDecryptPos1 == 0)
				m_nDecryptPos2++;
		}
	}
}

void CLinkCipher::Encrypt2(unsigned char* bufMsg, int nLen)
{
	Encrypt(bufMsg, nLen);
}

void CLinkCipher::Empty5(DWORD dwData)
{
}

void CLinkCipher::ChangeCode(DWORD dwData)
{
	DWORD	dwLow	= dwData & 0xFFFF;
	DWORD	dwHigh	= dwData >> 16;
	DWORD	dwData1	= dwLow * dwLow;
	DWORD	dwData2	= dwHigh * dwHigh;
	for(int i = 0; i < 256; i += 4)
	{
		*(DWORD*)&m_bufCode1[i] ^= dwData1;
		*(DWORD*)&m_bufCode2[i] ^= dwData2;
		*(DWORD*)&m_bufCode3[i] = *(DWORD*)&m_bufCode1[i] ^ *(DWORD*)&m_bufCode2[i];
		*(DWORD*)&m_bufCode4[i] = *(DWORD*)&m_bufCode1[i] & *(DWORD*)&m_bufCode2[i];
	}
}

CLinkCipher* CLinkCipher::Clone()
{
	CLinkCipher* pCipher = new CLinkCipher(*this);
	if(!pCipher)
		return NULL;
	return pCipher;
}
