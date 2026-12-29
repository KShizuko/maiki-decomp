#ifndef _S_CELL_H
#define _S_CELL_H

#include <windows.h>

const int	LAYER_TOP			= -1;

const int	MASK_SEARCHED		= 0x80;
const int	MASK_ROLECOUNT		= 0x7F;
const int	MASK_MASK			= 0x0001;
const int	MASK_ALTITUDE		= 0xFFFE;
const int	MAX_IDXLAYER		= 0xFFFF;
const int	IDXLAYER_NONE		= USHORT(-1);
const int	DEFAULT_FLOORATTR	= 0;
const int	ALTITUDE_LIMIT		= 32767;

const int	SIZE_CELL			= 3;

int		GetLayerIdx		(char* pCell);
void	SetLayerIdx		(char* pCell, USHORT idx);

#endif
