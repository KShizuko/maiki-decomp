#include <stdlib.h>
#include <stddef.h>
#include "GameDbCode/DbRecord.h"
#include "MD_Table.h"

RECSET* RECSET_Create(int num)
{
	if(num <= 0)
		return NULL;
	RECSET* recset = (RECSET*)calloc(num*sizeof(DbRecord*) + offsetof(RECSET, recs), 1);
	recset->numRecs	= num;
	return recset;
}

void RECSET_Free(RECSET* recset)
{
	for(int i = 0; i < recset->numRecs; i++)
	{
		if(recset->recs[i])
			FreeRecord(recset->recs[i]);
	}
	free(recset);
}
