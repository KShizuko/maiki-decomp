#if !defined(AFX_DROPRULEGROUP_H__13989434_F1AB_4C95_B04C_C15619CFBBB8__INCLUDED_)
#define AFX_DROPRULEGROUP_H__13989434_F1AB_4C95_B04C_C15619CFBBB8__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)

#include "define.h"
#include "I_mydb.h"
#include "GameData.h"
#include "GameObj.h"
#include "T_SingleObjSet2.h"
#include "MyHeap.h"
#include <vector>
using namespace std;

enum DROPITEMRULEDATA
{
	DROPITEMRULEDATA_ID_=0,
	DROPITEMRULEDATA_GROUPID,
	DROPITEMRULEDATA_RULEID,
	DROPITEMRULEDATA_CHANCE,
	DROPITEMRULEDATA_ITEM0,
};
const int	_MAX_DROPRULE_ITEM	= 15;
char	szDropItemRuleTable[];
typedef	CGameData<DROPITEMRULEDATA, szDropItemRuleTable, szID>	CDropItemRuleData;

class IDatabase;
class CDropRuleGroup
{
public:
	CDropRuleGroup();
	virtual ~CDropRuleGroup();

public:
	static	CDropRuleGroup*	CreateNew()	{ return new CDropRuleGroup; }
	ULONG	Release()	{ delete this; return 0; }

public:
	bool	Create(OBJID	idRuleGroup, IDatabase*	pDb);
	void	Destroy();

	bool	LoadInfo(IRecordset*	pRes);
	OBJID	GetDropItem(int nPercent);

protected:
	typedef ISingleObjSet2<CDropItemRuleData>	RULE_SET;

	OBJID		m_idRuleGroup;
	RULE_SET*	m_setRule;

	MYHEAP_DECLARATION(s_heap)
};

#endif
