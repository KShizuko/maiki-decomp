#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "NetMsg.h"
#include "MsgNpcInfoEx.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgNpcInfoExLayout : CMsgNpcInfoEx { typedef CMsgNpcInfoEx::MSG_Info INFO; using CMsgNpcInfoEx::m_pInfo; };
typedef CMsgNpcInfoExLayout::INFO	NX;

static_assert(offsetof(NX, id) == 0x00 && offsetof(NX, dwMaxLife) == 0x04 && offsetof(NX, dwLife) == 0x08 && offsetof(NX, usCellX) == 0x0C
		&& offsetof(NX, usCellY) == 0x0E && offsetof(NX, usLook) == 0x10 && offsetof(NX, usType) == 0x12 && offsetof(NX, usSort) == 0x14, "");
static_assert(offsetof(NX, usLevel) == 0x16 && offsetof(NX, cLength) == 0x18 && offsetof(NX, cFat) == 0x19 && offsetof(NX, szBuf) == 0x1A
		&& sizeof(NX) == 0x1C, "");
static_assert(sizeof(CMsgNpcInfoEx) == 0x42C && offsetof(CMsgNpcInfoExLayout, m_pInfo) == 0x41C, "");
static_assert(_MSG_NPCINFOEX == 1109 && _MAX_MSGSIZE - sizeof(NX) + 1 == 0x3E5, "");

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static WORD		WireWord(CNetMsg& msg, int nWire)	{ WORD w; memcpy(&w, msg.GetBuf() + nWire - 4, 2); return w; }
static BYTE		WireByte(CNetMsg& msg, int nWire)	{ return (BYTE)msg.GetBuf()[nWire - 4]; }

TEST_CLASS(MapGroupMsgNpcInfoExTests)
{
public:
	TEST_METHOD(NpcInfoExBuildsTheStall)
	{
		CMsgNpcInfoEx msg;
		Assert::IsTrue(msg.Create(0x00012345, 410001, 420002, 14, 0, 4003, 0x0123, 0x0456, 0, 0, "owner") != FALSE);
		Assert::AreEqual((OBJID)1109, msg.GetType());
		Assert::AreEqual(0x1B + 7, (int)msg.GetSize());
		Assert::AreEqual((DWORD)0x00012345, WireDword(msg, 0x04));
		Assert::AreEqual((DWORD)410001, WireDword(msg, 0x08));
		Assert::AreEqual((DWORD)420002, WireDword(msg, 0x0C));
		Assert::AreEqual((WORD)0x0123, WireWord(msg, 0x10));
		Assert::AreEqual((WORD)0x0456, WireWord(msg, 0x12));
		Assert::AreEqual((WORD)4003, WireWord(msg, 0x14));
		Assert::AreEqual((WORD)14, WireWord(msg, 0x16));
		Assert::AreEqual((WORD)0, WireWord(msg, 0x18));
		Assert::AreEqual((WORD)0, WireWord(msg, 0x1A));
		Assert::AreEqual((BYTE)1, WireByte(msg, 0x1E));
		Assert::AreEqual((BYTE)5, WireByte(msg, 0x1F));
		Assert::AreEqual(0, memcmp(msg.GetBuf() + 0x1C, "owner", 5));
	}

	TEST_METHOD(NpcInfoExWithoutAName)
	{
		CMsgNpcInfoEx msg;
		Assert::IsTrue(msg.Create(7, 100, 50, 21, 1, 9990, 1, 2, 3, 4) != FALSE);
		Assert::AreEqual(0x1B + 1, (int)msg.GetSize());
		Assert::AreEqual((BYTE)0, WireByte(msg, 0x1E));
		Assert::AreEqual((BYTE)3, WireByte(msg, 0x1C));
		Assert::AreEqual((BYTE)4, WireByte(msg, 0x1D));
	}
};
