#if !defined(MK_NPCMERCENARYMISSION_H)
#define MK_NPCMERCENARYMISSION_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "define.h"
#include "MyHeap.h"

class CNpc;
class CUser;
class CDBTblMission;
class CDBTblMissionData;

class CNpcMercenaryMission
{
public:
	CNpcMercenaryMission();
	static CNpcMercenaryMission*	CreateNew()		{ return new CNpcMercenaryMission; }

public:
	virtual bool	Create(PROCESS_ID idProcess, CNpc* pOwner);
	virtual bool	AcceptMission(CUser* pUser, OBJID idMission);
	virtual bool	SendMissionList(CUser* pUser);
	virtual bool	SendMission(CUser* pUser);
	virtual ULONG	Release()		{ delete this; return 0; }
protected:
	virtual ~CNpcMercenaryMission();

protected:
	bool	CheckMission(CUser* pUser, CDBTblMissionData* pDBTblMissionData);

protected:
	CNpc*			m_pOwner;
	CDBTblMission*	m_pDBTblMission;
	PROCESS_ID		m_idProcess;

	MYHEAP_DECLARATION(s_heap)
};

#endif
