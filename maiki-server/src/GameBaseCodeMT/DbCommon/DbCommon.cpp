#include <string.h>
#include "common.h"
#include "DbCommon.h"
bool GetTableName(const char* szSQL, char* szBuf, int nLen)
{
	CHECKF(szSQL && szSQL[0]);
	const char* pos = strstr(szSQL, "FROM");
	if(!pos)
		pos = strstr(szSQL, "from");
	CHECKF(pos);
	pos = strstr(pos, " ");
	pos += strspn(pos, " ");
	const char* last = pos;
	while(*last && *last != ' ')
		last++;
	CHECKF(pos != last);
	CHECKF(nLen > last-pos);
	strncpy(szBuf, pos, last-pos);
	szBuf[last-pos] = 0;
	return true;
}

bool IsSelectAll(char* szSQL)
{
	return strstr(_strupr(szSQL), "SELECT * FROM") != NULL;
}

char* CopyString(const char* szStr)
{
	if(!szStr || !szStr[0])
		return NULL;
	char* p = (char*)calloc(strlen(szStr)+1, 1);
	strcpy(p, szStr);
	return p;
}

static SOLID_BLOCK*	s_pSolid = NULL;

char* solidString(const char* szStr)
{
	if(!s_pSolid)
	{
		s_pSolid = (SOLID_BLOCK*)calloc(sizeof(SOLID_BLOCK) + SOLID_BLOCKSIZE, 1);
		s_pSolid->nFree	= SOLID_BLOCKSIZE;
		s_pSolid->nUsed	= 0;
		s_pSolid->pBase	= (char*)s_pSolid + sizeof(SOLID_BLOCK);
	}

	int nNeed = (int)(strlen(szStr) + 4) & ~3;
	if(nNeed > s_pSolid->nFree)
	{
		LOGERROR("solidString overflow");
		return CopyString(szStr);
	}

	char* p = s_pSolid->pBase + s_pSolid->nUsed;
	s_pSolid->nFree	-= nNeed;
	strcpy(p, szStr);
	s_pSolid->nUsed	+= nNeed;
	return p;
}

void* DbCalloc(int nNum, int nSize)
{
	return calloc(nNum, nSize);
}
