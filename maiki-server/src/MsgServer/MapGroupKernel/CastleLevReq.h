#if !defined(MK_CASTLELEVREQ_H)
#define MK_CASTLELEVREQ_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include <map>

enum CASTLELEVREQDATA
{
	CASTLELEVREQDATA_ID_=0,
	CASTLELEVREQDATA_LEVEL,
	CASTLELEVREQDATA_MONEY,
	CASTLELEVREQDATA_EMONEY,
	CASTLELEVREQDATA_WOOD,
	CASTLELEVREQDATA_POPULATION,
	CASTLELEVREQDATA_BUILDING,
	CASTLELEVREQDATA_MAP_ID,
	CASTLELEVREQDATA_BUILD_OPER_LIMIT,
};
char	szCastleLevReqTable[];
typedef	CGameData<CASTLELEVREQDATA, szCastleLevReqTable, szID>	CCastleLevReqData;

class IDatabase;
class CCastleLevReqSet
{
public:
	CCastleLevReqSet();
	~CCastleLevReqSet();
	void	Release()		{ delete this; }

public:
	bool	Create		(IDatabase* pDb);
	CCastleLevReqData*	QueryLevReq	(int nLevel);

protected:
	typedef std::map<int, CCastleLevReqData*>	MAP_LEVREQ;
	MAP_LEVREQ	m_setLevReq;
};

#endif
