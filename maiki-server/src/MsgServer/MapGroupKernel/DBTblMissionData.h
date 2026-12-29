#if !defined(MK_DBTBLMISSIONDATA_H)
#define MK_DBTBLMISSIONDATA_H

#if _MSC_VER > 1000
#pragma once
#endif

#include <stddef.h>
#include "DBTblData.h"
#include "GameObj.h"
#include "MyHeap.h"

extern char	szMissionTable[];
enum MISSIONDATA
{	MISSION_FIELD_ID = 0, MISSION_FIELD_OWNER_NPC, MISSION_FIELD_MISSION_ID, MISSION_FIELD_STATUS, MISSION_FIELD_BEGIN_TIME, MISSION_FIELD_END_TIME,
	MISSION_FIELD_ACCEPT_ACTION, MISSION_FIELD_REQ_MERCENARY_LEVEL };
struct MISSION_INFO
{
	OBJID	idOwnerNpc;
	OBJID	idMission;
	int		nStatus;
	char	szBeginTime[20];
	char	szEndTime[20];
	int		idAcceptAction;
	int		nReqMercenaryLevel;
};
#define	MISSION_FIELD_BIND(member, type, size, datetime, name)		{ ++s_sFieldNumber, (short)offsetof(MISSION_INFO, member), type, size, (short)(s_sFieldNumber - 1), datetime, name }

class CDBTblMissionData : public CDBTblData<CDBTblMissionData, MISSION_INFO, MISSIONDATA, szMissionTable, szID>
{
public:
	static CDBTblMissionData*	CreateNew()		{ return new CDBTblMissionData; }
	static short	GetFieldIndexMin()		{ return MISSION_FIELD_OWNER_NPC; }
	static short	GetFieldIndexMax()		{ return MISSION_FIELD_REQ_MERCENARY_LEVEL; }
	static FIELD_BIND_INFO*	GetFieldBindInfo()
	{
		static FIELD_BIND_INFO	s_FieldBindInfo[]	= {
			MISSION_FIELD_BIND(idOwnerNpc,			FIELDTYPE_INT,		sizeof(OBJID),	false,	"Owner_npc"),
			MISSION_FIELD_BIND(idMission,			FIELDTYPE_INT,		sizeof(OBJID),	false,	"mission_id"),
			MISSION_FIELD_BIND(nStatus,				FIELDTYPE_INT,		sizeof(int),	false,	"status"),
			MISSION_FIELD_BIND(szBeginTime,			FIELDTYPE_STRING,	20,				true,	"begin_time"),
			MISSION_FIELD_BIND(szEndTime,			FIELDTYPE_STRING,	20,				true,	"end_time"),
			MISSION_FIELD_BIND(idAcceptAction,		FIELDTYPE_INT,		sizeof(int),	false,	"accept_action"),
			MISSION_FIELD_BIND(nReqMercenaryLevel,	FIELDTYPE_INT,		sizeof(int),	false,	"req_mercynary_level"),
			{ -1, -1, FIELDTYPE_END, -1, -1, false, "" } };
		IF_NOT(s_sFieldNumber == (GetFieldIndexMax() - GetFieldIndexMin() + 1))
			return NULL;
		return s_FieldBindInfo;
	}

protected:
	static short	s_sFieldNumber;
	MYHEAP_DECLARATION(s_heap)
};

#endif
