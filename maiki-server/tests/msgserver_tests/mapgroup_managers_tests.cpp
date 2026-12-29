#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include "CppUnitTest.h"

#include "UserManager.h"
#include "define.h"
#include "RoleManager.h"
#include "NpcManager.h"
#include "MapGroup.h"
#include "AllMsg.h"
#include "Eudemon.h"
#include "Npc.h"
#include "MsgAiNpcInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(CRoleManager) == 0x0C && sizeof(CNpcManager) == 0x08, "");

static_assert(OBJ_USER == 0x100001 && OBJ_MONSTER == 0x100002 && OBJ_NPC == 0x100040, "");
static_assert(CALLPETID_FIRST == 0xAAE61 && CALLPETID_LAST == 0xC34FF, "");
static_assert(EUDEMON_ID_FIRST == 0x77359400u && EUDEMON_ID_LAST == 0xE87546FFu, "");
static_assert(_ROLE_FURNITURE_NPC == 0x19 && _ROLE_3DFURNITURE_NPC == 0x65 && NPCDATA_TYPE == 4 && NPCDATA_SORT == 0x1D, "");
static_assert(_TXTATR_NORMAL == 0x7D0 && _TXTATR_SYSTEM == 0x7D5, "");
static_assert(MSGAINPCINFO_CREATENEW == 1 && MSGAINPCINFO_CREATEMORE == 2, "");
static_assert(OWNER_NONE == 0 && OWNER_USER == 1 && NPCTYPEDATA_AITYPE == 0x2A && ITEMDATA_MONSTERTYPE == 0x86, "");
static_assert(sizeof(ST_CREATENEWNPC) == 0x20 && sizeof(GEN_INFO) == 8 && sizeof(SQLBUF) == 0x400, "");
static_assert(offsetof(ST_CREATENEWNPC, nData) == 0x10 && offsetof(ST_CREATENEWNPC, usPosX) == 0x14 && offsetof(ST_CREATENEWNPC, usPosY) == 0x16
		&& offsetof(ST_CREATENEWNPC, usAction) == 0x18 && offsetof(ST_CREATENEWNPC, usType) == 0x1A && offsetof(ST_CREATENEWNPC, ucOwnerType) == 0x1C
		&& offsetof(ST_CREATENEWNPC, ucUnknown1D) == 0x1D, "");
static_assert(offsetof(GEN_INFO, id) == 0 && offsetof(GEN_INFO, usPosX) == 4 && offsetof(GEN_INFO, usPosY) == 6, "");

struct CRoleManagerLayout : CRoleManager
{
	static size_t	SetRole()	{ return offsetof(CRoleManagerLayout, m_setRole); }
	static size_t	Process()	{ return offsetof(CRoleManagerLayout, m_idProcess); }
};
struct CNpcManagerLayout : CNpcManager
{
	static size_t	Process()	{ return offsetof(CNpcManagerLayout, m_idProcess); }
};

TEST_CLASS(MapGroupManagersTests)
{
public:
	TEST_METHOD(ManagersMembers)
	{
		Assert::AreEqual((size_t)4, CRoleManagerLayout::SetRole());
		Assert::AreEqual((size_t)8, CRoleManagerLayout::Process());
		Assert::AreEqual((size_t)4, CNpcManagerLayout::Process());
	}
};
