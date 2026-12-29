#if !defined(MK_CASTLEBUILDTYPE_H)
#define MK_CASTLEBUILDTYPE_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include <map>

enum BUILDTYPEDATA
{
	BUILDTYPEDATA_ID_=0,
	BUILDTYPEDATA_TYPE,
	BUILDTYPEDATA_EFFECT,
	BUILDTYPEDATA_MONEY,
	BUILDTYPEDATA_WOOD,
	BUILDTYPEDATA_STONE,
	BUILDTYPEDATA_EMONEY,
	BUILDTYPEDATA_REQ_BUILD,
	BUILDTYPEDATA_BUILD_OFFICIAL,
	BUILDTYPEDATA_BUILD_RANK,
	BUILDTYPEDATA_SPECIAL_SKILL,
	BUILDTYPEDATA_LINK_MAP,
	BUILDTYPEDATA_CASTLE_SUPPORT,
	BUILDTYPEDATA_TASK_ID,
};
char	szBuildTypeTable[];
typedef	CGameData<BUILDTYPEDATA, szBuildTypeTable, szID>	CBuildTypeData;

class IDatabase;
class CCastleBuildTypeSet
{
public:
	CCastleBuildTypeSet();
	~CCastleBuildTypeSet();
	void	Release()		{ delete this; }

public:
	bool	Create		(IDatabase* pDb);
	CBuildTypeData*	QueryBuildType	(OBJID idType);

protected:
	typedef std::map<OBJID, CBuildTypeData*>	MAP_BUILDTYPE;
	MAP_BUILDTYPE	m_setBuildType;
};

#endif
