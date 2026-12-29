#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgTeamXP.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct CMsgTeamXPHeldLayout : CMsgTeamXP { void SetType(OBJID t) { m_unMsgType = t; } };

static DWORD	TxWireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static WORD		TxWireWord(CNetMsg& msg, int nWire)		{ WORD w; memcpy(&w, msg.GetBuf() + nWire - 4, 2); return w; }

TEST_CLASS(MapGroupMsgEudMoreTests)
{
public:
	TEST_METHOD(TeamXPBuildsClientBytes)
	{
		CMsgTeamXP msg;
		Assert::IsTrue(msg.Create(1000301, TEAMXP_ASK_JOIN_TEAMXP, 2, 0x12345678) == TRUE);
		Assert::AreEqual((OBJID)1119, msg.GetType());
		Assert::AreEqual(0x20, msg.GetSize() + 4);
		Assert::AreEqual((WORD)TEAMXP_ASK_JOIN_TEAMXP, TxWireWord(msg, 4));
		Assert::AreEqual((WORD)0, TxWireWord(msg, 6));
		Assert::AreEqual((DWORD)1000301, TxWireDword(msg, 8));
		Assert::AreEqual((DWORD)2, TxWireDword(msg, 0x0C));
		Assert::AreEqual((DWORD)0, TxWireDword(msg, 0x10));
		Assert::AreEqual((DWORD)0, TxWireDword(msg, 0x14));
		Assert::AreEqual((DWORD)0, TxWireDword(msg, 0x18));
		Assert::AreEqual((DWORD)0x12345678, TxWireDword(msg, 0x1C));
		Assert::IsTrue(msg.Create(1000302, TEAMXP_KILL_MOMSTER_AMOUNT, 7) == TRUE);
		Assert::AreEqual((WORD)TEAMXP_KILL_MOMSTER_AMOUNT, TxWireWord(msg, 4));
		Assert::AreEqual((DWORD)7, TxWireDword(msg, 0x0C));
		Assert::AreEqual((DWORD)0, TxWireDword(msg, 0x1C));
	}

	TEST_METHOD(TeamXPParsesTheClientBody)
	{
		char buf[0x1C];
		memset(buf, 0, sizeof(buf));
		WORD usAction = TEAMXP_ANSWER_JOIN_TEAMXP;	memcpy(buf + 0, &usAction, 2);
		DWORD idUser = 1000303;						memcpy(buf + 4, &idUser, 4);
		DWORD dwStamp = 0;							memcpy(buf + 0x18, &dwStamp, 4);
		CMsgTeamXPHeldLayout msg;
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == FALSE);
		msg.SetType(_MSG_TEAMXP);
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == TRUE);
		Assert::AreEqual((WORD)TEAMXP_ANSWER_JOIN_TEAMXP, TxWireWord(msg, 4));
		Assert::AreEqual((DWORD)1000303, TxWireDword(msg, 8));
		msg.SetType(_MSG_TEAMXP + 1);
		Assert::IsTrue(msg.Create(buf, sizeof(buf)) == FALSE);
	}
};
