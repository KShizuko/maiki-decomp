#if !defined(MK_PKBONUSDATA_H)
#define MK_PKBONUSDATA_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include <map>

enum PKBONUSDATA
{
	PKBONUSDATA_ID_=0,
	PKBONUSDATA_TARGET_ID,
	PKBONUSDATA_TARGET_NAME,
	PKBONUSDATA_HUNTER_ID,
	PKBONUSDATA_HUNTER_NAME,
	PKBONUSDATA_BONUS,
};
char	szPkBonusTable[];
typedef	CGameData<PKBONUSDATA, szPkBonusTable, szID>	CPkBonusData;

struct PKBONUS_INFO
{
	OBJID	id;
	OBJID	idTarget;
	char	szTargetName[_MAX_NAMESIZE];
	OBJID	idHunter;
	char	szHunterName[_MAX_NAMESIZE];
	int		nBonus;
};

class IDatabase;
class CPKBonusDataSet
{
public:
	CPKBonusDataSet();
	virtual ~CPKBonusDataSet();
	ULONG	Release()				{ delete this; return 0; }

public:
	bool	Create		(IDatabase* pDb);
	CPkBonusData*	GetObj			(OBJID id);
	CPkBonusData*	AddBonus		(const PKBONUS_INFO* pInfo);
	bool	DeleteBonus	(OBJID id);
	CPkBonusData*	QueryByHunter	(OBJID idHunter);
	CPkBonusData*	QueryByTarget	(OBJID idTarget, int nBonus);
	int		CountByHunter	(OBJID idHunter);
	bool	IsExist		(OBJID id, bool bHunter, int nBonus, int nMode);

protected:
	typedef std::map<OBJID, CPkBonusData*>	MAP_BONUS;
	MAP_BONUS	m_setBonus;
	IDatabase*	m_pDb;
};

#endif
