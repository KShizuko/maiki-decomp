#ifndef	DBCOMMON_H
#define	DBCOMMON_H

#include <stdlib.h>

const int	SOLID_BLOCKSIZE		= 0x200000;

struct SOLID_BLOCK
{
	char*		pBase;
	int			nFree;
	int			nUsed;
};

bool	GetTableName	(const char* szSQL, char* szBuf, int nLen);
bool	IsSelectAll		(char* szSQL);
char*	CopyString		(const char* szStr);
char*	solidString		(const char* szStr);
void*	DbCalloc		(int nNum, int nSize);

#endif
