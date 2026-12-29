#ifndef	MD_TABLE_H
#define	MD_TABLE_H

#include "GameDbCode/DbRecord.h"

struct RECSET
{
	int			numRecs;
	DbRecord*	recs[1];
};

RECSET*	RECSET_Create	(int num);
void	RECSET_Free		(RECSET* recset);

#endif
