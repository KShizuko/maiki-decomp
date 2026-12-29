#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <vector>
#include <map>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "GameMap.h"
#include "Npc.h"
#include "NpcTable.h"
#include "NpcLink.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

#ifdef	NDEBUG
struct CNpcTableLayout : CNpcTable { using CNpcTable::m_idProcess; using CNpcTable::m_pOwner; using CNpcTable::m_setTable; };
struct CNpcLinkLayout : CNpcLink { using CNpcLink::m_idProcess; using CNpcLink::m_pOwner; using CNpcLink::m_pLinkMap; };
static_assert(sizeof(CNpcTable) == 0x10 && offsetof(CNpcTableLayout, m_idProcess) == 4 && offsetof(CNpcTableLayout, m_pOwner) == 8
		&& offsetof(CNpcTableLayout, m_setTable) == 0x0C, "");
static_assert(sizeof(CNpcLink) == 0x10 && offsetof(CNpcLinkLayout, m_idProcess) == 4 && offsetof(CNpcLinkLayout, m_pOwner) == 8
		&& offsetof(CNpcLinkLayout, m_pLinkMap) == 0x0C, "");
static_assert(sizeof(CTableData) == 0x0C, "");
static_assert(TABLEDATA_NPCID == 1 && TABLEDATA_TYPE == 2 && TABLEDATA_KEY == 3 && TABLEDATA_DATASTR == 4 && TABLEDATA_DATA0 == 5
		&& TABLEDATA_DATA3 == 8 && TABLEDATA_SIZE == 4, "");
static_assert(NPCDATA_LINKID == 25 && NPCDATA_SORT == 29, "");
#endif

TEST_CLASS(MapGroupGroup3NpcTests)
{
public:
	TEST_METHOD(NpcTableAndLinkLayouts)
	{
		Assert::AreEqual(4u, (unsigned)sizeof(void*));
	}
};
