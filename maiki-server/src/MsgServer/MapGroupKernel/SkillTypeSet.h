#if !defined(MK_SKILLTYPESET_H)
#define MK_SKILLTYPESET_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include <map>

enum SKILLTYPEDATA
{
	SKILLTYPEDATA_ID_=0,
	SKILLTYPEDATA_TYPE,
	SKILLTYPEDATA_SORT,
	SKILLTYPEDATA_NAME,
	SKILLTYPEDATA_MULTI,
	SKILLTYPEDATA_TARGET,
	SKILLTYPEDATA_LEVEL,
	SKILLTYPEDATA_CONSUME_TYPE,
	SKILLTYPEDATA_CONSUME_AMOUNT,
	SKILLTYPEDATA_INTONE_SPEED,
	SKILLTYPEDATA_STEP_SECS,
	SKILLTYPEDATA_DELAY_MS,
	SKILLTYPEDATA_RANGE,
	SKILLTYPEDATA_DISTANCE,
	SKILLTYPEDATA_STATUS,
	SKILLTYPEDATA_NEED_PROF,
	SKILLTYPEDATA_NEED_EXP,
	SKILLTYPEDATA_AUTO_UPLEV,
	SKILLTYPEDATA_NEED_LEVEL,
	SKILLTYPEDATA_AUTO_LEARN,
};
char	szSkillTypeTable[];
typedef	CGameData<SKILLTYPEDATA, szSkillTypeTable, szID>	CSkillTypeData;

class IDatabase;
class CSkillType
{
public:
	CSkillType();
	virtual ~CSkillType();
	ULONG	Release()				{ delete this; return 0; }

public:
	bool	Create	(IDatabase* pDb);
	CSkillTypeData*	QuerySkillType	(int nType, int nLevel);		CSkillTypeData*	GetObj	(int nType, int nLevel)		{ return QuerySkillType(nType, nLevel); }

protected:
	typedef std::map<int, CSkillTypeData*>	MAP_TYPE;
	MAP_TYPE	m_setType;
};

#endif
