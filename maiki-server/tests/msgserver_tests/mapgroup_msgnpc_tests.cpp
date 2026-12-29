#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgNpc.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgNpcLayout : CMsgNpc { typedef CMsgNpc::MSG_Info INFO; using CMsgNpc::m_pInfo; };
typedef CMsgNpcLayout::INFO	NP;

static_assert(offsetof(NP, id) == 0x00 && offsetof(NP, dwData) == 0x04 && offsetof(NP, usPosX) == 0x04 && offsetof(NP, usPosY) == 0x06, "");
static_assert(offsetof(NP, usAction) == 0x08 && offsetof(NP, usType) == 0x0A && sizeof(NP) == 0x0C, "");
static_assert(sizeof(CMsgNpc) == 0x420 && offsetof(CMsgNpcLayout, m_pInfo) == 0x41C, "");
static_assert(_MSG_NPC == 2031 && EVENT_BEACTIVED == 0 && EVENT_ADDNPC == 1 && EVENT_LEAVEMAP == 2 && EVENT_DELNPC == 3
		&& EVENT_CHANGEPOS == 4 && EVENT_LAYNPC == 5, "");

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static WORD		WireWord(CNetMsg& msg, int nWire)	{ WORD w; memcpy(&w, msg.GetBuf() + nWire - 4, 2); return w; }

TEST_CLASS(MapGroupMsgNpcTests)
{
public:
	TEST_METHOD(NpcBuildsLeaveMapWithTheOwner)
	{
		CMsgNpc msg;
		Assert::IsTrue(msg.Create(EVENT_LEAVEMAP, 0x00012345, 0, 0x000F4241) != FALSE);
		Assert::AreEqual((OBJID)2031, msg.GetType());
		Assert::AreEqual(0x10, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)0x00012345, WireDword(msg, 0x04));
		Assert::AreEqual((DWORD)0x000F4241, WireDword(msg, 0x08));
		Assert::AreEqual((WORD)EVENT_LEAVEMAP, WireWord(msg, 0x0C));
		Assert::AreEqual((WORD)0, WireWord(msg, 0x0E));
	}

	TEST_METHOD(NpcBuildsLeaveMapWithTheDefaults)
	{
		CMsgNpc msg;
		Assert::IsTrue(msg.Create(EVENT_LEAVEMAP, 0x00012346) != FALSE);
		Assert::AreEqual((DWORD)0x00012346, WireDword(msg, 0x04));
		Assert::AreEqual((DWORD)0, WireDword(msg, 0x08));
		Assert::AreEqual((WORD)EVENT_LEAVEMAP, WireWord(msg, 0x0C));
		Assert::AreEqual((WORD)0, WireWord(msg, 0x0E));
	}

	TEST_METHOD(NpcPutsTheTypeAfterTheAction)
	{
		CMsgNpc msg;
		Assert::IsTrue(msg.Create(EVENT_LAYNPC, 7, 0x1234, 0xAABBCCDD) != FALSE);
		Assert::AreEqual((WORD)0x1234, WireWord(msg, 0x0E));
		Assert::AreEqual((DWORD)0xAABBCCDD, WireDword(msg, 0x08));
	}

	TEST_METHOD(NpcParsesTheClientsClick)
	{
		char buf[0x0C];
		memset(buf, 0, sizeof(buf));
		DWORD id = 0x00012347;		memcpy(buf + 0, &id, 4);
		WORD usAction = EVENT_DELNPC;	memcpy(buf + 8, &usAction, 2);
		CMsgNpcLayout msg;
		Assert::IsTrue(msg.Create((char*)NULL, sizeof(buf)) == FALSE);
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == TRUE);
		Assert::AreEqual((OBJID)0x00012347, msg.m_pInfo->id);
		Assert::AreEqual((unsigned short)EVENT_DELNPC, msg.m_pInfo->usAction);
	}
};
