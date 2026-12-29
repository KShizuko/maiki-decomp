#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <type_traits>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "MsgAction.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static WORD		WireWord(CNetMsg& msg, int nWire)	{ WORD w; memcpy(&w, msg.GetBuf() + nWire - 4, 2); return w; }

TEST_CLASS(MapGroupMsgActionTests)
{
public:
	TEST_METHOD(CreateBuildsClientBytes)
	{
		CMsgAction msg;
		Assert::IsTrue(msg.Create(70001, 312, 245, 3, actionEmotion, 0x11223344) == TRUE);
		Assert::AreEqual((OBJID)_MSG_ACTION, msg.GetType());
		Assert::AreEqual(28, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)70001, WireDword(msg, 8));
		Assert::AreEqual((WORD)312, WireWord(msg, 0x0C));
		Assert::AreEqual((WORD)245, WireWord(msg, 0x0E));
		Assert::AreEqual((WORD)3, WireWord(msg, 0x10));
		Assert::AreEqual((DWORD)0x11223344, WireDword(msg, 0x14));
		Assert::AreEqual((WORD)(actionEmotion + 9527), WireWord(msg, 0x18));
	}

	TEST_METHOD(EveryBuilderRefusesIdNone)
	{
		CMsgAction msg;
		Assert::IsTrue(msg.Create(ID_NONE, 1, 2, 3, actionEmotion, 4) == FALSE);
		Assert::IsTrue(msg.CreateD(ID_NONE, ID_NONE, 4, actionEmotion) == FALSE);
		Assert::IsTrue(msg.CreateWithTime(ID_NONE, 1, 2, 3, actionEmotion, 4, 5) == FALSE);
		Assert::IsTrue(msg.CreateB(ID_NONE, 5, 1, 2, 3, actionEmotion, 4) == FALSE);
		Assert::IsTrue(msg.CreateA(ID_NONE, 5, 4, actionEmotion) == FALSE);
		Assert::IsTrue(msg.Create(ID_NONE, 1, 2, 3, actionEmotion, (USHORT)6, (USHORT)7) == FALSE);
	}

	TEST_METHOD(CreateDBuildsIdDataAndNoTime)
	{
		CMsgAction msg;
		Assert::IsTrue(msg.CreateD(70002, ID_NONE, 55, actionTeamXpLight) == TRUE);
		Assert::AreEqual(28, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)0, WireDword(msg, 4));
		Assert::AreEqual((DWORD)70002, WireDword(msg, 8));
		Assert::AreEqual((DWORD)0, WireDword(msg, 0x0C));
		Assert::AreEqual((WORD)0, WireWord(msg, 0x10));
		Assert::AreEqual((DWORD)55, WireDword(msg, 0x14));
		Assert::AreEqual((WORD)(actionTeamXpLight + 9527), WireWord(msg, 0x18));
	}

	TEST_METHOD(CreateWithTimeStoresTheGivenTime)
	{
		CMsgAction msg;
		Assert::IsTrue(msg.CreateWithTime(70003, 10, 20, 4, actionJump, 0x99, 0xABCDEF01) == TRUE);
		Assert::AreEqual((DWORD)0xABCDEF01, WireDword(msg, 4));
		Assert::AreEqual((DWORD)70003, WireDword(msg, 8));
		Assert::AreEqual((WORD)10, WireWord(msg, 0x0C));
		Assert::AreEqual((WORD)20, WireWord(msg, 0x0E));
		Assert::AreEqual((WORD)4, WireWord(msg, 0x10));
		Assert::AreEqual((DWORD)0x99, WireDword(msg, 0x14));
		Assert::AreEqual((WORD)(actionJump + 9527), WireWord(msg, 0x18));
	}

	TEST_METHOD(CreateBStoresTheSecondArgumentAtFour)
	{
		CMsgAction msg;
		Assert::IsTrue(msg.CreateB(70004, 1000, 300, 400, 0, actionFlyMap, 70005) == TRUE);
		Assert::AreEqual((DWORD)1000, WireDword(msg, 4));
		Assert::AreEqual((DWORD)70004, WireDword(msg, 8));
		Assert::AreEqual((WORD)300, WireWord(msg, 0x0C));
		Assert::AreEqual((WORD)400, WireWord(msg, 0x0E));
		Assert::AreEqual((DWORD)70005, WireDword(msg, 0x14));
		Assert::AreEqual((WORD)(actionFlyMap + 9527), WireWord(msg, 0x18));
	}

	TEST_METHOD(CreateAStoresTheSecondArgumentOverTheTime)
	{
		CMsgAction msg;
		Assert::IsTrue(msg.CreateA(70006, 70007, 0, actionCallUpSpellOwner) == TRUE);
		Assert::AreEqual(28, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)70007, WireDword(msg, 4));
		Assert::AreEqual((DWORD)70006, WireDword(msg, 8));
		Assert::AreEqual((DWORD)0, WireDword(msg, 0x0C));
		Assert::AreEqual((WORD)0, WireWord(msg, 0x10));
		Assert::AreEqual((DWORD)0, WireDword(msg, 0x14));
		Assert::AreEqual((WORD)(actionCallUpSpellOwner + 9527), WireWord(msg, 0x18));
		Assert::IsTrue(msg.CreateA(70006, 0, 123, actionTransSpell, 5) == TRUE);
		Assert::AreEqual((DWORD)0, WireDword(msg, 4));
		Assert::AreEqual((WORD)5, WireWord(msg, 0x10));
		Assert::AreEqual((DWORD)123, WireDword(msg, 0x14));
	}

	TEST_METHOD(CreateWithTargetPosStoresTwoWords)
	{
		CMsgAction msg;
		Assert::IsTrue(msg.Create(70008, 11, 12, 2, actionJump, (USHORT)513, (USHORT)514) == TRUE);
		Assert::AreEqual((DWORD)70008, WireDword(msg, 8));
		Assert::AreEqual((WORD)11, WireWord(msg, 0x0C));
		Assert::AreEqual((WORD)12, WireWord(msg, 0x0E));
		Assert::AreEqual((WORD)2, WireWord(msg, 0x10));
		Assert::AreEqual((WORD)513, WireWord(msg, 0x14));
		Assert::AreEqual((WORD)514, WireWord(msg, 0x16));
		Assert::AreEqual((WORD)(actionJump + 9527), WireWord(msg, 0x18));
	}

	TEST_METHOD(ParseChecksTheType)
	{
		CMsgAction src;
		Assert::IsTrue(src.Create(70001, 1, 2, 3, actionEmotion, 4) == TRUE);
		CMsgAction dst;
		Assert::IsTrue(dst.Create(src.GetBuf(), src.GetSize()) == FALSE);
		Assert::IsTrue(dst.Create((char*)NULL, (DWORD)0) == FALSE);
	}
};
