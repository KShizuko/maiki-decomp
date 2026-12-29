#if !defined(MK_VARDATA_H)
#define MK_VARDATA_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "Myheap.h"
#include <map>

class IDatabase;
class CVarDataSet
{
public:
	CVarDataSet();
	virtual ~CVarDataSet();
	static CVarDataSet*	CreateNew()	{ return new CVarDataSet; }
	void	Release();

public:
	bool	Create		(IDatabase* pDb);
	int*	QueryData	(OBJID idObj, int nType);
	void	SetData		(OBJID idObj, int nType, int nData);
	void	ClearType	(int nType);
	void	Save		();
	void	OnTimer		(int* pTimerState);

protected:
	typedef std::map<OBJID, int>		MAP_DATA;
	typedef std::map<int, MAP_DATA>		MAP_VAR;
	MAP_VAR		m_setVar;
	IDatabase*	m_pDb;

	MYHEAP_DECLARATION(s_heap)
};

#endif
