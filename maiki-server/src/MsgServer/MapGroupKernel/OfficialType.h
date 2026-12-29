#if !defined(MK_OFFICIALTYPE_H)
#define MK_OFFICIALTYPE_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include <map>

enum OFFICIALTYPEDATA
{
	OFFICIALTYPEDATA_ID_=0,
	OFFICIALTYPEDATA_TYPE,
	OFFICIALTYPEDATA_REQ_LEV,
	OFFICIALTYPEDATA_DATA0,
	OFFICIALTYPEDATA_DATA1,
	OFFICIALTYPEDATA_DATA2,
	OFFICIALTYPEDATA_DATA3,
};
char	szOfficialTypeTable[];
typedef	CGameData<OFFICIALTYPEDATA, szOfficialTypeTable, szID>	COfficialTypeData;

class IDatabase;
class COfficialType
{
public:
	COfficialType();
	virtual ~COfficialType();
	ULONG	Release()				{ delete this; return 0; }

public:
	bool	Create		(IDatabase* pDb);
	void	AddData		(COfficialTypeData* pData);
	COfficialTypeData*	GetData		(DWORD nType, int nLev);
	COfficialTypeData*	GetData		(DWORD nType, int nLev, int nMin);
	COfficialTypeData*	GetFirst	(DWORD nType);
	COfficialTypeData*	GetMaxData0	(DWORD nType);

protected:
	typedef std::map<int, COfficialTypeData*>	MAP_LEV;
	typedef std::map<DWORD, MAP_LEV>			MAP_TYPE;
	MAP_TYPE	m_setType;
};

#endif
