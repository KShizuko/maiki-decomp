#if !defined(TOTEMTYPEDATASET_H)
#define TOTEMTYPEDATASET_H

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

enum TOTEMTYPEDATA
{
	TOTEMTYPEDATA_ID_=0,
	TOTEMTYPEDATA_TYPE=1,
	TOTEMTYPEDATA_EUDEMON_TYPE=2,
};

char	szTotemTypeTable[];
typedef	CGameData<TOTEMTYPEDATA,szTotemTypeTable,szID>	CTotemTypeData;

class IDatabase;
class CTotemTypeDataSet
{
	friend class CTotemGroup;
public:
	CTotemTypeDataSet();
	virtual ~CTotemTypeDataSet();

public:
	static CTotemTypeDataSet*	CreateNew()	{ return new CTotemTypeDataSet; }
	ULONG	Release()	{ delete this; return 0; }

	bool	Create(IDatabase* pDb);
	CTotemTypeData*	GetObjByID(OBJID id);
	CTotemTypeData*	GetObjByType(OBJID idType);
	bool	IsValidID(OBJID id);
	bool	IsValidTypeIDEx(int id);

protected:
	typedef map<OBJID, CTotemTypeData*>				MAP_TYPE;
	typedef map<OBJID, CTotemTypeData*>::iterator	Iter;

	MAP_TYPE	m_map;

	MYHEAP_DECLARATION(s_heap)
};

#endif
