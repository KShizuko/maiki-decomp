#if !defined(MK_EUDEMONRBNRQRSET_H)
#define MK_EUDEMONRBNRQRSET_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include "GameObjOrderSet.h"
#include <map>

enum RBNRQRDATA
{
	RBNRQRDATA_ID_=0,
	RBNRQRDATA_MIN,
	RBNRQRDATA_MAX,
	RBNRQRDATA_RAND_TYPE,
	RBNRQRDATA_SUC_PERCENT,
	RBNRQRDATA_SACRIFICE_LEV,
	RBNRQRDATA_SACRIFICE_FIDELITY,
	RBNRQRDATA_SACRIFICE_STARLEV,
	RBNRQRDATA_SACRIFICE_DMG_TYPE,
	RBNRQRDATA_RBN_RQR_TYPE,
};
char	szRbnRqrTable[];
typedef	CGameData<RBNRQRDATA, szRbnRqrTable, szID>	CRbnRqrData;
typedef	IGameObjSet<CRbnRqrData>	IRbnRqrSet;

class CEudemonRbnRqrSet
{
public:
	CEudemonRbnRqrSet()		{}
	~CEudemonRbnRqrSet();
	void	Release()		{ delete this; }

public:
	bool	Create		();
	IRbnRqrSet*		QuerySet	(OBJID idType);
	CRbnRqrData*	QueryRbnRqr	(OBJID idType, OBJID idValue);

protected:
	typedef std::map<OBJID, IRbnRqrSet*>	MAP_SET;
	MAP_SET		m_map;
};

#endif
