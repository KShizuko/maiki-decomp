#if !defined(MK_EUDEMONGRADEDATASET_H)
#define MK_EUDEMONGRADEDATASET_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "T_SingleObjSet2.h"
#include "EudemonGradeData.h"

typedef	ISingleObjSet2<CEudemonGradeData>		IEudemonGradeDataSet;
typedef	CSingleObjSet2<CEudemonGradeData>		CEudemonGradeDataSet;

#endif
