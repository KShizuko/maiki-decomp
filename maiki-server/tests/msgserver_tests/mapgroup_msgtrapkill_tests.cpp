#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgTrapKill.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgTrapKillLayout : CMsgTrapKill { typedef CMsgTrapKill::MSG_Info INFO; using CMsgTrapKill::m_pInfo; };
typedef CMsgTrapKillLayout::INFO	TK;

static_assert(offsetof(TK, idNpc) == 0x00 && offsetof(TK, usAction) == 0x04 && offsetof(TK, idTarget) == 0x08, "");
static_assert(offsetof(TK, usPosX) == 0x0C && offsetof(TK, usPosY) == 0x0E && sizeof(TK) == 0x10, "");
static_assert(sizeof(CMsgTrapKill) == 0x420 && offsetof(CMsgTrapKillLayout, m_pInfo) == 0x41C, "");
static_assert(_MSG_TRAPKILL == 20002 && EVENT_CHANGE_CURRENT_TRAP_KILL == 6, "");

TEST_CLASS(MapGroupMsgTrapKillTests)
{
public:
	TEST_METHOD(TrapKillBuildsTheNpcServersBody)
	{
		CMsgTrapKillLayout msg;
		Assert::IsTrue(msg.Create(0x00012345, EVENT_CHANGE_CURRENT_TRAP_KILL, 0x00ABCDEF, 0x123, 0x456) == TRUE);
		Assert::AreEqual((OBJID)20002, msg.GetType());
		Assert::AreEqual(0x10, msg.GetSize());
		const unsigned char expect[0x10] = { 0x45, 0x23, 0x01, 0x00, 0x06, 0x00, 0x00, 0x00, 0xEF, 0xCD, 0xAB, 0x00, 0x23, 0x01, 0x56, 0x04 };
		Assert::AreEqual(0, memcmp(expect, msg.GetBuf(), sizeof(expect)));
	}

	TEST_METHOD(TrapKillParseCopiesWithoutATypeTest)
	{
		CMsgTrapKillLayout msg;
		Assert::IsTrue(msg.Create(NULL, 0x10) == FALSE);
		char buf[0x10];
		memset(buf, 0, sizeof(buf));
		DWORD id = 0x777;	memcpy(buf, &id, 4);
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == TRUE);
		Assert::AreEqual((OBJID)0x777, msg.m_pInfo->idNpc);
	}
};
