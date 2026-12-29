#if !defined(MK_BONUSPOINTTYPESET_H)
#define MK_BONUSPOINTTYPESET_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include "T_KeyDataSet.h"

enum BONUSPOINTDATA
{
	BPDATA_ID_=0,
	BPDATA_ITEMTYPE_ID,
	BPDATA_BONUS_POINTS,
};
char	szBonusPointTypeTable[];
typedef	CGameData<int, szBonusPointTypeTable, szID>		CBonusPointTypeData;
typedef	CKeyDataSet<CBonusPointTypeData>		CBonusPointTypeSet;

#endif
