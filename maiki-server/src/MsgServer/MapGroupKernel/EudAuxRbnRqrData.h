#if !defined(EUDAUXRBNRQRDATA_H)
#define EUDAUXRBNRQRDATA_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include "Myheap.h"
#include <map>
using namespace std;

enum EUDAUXRBNRQRDATA
{
	EUDAUXRBNRQRDATA_ID_=0,
	EUDAUXRBNRQRDATA_EUDEMON_TYPE=1,
	EUDAUXRBNRQRDATA_SACRIFICE_STARLEV=2,
	EUDAUXRBNRQRDATA_AUX_STARLEV=3,
	EUDAUXRBNRQRDATA_AUX1_EMONEY=4,
	EUDAUXRBNRQRDATA_AUX2_EMONEY=5,
	EUDAUXRBNRQRDATA_AUX3_EMONEY=6,
	EUDAUXRBNRQRDATA_AUX4_EMONEY=7,
	EUDAUXRBNRQRDATA_AUX5_EMONEY=8,
};

char	szEudAuxRbnRqrTable[];
typedef	CGameData<EUDAUXRBNRQRDATA,szEudAuxRbnRqrTable,szID>	CEudAuxRbnRqrData;

class IDatabase;
class CEudAuxRbnRqrDataSet
{
public:
	CEudAuxRbnRqrDataSet();
	virtual ~CEudAuxRbnRqrDataSet();

public:
	static CEudAuxRbnRqrDataSet*	CreateNew()	{ return new CEudAuxRbnRqrDataSet; }
	ULONG	Release()	{ delete this; return 0; }

	bool	Create(IDatabase* pDb);
	CEudAuxRbnRqrData*	GetObjByType(OBJID idEudemonType, int nSacrificeStarLev);

protected:
	typedef map<OBJID, CEudAuxRbnRqrData*>				MAP_DATA;
	typedef map<OBJID, CEudAuxRbnRqrData*>::iterator	Iter;

	MAP_DATA	m_map;

	MYHEAP_DECLARATION(s_heap)
};

#endif
