#if !defined(MK_LEVEXP_H)
#define MK_LEVEXP_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include <map>

enum LEVEXPDATA
{
	LEVEXPDATA_ID_=0,
	LEVEXPDATA_TYPE,
	LEVEXPDATA_LEVEL,
	LEVEXPDATA_USRUPLEVEXP,
	LEVEXPDATA_EUDUPLEVEXP,
	LEVEXPDATA_STU_EXP,
	LEVEXPDATA_PERATK,
	LEVEXPDATA_OVERADJATK,
	LEVEXPDATA_PERXP,
	LEVEXPDATA_OVERADJXP,
	LEVEXPDATA_PERXPTEAM,
	LEVEXPDATA_OVERADJXPTEAM,
	LEVEXPDATA_PERKILLBONUS,
	LEVEXPDATA_OVERADJKILLBONUS,
	LEVEXPDATA_METEMPSYCHOSIS,
	LEVEXPDATA_UPLEVTIME,
	LEVEXPDATA_EXPBALLMAX,
	LEVEXPDATA_EXPLIMIT,
	LEVEXPDATA_SOULADJ,
};
char	szLevExpTable[];
typedef	CGameData<LEVEXPDATA, szLevExpTable, szID>	CLevExpData;

enum
{
	OVERADJUST_AUTO = 0,
	OVERADJUST_ATK,
	OVERADJUST_XP,
	OVERADJUST_XPTEAM,
	OVERADJUST_KILLBONUS,
	OVERADJUST_LAST,
};

class IRole;
class IDatabase;
class CLevExpSet
{
public:
	CLevExpSet()		{}
	~CLevExpSet();
	void	Release()		{ delete this; }

public:
	bool	Create		(IDatabase* pDb);
	CLevExpData*	QueryLevExp	(OBJID idType, int nLevel);
	__int64	AdjustExp	(IRole* pTarget, __int64 i64Exp, int nType, int nPercent);

protected:
	typedef std::map<DWORD, CLevExpData*>	MAP_LEVEXP;
	MAP_LEVEXP	m_setLevExp;
};

#endif
