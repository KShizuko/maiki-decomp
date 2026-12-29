#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <type_traits>
#include "CppUnitTest.h"
#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif

#include "MapGroup.h"
#include "PKItemMgr.h"
#include "PKItemData.h"
#include "GameConfig.h"

#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(PKITEMDATA_TARGET_ID == 2 && PKITEMDATA_HUNTER_ID == 4 && PKITEMDATA_MANHUNT_TIME == 6 && PKITEMDATA_BONUS == 7, "");
static_assert(CONFIGDATA_DATA1 == 2, "");
static_assert(OBJ_NPC == 0x100040, "");
static_assert(TIME_MINUTE == 2, "");

#ifdef	NDEBUG
static_assert(sizeof(CPKItemMgr) == 8, "");
static_assert(offsetof(CPKItemMgr, m_pNpc) == 4, "");
#endif

static_assert(std::is_same<decltype(&CPKItemMgr::IsHunter), bool (CPKItemMgr::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CPKItemMgr::IsTarget), bool (CPKItemMgr::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CPKItemMgr::NotifyLogin), void (CPKItemMgr::*)(CUser*)>::value, "");

TEST_CLASS(PKItemMgrTests)
{
public:
	TEST_METHOD(PKItemMgrColumns)
	{
		Assert::AreEqual(2, (int)PKITEMDATA_TARGET_ID);
		Assert::AreEqual(4, (int)PKITEMDATA_HUNTER_ID);
		Assert::AreEqual(6, (int)PKITEMDATA_MANHUNT_TIME);
		Assert::AreEqual(7, (int)PKITEMDATA_BONUS);
	}
};
