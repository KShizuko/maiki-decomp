#include "windows.h"
#include "define.h"
#include "GameLogicFunc.h"

int GetEffectByStatus(int nStatus)
{
	switch(nStatus)
	{
	case 1:	return 2;
	case 2:	return 5;
	case 3:	return 9;
	case 4:	return 1;
	case 9:	return 4;
	case 10:	return 20;
	case 12:	return 17;
	case 13: case 19: case 109:	return 21;
	case 14:	return 10;
	case 15:	return 19;
	case 16:	return 18;
	case 17:	return 13;
	case 18:	return 8;
	case 24: case 25: case 26:	return 14;
	case 27:	return 11;
	case 30:	return 34;
	case 38: case 39:	return 23;
	case 40:	return 35;
	case 41:	return 36;
	case 43:	return 37;
	case 45:	return 38;
	case 46:	return 39;
	case 47:	return 40;
	case 48:	return 41;
	case 49:	return 42;
	case 50:	return 43;
	case 51:	return 44;
	case 52:	return 45;
	case 60:	return 3;
	case 100:	return 46;
	case 101:	return 47;
	case 102:	return 48;
	case 103:	return 49;
	case 104:	return 50;
	case 105:	return 51;
	case 106: case 110:	return 52;
	case 107:	return 53;
	case 108:	return 54;
	case 120:	return 58;
	case 158:	return 61;
	case 163:	return 56;
	case 164:	return 63;
	case 165:	return 64;
	case 171:	return 29;
	case 175:	return 65;
	}
	return 0;
}

bool TestEffect(const EFFECT_SET& setEffect, int nEffect)
{
	CHECKF(nEffect >= 0 && nEffect < 128);

	if(nEffect == 0)
		return true;

	nEffect--;
	return (setEffect.setBit[nEffect / 32] & (1 << (nEffect % 32))) != 0;
}
