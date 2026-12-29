#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgTeamEx.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgTeamExRun : CMsgTeamEx { using CMsgTeamEx::m_pInfo; };

static_assert(_MSG_TEAMEX == 1124, "");

TEST_CLASS(MapGroupMsgTeamExTests)
{
public:
	TEST_METHOD(TeamExPointsAtTheBody)
	{
		CMsgTeamExRun msg;
		Assert::IsTrue((const void*)msg.m_pInfo == (const void*)msg.GetBuf());
		Assert::AreEqual((OBJID)0, msg.GetType());
	}

	TEST_METHOD(TeamExBuildsTheShortForm)
	{
		CMsgTeamExRun msg;
		Assert::IsTrue(msg.Create(0x00012345, _MSGTEAMEX_CREATE, 0x11223344) == TRUE);
		Assert::AreEqual((OBJID)_MSG_TEAMEX, msg.GetType());
		Assert::AreEqual(0x18, msg.GetSize());
		unsigned char want[0x18];
		memset(want, 0, sizeof(want));
		want[0x00] = 1;
		want[0x04] = 0x45;	want[0x05] = 0x23;	want[0x06] = 0x01;
		want[0x08] = 0x44;	want[0x09] = 0x33;	want[0x0A] = 0x22;	want[0x0B] = 0x11;
		Assert::IsTrue(memcmp(msg.GetBuf(), want, sizeof(want)) == 0);
	}

	TEST_METHOD(TeamExBuildsTheLongForm)
	{
		CMsgTeamExRun msg;
		Assert::IsTrue(msg.Create(0x0BB9, _MSGTEAMEX_INVITE, 0x64, 0x0A0B0C0D, 3, 25, 70, -150, "Abcde") == TRUE);
		Assert::AreEqual((OBJID)_MSG_TEAMEX, msg.GetType());
		Assert::AreEqual(0x18 + 4, msg.GetSize());
		unsigned char want[0x1C];
		memset(want, 0, sizeof(want));
		want[0x04] = 0xB9;	want[0x05] = 0x0B;
		want[0x08] = 0x64;
		want[0x0C] = 0x0D;	want[0x0D] = 0x0C;	want[0x0E] = 0x0B;	want[0x0F] = 0x0A;
		want[0x10] = 3;		want[0x11] = 25;	want[0x12] = 70;
		want[0x14] = 0x6A;	want[0x15] = 0xFF;
		memcpy(want + 0x16, "Abcde", 6);
		Assert::IsTrue(memcmp(msg.GetBuf(), want, sizeof(want)) == 0);
	}

	TEST_METHOD(TeamExEmptyNameKeepsTheBaseSize)
	{
		CMsgTeamExRun msg;
		Assert::IsTrue(msg.Create(1, _MSGTEAMEX_INVITE_REMOTE, 0, 0, 0, 0, 0, 0, "") == TRUE);
		Assert::AreEqual(0x18, msg.GetSize());
		Assert::AreEqual((int)_MSGTEAMEX_INVITE_REMOTE, (int)msg.m_pInfo->usAction);
	}

	TEST_METHOD(TeamExParseHasNoTypeTest)
	{
		char buf[8] = { 3, 0, 0, 0, 0x39, 0x30, 0, 0 };
		CMsgTeamExRun msg;
		Assert::IsTrue(msg.Create(NULL, sizeof(buf)) == FALSE);
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == TRUE);
		Assert::AreEqual((int)_MSGTEAMEX_APPLYJOIN_REMOTE, (int)msg.m_pInfo->usAction);
		Assert::AreEqual((OBJID)0x3039, msg.m_pInfo->idUser);
	}
};
