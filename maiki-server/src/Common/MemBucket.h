#ifndef	MEMBUCKET_H
#define	MEMBUCKET_H

const int	MEMBUCKET_BLOCKSIZE		= 0x400000;
const int	MEMBUCKET_MAXSMALL		= 0x1000;
const int	MEMBUCKET_LISTS			= 0x400;

struct MEM_BLOCK
{
	MEM_BLOCK*	pNext;
	int			nSize;
	int			nUsed;
	char*		pData;
};

struct MEM_BUCKET
{
	int			m_nPart1;
	int			m_nPart2;
	MEM_BLOCK*	pHead;
	MEM_BLOCK*	pCur;
	int*		setFree[MEMBUCKET_LISTS];
};

MEM_BUCKET*	MemBucketOpen	();
void		MemBucketClose	(MEM_BUCKET* pBucket);
void*		B_Alloc			(MEM_BUCKET* pBucket, int nSize);
void		B_Free			(MEM_BUCKET* pBucket, void* ptr);

#endif
