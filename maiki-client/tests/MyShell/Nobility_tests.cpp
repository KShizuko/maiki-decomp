#include "CppUnitTest.h"
#include <cstddef>
#include <cstring>
#include <type_traits>
#include "Nobility.h"
#include "slot_of.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(offsetof(NobilityInfo, i64Donation) == 0x0 && offsetof(NobilityInfo, nRank) == 0x8 && offsetof(NobilityInfo, nTitle) == 0xC
	&& sizeof(NobilityInfo) == 0x10, "");
static_assert(sizeof(NobilityInfo30) == 0x10, "");
static_assert(offsetof(NobilityBattleInfo, dwBattle) == 0x4 && offsetof(NobilityBattleInfo, dwBegin) == 0x8
	&& offsetof(NobilityBattleInfo, dwDuration) == 0xC && offsetof(NobilityBattleInfo, dwData68) == 0x10 && sizeof(NobilityBattleInfo) == 0x14, "");
static_assert(sizeof(NobilityInfo6C) == 0x8, "");
static_assert(std::is_abstract<INobility>::value && !std::has_virtual_destructor<INobility>::value, "");
static_assert(std::has_virtual_destructor<CNobility>::value, "");
static_assert(std::is_same<decltype(&CNobility::GetDataE0), __int64 (CNobility::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CNobility::SetDataE0), void (CNobility::*)(int, __int64)>::value, "");
static_assert(std::is_same<decltype(&CNobility::HasDataE0), BOOL (CNobility::*)()>::value, "");
static_assert(std::is_same<decltype(&CNobility::TestHeroStatus62), bool (CNobility::*)()>::value, "");
static_assert(std::is_same<decltype(&CNobility::IsCastleMapOwner), bool (CNobility::*)()>::value, "");
static_assert(std::is_same<decltype(&CNobility::SetBattle), void (CNobility::*)(DWORD, DWORD, DWORD, DWORD)>::value, "");
static_assert(std::is_same<decltype(&NobilityQuery), INobility* (*)()>::value, "");

namespace MyShellTests
{
	TEST_CLASS(NobilityTests)
	{
	public:
		TEST_METHOD(TheNobilityRecordsFieldsLieWhereTheReadersReadThem)
		{
			unsigned char buf[sizeof(NobilityInfo)];
			memset(buf, 0, sizeof(buf));
			buf[0x0] = 0x00; buf[0x1] = 0xE4; buf[0x2] = 0x0B; buf[0x3] = 0x54; buf[0x4] = 0x02;
			buf[0x8] = 0x0C;
			buf[0xC] = 0x03;
			NobilityInfo info;
			memcpy(&info, buf, sizeof(info));
			Assert::IsTrue(info.i64Donation == 10000000000LL);
			Assert::AreEqual(12, info.nRank);
			Assert::AreEqual(3, info.nTitle);
		}
	};
}

namespace MyShellTests
{
	TEST_CLASS(NobilityMemberTests)
	{
	public:
		TEST_METHOD(TheLastRanksSlotPutsTheRestOneLater)
		{
			Assert::AreEqual(1, SlotOf(&INobility::GetInfo));
			Assert::AreEqual(2, SlotOf(&INobility::GetLastRank));
			Assert::AreEqual(3, SlotOf(&INobility::SetInfo));
			Assert::AreEqual(0x38 / 4, SlotOf(&INobility::ClearRank));
			Assert::AreEqual(0x58 / 4, SlotOf(&INobility::ResetCastle));
			Assert::AreEqual(0xD4 / 4, SlotOf(&INobility::GetDataD8));
			Assert::AreEqual(54, SlotOf(&INobility::SetDataD8));
		}
	};
}

struct NobilityProbe
{
	static_assert(offsetof(CNobility, m_dwData08) == 0x8 && offsetof(CNobility, m_nLastRank) == 0xC && offsetof(CNobility, m_infoNobility) == 0x10
		&& offsetof(CNobility, m_setRank) == 0x20, "");
};
