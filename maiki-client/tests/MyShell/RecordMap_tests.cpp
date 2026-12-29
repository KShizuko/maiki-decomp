#include "CppUnitTest.h"
#include <cstddef>
#include <cstring>
#include <type_traits>
#include "RecordMap.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(offsetof(EntryMapInfo, dwData0) == 0x0 && sizeof(EntryMapInfo) == 0x1C, "");
static_assert(offsetof(EntryMapInfo, szName4) == 0x4 && offsetof(EntryMapInfo, nData14) == 0x14 && offsetof(EntryMapInfo, nData18) == 0x18, "");
static_assert(offsetof(RecordMapInfo, dwData0) == 0x0 && offsetof(RecordMapInfo, strName4) < offsetof(RecordMapInfo, strName14)
	&& offsetof(RecordMapInfo, strName14) < offsetof(RecordMapInfo, dwData24) && offsetof(RecordMapInfo, dwData24) < offsetof(RecordMapInfo, dwData28), "");
static_assert(std::is_abstract<IRecordMap>::value && !std::has_virtual_destructor<IRecordMap>::value, "");
static_assert(std::is_abstract<IEntryMap>::value && !std::has_virtual_destructor<IEntryMap>::value, "");
static_assert(!std::has_virtual_destructor<CStateFlag>::value && !std::has_virtual_destructor<CRecordMap>::value
	&& !std::has_virtual_destructor<CEntryMap>::value, "");
static_assert(std::is_same<decltype(&CRecordMap::AddRecordSet), void (CRecordMap::*)(int, const VEC_RECORDMAPINFO&)>::value, "");
static_assert(std::is_same<decltype(&CRecordMap::GetRecord), RecordMapInfo* (CRecordMap::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CRecordMap::HasRecordSet), BOOL (CRecordMap::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CEntryMap::AddEntry), void (CEntryMap::*)(int, const EntryMapInfo&)>::value, "");
static_assert(std::is_same<decltype(&CEntryMap::GetEntrySet), VEC_ENTRYMAPINFO* (CEntryMap::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CEntryMap::GetData14), bool (CEntryMap::*)()>::value, "");
static_assert(std::is_same<decltype(&CStateFlag::CheckState), DWORD (CStateFlag::*)()>::value, "");
static_assert(std::is_same<decltype(&StateFlagQuery), CStateFlag* (*)()>::value, "");
static_assert(std::is_same<decltype(&RecordMapQuery), IRecordMap* (*)()>::value, "");
static_assert(std::is_same<decltype(&EntryMapQuery), IEntryMap* (*)()>::value, "");

namespace MyShellTests
{
	TEST_CLASS(RecordMapTests)
	{
	public:
		TEST_METHOD(TheEntryRecordsIdLiesAtItsFirstDword)
		{
			unsigned char buf[sizeof(EntryMapInfo)];
			memset(buf, 0, sizeof(buf));
			buf[0x0] = 0x41; buf[0x1] = 0x42; buf[0x2] = 0x0F; buf[0x3] = 0x00;
			buf[0x4] = 0x07;
			buf[0x18] = 0x09;
			EntryMapInfo info;
			memcpy(&info, buf, sizeof(info));
			Assert::AreEqual((DWORD)1000001, info.dwData0);
			Assert::AreEqual((char)7, info.szName4[0]);
			Assert::AreEqual(9, info.nData18);
		}
	};
}
