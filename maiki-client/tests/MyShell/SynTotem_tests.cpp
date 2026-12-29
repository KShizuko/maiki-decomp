#include "CppUnitTest.h"
#include <type_traits>
#include <stddef.h>
#include "SynTotem.h"
#include "slot_of.h"

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(SynTotemItemInfo) == 0x1C, "");
static_assert(offsetof(SynTotemItemInfo, idItem) == 0x0, "");
static_assert(offsetof(SynTotemItemInfo, nData08) == 0x8, "");
static_assert(offsetof(SynTotemItemInfo, ucData0C) == 0xC, "");
static_assert(offsetof(SynTotemItemInfo, ucData0D) == 0xD, "");
static_assert(offsetof(SynTotemItemInfo, nData10) == 0x10, "");

static_assert(sizeof(SynTotemItemFlag) == 8, "");
static_assert(offsetof(SynTotemItemFlag, dwData) == 4, "");

static_assert(sizeof(SynTotemData9C) == 0x0C, "");

static_assert(std::is_abstract<ISynTotem>::value, "");
static_assert(!std::has_virtual_destructor<ISynTotem>::value, "");
static_assert(std::has_virtual_destructor<CSynTotem>::value, "");

static_assert(std::is_same<decltype(&CSynTotem::AddMsg), void (CSynTotem::*)(const std::string*)>::value, "");
static_assert(std::is_same<decltype(&CSynTotem::GetRank), SynTotemRank* (CSynTotem::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CSynTotem::GetData94), int (CSynTotem::*)()>::value, "");
static_assert(std::is_same<decltype(&CSynTotem::GetDataB0), int (CSynTotem::*)()>::value, "");
static_assert(std::is_same<decltype(&CSynTotem::SendAction267A), void (CSynTotem::*)(DWORD, DWORD, OBJID)>::value, "");
static_assert(std::is_same<decltype(&CSynTotem::AddEudemon), void (CSynTotem::*)(int, const SynTotemEudemon&)>::value, "");
static_assert(std::is_same<decltype(&CSynTotem::HasEudemon), bool (CSynTotem::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CSynTotem::FindEudemon), SynTotemEudemon* (CSynTotem::*)(int, OBJID)>::value, "");
static_assert(std::is_same<decltype(&CSynTotem::GetTotemPower), int (CSynTotem::*)(USHORT)>::value, "");
static_assert(std::is_same<decltype(&SynTotemQuery), ISynTotem* (*)()>::value, "");

static_assert(std::is_same<decltype(&CSynTotem::SendMsg2058), void (CSynTotem::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CSynTotem::HasItemFlag), BOOL (CSynTotem::*)(OBJID, DWORD)>::value, "");

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace MyShellTests
{
	TEST_CLASS(SynTotemMemberTests)
	{
	public:
		TEST_METHOD(TheNewSlotsStandInPlace)
		{
			Assert::AreEqual(2, SlotOf(&ISynTotem::GetItemInfo));
			Assert::AreEqual(0x0C / 4, SlotOf(&ISynTotem::HasItemFlag));
			Assert::AreEqual(4, SlotOf(&ISynTotem::CheckItemFlag));
			Assert::AreEqual(0x14 / 4, SlotOf(&ISynTotem::SetItemFlag));
			Assert::AreEqual(6, SlotOf(&ISynTotem::AddItemInfo));
			Assert::AreEqual(0x1C / 4, SlotOf(&ISynTotem::SendMsg2058));
			Assert::AreEqual(0x28 / 4, SlotOf(&ISynTotem::SetDataE4));
			Assert::AreEqual(0x88 / 4, SlotOf(&ISynTotem::CheckItemInfo));
			Assert::AreEqual(46, SlotOf(&ISynTotem::ResetRank));
		}
	};
}
