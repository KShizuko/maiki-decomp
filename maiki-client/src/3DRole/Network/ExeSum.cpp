#include "ExeSum.h"
#include "ProcessProbe.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <new>

CExeSum* CExeSum::s_pInstance = NULL;

CExeSum::CExeSum()
{
	m_dwPoly = 0x04C11DB7;
	this->InitTable();
}

CExeSum::~CExeSum()
{
	s_pInstance = NULL;
}

void CExeSum::InitTable()
{
	for (int i = 0; i <= 0xFF; i++)
	{
		unsigned long uValue = ((CCrc32*)this)->Reflect(i, 8) << 24;
		for (int j = 8; j != 0; j--)
			uValue = ((uValue & 0x80000000) ? m_dwPoly : 0) ^ (uValue << 1);
		m_table[i] = ((CCrc32*)this)->Reflect(uValue, 32);
	}
}

int CExeSum::FileSum(const char* pszFile)
{
	char szPath[_MAX_PATH];
	char szDrive[4] = "";
	char szDir[0x100], szName[0x100], szExt[0x100];
	if (!pszFile)
	{
		::GetModuleFileNameA(::GetModuleHandleA(NULL), szPath, _MAX_PATH);
		_splitpath(szPath, szDrive, szDir, szName, szExt);
	}
	else
		strcpy(szPath, pszFile);

	int nSum = 0;
	FILE* fp = fopen(szPath, "rb");
	if (!fp)
	{
		int nDrive;
		memcpy(&nDrive, szDrive, sizeof(nDrive));
		return nDrive;
	}
	char buf[0x400];
	memset(buf, 0, sizeof(buf));
	int nRead;
	do
	{
		memset(buf, 0, sizeof(buf));
		nRead = (int)fread(buf, 1, 0x400, fp);
		for (DWORD i = 0; i < (DWORD)nRead; i++)
			nSum += (signed char)buf[i];
	}
	while (nRead >= 0x400);
	fclose(fp);
	return nSum;
}

CExeSum* CExeSum::GetInstance()
{
	if (!s_pInstance)
	{
		CExeSum* pSum = new (std::nothrow) CExeSum;
		s_pInstance = pSum;
	}
	return s_pInstance;
}

WORD CExeSum::DestroyInstance()
{
	if (s_pInstance)
		delete s_pInstance;
	return 0;
}

int ExeSum(const char* pszFile)
{
	CExeSum* pSum = CExeSum::GetInstance();
	if (!pSum)
		return 0;
	int nSum = pSum->FileSum(pszFile);
	CExeSum::DestroyInstance();
	return nSum;
}
