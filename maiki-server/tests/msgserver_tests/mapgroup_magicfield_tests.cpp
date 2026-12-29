#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "MagicFieldMgr.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(CoreMagicFieldTests)
{
public:
	TEST_METHOD(RangeTypeOfTheFiveFieldTypes)
	{
		Assert::AreEqual((int)FIELD_RANGE_MAP, CFieldConvert::ToRangeType(201));
		Assert::AreEqual((int)FIELD_RANGE_MAP, CFieldConvert::ToRangeType(202));
		Assert::AreEqual((int)FIELD_RANGE_MAP, CFieldConvert::ToRangeType(203));
		Assert::AreEqual((int)FIELD_RANGE_REGION, CFieldConvert::ToRangeType(204));
		Assert::AreEqual((int)FIELD_RANGE_MAP, CFieldConvert::ToRangeType(205));
		Assert::AreEqual(0, CFieldConvert::ToRangeType(200));
		Assert::AreEqual(0, CFieldConvert::ToRangeType(206));
		Assert::AreEqual(0, CFieldConvert::ToRangeType(0));
		Assert::AreEqual(0, CFieldConvert::ToRangeType(-1));
		Assert::AreEqual(1, (int)FIELD_RANGE_MAP);
		Assert::AreEqual(2, (int)FIELD_RANGE_REGION);
	}

	TEST_METHOD(ValidTypesAre201To205)
	{
		Assert::AreEqual(0, CFieldConvert::IsValidType(200));
		Assert::AreEqual(1, CFieldConvert::IsValidType(201));
		Assert::AreEqual(1, CFieldConvert::IsValidType(205));
		Assert::AreEqual(0, CFieldConvert::IsValidType(206));
		Assert::AreEqual(0, CFieldConvert::IsValidType(-201));
	}

	TEST_METHOD(OwnerTypeOfTheFiveFieldTypes)
	{
		Assert::AreEqual(2, CFieldConvert::ToOwnerType(201));
		Assert::AreEqual(3, CFieldConvert::ToOwnerType(202));
		Assert::AreEqual(4, CFieldConvert::ToOwnerType(203));
		Assert::AreEqual(1, CFieldConvert::ToOwnerType(204));
		Assert::AreEqual(1, CFieldConvert::ToOwnerType(205));
		Assert::AreEqual(0, CFieldConvert::ToOwnerType(200));
		Assert::AreEqual(0, CFieldConvert::ToOwnerType(206));
	}
};

static_assert(sizeof(MK_MAGICFIELD_INFO) == 0x48 && offsetof(MK_MAGICFIELD_INFO, idMap) == 0 && offsetof(MK_MAGICFIELD_INFO, idField) == 4
	&& offsetof(MK_MAGICFIELD_INFO, usFieldType) == 8 && offsetof(MK_MAGICFIELD_INFO, usMagicType) == 0x0A && offsetof(MK_MAGICFIELD_INFO, nPosX) == 0x0C
	&& offsetof(MK_MAGICFIELD_INFO, nPosY) == 0x10 && offsetof(MK_MAGICFIELD_INFO, idOwner) == 0x14 && offsetof(MK_MAGICFIELD_INFO, nLevel) == 0x18
	&& offsetof(MK_MAGICFIELD_INFO, nSecs) == 0x1C && offsetof(MK_MAGICFIELD_INFO, nPower) == 0x20 && offsetof(MK_MAGICFIELD_INFO, idGroup) == 0x24
	&& offsetof(MK_MAGICFIELD_INFO, szOwnerName) == 0x28 && offsetof(MK_MAGICFIELD_INFO, szGroupName) == 0x38, "");
