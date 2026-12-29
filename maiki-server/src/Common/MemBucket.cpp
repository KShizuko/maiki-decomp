#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdarg.h>
#include <time.h>
#include "MemBucket.h"

static void	MemBucketLog(const char* fmt, ...)
{
	char	szMsg[1024];
	char	szFile[256];
	va_list	args;
	va_start(args, fmt);
	vsprintf(szMsg, fmt, args);
	va_end(args);

	time_t	tNow;
	time(&tNow);
	struct tm*	pTime = localtime(&tNow);
	sprintf(szFile, "syslog\\SZ_SERVER %04d-%02d-%02d.log", pTime->tm_year + 1900, pTime->tm_mon + 1, pTime->tm_mday);
	FILE*	fp = fopen(szFile, "a+");
	if(fp)
	{
		fprintf(fp, "%02d:%02d:%02d ", pTime->tm_hour, pTime->tm_min, pTime->tm_sec);
		fprintf(fp, "%s\n", szMsg);
		fclose(fp);
	}
}

static void	alloc_block(MEM_BUCKET* pBucket)
{
	MEM_BLOCK*	pBlock = (MEM_BLOCK*)calloc(1, sizeof(MEM_BLOCK) + MEMBUCKET_BLOCKSIZE);
	if(!pBlock)
	{
		MemBucketLog("alloc_block: alloc new block failed.");
		return;
	}
	if(!pBucket->pHead)
	{
		pBucket->pCur	= pBlock;
		pBucket->pHead	= pBlock;
	}
	pBucket->pCur->pNext	= pBlock;
	pBucket->pCur			= pBlock;
	pBlock->pNext	= NULL;
	pBlock->nSize	= MEMBUCKET_BLOCKSIZE;
	pBlock->nUsed	= 0;
	pBlock->pData	= (char*)(pBlock + 1);
}

static int	bucket_index(int nSize)
{
	return ((nSize + 3) >> 2) - 1;
}

MEM_BUCKET*	MemBucketOpen()
{
	MEM_BUCKET*	pBucket = (MEM_BUCKET*)calloc(sizeof(MEM_BUCKET), 1);
	if(!pBucket)
	{
		MemBucketLog("MemBucketOpen: alloc new block failed.");
		return NULL;
	}
	alloc_block(pBucket);
	return pBucket;
}

void	MemBucketClose(MEM_BUCKET* pBucket)
{
	MEM_BLOCK*	pBlock = pBucket->pHead;
	while(pBlock)
	{
		MEM_BLOCK*	pNext = pBlock->pNext;
		free(pBlock);
		pBlock = pNext;
	}
}

void*	B_Alloc(MEM_BUCKET* pBucket, int nSize)
{
	int	nAlign	= (nSize + 3) & ~3;
	int	nTotal	= nAlign + 8;
	if(nAlign <= 0)
	{
		MemBucketLog("B_Alloc: error alloc size.");
		return NULL;
	}
	if(nAlign > MEMBUCKET_MAXSMALL)
	{
		int*	pChunk = (int*)malloc(nTotal);
		if(!pChunk)
		{
			MemBucketLog("malloc failed.");
			return NULL;
		}
		pChunk[0]	= nTotal;
		return pChunk + 2;
	}

	int	idx = bucket_index(nAlign);
	if(idx >= MEMBUCKET_LISTS)
	{
		MemBucketLog("B_Alloc bucket_index invalid.");
		return NULL;
	}
	if(pBucket->setFree[idx])
	{
		int*	pChunk = pBucket->setFree[idx];
		pBucket->setFree[idx]	= (int*)pChunk[1];
		return pChunk + 2;
	}
	if(!pBucket->pCur)
	{
		MemBucketLog("B_Alloc: cannot got block.");
		return NULL;
	}
	if(pBucket->pCur->nSize - pBucket->pCur->nUsed < nTotal)
		alloc_block(pBucket);
	int*	pChunk = (int*)(pBucket->pCur->pData + pBucket->pCur->nUsed);
	pBucket->pCur->nUsed	+= nTotal;
	pChunk[0]	= nTotal;
	pChunk[1]	= 0;
	return pChunk + 2;
}

void	B_Free(MEM_BUCKET* pBucket, void* ptr)
{
	int*	pChunk	= (int*)ptr - 2;
	int		nAlign	= pChunk[0] - 8;
	if(nAlign <= 0)
	{
		MemBucketLog("B_Free: error free size.");
		return;
	}
	if(nAlign > MEMBUCKET_MAXSMALL)
	{
		free(pChunk);
		return;
	}

	int	idx = bucket_index(nAlign);
	if(idx >= MEMBUCKET_LISTS)
	{
		MemBucketLog("B_Free bucket_index invalid.");
		return;
	}
	pChunk[1]	= (int)pBucket->setFree[idx];
	pBucket->setFree[idx]	= pChunk;
}
