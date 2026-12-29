#include "EncryptData.h"
#include "Hero.h"
#include "RC5_321216.h"

#define f_rnd(i,a,b,c,d)                    \
        u = _rotl(d * (d + d + 1), 5);       \
        t = _rotl(b * (b + b + 1), 5);       \
        a = _rotl(a ^ t, u) + l_key[i];      \
        c = _rotl(c ^ u, t) + l_key[i + 1]

#define i_rnd(i,a,b,c,d)                    \
        u = _rotl(d * (d + d + 1), 5);       \
        t = _rotl(b * (b + b + 1), 5);       \
        c = _rotr(c - l_key[i + 1], t) ^ u;  \
        a = _rotr(a - l_key[i], u) ^ t

DWORD *CEncryptData::set_key(const DWORD in_key[], const DWORD key_len)
{   
	DWORD  i, j, k, a, b, l[8], t;

    l_key[0] = 0xb7e15163;

    for(k = 1; k < 44; ++k)
        
        l_key[k] = l_key[k - 1] + 0x9e3779b9;

    for(k = 0; k < key_len / 32; ++k)

        l[k] = in_key[k];

    t = (key_len / 32) - 1;
	if(t>key_len)
		t=0;
    a = b = i = j = 0;

    for(k = 0; k < 132; ++k)
    {
		a = _rotl(l_key[i] + a + b, 3); b += a;
        b = _rotl(l[j] + b, b);
        l_key[i] = a; l[j] = b;
        i = (i == 43 ? 0 : i + 1);
        j = (j == t ? 0 : j + 1);
    }

    return l_key;
};

inline void CEncryptData::encrypt(const DWORD in_blk[4], DWORD out_blk[4])
{   
	DWORD  a,b,c,d,t,u;

    a = in_blk[0]; b = in_blk[1] + l_key[0];
    c = in_blk[2]; d = in_blk[3] + l_key[1];

    f_rnd( 2,a,b,c,d); f_rnd( 4,b,c,d,a);
    f_rnd( 6,c,d,a,b); f_rnd( 8,d,a,b,c);
    f_rnd(10,a,b,c,d); f_rnd(12,b,c,d,a);
    f_rnd(14,c,d,a,b); f_rnd(16,d,a,b,c);
    f_rnd(18,a,b,c,d); f_rnd(20,b,c,d,a);
    f_rnd(22,c,d,a,b); f_rnd(24,d,a,b,c);
    f_rnd(26,a,b,c,d); f_rnd(28,b,c,d,a);
    f_rnd(30,c,d,a,b); f_rnd(32,d,a,b,c);
    f_rnd(34,a,b,c,d); f_rnd(36,b,c,d,a);
    f_rnd(38,c,d,a,b); f_rnd(40,d,a,b,c);

    out_blk[0] = a + l_key[42]; out_blk[1] = b;
    out_blk[2] = c + l_key[43]; out_blk[3] = d;
};

inline void CEncryptData::decrypt(const DWORD in_blk[4], DWORD out_blk[4])
{   
	DWORD  a,b,c,d,t,u;

    d = in_blk[3]; c = in_blk[2] - l_key[43]; 
    b = in_blk[1]; a = in_blk[0] - l_key[42];

    i_rnd(40,d,a,b,c); i_rnd(38,c,d,a,b);
    i_rnd(36,b,c,d,a); i_rnd(34,a,b,c,d);
    i_rnd(32,d,a,b,c); i_rnd(30,c,d,a,b);
    i_rnd(28,b,c,d,a); i_rnd(26,a,b,c,d);
    i_rnd(24,d,a,b,c); i_rnd(22,c,d,a,b);
    i_rnd(20,b,c,d,a); i_rnd(18,a,b,c,d);
    i_rnd(16,d,a,b,c); i_rnd(14,c,d,a,b);
    i_rnd(12,b,c,d,a); i_rnd(10,a,b,c,d);
    i_rnd( 8,d,a,b,c); i_rnd( 6,c,d,a,b);
    i_rnd( 4,b,c,d,a); i_rnd( 2,a,b,c,d);

    out_blk[3] = d - l_key[1]; out_blk[2] = c; 
    out_blk[1] = b - l_key[0]; out_blk[0] = a; 
};

CEncryptData::CEncryptData()
{
	DWORD dwPassWord[4]={::RandGet(INT_MAX, true), ::RandGet(INT_MAX), ::RandGet(INT_MAX), ::RandGet(INT_MAX)};
	this->set_key(dwPassWord, 4);
	this->SetValue(0);
}

CEncryptData::~CEncryptData()
{

}

void CEncryptData::SetValue(int nData)
{
	if( nData > 0)
		int fda = 0;
	DWORD dwTemp[4]={nData&0x000000ff, (nData>>8)&0x000000ff, (nData>>16)&0x000000ff, (nData>>24)&0x000000ff};
	this->encrypt(dwTemp, m_dwValue);
}
int CEncryptData::GetValue(void)
{
	DWORD dwTemp[4]={0,0,0,0};
	this->decrypt(m_dwValue, dwTemp);
	DWORD dwLife = (dwTemp[0] + ((dwTemp[1]<<8)&0x0000ff00) + ((dwTemp[2]<<16)&0x00ff0000) + ((dwTemp[3]<<24)&0xff000000));
	return (int)(dwTemp[0] + ((dwTemp[1]<<8)&0x0000ff00) + ((dwTemp[2]<<16)&0x00ff0000) + ((dwTemp[3]<<24)&0xff000000));
}
CRc5_321216*	g_pEncryptRc5	= NULL;
void ResetEncryptRc5(void)
{
	if(g_pEncryptRc5)
		delete g_pEncryptRc5;
	g_pEncryptRc5 = NULL;
	g_pEncryptRc5 = new CRc5_321216;
	srand(::TimeGet());
	unsigned char bufKey[RC5_16];
	for(unsigned int i = 0; i < RC5_16; i++)
		bufKey[i] = rand() % 256;
	g_pEncryptRc5->Rc5InitKey(bufKey);
}
CEncryptString::CEncryptString()
{
	memset(m_dwKey, 0, sizeof(m_dwKey));
	for(int i = 0; i < MAXESTR; i++)
		m_szBuffer[i] = (char)this->Random(255);
	m_szBuffer[0] = 0;
	DWORD dwKey[16];
	for(int j = 0; j < 16; j++)
		{ dwKey[j] = this->Random(255); dwKey[j] = (dwKey[j] << 8) + this->Random(255); dwKey[j] = (dwKey[j] << 8) + this->Random(255); dwKey[j] = (dwKey[j] << 8) + this->Random(255); }
	this->SetKey(dwKey, 16);
	m_dwData208 = 0;
	m_dwLength = 0;
	this->SetString("");
}
CEncryptString::~CEncryptString(){ this->ClassEnd(); }
void CEncryptString::SetString(const char* pszString)
{
	MYASSERT(pszString);
	MYASSERT(strlen(pszString) < MAXESTR);
	if(!pszString || strlen(pszString) >= MAXESTR)
		return;
	m_dwLength = strlen(pszString);
	memset(m_szBuffer, 0, sizeof(m_szBuffer));
	strcpy(m_szBuffer, pszString);
	for(DWORD i = 0; i < m_dwLength + 1; i++)
		m_szBuffer[i] ^= (char)(((i - 0x29) * i * 0x67) ^ ((const BYTE*)m_dwKey)[i & 0xFF] ^ ((i >> 4) * 0x66));
}
char* CEncryptString::GetString(void)
{
	static char s_szString[4][MAXESTR];
	static DWORD s_dwIndex = 0;
	char* pszString = s_szString[s_dwIndex++ & 3];
	memcpy(pszString, m_szBuffer, MAXESTR);
	for(DWORD i = 0; i < m_dwLength + 1; i++)
		pszString[i] ^= (char)(((i - 0x29) * i * 0x67) ^ ((const BYTE*)m_dwKey)[i & 0xFF] ^ ((i >> 4) * 0x66));
	pszString[m_dwLength] = 0;
	return pszString;
}
void CEncryptString::SetKey(const DWORD* pKey, DWORD dwLen)
{
	for(DWORD i = 0; i < ESTRINGPASLENGTH; i++)
		m_dwKey[i] = pKey[i % dwLen];
}
void CEncryptString::GetRc5String(CRc5_321216* pRc5, char* pszBuf, DWORD dwSize)
{
	if(!pRc5 || !pszBuf)
		return;
	int nSize = MAXESTR;
	if(dwSize < (DWORD)MAXESTR)
		nSize = dwSize;
	char szBuf[MAXESTR];
	memcpy(szBuf, m_szBuffer, MAXESTR);
	int nLen8 = (nSize / 8) * 8;
	if(nLen8 > 0 && nLen8 / 8 > 0)
	{
		int nBlocks = nLen8 / 8;
		for(int k = 0; k < nBlocks; k++)
		{
			DWORD dwSub0 = pRc5->m_bufSub[0];
			DWORD le = 0;
			for(int i = k * 8; i < k * 8 + 4; i++)
			{
				BYTE ucText = (BYTE)(szBuf[i] ^ (char)(((i - 0x29) * i * 0x67) ^ ((const BYTE*)m_dwKey)[i % 256] ^ ((i >> 4) * 0x66)));
				le += ((DWORD)((const BYTE*)&dwSub0)[i - k * 8] << ((i - k * 8) * 8)) + ((DWORD)ucText << ((i - k * 8) * 8));
			}
			DWORD dwSub1 = pRc5->m_bufSub[1];
			DWORD re = 0;
			for(int i = k * 8 + 4; i < k * 8 + 8; i++)
			{
				BYTE ucText = (BYTE)(szBuf[i] ^ (char)(((i - 0x29) * i * 0x67) ^ ((const BYTE*)m_dwKey)[i % 256] ^ ((i >> 4) * 0x66)));
				re += ((DWORD)((const BYTE*)&dwSub1)[i - k * 8 - 4] << ((i - k * 8 - 4) * 8)) + ((DWORD)ucText << ((i - k * 8 - 4) * 8));
			}
			for(int r = 1; r <= RC5_12; r++)
			{
				le = _rotl(le ^ re, re & 0x1F) + pRc5->m_bufSub[2 * r];
				re = _rotl(re ^ le, le & 0x1F) + pRc5->m_bufSub[2 * r + 1];
			}
			*(DWORD*)(szBuf + k * 8) = le;
			*(DWORD*)(szBuf + k * 8 + 4) = re;
		}
	}
	memcpy(pszBuf, szBuf, nSize);
}
char* CEncryptString::GetString(char* pszBuf, DWORD dwSize)
{
	static char s_szNull[4];
	if(!pszBuf)
		return s_szNull;
	char szBuf[MAXESTR];
	memcpy(szBuf, m_szBuffer, MAXESTR);
	for(DWORD i = 0; i < m_dwLength + 1; i++)
	{
		if(i >= dwSize)
			break;
		pszBuf[i] = (char)(((i - 0x29) * i * 0x67) ^ ((const BYTE*)m_dwKey)[i & 0xFF] ^ ((i >> 4) * 0x66) ^ szBuf[i]);
	}
	pszBuf[dwSize - 1] = 0;
	return pszBuf;
}
void CEncryptString::Copy(CEncryptString& str)
{
	this->SetData208(str.m_dwData208);
	char szBuf[MAXESTR] = "";
	this->SetString(str.GetString(szBuf, MAXESTR));
}
static DWORD s_dwRandSeed = 0xE89;
DWORD CEncryptString::Random(int nMax, BOOL bReset)
{
	DWORD dwSeed = bReset ? ::TimeGet() : s_dwRandSeed;
	dwSeed = (dwSeed * 13661 + 0x17061B) % 0x6CF39B;
	s_dwRandSeed = dwSeed;
	return dwSeed / (0x6CF39B / nMax + 1);
}
void CEncryptString::SetData208(DWORD dwData)
{
	m_dwData208 = dwData;
	this->SetString("");
}
void CEncryptString::ClassEnd(void)
{
	char szEnd[32];
	strcpy(szEnd, "this is Class End");
}
