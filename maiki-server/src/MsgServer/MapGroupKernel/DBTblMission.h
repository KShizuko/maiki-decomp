#if !defined(MK_DBTBLMISSION_H)
#define MK_DBTBLMISSION_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "DBTbl.h"
#include "DBTblMissionData.h"
#include "MyHeap.h"

class CDBTblMission : public CDBTbl<CDBTblMissionData>
{
public:
	CDBTblMission();
	static CDBTblMission*	CreateNew()		{ return new CDBTblMission; }
	bool	Create(PROCESS_ID idProcess, OBJID idNpc);

protected:
	virtual IDatabase*	GetDatabase()		{ return Database(); }

protected:
	PROCESS_ID		m_idProcess;
	MYHEAP_DECLARATION(s_heap)
};

#endif
