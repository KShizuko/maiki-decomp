#include "s_Cell.h"

int GetLayerIdx(char* pCell)
{
	if(pCell[0] & 0x80)
		return IDXLAYER_NONE;
	return *(USHORT*)(pCell+1);
}

void SetLayerIdx(char* pCell, USHORT idx)
{
	pCell[0] &= 0x7F;
	*(USHORT*)(pCell+1) = idx;
}
