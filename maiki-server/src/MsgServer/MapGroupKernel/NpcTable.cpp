#include "NpcTable.h"
#include "MapGroup.h"
#include "GameMap.h"
#include "Npc.h"
char	szNpcTableTable[]		= _TBL_TABLE;
MYHEAP_IMPLEMENTATION(CNpcTable,s_heap)
CNpcTable::CNpcTable()
{

}

CNpcTable::~CNpcTable()
{
}

bool CNpcTable::Create(PROCESS_ID idProcess, CNpc* pOwner, OBJID idNpc)
{
	m_pOwner	= pOwner;
	m_idProcess	= idProcess;
	m_setTable	= CTableSet::CreateNew();

	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT * FROM %s WHERE npc_id=%u ORDER BY id LIMIT 100", _TBL_TABLE, idNpc);
	IF_NOT(m_setTable->Create(szSQL, false))
		return false;

	return true;
}
