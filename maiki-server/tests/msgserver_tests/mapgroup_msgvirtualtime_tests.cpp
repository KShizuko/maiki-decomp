#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <string.h>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "MsgVirtualTime.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(_MSG_VIRTUALTIME == 2065 && VTIME_LOGIN == 1 && VTIME_UPDATE == 2 && VTIME_SUNRISE == 3 && VTIME_SUNSET == 4, "");
static_assert(sizeof(CMsgVirtualTime) == 0x420, "");

TEST_CLASS(MapGroupMsgVirtualTimeTests)
{
public:
	TEST_METHOD(VirtualTimeBuildsTheDay)
	{
		VTIME_DAY day;
		day.usYear = 0x07D8;	day.ucMonth = 5;	day.ucDay = 14;	day.ucSolarTerm = 9;	day.usSunrise = 0x0384;	day.usSunset = 0x0A8C;
		CMsgVirtualTime msg;
		Assert::IsTrue(msg.Create(VTIME_SUNSET, &day, 0x0A8C));
		Assert::AreEqual((OBJID)_MSG_VIRTUALTIME, msg.GetType());
		Assert::AreEqual(0x0E, msg.GetSize());
		static const unsigned char want[0x0E] = { 0x04, 0x00, 0x8C, 0x0A, 0xD8, 0x07, 0x05, 0x0E, 0x09, 0x00, 0x84, 0x03, 0x8C, 0x0A };
		Assert::AreEqual(0, memcmp(msg.GetBuf(), want, sizeof(want)));
	}
	TEST_METHOD(VirtualTimeRefusesNoDay)
	{
		CMsgVirtualTime msg;
		Assert::IsFalse(msg.Create(VTIME_SUNRISE, NULL, 0));
	}
};
