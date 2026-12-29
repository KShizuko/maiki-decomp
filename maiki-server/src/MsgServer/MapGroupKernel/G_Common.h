#if !defined(MK_G_COMMON_H)
#define MK_G_COMMON_H

#if _MSC_VER > 1000
#pragma once
#endif

#include <windows.h>
#include <time.h>
#include "define.h"

time_t		GetServerTime		();
bool		IsInCircleRange		(int x, int y, int nCenterX, int nCenterY, int nRange);
bool		IsInCircle			(const POINT& pos, const POINT& posCenter, int nRange);
int			CalcEudAttrScore	(int nValue, int nData1, int nData3, int nData2, int nKind, bool bReborn);
int			CalcEudGrowScore	(int nValue, int nData1, int nData3, int nData2, int nKind, bool bReborn);
bool		Cheat_CodeIsValid	();
const char*	Cheat_GetCode		();
void		Cheat_SetCode		(const char* pszCode, int nLen);
DWORD		CalcItemChkSum		(OBJID id, OBJID idType, DWORD dwGem1, DWORD dwGem2, DWORD dwMagic3);
DWORD		CalcEudemonChkSum	(OBJID id, DWORD dwSum1, DWORD dwSum2, DWORD dwSum3, DWORD dwReborn);
DWORD		EmoneyChkSum		(OBJID idAccount, DWORD dwEmoney, DWORD dwEmoney2);
bool		EmoneyCostLog		(DWORD d1, DWORD d2, DWORD d3, DWORD d4, DWORD d5, DWORD d6, DWORD d7, DWORD d8, DWORD d9, DWORD d10);
bool		GmActionLog			(DWORD d1, DWORD d2, DWORD d3, DWORD d4, DWORD d5, DWORD d6, DWORD d7, DWORD d8, DWORD d9);

#endif
