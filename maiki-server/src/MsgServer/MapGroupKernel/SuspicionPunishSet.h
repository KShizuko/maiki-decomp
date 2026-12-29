#if !defined(MK_SUSPICIONPUNISHSET_H)
#define MK_SUSPICIONPUNISHSET_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include <map>

enum SUSPUNISHDATA
{
	SUSPUNISHDATA_ID_=0,
	SUSPUNISHDATA_PUNISH_RESULT,
	SUSPUNISHDATA_TYPE,
	SUSPUNISHDATA_SUSPICION1,
	SUSPUNISHDATA_SUSPICION2,
	SUSPUNISHDATA_SUSPICION3,
	SUSPUNISHDATA_SUSPICION4,
	SUSPUNISHDATA_SUSPICION5,
	SUSPUNISHDATA_SUSPICION6,
	SUSPUNISHDATA_SUSPICION7,
	SUSPUNISHDATA_SUSPICION8,
};
char	szSusPunishTable[];
typedef	CGameData<SUSPUNISHDATA, szSusPunishTable, szID>	CSusPunishData;

class CSusPunishSet
{
public:
	CSusPunishSet();
	virtual ~CSusPunishSet();
	ULONG	Release()				{ delete this; return 0; }

public:
	typedef std::map<int, int>	SUS_SET;
	bool	Create		();
	CSusPunishData*	QueryPunish	(SUS_SET& setSus);
	bool	IsMatch		(SUS_SET& setSus, SUS_SET& setNeed);

protected:
	typedef std::map<int, CSusPunishData*>	MAP_DATA;
	MAP_DATA	m_map;
};

#endif
