#if !defined(MK_EUDTRAINDMGDATASET_H)
#define MK_EUDTRAINDMGDATASET_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "ConstGameData.h"
#include "GameObj.h"
#include "T_KeyDataSet.h"

enum EUDTRAINDMGDATA
{
	EUDTRAINDMG_Id,
	EUDTRAINDMG_DeltaLevel,
	EUDTRAINDMG_DmgAdd,
};
char	szEudTrainDmgTable[];
typedef	CConstGameData<int, szEudTrainDmgTable, EUDTRAINDMG_Id>		CEudTrainDmgData;
typedef	CKeyDataSet<CEudTrainDmgData>		CEudTrainDmgDataSet;

#endif
