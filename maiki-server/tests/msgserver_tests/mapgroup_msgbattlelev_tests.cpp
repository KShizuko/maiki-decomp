#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgBattleLevAttrib.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgBattleLevAttribLayout : CMsgBattleLevAttrib { typedef CMsgBattleLevAttrib::MSG_Info INFO; using CMsgBattleLevAttrib::m_pInfo; using CMsgBattleLevAttrib::m_StrPacker; };

typedef CMsgBattleLevAttribLayout::INFO	T1;
static_assert(offsetof(T1, btAction) == 0 && offsetof(T1, idUser) == 4 && offsetof(T1, infoList.setData) == 8
		&& offsetof(T1, infoList.usTotal) == 0x16 && offsetof(T1, szBuf) == 0x18 && sizeof(T1) == 0x1C, "");
static_assert(offsetof(T1, infoExtra.usSynRank) == 8 && offsetof(T1, infoExtra.ucTotemShare) == 0x0A
		&& offsetof(T1, infoExtra.ucNobilityRank) == 0x0B && offsetof(T1, infoExtra.ucNobilityValue) == 0x0C
		&& offsetof(T1, infoExtra.ucXpAdd) == 0x0D && offsetof(T1, infoExtra.usBitten) == 0x0E
		&& offsetof(T1, infoExtra.usMagicField) == 0x10 && offsetof(T1, infoExtra.ucCastleLev) == 0x12, "");
static_assert(offsetof(CMsgBattleLevAttribLayout, m_pInfo) == 0x41C && offsetof(CMsgBattleLevAttribLayout, m_StrPacker) == 0x420, "");
static_assert(_MAX_MSGSIZE - sizeof(T1) + 1 == 0x3E5, "");
static_assert(_MSG_BATTLELEVATTRIB == 2061 && actionBattleLevNone == 0 && actionBattleLevList == 1 && actionBattleLevExtraList == 2, "");

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static WORD		WireWord(CNetMsg& msg, int nWire)	{ WORD w; memcpy(&w, msg.GetBuf() + nWire - 4, 2); return w; }
static BYTE		WireByte(CNetMsg& msg, int nWire)	{ return (BYTE)msg.GetBuf()[nWire - 4]; }

TEST_CLASS(MapGroupMsgBattleLevTests)
{
public:
	TEST_METHOD(BattleLevCreateBuildsTheHead)
	{
		CMsgBattleLevAttrib msg0;
		Assert::IsFalse(msg0.Create(actionBattleLevNone, 1));

		CMsgBattleLevAttrib msg;
		Assert::IsTrue(msg.Create(actionBattleLevList, 0x11223344));
		Assert::AreEqual((OBJID)2061, msg.GetType());
		Assert::AreEqual(32, msg.GetSize() + 4);
		Assert::AreEqual((BYTE)1, WireByte(msg, 0x04));
		Assert::AreEqual((DWORD)0x11223344, WireDword(msg, 0x08));
		for(int i = 0x0C; i < 0x20; i++)
			Assert::AreEqual((BYTE)0, WireByte(msg, i));
	}

	TEST_METHOD(BattleLevSetAttribList)
	{
		CMsgBattleLevAttrib msg;
		Assert::IsTrue(msg.Create(actionBattleLevList, 7));
		Assert::IsTrue(msg.SetAttrib(0, 0x101, 0x102));
		Assert::IsTrue(msg.SetAttrib(1, 0x55, 0x03));
		for(int i = 2; i <= 6; i++)
			Assert::IsTrue(msg.SetAttrib(i, 2*i, 2*i+1));
		Assert::IsTrue(msg.SetAttrib(7, 0x77, 0x12345));
		Assert::IsFalse(msg.SetAttrib(8, 1, 1));
		Assert::IsFalse(msg.SetAttrib(11, 1, 1));
		Assert::IsFalse(msg.SetAttrib(-1, 1, 1));
		Assert::AreEqual((BYTE)0x01, WireByte(msg, 0x0C));
		Assert::AreEqual((BYTE)0x02, WireByte(msg, 0x0D));
		Assert::AreEqual((BYTE)0x03, WireByte(msg, 0x0E));
		for(int i = 2; i <= 6; i++)
		{
			Assert::AreEqual((BYTE)(2*i), WireByte(msg, 0x0F + 2*(i-2)));
			Assert::AreEqual((BYTE)(2*i+1), WireByte(msg, 0x10 + 2*(i-2)));
		}
		Assert::AreEqual((BYTE)0, WireByte(msg, 0x19));
		Assert::AreEqual((WORD)0x2345, WireWord(msg, 0x1A));
		Assert::AreEqual(32, msg.GetSize() + 4);
	}

	TEST_METHOD(BattleLevSetAttribExtra)
	{
		CMsgBattleLevAttrib msg;
		Assert::IsTrue(msg.Create(actionBattleLevExtraList, 7));
		Assert::IsTrue(msg.SetAttrib(11, 0x1234, 0x56));
		Assert::IsTrue(msg.SetAttrib(12, 0x07, 0x08));
		Assert::IsTrue(msg.SetAttrib(13, 0x99, 0x09));
		Assert::IsTrue(msg.SetAttrib(20, 0x99, 0xABCD));
		Assert::IsTrue(msg.SetAttrib(14, 0x99, 0x4321));
		Assert::IsTrue(msg.SetAttrib(19, 0x99, 0x0A));
		for(int i = 15; i <= 18; i++)
			Assert::IsFalse(msg.SetAttrib(i, 1, 1));
		Assert::IsFalse(msg.SetAttrib(0, 1, 1));
		Assert::IsFalse(msg.SetAttrib(21, 1, 1));
		Assert::AreEqual((WORD)0x1234, WireWord(msg, 0x0C));
		Assert::AreEqual((BYTE)0x56, WireByte(msg, 0x0E));
		Assert::AreEqual((BYTE)0x07, WireByte(msg, 0x0F));
		Assert::AreEqual((BYTE)0x08, WireByte(msg, 0x10));
		Assert::AreEqual((BYTE)0x09, WireByte(msg, 0x11));
		Assert::AreEqual((WORD)0xABCD, WireWord(msg, 0x12));
		Assert::AreEqual((WORD)0x4321, WireWord(msg, 0x14));
		Assert::AreEqual((BYTE)0x0A, WireByte(msg, 0x16));
		Assert::AreEqual((BYTE)0, WireByte(msg, 0x17));
	}

	TEST_METHOD(BattleLevAppendStrings)
	{
		CMsgBattleLevAttrib msg;
		Assert::IsTrue(msg.Create(actionBattleLevList, 7));
		Assert::IsFalse(msg.AppendEudemonEx("e", 1, 2, 3, 4));
		Assert::IsFalse(msg.AppendUser("u", 1));
		Assert::IsFalse(msg.AppendEudemon(NULL, 1, true, false, 2));
		Assert::IsTrue(msg.AppendEudemon("ab", 30, true, false, 28));
		Assert::AreEqual((BYTE)1, WireByte(msg, 0x1C));
		Assert::AreEqual((BYTE)12, WireByte(msg, 0x1D));
		Assert::AreEqual(0, memcmp(msg.GetBuf() + 0x1E - 4, "ab 30 1 0 28", 12));
		Assert::AreEqual(32 + 13, msg.GetSize() + 4);

		CMsgBattleLevAttrib msg2;
		Assert::IsTrue(msg2.Create(actionBattleLevExtraList, 7));
		Assert::IsFalse(msg2.AppendEudemon("e", 1, true, true, 2));
		Assert::IsTrue(msg2.AppendEudemonEx("x", 9, 2, 3, 4));
		Assert::IsTrue(msg2.AppendUser("y", 5));
		Assert::IsTrue(msg2.AppendName(10, "z", 6));
		Assert::IsFalse(msg2.AppendName(10, NULL, 6));
		Assert::IsTrue(msg2.AppendValue(15, 1, 2));
		Assert::IsTrue(msg2.AppendValue3(18, 1, 2, 3));
		Assert::AreEqual((BYTE)5, WireByte(msg2, 0x1C));
		const char* setText[] = { "8 x 9 2 3 4", "9 y 5", "10 z 6", "15 1 2", "18 1 2 3" };
		int nPos = 0x1D;
		for(int i = 0; i < 5; i++)
		{
			int nLen = (int)strlen(setText[i]);
			Assert::AreEqual((BYTE)nLen, WireByte(msg2, nPos));
			Assert::AreEqual(0, memcmp(msg2.GetBuf() + nPos + 1 - 4, setText[i], nLen));
			nPos += 1 + nLen;
		}
		Assert::AreEqual(nPos + 3, msg2.GetSize() + 4);
		Assert::IsFalse(msg2.AppendString(NULL));
	}
};
