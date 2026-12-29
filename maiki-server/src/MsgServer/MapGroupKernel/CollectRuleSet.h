#if !defined(MK_COLLECTRULESET_H)
#define MK_COLLECTRULESET_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "ConstGameData.h"
#include "GameObj.h"
#include "T_KeyDataSet.h"

enum COLLECTRULEDATA
{
	CRULE_Id,
	CRULE_MonsterId,
	CRULE_BaseSuc,
	CRULE_SampleSuc,
	CRULE_Escape,
	CRULE_CostEp,
	CRULE_Exp,
	CRULE_BaseDice,
	CRULE_NeedMonsterbook,
	CRULE_VipReq,
};
char	szCollectRuleTable[];
typedef	CConstGameData<int, szCollectRuleTable, CRULE_Id>		CCollectRuleData;
typedef	CKeyDataSet<CCollectRuleData>		CCollectRuleSet;

#endif
