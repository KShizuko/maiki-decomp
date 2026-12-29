#include <stdio.h>
#include <stdlib.h>
#include "AuthCoder.h"

CAuthCoder::~CAuthCoder()
{
	m_setKey.clear();
	m_mapData.clear();
}

bool CAuthCoder::Init()
{
	char	szFile[] = "verify.dat";
	FILE* fp = fopen(szFile, "r");
	if(!fp)
		return false;

	struct { DWORD key; AUTHCODE_DATA data; } rec;
	while(fread(&rec, 1, sizeof(rec), fp) == sizeof(rec))
	{
		m_setKey.push_back(rec.key);
		m_mapData[rec.key] = rec.data;
	}

	fclose(fp);
	return true;
}

DWORD CAuthCoder::GetCode(DWORD key, DWORD idUser)
{
	MAP_DATA::iterator i = m_mapData.find(key);
	if(i == m_mapData.end())
		return 0;

	AUTHCODE_DATA data = i->second;
	return data.v[(DWORD)AuthCodeMix(idUser) % 3];
}

DWORD CAuthCoder::GetRandKey()
{
	unsigned int n = m_setKey.size();
	if(n == 0)
		return 0;
	return m_setKey[(unsigned int)rand() % n];
}

int AuthCodeMix(int n)
{
	return n ^ 0x4B4;
}
