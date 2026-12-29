#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <string.h>
#include "common.h"
#include "CacheFile.h"

const int	CFILE_BUFSIZE	= 0x1000;
const int	MAX_CFILES		= 0x400;
const int	CFILE_HASHSIZE	= 0x100;

struct CFILE
{
	char*	pBuf;
	int		nLen;
	int		nSize;
	char*	pName;
	CFILE*	pNext;
	CFILE*	pHashNext;
};

static struct
{
	CFILE	setFile[MAX_CFILES];
	CFILE*	setHash[CFILE_HASHSIZE];
	CFILE*	pFileList;
	int		nFiles;
} s_xCacheFile;

static inline char	CacheFile_Lower(char ch)	{ return (ch >= 'A' && ch <= 'Z') ? (char)(ch + ('a' - 'A')) : ch; }

static int	CacheFile_Hash(const char* pszFile)
{
	int	nHash = 0;
	for(int i = 0; pszFile[i]; i++)
		nHash	+= CacheFile_Lower(pszFile[i]) * (0x77 + i);
	return nHash & (CFILE_HASHSIZE-1);
}

static CFILE*	CacheFile_Find(const char* pszFile)
{
	for(CFILE* p = s_xCacheFile.setHash[CacheFile_Hash(pszFile)]; p; p = p->pHashNext)
	{
		if(_stricmp(pszFile, p->pName) == 0)
			return p;
	}
	return NULL;
}

static CFILE*	CacheFile_Get(const char* pszFile)
{
	if(pszFile == NULL)
	{
		LOGERROR("CacheFile_Get: Null parameter");
		return NULL;
	}

	CFILE* p = CacheFile_Find(pszFile);
	if(p)
		return p;

	if(s_xCacheFile.nFiles > MAX_CFILES)
	{
		LOGERROR("MAX_CFILES");
		return NULL;
	}

	p	= &s_xCacheFile.setFile[s_xCacheFile.nFiles];
	s_xCacheFile.nFiles++;
	p->pName	= _strdup(pszFile);
	p->nSize	= CFILE_BUFSIZE;
#pragma push_macro("new")
#undef	new
	p->pBuf		= (char*)operator new(CFILE_BUFSIZE);
#pragma pop_macro("new")
	p->pNext	= s_xCacheFile.pFileList;
	s_xCacheFile.pFileList	= p;

	int	nHash	= CacheFile_Hash(pszFile);
	p->pHashNext	= s_xCacheFile.setHash[nHash];
	s_xCacheFile.setHash[nHash]	= p;
	return p;
}

static bool	CacheFile_Flush(CFILE* p)
{
	if(!p)
	{
		LOGERROR("CacheFile_Flush parameter");
		return false;
	}

	if(p->nLen == 0)
		return true;

	FILE* fp = fopen(p->pName, "a+");
	if(!fp)
	{
		p->nLen	= 0;
		LOGERROR("fopen %s failed.", p->pName);
		return false;
	}

	fwrite(p->pBuf, p->nLen, 1, fp);
	fclose(fp);
	p->nLen	= 0;
	return true;
}

bool	CacheFile_Write(const char* pszFile, const char* fmt, ...)
{
	CFILE* p = CacheFile_Get(pszFile);
	if(!p)
		return false;

	char	szBuf[0x400];
	va_list	args;
	va_start(args, fmt);
	_vsnprintf(szBuf, 0x3FF, fmt, args);
	va_end(args);
	szBuf[0x3FF]	= 0;

	int	nLen	= strlen(szBuf);
	if(p->nLen + nLen >= p->nSize)
	{
		if(!CacheFile_Flush(p))
			return false;
	}

	memcpy(p->pBuf + p->nLen, szBuf, nLen);
	p->nLen	+= nLen;
	return true;
}

void	CacheFile_FlushAll()
{
	for(int i = 0; i < s_xCacheFile.nFiles; i++)
		CacheFile_Flush(&s_xCacheFile.setFile[i]);
}

void	CacheFile_Release()
{
	CacheFile_FlushAll();
	for(int i = 0; i < s_xCacheFile.nFiles; i++)
	{
		CFILE* p = &s_xCacheFile.setFile[i];
		if(p)
		{
			free(p->pBuf);
			free(p->pName);
		}
	}
	memset(s_xCacheFile.setFile, 0, sizeof(s_xCacheFile.setFile));
}
