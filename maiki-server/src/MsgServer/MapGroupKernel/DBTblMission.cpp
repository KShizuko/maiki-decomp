#include "MapGroup.h"
#include "DBTblMission.h"

MYHEAP_IMPLEMENTATION(CDBTblMission,s_heap)
char	szMissionTable[]	= "cq_mission";

CDBTblMission::CDBTblMission()
{
	m_idProcess	= ID_NONE;
}

bool CDBTblMission::Create(PROCESS_ID idProcess, OBJID idNpc)
{
	char szSQL[1024] = "";
	m_idProcess	= idProcess;
	_snprintf(szSQL, 1024, "SELECT * FROM %s WHERE Owner_npc=%d", szMissionTable, idNpc);
	return CDBTbl<CDBTblMissionData>::Create(idProcess, szSQL);
}
