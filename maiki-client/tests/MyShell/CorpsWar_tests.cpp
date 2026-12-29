#include "CppUnitTest.h"
#include <cstddef>
#include <cstring>
#include <type_traits>
#include "CorpsWar.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(offsetof(CORPSWAR_CMD, dwCommand) == 0x0 && offsetof(CORPSWAR_CMD, dwData) == 0x4 && sizeof(CORPSWAR_CMD) == 0x8, "");
static_assert(offsetof(CORPSWAR_MEMBER, id) == 0x0 && offsetof(CORPSWAR_MEMBER, dwData) == 0x4 && offsetof(CORPSWAR_MEMBER, dwPosX) == 0x8
	&& offsetof(CORPSWAR_MEMBER, dwPosY) == 0xC && sizeof(CORPSWAR_MEMBER) == 0x10, "");
static_assert(offsetof(CORPSWAR_TEXT, nPosX) == 0x0 && offsetof(CORPSWAR_TEXT, nPosY) == 0x4 && offsetof(CORPSWAR_TEXT, dwColor) == 0x8
	&& offsetof(CORPSWAR_TEXT, strText) == 0xC, "");
static_assert(std::is_abstract<ICorpsWar>::value && !std::has_virtual_destructor<ICorpsWar>::value, "");
static_assert(!std::has_virtual_destructor<CCorpsWar>::value, "");
static_assert(std::is_same<decltype(&CCorpsWar::GetExp), __int64 (CCorpsWar::*)()>::value, "");
static_assert(std::is_same<decltype(&CCorpsWar::SetExp), void (CCorpsWar::*)(__int64)>::value, "");
static_assert(std::is_same<decltype(&CCorpsWar::GetData04), bool (CCorpsWar::*)()>::value, "");
static_assert(std::is_same<decltype(&CCorpsWar::Revive), bool (CCorpsWar::*)()>::value, "");
static_assert(std::is_same<decltype(&CCorpsWar::StartRevive), void (CCorpsWar::*)(DWORD, bool, bool)>::value, "");
static_assert(std::is_same<decltype(&CCorpsWar::SetMemberPos), void (CCorpsWar::*)(OBJID, DWORD, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CCorpsWar::GetMemberByIndex), CORPSWAR_MEMBER* (CCorpsWar::*)(USHORT)>::value, "");
static_assert(std::is_same<decltype(&CCorpsWar::IsCmdEmpty), BOOL (CCorpsWar::*)()>::value, "");
static_assert(std::is_same<decltype(&CorpsWarQuery), ICorpsWar* (*)()>::value, "");

namespace MyShellTests
{
	TEST_CLASS(CorpsWarTests)
	{
	public:
		TEST_METHOD(TheComradeRecordsFieldsLieWhereTheReadersReadThem)
		{
			unsigned char buf[sizeof(CORPSWAR_MEMBER)];
			memset(buf, 0, sizeof(buf));
			buf[0x0] = 0x41; buf[0x1] = 0x42;
			buf[0x4] = 0x07;
			buf[0x8] = 0x10; buf[0x9] = 0x01;
			buf[0xC] = 0x20;
			CORPSWAR_MEMBER info;
			memcpy(&info, buf, sizeof(info));
			Assert::AreEqual((unsigned long)0x4241, (unsigned long)info.id);
			Assert::AreEqual((unsigned long)7, (unsigned long)info.dwData);
			Assert::AreEqual((unsigned long)0x110, (unsigned long)info.dwPosX);
			Assert::AreEqual((unsigned long)0x20, (unsigned long)info.dwPosY);
		}
	};
}
