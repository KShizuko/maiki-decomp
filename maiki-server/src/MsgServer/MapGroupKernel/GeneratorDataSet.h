#if !defined(MK_GENERATORDATASET_H)
#define MK_GENERATORDATASET_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "T_SingleObjSet2.h"
#include "GameData.h"
#include "GameObj.h"

enum GENERATORDATA
{
	GENDATA_ID_=0,
	GENDATA_MAPID,
	GENDATA_BOUND_X,
	GENDATA_BOUND_Y,
	GENDATA_BOUND_CX,
	GENDATA_BOUND_CY,
	GENDATA_GRID,
	GENDATA_REST_SECS,
	GENDATA_MAX_PER_GEN,
	GENDATA_NPCTYPE,
	GENDATA_TIMER_BEGIN,
	GENDATA_TIMER_END,
	GENDATA_BORN_X,
	GENDATA_BORN_Y,
	GENDATA_MAX_AMOUNT,
};
char	szGeneratorTable[];
typedef	CGameData<int, szGeneratorTable, szID>		CGeneratorData;
typedef	ISingleObjSet2<CGeneratorData>		IGeneratorDataSet;
typedef	CSingleObjSet2<CGeneratorData>		CGeneratorDataSet;

#endif
