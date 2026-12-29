#if !defined(MK_SUSPUNISHTYPESET_H)
#define MK_SUSPUNISHTYPESET_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include <map>

enum PUNISHTYPEDATA
{
	PUNISHTYPEDATA_ID_=0,
	PUNISHTYPEDATA_PUNISH_STATUS,
	PUNISHTYPEDATA_TIME,
};
char	szPunishTypeTable[];
typedef	CGameData<PUNISHTYPEDATA, szPunishTypeTable, szID>	CPunishTypeData;

class CSusPunishTypeSet
{
public:
	CSusPunishTypeSet();
	virtual ~CSusPunishTypeSet();
	ULONG	Release()					{ delete this; return 0; }

public:
	bool	Create	();
	CPunishTypeData*	GetObj	(int idType);

protected:
	typedef std::map<int, CPunishTypeData*>	MAP_DATA;
	MAP_DATA	m_map;
};

#endif
