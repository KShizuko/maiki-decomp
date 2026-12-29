#if !defined(MK_SOULVALUELEVSET_H)
#define MK_SOULVALUELEVSET_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include <map>

enum SOULVALUELEVDATA
{
	SOULVALUELEVDATA_ID_=0,
	SOULVALUELEVDATA_SOUL_LEV,
	SOULVALUELEVDATA_REQ_LEV,
	SOULVALUELEVDATA_SOUL_MAX,
};
char	szSoulValueLevTable[];
typedef	CGameData<SOULVALUELEVDATA, szSoulValueLevTable, szID>	CSoulValueLevData;

class CSoulValueLevSet
{
public:
	CSoulValueLevSet();
	virtual ~CSoulValueLevSet();
	ULONG	Release()				{ delete this; return 0; }

public:
	bool	Create	();
	CSoulValueLevData*	GetObj			(int nSoulLev);
	CSoulValueLevData*	FindByReqLev	(int nLev);
	int		GetMaxSoulLev	();

protected:
	typedef std::map<int, CSoulValueLevData*>	MAP_DATA;
	MAP_DATA	m_map;
};

#endif
