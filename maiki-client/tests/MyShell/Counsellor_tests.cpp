#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "Counsellor.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(!std::has_virtual_destructor<CCounsellor>::value, "");
static_assert(CCounsellor::KIND_AMOUNT == 11, "");
static_assert(std::is_same<decltype(&CCounsellor::GetState), int (CCounsellor::*)(int, std::string&)>::value, "");
static_assert(std::is_same<decltype(&CCounsellor::GetInfoByIndex), COUNSELLOR_INFO* (CCounsellor::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CCounsellor::Jump), BOOL (CCounsellor::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CCounsellor::SetJumpTimes), void (CCounsellor::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CCounsellor::ShowKind), void (CCounsellor::*)(int, int, int, int)>::value, "");
static_assert(std::is_same<decltype(&CCounsellor::ShowValue), void (CCounsellor::*)(int, COUNSELLOR_SHOW*, int)>::value, "");
static_assert(std::is_same<decltype(&CCounsellor::GetShow), BOOL (CCounsellor::*)(COUNSELLOR_INFO*, COUNSELLOR_SHOW*, int)>::value, "");
static_assert(std::is_same<decltype(&CCounsellor::GetTip), const char* (CCounsellor::*)(COUNSELLOR_INFO*)>::value, "");
static_assert(std::is_same<decltype(&CCounsellor::CountState), void (CCounsellor::*)(int*, int*)>::value, "");
static_assert(std::is_same<decltype(&CCounsellor::IsKind), bool (CCounsellor::*)(COUNSELLOR_INFO*, int)>::value, "");
static_assert(std::is_same<decltype(&CCounsellor::CanAppoint), bool (CCounsellor::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CCounsellor::IsAllAppointed), bool (CCounsellor::*)()>::value, "");
static_assert(std::is_same<decltype(&CCounsellor::GetLimit), int (CCounsellor::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CounsellorQuery), CCounsellor* (*)()>::value, "");
static_assert(offsetof(COUNSELLOR_INFO, nType) == 0x0 && offsetof(COUNSELLOR_INFO, idEudemon) == 0x4 && offsetof(COUNSELLOR_INFO, dwData8) == 0x8
	&& offsetof(COUNSELLOR_INFO, dwData0C) == 0xC && offsetof(COUNSELLOR_INFO, ucData10) == 0x10 && offsetof(COUNSELLOR_INFO, nStar) == 0x14
	&& offsetof(COUNSELLOR_INFO, dwTime) == 0x18 && offsetof(COUNSELLOR_INFO, ucLevel) == 0x1C && offsetof(COUNSELLOR_INFO, strName) == 0x20, "");

namespace MyShellTests
{
	TEST_CLASS(CounsellorTests)
	{
	public:
		TEST_METHOD(TheRecordsKindIsItsTypeOverTenSigned)
		{
			COUNSELLOR_INFO info;
			info.nType = 20;
			Assert::AreEqual(2, info.nType / 10);
			info.nType = 119;
			Assert::AreEqual(11, info.nType / 10);
			info.nType = -15;
			Assert::AreEqual(-1, info.nType / 10);
		}
	};
}
