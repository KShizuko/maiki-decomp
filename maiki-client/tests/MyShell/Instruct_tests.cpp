#include "CppUnitTest.h"
#include <cstddef>
#include <cstring>
#include <type_traits>
#include "Instruct.h"
#include "slot_of.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(offsetof(InstructInfo, usMinLev) == 0x08 && offsetof(InstructInfo, usMaxLev) == 0x0A, "");
static_assert(offsetof(InstructInfo, ucData0C) == 0x0C && offsetof(InstructInfo, ucMinVip) == 0x0D && offsetof(InstructInfo, ucMaxVip) == 0x0E
	&& offsetof(InstructInfo, ucData0F) == 0x0F && offsetof(InstructInfo, ucData10) == 0x10, "");
static_assert(offsetof(InstructInfo, usMinSynRank) == 0x12 && offsetof(InstructInfo, usMaxSynRank) == 0x14 && offsetof(InstructInfo, usMinData16) == 0x16
	&& offsetof(InstructInfo, usMaxData18) == 0x18, "");
static_assert(offsetof(InstructInfo, ucMaxTitle) == 0x1A && offsetof(InstructInfo, ucMinTitle) == 0x1B && offsetof(InstructInfo, ucKey) == 0x1C
	&& offsetof(InstructInfo, ucSex) == 0x1D && offsetof(InstructInfo, ucProfession) == 0x1E, "");
static_assert(offsetof(InstructInfo, ucBtnActionType) == 0x11, "");
static_assert(std::is_same<decltype(&CInstruct::TestFlag), BOOL (CInstruct::*)(DWORD)>::value, "");
static_assert(std::is_same<decltype(&CInstruct::IsNameIn), bool (CInstruct::*)(const char*)>::value, "");
static_assert(std::is_same<decltype(&CInstruct::HasInfoC8), bool (CInstruct::*)()>::value, "");
static_assert(std::is_same<decltype(&CInstruct::TestPlayer), BOOL (CInstruct::*)(CPlayer*, int)>::value, "");
static_assert(std::is_same<decltype(&CInstruct::GetNameByIndex), std::string (CInstruct::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CInstruct::SetData30), void (CInstruct::*)(DWORD, DWORD, DWORD, std::string)>::value, "");
static_assert(std::is_same<decltype(&CInstruct::GetInfoA8ByIndex), InstructInfo* (CInstruct::*)(int)>::value, "");
static_assert(!std::has_virtual_destructor<CInstruct>::value, "");
static_assert(std::is_same<decltype(&InstructQuery), CInstruct* (*)()>::value, "");

namespace MyShellTests
{
	TEST_CLASS(InstructTests)
	{
	public:
		TEST_METHOD(TheRecordsFieldsLieWhereCheckInfoReadsThem)
		{
			unsigned char buf[0x20];
			memset(buf, 0, sizeof(buf));
			buf[0x08] = 0x2C; buf[0x09] = 0x01;
			buf[0x0A] = 0x90; buf[0x0B] = 0x01;
			buf[0x0D] = 2; buf[0x0E] = 5;
			buf[0x12] = 3; buf[0x14] = 0xE8; buf[0x15] = 0x03;
			buf[0x1A] = 7; buf[0x1B] = 1; buf[0x1C] = 9; buf[0x1D] = 1; buf[0x1E] = 0x0B;
			InstructInfo info;
			memcpy(&info, buf, sizeof(buf));
			info.dwFlag = 0x12;
			Assert::AreEqual((int)300, (int)info.usMinLev);
			Assert::AreEqual((int)400, (int)info.usMaxLev);
			Assert::AreEqual((int)2, (int)info.ucMinVip);
			Assert::AreEqual((int)5, (int)info.ucMaxVip);
			Assert::AreEqual((int)3, (int)info.usMinSynRank);
			Assert::AreEqual((int)1000, (int)info.usMaxSynRank);
			Assert::AreEqual((int)7, (int)info.ucMaxTitle);
			Assert::AreEqual((int)1, (int)info.ucMinTitle);
			Assert::AreEqual((int)9, (int)info.ucKey);
			Assert::AreEqual((int)1, (int)info.ucSex);
			Assert::AreEqual((int)11, (int)info.ucProfession);
			Assert::AreEqual((unsigned long)0x12, (unsigned long)info.dwFlag);
		}
	};
}

namespace MyShellTests
{
	TEST_CLASS(InstructMemberTests)
	{
	public:
		TEST_METHOD(TheLotterysSlotPutsTheRestOneLater)
		{
			Assert::AreEqual(54, SlotOf(&CInstruct::HasInfoC8));
			Assert::AreEqual(55, SlotOf(&CInstruct::GetLotteryLeft));
			Assert::AreEqual(56, SlotOf(&CInstruct::SetMask8C));
			Assert::AreEqual(0xEC / 4, SlotOf(&CInstruct::GetMask90Digit));
			Assert::AreEqual(0x114 / 4, SlotOf(&CInstruct::ClearInfo));
			Assert::AreEqual(0x120 / 4, SlotOf(&CInstruct::LoadMask94));
		}
	};
}

struct InstructProbe
{
	static_assert(offsetof(CInstruct, m_ucDigit8C) == offsetof(CInstruct, m_dwMask94) + 4 && offsetof(CInstruct, m_ucDigit90) == offsetof(CInstruct, m_ucDigit8C) + 0x20
		&& offsetof(CInstruct, m_ucDigit94) == offsetof(CInstruct, m_ucDigit8C) + 0x2A && offsetof(CInstruct, m_setInfo98) == offsetof(CInstruct, m_ucDigit8C) + 0x34, "");
};
