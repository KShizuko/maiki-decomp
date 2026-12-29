#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgTrade.h"
#include "MsgTick.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct CMsgTradeTyped : CMsgTrade { void SetType(OBJID t) { m_unMsgType = t; } };
struct CMsgTickTyped : CMsgTick { void SetType(OBJID t) { m_unMsgType = t; } };

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static WORD		WireWord(CNetMsg& msg, int nWire)	{ WORD w; memcpy(&w, msg.GetBuf() + nWire - 4, 2); return w; }

TEST_CLASS(MapGroupMoreTests)
{
public:
	TEST_METHOD(TradeBuildsMoneyAll)
	{
		CMsgTrade msg;
		Assert::IsTrue(msg.Create(_TRADE_MONEYALL, 0x0001E240) != FALSE);
		Assert::AreEqual((OBJID)1056, msg.GetType());
		Assert::AreEqual(12, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)0x0001E240, WireDword(msg, 0x04));
		Assert::AreEqual((WORD)_TRADE_MONEYALL, WireWord(msg, 0x08));
		Assert::AreEqual((WORD)0, WireWord(msg, 0x0A));
	}

	TEST_METHOD(TradeParsesOnlyItsType)
	{
		unsigned char buf[8] = { 0x45, 0x23, 0x01, 0x00, 0x0A, 0x00, 0x00, 0x00 };
		CMsgTradeTyped msg;
		Assert::IsFalse(msg.Create((char*)buf, sizeof(buf)) != FALSE);
		msg.SetType(_MSG_TRADE);
		Assert::IsTrue(msg.Create((char*)buf, sizeof(buf)) != FALSE);
		Assert::AreEqual((DWORD)0x00012345, WireDword(msg, 0x04));
		Assert::AreEqual((WORD)_TRADE_OK, WireWord(msg, 0x08));
		msg.SetType(_MSG_TRADE + 1);
		Assert::IsFalse(msg.Create((char*)buf, sizeof(buf)) != FALSE);
	}

	TEST_METHOD(TickBuildsForThePlayer)
	{
		CMsgTick none;
		Assert::IsFalse(none.Create((OBJID)0) != FALSE);
		CMsgTick msg;
		Assert::IsTrue(msg.Create((OBJID)0x000F4241) != FALSE);
		Assert::AreEqual((OBJID)1012, msg.GetType());
		Assert::AreEqual(16, msg.GetSize() + 4);
		Assert::AreEqual((DWORD)0x000F4241, WireDword(msg, 0x04));
		Assert::AreEqual((DWORD)0, WireDword(msg, 0x08));
		Assert::AreEqual((DWORD)0, WireDword(msg, 0x0C));
	}

	TEST_METHOD(TickParsesOnlyItsType)
	{
		unsigned char buf[12] = { 0x41, 0x42, 0x0F, 0x00, 1, 2, 3, 4, 5, 6, 7, 8 };
		CMsgTickTyped msg;
		Assert::IsFalse(msg.Create((char*)buf, sizeof(buf)) != FALSE);
		msg.SetType(_MSG_TICK);
		Assert::IsTrue(msg.Create((char*)buf, sizeof(buf)) != FALSE);
		Assert::AreEqual((DWORD)0x000F4241, WireDword(msg, 0x04));
		msg.SetType(_MSG_TICK + 1);
		Assert::IsFalse(msg.Create((char*)buf, sizeof(buf)) != FALSE);
	}
};
