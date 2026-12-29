#if !defined(MK_CONTROLCENTERDATA_H)
#define MK_CONTROLCENTERDATA_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include <map>

enum CONTROLCENTERDATA
{
	CONTROLCENTERDATA_ID_=0,
	CONTROLCENTERDATA_PLAYERID,
	CONTROLCENTERDATA_TYPE,
	CONTROLCENTERDATA_ITEMID,
	CONTROLCENTERDATA_DATA0,
	CONTROLCENTERDATA_DATA1,
	CONTROLCENTERDATA_DATA2,
	CONTROLCENTERDATA_DATA3,
};
char	szControlCenterTable[];
typedef	CGameData<CONTROLCENTERDATA, szControlCenterTable, szID>	CGameControlCenterData;

struct CONTROLCENTERINFO
{
	OBJID	idPlayer;
	DWORD	nType;
	OBJID	idItem;
	int		nData[4];
};

class IDatabase;
class CUser;
class CControlCenterData
{
public:
	CControlCenterData();
	virtual ~CControlCenterData();
	static CControlCenterData*	CreateNew()		{ return new CControlCenterData; }
	ULONG	Release()				{ delete this; return 0; }

public:
	bool	Create		(CUser* pOwner, IDatabase* pDb);
	CGameControlCenterData*	QueryData	(DWORD nType);
	CGameControlCenterData*	AddData		(const CONTROLCENTERINFO* pInfo);
	bool	DelData		(DWORD nType);

protected:
	typedef std::map<DWORD, CGameControlCenterData*>	MAP_DATA;
	MAP_DATA	m_setData;
	DWORD		m_dwPart19[7];
	IDatabase*	m_pDb;
	CUser*		m_pOwner;
};

#endif
