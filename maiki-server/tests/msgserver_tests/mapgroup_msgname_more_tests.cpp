#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <string.h>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "AllMsg.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static WORD		WireWord(CNetMsg& msg, int nWire)	{ WORD w; memcpy(&w, msg.GetBuf() + nWire - 4, 2); return w; }
static BYTE		WireByte(CNetMsg& msg, int nWire)	{ return (BYTE)msg.GetBuf()[nWire - 4]; }

TEST_CLASS(MapGroupMsgNameMoreTests)
{
public:
	TEST_METHOD(CreateBuildsTypeDataAndPack)
	{
		CMsgName msg;
		Assert::IsTrue(msg.Create(NAMEACT_QUERY_MATE, "Abc", 0x01020304) == TRUE);
		Assert::AreEqual((OBJID)_MSG_NAME, msg.GetType());
		Assert::AreEqual((DWORD)0x01020304, WireDword(msg, 4));
		Assert::AreEqual((WORD)NAMEACT_QUERY_MATE, WireWord(msg, 8));
		Assert::AreEqual((BYTE)1, WireByte(msg, 0x0A));
		Assert::AreEqual((BYTE)3, WireByte(msg, 0x0B));
		Assert::AreEqual(0, memcmp(msg.GetBuf() + 0x0C - 4, "Abc", 3));
		Assert::AreEqual(0x0B + 1 + 1 + 3, msg.GetSize() + 4);
	}

	TEST_METHOD(CreateWithWordsBuildsWords)
	{
		CMsgName msg;
		Assert::IsTrue(msg.Create(NAMEACT_QUERYSYN_RANK_NUMBER, "70", (USHORT)12, (USHORT)5) == TRUE);
		Assert::AreEqual((WORD)12, WireWord(msg, 4));
		Assert::AreEqual((WORD)5, WireWord(msg, 6));
		Assert::AreEqual((WORD)NAMEACT_QUERYSYN_RANK_NUMBER, WireWord(msg, 8));
		Assert::AreEqual(0x0B + 1 + 1 + 2, msg.GetSize() + 4);
	}

	TEST_METHOD(CreateHeadBuildsNoString)
	{
		CMsgName msg;
		Assert::IsTrue(msg.CreateHead(NAMEACT_GET_INTERVAL_SEC_TO_ZERO, 3600) == TRUE);
		Assert::AreEqual((DWORD)3600, WireDword(msg, 4));
		Assert::AreEqual((WORD)NAMEACT_GET_INTERVAL_SEC_TO_ZERO, WireWord(msg, 8));
		Assert::AreEqual((BYTE)0, WireByte(msg, 0x0A));
	}

	TEST_METHOD(AppendStrAddsTheSecondString)
	{
		CMsgName msg;
		Assert::IsTrue(msg.Create(NAMEACT_FIREWORKS, "A", 0) == TRUE);
		Assert::IsTrue(msg.AppendStr("BC") == TRUE);
		Assert::AreEqual((BYTE)2, WireByte(msg, 0x0A));
		Assert::AreEqual(0x0B + 1 + (1 + 1) + (1 + 2), msg.GetSize() + 4);
	}

	TEST_METHOD(ParseTakesTheClientsRename)
	{
		char buf[32] = { 0 };
		WORD wSize = 0x0B + 1 + 1 + 4, wType = 1015;
		memcpy(buf, &wSize, 2);	memcpy(buf + 2, &wType, 2);
		DWORD idItem = 0x00112233;	memcpy(buf + 4, &idItem, 4);
		buf[8] = NAMEACT_CHANGE_EUDEMON_NAME;	buf[0x0A] = 1;	buf[0x0B] = 4;	memcpy(buf + 0x0C, "Wolf", 4);
		CMsgName msg;
		Assert::IsTrue(msg.MakeClientMsg(0, 1, wType, buf + 4, wSize - 4, 0));
		Assert::AreEqual((WORD)NAMEACT_CHANGE_EUDEMON_NAME, WireWord(msg, 8));
		Assert::AreEqual((DWORD)0x00112233, WireDword(msg, 4));
		WORD wOther = 1010;
		CMsgName msg2;
		Assert::IsFalse(msg2.MakeClientMsg(0, 1, wOther, buf + 4, wSize - 4, 0));
	}
};
