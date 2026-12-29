#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgNpcMercenaryMission.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgNpcMercenaryMissionLayout : CMsgNpcMercenaryMission
{ typedef CMsgNpcMercenaryMission::MSG_Info INFO; using CMsgNpcMercenaryMission::m_pInfo; using CMsgNpcMercenaryMission::m_StrPacker; };
typedef CMsgNpcMercenaryMissionLayout::INFO	NM;

static_assert(offsetof(NM, usAction) == 0 && offsetof(NM, setData) == 2, "");
static_assert(sizeof(CMsgNpcMercenaryMission) == 0x42C && offsetof(CMsgNpcMercenaryMissionLayout, m_pInfo) == 0x41C
		&& offsetof(CMsgNpcMercenaryMissionLayout, m_StrPacker) == 0x420, "");
static_assert(_MSG_NPCMERCENARYMISSION == 2049, "");
static_assert(CMsgNpcMercenaryMission::ACTION_MIN == 0 && CMsgNpcMercenaryMission::ACTION_MAX == 7
		&& CMsgNpcMercenaryMission::ACTION_MISSION_LIST_QUERY == 1 && CMsgNpcMercenaryMission::ACTION_MISSION_LIST_NOTIFY == 2
		&& CMsgNpcMercenaryMission::ACTION_MISSION_ACCEPT == 3 && CMsgNpcMercenaryMission::ACTION_MISSION_ACCEPT_STATUS == 4
		&& CMsgNpcMercenaryMission::ACTION_MISSION_ONE_QUERY == 5 && CMsgNpcMercenaryMission::ACTION_MISSION_ONE_NOTIFY == 6, "");

TEST_CLASS(MapGroupMsgNpcMercenaryMissionTests)
{
public:
	TEST_METHOD(MissionConstructorSetsItsType)
	{
		CMsgNpcMercenaryMissionLayout msg;
		Assert::AreEqual((OBJID)2049, msg.GetType());
		Assert::IsTrue((const void*)msg.m_pInfo == (const void*)msg.GetBuf());
	}

	TEST_METHOD(MissionBuildsWithinItsActions)
	{
		CMsgNpcMercenaryMissionLayout msg;
		DWORD data = 0x01020304;
		Assert::IsFalse(msg.Create(CMsgNpcMercenaryMission::ACTION_MIN, &data, sizeof(data)));
		Assert::IsFalse(msg.Create(CMsgNpcMercenaryMission::ACTION_MAX, &data, sizeof(data)));
		Assert::IsTrue(msg.Create(CMsgNpcMercenaryMission::ACTION_MISSION_ONE_NOTIFY, &data, sizeof(data)));
		Assert::AreEqual(6, msg.GetSize());
		const unsigned char expect[6] = { 0x06, 0x00, 0x04, 0x03, 0x02, 0x01 };
		Assert::AreEqual(0, memcmp(expect, msg.GetBuf(), sizeof(expect)));
		Assert::IsTrue(msg.Create(CMsgNpcMercenaryMission::ACTION_MISSION_ACCEPT_STATUS, NULL, 0));
		Assert::AreEqual(2, msg.GetSize());
	}
};
