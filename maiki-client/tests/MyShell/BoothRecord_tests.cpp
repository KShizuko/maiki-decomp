#include "CppUnitTest.h"
#include <cstddef>
#include <cstring>
#include <type_traits>
#include "BoothRecord.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(BOOTH_RECORD) == 0x18, "");
static_assert(offsetof(BOOTH_RECORD, idItem) == 0x0 && offsetof(BOOTH_RECORD, dwType) == 0x4 && offsetof(BOOTH_RECORD, dwPrice) == 0x8
	&& offsetof(BOOTH_RECORD, dwAddition) == 0xC && offsetof(BOOTH_RECORD, dwMoney) == 0x10 && offsetof(BOOTH_RECORD, dwState) == 0x14, "");
static_assert(std::is_polymorphic<CBoothRecord>::value && !std::has_virtual_destructor<CBoothRecord>::value, "");
static_assert(std::is_same<decltype(&CBoothRecord::AddRecord), void (CBoothRecord::*)(OBJID, DWORD, DWORD, DWORD, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CBoothRecord::DelRecord), void (CBoothRecord::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CBoothRecord::SellRecord), void (CBoothRecord::*)(OBJID, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CBoothRecord::GetSum), __int64 (CBoothRecord::*)(DWORD, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CBoothRecord::GetRecord), BOOTH_RECORD* (CBoothRecord::*)(int, BOOL)>::value, "");
static_assert(std::is_same<decltype(&BoothRecordQuery), CBoothRecord* (*)()>::value, "");

namespace MyShellTests
{
	TEST_CLASS(BoothRecordTests)
	{
	public:
		TEST_METHOD(TheRecordsFieldsLieWhereSlotZeroStoresThem)
		{
			const DWORD raw[6] = { 1001, 135000, 500, 3, 1, 1 };
			BOOTH_RECORD info;
			memcpy(&info, raw, sizeof(info));
			Assert::AreEqual((DWORD)1001, (DWORD)info.idItem);
			Assert::AreEqual((DWORD)135000, info.dwType);
			Assert::AreEqual((DWORD)500, info.dwPrice);
			Assert::AreEqual((DWORD)3, info.dwAddition);
			Assert::AreEqual((DWORD)1, info.dwMoney);
			Assert::AreEqual((DWORD)1, info.dwState);
		}
	};
}
