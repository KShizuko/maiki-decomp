#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgWalkEx.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgWalkExLayout : CMsgWalkEx { using CMsgWalkEx::m_pInfo; void SetType(OBJID t) { m_unMsgType = t; } };

TEST_CLASS(MapGroupMsgWalkExTests)
{
public:
	TEST_METHOD(WalkExBuildsTheBodyClientReads)
	{
		CMsgWalkExLayout msg;
		Assert::IsTrue(msg.Create(0, 1, 0, 2, 3) == FALSE);
		Assert::IsTrue(msg.Create(0x00012345, 0x1B, 21, 0x123, 0x456) == TRUE);
		Assert::AreEqual((OBJID)3005, msg.GetType());
		Assert::AreEqual(0x10, msg.GetSize());
		const unsigned char expect[0x10] = { 0, 0, 0, 0, 0x45, 0x23, 0x01, 0x00, 0x23, 0x01, 0x56, 0x04, 0x1B, 21, 0, 0 };
		Assert::AreEqual(0, memcmp(expect, msg.GetBuf(), sizeof(expect)));
	}

	TEST_METHOD(WalkExParsesOnlyItsType)
	{
		char buf[0x10];
		memset(buf, 0, sizeof(buf));
		DWORD dwClock = 0xCAFEBABE;	memcpy(buf + 0, &dwClock, 4);
		DWORD idUser = 0x2222;		memcpy(buf + 4, &idUser, 4);
		CMsgWalkExLayout msg;
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == FALSE);
		msg.SetType(_MSG_WALKEX);
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == TRUE);
		Assert::AreEqual((OBJID)0x2222, msg.m_pInfo->idUser);
	}
};
