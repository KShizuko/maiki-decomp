#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <type_traits>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "UserStatusSave.h"
#include "ItemData.h"
#include "Network/MsgName.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(StatusInfoStruct) == 0x18, "");
static_assert(offsetof(StatusInfoStruct, nStatus) == 0x00 && offsetof(StatusInfoStruct, nPower) == 0x04 && offsetof(StatusInfoStruct, nSecs) == 0x08
		&& offsetof(StatusInfoStruct, nTimes) == 0x0C && offsetof(StatusInfoStruct, dwData0) == 0x10 && offsetof(StatusInfoStruct, dwData1) == 0x14, "");

static_assert(offsetof(USERSTATUS, setEggTime) > offsetof(USERSTATUS, setStatus) && offsetof(USERSTATUS, nKeepMS) > offsetof(USERSTATUS, setEggTime)
		&& offsetof(USERSTATUS, tSave) == offsetof(USERSTATUS, nKeepMS) + 4, "");
static_assert(sizeof(clock_t) == 4, "");

static_assert(NAMEACT_GODTRANSLATE_STATUS == 216, "");
static_assert(TIME_SECOND == 1, "");
static_assert(ITEMDATA_TYPE == 1, "");

static_assert(std::is_same<decltype(&CUserStatusSave::GetEggTime), int (CUserStatusSave::*)(OBJID, OBJID)>::value, "");
static_assert(std::is_same<decltype(&CUserStatusSave::OnLogin), bool (CUserStatusSave::*)(CUser*)>::value, "");
static_assert(std::is_same<decltype(&CUserStatusSave::OnLogout), bool (CUserStatusSave::*)(CUser*)>::value, "");
static_assert(std::is_same<decltype(&CUserStatusSave::OnTimer), void (CUserStatusSave::*)(time_t)>::value, "");
static_assert(std::is_same<decltype(&CUserStatusSave::CreateNew), CUserStatusSave* (*)()>::value, "");

TEST_CLASS(UserStatusSaveTests)
{
public:
	TEST_METHOD(UserStatusSaveRecord)
	{
		Assert::AreEqual(0x18, (int)sizeof(StatusInfoStruct));
		Assert::AreEqual(0x10, (int)offsetof(StatusInfoStruct, dwData0));
		Assert::AreEqual(216, (int)NAMEACT_GODTRANSLATE_STATUS);
	}
};
