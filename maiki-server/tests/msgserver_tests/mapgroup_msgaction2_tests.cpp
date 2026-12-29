#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgAction2.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgAction2Layout : CMsgAction2 { typedef CMsgAction2::MSG_Info INFO; using CMsgAction2::m_pInfo; };

typedef CMsgAction2Layout::INFO	A2;
static_assert(offsetof(A2, dwTimeStamp) == 0x00 && offsetof(A2, dwData2) == 0x04 && offsetof(A2, idUser) == 0x08 && offsetof(A2, usData0) == 0x0C
		&& offsetof(A2, usData1) == 0x0E && offsetof(A2, usData2) == 0x10 && offsetof(A2, usAction) == 0x12 && offsetof(A2, dwData) == 0x14
		&& sizeof(A2) == 0x18, "");
static_assert(sizeof(CMsgAction2) == 0x420 && offsetof(CMsgAction2Layout, m_pInfo) == 0x41C, "");

TEST_CLASS(MsgAction2Tests)
{
public:
	TEST_METHOD(TypeAndActions)
	{
		Assert::AreEqual(1032, (int)_MSG_ACTION2);
		Assert::AreEqual(40, (int)action2_TransTo);
		Assert::AreEqual(29, (int)action2_QueryWhoInCastle);
		Assert::AreEqual(26, (int)action2_CastleUplevToday);
		Assert::AreEqual(14, (int)action2_CastleBuildUpLev);
		Assert::AreEqual(1, (int)action2_MapPoint);
		Assert::AreEqual(130, (int)action2_XpLookFace);
		Assert::AreEqual(50, (int)action2_DirectLottery);
		Assert::AreEqual(140, (int)action2_QueryFee);
	}
};
