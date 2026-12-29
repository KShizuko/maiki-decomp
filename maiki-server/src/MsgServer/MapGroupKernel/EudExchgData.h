#if !defined(MK_EUDEXCHGDATA_H)
#define MK_EUDEXCHGDATA_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "ConstGameData.h"
#include "GameObj.h"
#include "T_KeyDataSet.h"

enum EUDEXCHGDATA
{
	EUDEXCHGDATA_ID_=0,
	EUDEXCHGDATA_ITEMTYPE_ID,
	EUDEXCHGDATA_COST,
};
char	szEudExchgTable[];
typedef	CConstGameData<int, szEudExchgTable, EUDEXCHGDATA_ID_>		CEudExchgData;
typedef	CKeyDataSet<CEudExchgData>		CEudExchgDataSet;

#endif
