#if !defined(MK_DROPRULEDATA_H)
#define MK_DROPRULEDATA_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include <map>

enum DROPRULEDATA
{
	DROPRULEDATA_ID_=0,
	DROPRULEDATA_TYPE,
	DROPRULEDATA_CHANCE,
	DROPRULEDATA_ITEMTYPE_ID,
	DROPRULEDATA_QUALITY0,
	DROPRULEDATA_QUALITY1,
	DROPRULEDATA_QUALITY2,
	DROPRULEDATA_QUALITY3,
	DROPRULEDATA_QUALITY4,
	DROPRULEDATA_GEM_NONE,
	DROPRULEDATA_GEM,
	DROPRULEDATA_ADDITION_NONE,
	DROPRULEDATA_ADDITION,
	DROPRULEDATA_EUDEMON_ATK_NONE,
	DROPRULEDATA_EUDEMON_ATK,
	DROPRULEDATA_IDENTIFY_NONE,
	DROPRULEDATA_IDENTIFY,
};
char	szDropRuleTable[];
typedef	CGameData<DROPRULEDATA, szDropRuleTable, szID>	CDropRuleData;

class IDatabase;
class CDropRuleDataSet
{
public:
	CDropRuleDataSet();
	virtual ~CDropRuleDataSet();
	ULONG	Release()				{ delete this; return 0; }

public:
	bool	Create		(IDatabase* pDb);
	int		SumChance	(int nType);
	CDropRuleData*	Pick	(int nType, int nRand);

protected:
	typedef std::map<OBJID, CDropRuleData*>	MAP_DATA;
	MAP_DATA	m_map;
};

#endif
