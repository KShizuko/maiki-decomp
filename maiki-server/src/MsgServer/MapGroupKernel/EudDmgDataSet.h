#if !defined(MK_EUDDMGDATASET_H)
#define MK_EUDDMGDATASET_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include <map>

enum EUDDMGDATA
{
	EUDDMGDATA_ID_=0,
	EUDDMGDATA_MST_TYPE_ID,
	EUDDMGDATA_EUD_TYPE_ID,
	EUDDMGDATA_REQ_DMG_TYPE,
	EUDDMGDATA_REQ_STAR_LEV,
	EUDDMGDATA_EUD_ATK_DMG,
	EUDDMGDATA_EUD_ATK_HP_PERCENT,
	EUDDMGDATA_MST_ATK_DMG,
	EUDDMGDATA_MON_ATK_HP_PERCENT,
	EUDDMGDATA_OTHER_ATK_DMG,
	EUDDMGDATA_OTHER_ATK_HP_PERCENT,
	EUDDMGDATA_MST_ATK_OTHER_DMG,
	EUDDMGDATA_MST_ATK_OTHER_HP_PERCENT,
};
char	szEudDmgTable[];
typedef	CGameData<EUDDMGDATA, szEudDmgTable, szID>	CEudDmgData;

class IDatabase;
class CEudDmgDataSet
{
public:
	CEudDmgDataSet();
	virtual ~CEudDmgDataSet();
	ULONG	Release()				{ delete this; return 0; }

public:
	bool	Create		(IDatabase* pDb);
	CEudDmgData*	QueryData	(OBJID idMstType);
	CEudDmgData*	QueryData	(OBJID idMstType, OBJID idEudType);

protected:
	typedef std::map<OBJID, CEudDmgData*>	MAP_MST;
	typedef std::map<__int64, CEudDmgData*>	MAP_PAIR;
	MAP_MST		m_setMst;
	MAP_PAIR	m_setPair;
};

#endif
