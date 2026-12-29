#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgFriendInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgFriendInfoLayout : CMsgFriendInfo { typedef CMsgFriendInfo::MSG_Info INFO; using CMsgFriendInfo::m_pInfo; };

typedef CMsgFriendInfoLayout::INFO	F1;
static_assert(offsetof(F1, idFriend) == 0 && offsetof(F1, dwLook) == 4 && offsetof(F1, ucLevel) == 8 && offsetof(F1, ucProfession) == 9
		&& offsetof(F1, sPk) == 0x0A && offsetof(F1, dwSynID_Rank) == 0x0C && offsetof(F1, szMate) == 0x10 && offsetof(F1, ucNobilityRank) == 0x20
		&& offsetof(F1, ucAction) == 0x21 && offsetof(F1, ucTitle) == 0x22 && offsetof(F1, usRank) == 0x24 && offsetof(F1, dwStatus) == 0x28
		&& sizeof(F1) == 0x2C, "");
static_assert(sizeof(CMsgFriendInfo) == 0x420 && offsetof(CMsgFriendInfoLayout, m_pInfo) == 0x41C, "");
static_assert(_MSG_FRIENDINFO == 2033 && _FRIEND_INFO == 0 && _ENEMY_INFO == 1 && _PARTNER_INFO == 2, "");

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static WORD		WireWord(CNetMsg& msg, int nWire)	{ WORD w; memcpy(&w, msg.GetBuf() + nWire - 4, 2); return w; }
static BYTE		WireByte(CNetMsg& msg, int nWire)	{ return (BYTE)msg.GetBuf()[nWire - 4]; }

TEST_CLASS(MapGroupMsgFriendInfoTests)
{
public:
	TEST_METHOD(FriendInfoBuildsTheFrameClientReads)
	{
		CMsgFriendInfo msg;
		Assert::IsTrue(msg.Create(_PARTNER_INFO, 0x2711, 0x0BEBC201, 120, 25, -3, 0x01000005, 0x1234, "mate", 7, 9, 1) != FALSE);
		Assert::AreEqual((OBJID)2033, msg.GetType());
		Assert::AreEqual(0x30, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)0x2711, WireDword(msg, 0x04));
		Assert::AreEqual((DWORD)0x0BEBC201, WireDword(msg, 0x08));
		Assert::AreEqual((BYTE)120, WireByte(msg, 0x0C));
		Assert::AreEqual((BYTE)25, WireByte(msg, 0x0D));
		Assert::AreEqual((WORD)0xFFFD, WireWord(msg, 0x0E));
		Assert::AreEqual((DWORD)0x01000005, WireDword(msg, 0x10));
		Assert::AreEqual(0, strcmp(msg.GetBuf() + 0x10, "mate"));
		Assert::AreEqual((BYTE)7, WireByte(msg, 0x24));
		Assert::AreEqual((BYTE)2, WireByte(msg, 0x25));
		Assert::AreEqual((BYTE)9, WireByte(msg, 0x26));
		Assert::AreEqual((BYTE)0, WireByte(msg, 0x27));
		Assert::AreEqual((WORD)0x1234, WireWord(msg, 0x28));
		Assert::AreEqual((WORD)0, WireWord(msg, 0x2A));
		Assert::AreEqual((DWORD)1, WireDword(msg, 0x2C));
	}

	TEST_METHOD(FriendInfoStatusDefaultsToZero)
	{
		CMsgFriendInfo msg;
		Assert::IsTrue(msg.Create(_FRIEND_INFO, 1, 2, 3, 4, 5, 6, 7, "", 8, 9) != FALSE);
		Assert::AreEqual((DWORD)0, WireDword(msg, 0x2C));
		Assert::AreEqual((BYTE)0, WireByte(msg, 0x25));
	}

	TEST_METHOD(FriendInfoRefusesNoMate)
	{
		CMsgFriendInfo msg;
		Assert::IsFalse(msg.Create(_ENEMY_INFO, 1, 2, 3, 4, 5, 6, 7, NULL, 8, 9) != FALSE);
	}
};
