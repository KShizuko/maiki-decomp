#if !defined(MK_EUDEMONRBNTYPESET_H)
#define MK_EUDEMONRBNTYPESET_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "T_SingleObjSet2.h"
#include "EudemonGradeData.h"

typedef	ISingleObjSet2<CEudemonRbnTypeData>		IEudemonRbnTypeSet;
typedef	CSingleObjSet2<CEudemonRbnTypeData>		CEudemonRbnTypeSet;

#endif
