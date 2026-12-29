#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <string.h>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "MsgSyndicate.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static WORD		WireWord(CNetMsg& msg, int nWire)	{ WORD w; memcpy(&w, msg.GetBuf() + nWire - 4, 2); return w; }
static BYTE		WireByte(CNetMsg& msg, int nWire)	{ return (BYTE)msg.GetBuf()[nWire - 4]; }

TEST_CLASS(MapGroupMsgSynMoreTests)
{
public:
	TEST_METHOD(CreateBuilds14hBytes)
	{
		CMsgSyndicate msg;
		Assert::IsTrue(msg.Create(SET_ALLY, 0x01020304, 0x0A0B0C0D) == TRUE);
		Assert::AreEqual((OBJID)_MSG_SYNDICATE, msg.GetType());
		Assert::AreEqual(0x14, msg.GetSize() + 4);
		Assert::AreEqual((WORD)SET_ALLY, WireWord(msg, 4));
		Assert::AreEqual((DWORD)0x01020304, WireDword(msg, 8));
		Assert::AreEqual((DWORD)0x0A0B0C0D, WireDword(msg, 0x0C));
	}

	TEST_METHOD(CreateSetSynBuildsByteAndName)
	{
		CMsgSyndicate msg;
		Assert::IsTrue(msg.Create(SET_SYN, 7, 3, 2, "Abc") == TRUE);
		Assert::AreEqual((WORD)SET_SYN, WireWord(msg, 4));
		Assert::AreEqual((DWORD)7, WireDword(msg, 8));
		Assert::AreEqual((DWORD)3, WireDword(msg, 0x0C));
		Assert::AreEqual((BYTE)2, WireByte(msg, 0x10));
		Assert::AreEqual((BYTE)1, WireByte(msg, 0x11));
		Assert::AreEqual((BYTE)3, WireByte(msg, 0x12));
		Assert::AreEqual(0, memcmp(msg.GetBuf() + 0x13 - 4, "Abc", 3));
		Assert::AreEqual(0x13 + 1 + 1 + 3, msg.GetSize() + 4);
	}

	TEST_METHOD(CreateWithNameBuildsName)
	{
		CMsgSyndicate msg;
		Assert::IsTrue(msg.Create(SYN_HIRE_SUCC, 9, 990, "Xy") == TRUE);
		Assert::AreEqual((BYTE)0, WireByte(msg, 0x10));
		Assert::AreEqual((BYTE)1, WireByte(msg, 0x11));
		Assert::AreEqual((BYTE)2, WireByte(msg, 0x12));
		Assert::AreEqual(0x13 + 1 + 1 + 2, msg.GetSize() + 4);
	}

	TEST_METHOD(ParseChecksTheType)
	{
		CMsgSyndicate src;
		Assert::IsTrue(src.Create(_CLEAR_ALLY, 0, 0, "Legi") == TRUE);
		CMsgSyndicate dst;
		Assert::IsTrue(dst.Create(src.GetBuf(), src.GetSize()) == FALSE);
		Assert::IsTrue(dst.Create((char*)NULL, (DWORD)0) == FALSE);
	}
};
