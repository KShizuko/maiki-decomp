#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "CastleManager.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(offsetof(CASTLE_ITEM, id) == 0x0 && offsetof(CASTLE_ITEM, dwData0C) == 0xC && sizeof(CASTLE_ITEM) == 0x10, "");
static_assert(offsetof(CASTLE_TASK, dwData) == 0x4 && offsetof(CASTLE_TASK, idType) == 0x8 && offsetof(CASTLE_TASK, id) == 0xC
	&& offsetof(CASTLE_TASK, nPosX) == 0x10 && offsetof(CASTLE_TASK, nPosY) == 0x14 && offsetof(CASTLE_TASK, dwState) == 0x18
	&& sizeof(CASTLE_TASK) == 0x1C, "");
static_assert(offsetof(CASTLE_PAIR, dwData04) == 0x4 && sizeof(CASTLE_PAIR) == 0x8, "");
static_assert(std::is_abstract<ICastleManager>::value && !std::has_virtual_destructor<ICastleManager>::value, "");
static_assert(!std::has_virtual_destructor<CCastleManager>::value, "");
static_assert(CASTLE_KIND_AMOUNT == 7 && CASTLE_DATA_AMOUNT == 14 && CASTLE_TEXT_AMOUNT == 1, "");
static_assert(std::is_same<decltype(&CCastleManager::AddUnit), void (CCastleManager::*)(DWORD, OBJID, WORD, WORD)>::value, "");
static_assert(std::is_same<decltype(&CCastleManager::ApplyBuild), void (CCastleManager::*)(OBJID, BYTE, WORD, WORD)>::value, "");
static_assert(std::is_same<decltype(&CCastleManager::GetCastleData), DWORD (CCastleManager::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CCastleManager::CreateRole), CPlayer* (CCastleManager::*)(OBJID, OBJID, int, int, int)>::value, "");
static_assert(offsetof(CASTLE_TASK, dwAction) == 0x0, "");
static_assert(offsetof(CASTLE_TEXT, dwData04) == 0x4 && offsetof(CASTLE_TEXT, dwData08) == 0x8 && offsetof(CASTLE_TEXT, ucData0C) == 0xC
	&& sizeof(((CASTLE_TEXT*)0)->ucData0C) == 1, "");
static_assert(std::is_same<decltype(&CCastleManager::AddTask), BOOL (CCastleManager::*)(OBJID, OBJID, int, DWORD, const CMyPos*)>::value, "");
static_assert(std::is_same<decltype(&CCastleManager::GetText), bool (CCastleManager::*)(DWORD, DWORD, CASTLE_TEXT*)>::value, "");
static_assert(std::is_same<decltype(&CCastleManager::AddRemoveTask), void (CCastleManager::*)(OBJID, DWORD, OBJID, int, int)>::value, "");
static_assert(std::is_same<decltype(&CCastleManager::GetObjByLevel), CastleObj* (CCastleManager::*)(OBJID, DWORD)>::value, "");

namespace MyShellTests
{
	TEST_CLASS(CastleManagerTests)
	{
	public:
		TEST_METHOD(KindsAndBoundsAreRight)
		{
			Assert::AreEqual(7, CASTLE_KIND_AMOUNT);
			Assert::AreEqual(14, CASTLE_DATA_AMOUNT);
			Assert::AreEqual((size_t)0x1C, sizeof(CASTLE_TASK));
		}
	};
}
