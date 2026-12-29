#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgSynWar.h"
#include "MsgPos.h"
#include "MsgDataInfo.h"
#include "MsgQuiz.h"
#include "MsgPKGame.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgSynWarLayout : CMsgSynWar { typedef CMsgSynWar::MSG_Info INFO; using CMsgSynWar::m_pInfo; };
struct CMsgPosLayout : CMsgPos { typedef CMsgPos::MSG_Info INFO; using CMsgPos::m_pInfo; };
struct CMsgDataInfoLayout : CMsgDataInfo { typedef CMsgDataInfo::MSG_Info INFO; using CMsgDataInfo::m_pInfo; };
struct CMsgQuizLayout : CMsgQuiz { typedef CMsgQuiz::MSG_Info INFO; using CMsgQuiz::m_pInfo; using CMsgQuiz::m_StrPacker; };
struct CMsgPKGameLayout : CMsgPKGame { typedef CMsgPKGame::MSG_Info INFO; typedef CMsgPKGame::PKGAME_RECORD RECORD; using CMsgPKGame::m_pInfo; };

typedef CMsgSynWarLayout::INFO	S1;
static_assert(offsetof(S1, usType) == 0x00 && offsetof(S1, usAmount) == 0x02 && offsetof(S1, setInfo) == 0x04, "");
static_assert(offsetof(SYN_WAR_SCORE_INFO, dwData) == 0 && offsetof(SYN_WAR_SCORE_INFO, szName) == 4 && sizeof(SYN_WAR_SCORE_INFO) == 0x14, "");
static_assert(sizeof(CMsgSynWar) == 0x420 && offsetof(CMsgSynWarLayout, m_pInfo) == 0x41C, "");
static_assert(MSGSYNWAR_START == 1 && MSGSYNWAR_ENTER == 2 && MSGSYNWAR_SCORE_LIST == 5 && MSGSYNWAR_REVIVE_OTHER == 6 && MSGSYNWAR_REVIVE_SELF == 7
		&& MSGSYNWAR_REVIVE_OTHER2 == 8 && MSGSYNWAR_REVIVE_SELF2 == 9 && MSGSYNWAR_LEAVE == 10 && MSGSYNWAR_MAPANDFLAGMASTER == 11
		&& MSGSYNWAR_KILL_SORT == 12 && MSGSYNWAR_QUERY_AMOUNT == 13 && MSGSYNWAR_QUERY_MONEY == 14 && MSGSYNWAR_QUERY_SYNWAR_SCORE == 15
		&& MSGSYNWAR_END == 16, "");
typedef CMsgPosLayout::INFO	S2;
static_assert(offsetof(S2, usType) == 0x00 && offsetof(S2, usAmount) == 0x02 && offsetof(S2, setInfo) == 0x04, "");
static_assert(offsetof(ROLE_POS_INFO, idRole) == 0 && offsetof(ROLE_POS_INFO, usPosX) == 4 && offsetof(ROLE_POS_INFO, usPosY) == 6 && sizeof(ROLE_POS_INFO) == 8, "");
static_assert(sizeof(CMsgPos) == 0x420 && offsetof(CMsgPosLayout, m_pInfo) == 0x41C, "");
typedef CMsgDataInfoLayout::INFO	S3;
static_assert(offsetof(S3, usType) == 0x00 && offsetof(S3, usAmount) == 0x02 && offsetof(S3, setInfo) == 0x04, "");
static_assert(offsetof(ROLE_DATA_INFO, idRole) == 0 && offsetof(ROLE_DATA_INFO, dwData1) == 4 && offsetof(ROLE_DATA_INFO, dwData2) == 8 && sizeof(ROLE_DATA_INFO) == 0x0C, "");
static_assert(sizeof(CMsgDataInfo) == 0x420 && offsetof(CMsgDataInfoLayout, m_pInfo) == 0x41C, "");
static_assert(MSGDATAINFO_SYNWAR_USER_BATTLEV == 1 && MSGDATAINFO_ADD20STAR_PROGRESS_GAMING_INQUIRE == 4 && MSGDATAINFO_GET25STAREUD == 8, "");
typedef CMsgQuizLayout::INFO	S4;
static_assert(offsetof(S4, dwData) == 0x00 && offsetof(S4, usData) == 0x04 && offsetof(S4, usBufLen) == 0x06 && offsetof(S4, usBufLen2) == 0x08
		&& offsetof(S4, ucType) == 0x0A && offsetof(S4, ucParam) == 0x0B && offsetof(S4, szBuf) == 0x0C && sizeof(S4) == 0x10, "");
static_assert(offsetof(CMsgQuizLayout, m_pInfo) == 0x41C && offsetof(CMsgQuizLayout, m_StrPacker) == 0x420, "");
static_assert(_MAX_MSGSIZE - sizeof(S4) + 1 == 0x3F1, "");
static_assert(MSGQUIZ_START == 1 && MSGQUIZ_QUESTION == 2 && MSGQUIZ_ANSWER == 3 && MSGQUIZ_QUIT == 10 && MSGQUIZ_AdvertStart == 11
		&& MSGQUIZ_SCORE == 12 && MSGQUIZ_EXPBALL_ANSWER == 16 && MSGQUIZ_EXPBALL_MK20 == 20 && MSGQUIZ_QUIZ_ANSWER_NUM == 21, "");
typedef CMsgPKGameLayout::INFO		S5;
typedef CMsgPKGameLayout::RECORD	S5R;
static_assert(offsetof(S5, usType) == 0x00 && offsetof(S5, usData0) == 0x02 && offsetof(S5, usData1) == 0x04 && offsetof(S5, usAmount) == 0x06
		&& offsetof(S5, setRecord) == 0x08, "");
static_assert(offsetof(S5R, dwData) == 0 && offsetof(S5R, szName) == 8 && offsetof(S5R, dwParam) == 8 && sizeof(S5R) == 0x18, "");
static_assert(offsetof(PKGAME_KILL_INFO, id) == 0 && offsetof(PKGAME_KILL_INFO, szName) == 8 && sizeof(PKGAME_KILL_INFO) == 0x18, "");
static_assert(offsetof(PKGAME_BALANCE_INFO, dwData0) == 0 && offsetof(PKGAME_BALANCE_INFO, dwData1) == 8 && offsetof(PKGAME_BALANCE_INFO, dwData2) == 0x0C
		&& sizeof(PKGAME_BALANCE_INFO) == 0x18, "");
static_assert(sizeof(CMsgPKGame) == 0x420 && offsetof(CMsgPKGameLayout, m_pInfo) == 0x41C, "");
static_assert(MSGPKGAME_START == 1 && MSGPKGAME_APPLY_ENTER == 2 && MSGPKGAME_ENTERMAP == 3 && MSGPKGAME_MAP_FLASH == 4 && MSGPKGAME_DEADANDLEAVE == 5
		&& MSGPKGAME_BALANCE == 6 && MSGPKGAME_END == 7, "");

static_assert(_MSG_SYNWAR == 1033 && _MSG_POS == 1034 && _MSG_DATAINFO == 1035 && _MSG_QUIZ == 1021 && _MSG_PKGAME == 1031, "");

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static WORD		WireWord(CNetMsg& msg, int nWire)	{ WORD w; memcpy(&w, msg.GetBuf() + nWire - 4, 2); return w; }

TEST_CLASS(MapGroupMsgEventTests)
{
public:
	TEST_METHOD(PosBuildsRecords)
	{
		CMsgPos msg;
		Assert::IsFalse(msg.Create(MSGPOS_NONE));
		Assert::IsTrue(msg.Create(MSGPOS_TUTOR_USER_POS));
		Assert::AreEqual((OBJID)1034, msg.GetType());
		Assert::AreEqual(8, msg.GetSize() + 4);
		Assert::IsTrue(msg.Append(0x11223344, 120, 340));
		Assert::IsTrue(msg.Append(0x55, 0xFFFF, 1));
		Assert::AreEqual(8 + 2 * 8, msg.GetSize() + 4);
		Assert::AreEqual((WORD)2, WireWord(msg, 0x04));
		Assert::AreEqual((WORD)2, WireWord(msg, 0x06));
		Assert::AreEqual((DWORD)0x11223344, WireDword(msg, 0x08));
		Assert::AreEqual((WORD)120, WireWord(msg, 0x0C));
		Assert::AreEqual((WORD)340, WireWord(msg, 0x0E));
		Assert::AreEqual((DWORD)0x55, WireDword(msg, 0x10));
		Assert::AreEqual((WORD)0xFFFF, WireWord(msg, 0x14));
		Assert::AreEqual((WORD)1, WireWord(msg, 0x16));
	}

	TEST_METHOD(PosStopsBelowThePacketSize)
	{
		CMsgPos msg;
		Assert::IsTrue(msg.Create(MSGPOS_SYNWAR_USER_POS));
		for(int i = 0; i < 0x7F; i++)
			Assert::IsTrue(msg.Append(i, 1, 2));
		Assert::IsFalse(msg.Append(0x7F, 1, 2));
		Assert::AreEqual((WORD)0x7F, WireWord(msg, 0x06));
		Assert::AreEqual(4 + 0x7F * 8, msg.GetSize());
	}
};
