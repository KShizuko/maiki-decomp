#define	WORLD_KERNEL
#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <string.h>
#include <time.h>
#include "CppUnitTest.h"
#include "AllMsg.h"
#include "WorldKernel.h"
#include "SynWorldShell.h"
#include "SynWorldManager.h"
#include "UserInfoTrace.h"
#include "MsgAccount_A.h"
#include "MsgLogin_A.h"
#include "MsgFee_A.h"
#include "MsgQueryFee_A.h"
#include "I_Shell.h"
#include "..\shared\talk_answer_ok.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

long				g_nRestart		= false;
long				g_nServerClosed	= false;
STAT_STRUCT			g_stat;
int					GetServerVersion()		{ return 129; }
int		RankOfIndex(int nPos);

namespace
{
void AssertBody(CNetMsg& msg, const unsigned char* pExpect, int nLen, int nSkipFrom = -1, int nSkipTo = -1)
{
	const unsigned char* pBody = (const unsigned char*)msg.GetBuf();
	for(int i = 0; i < nLen; i++)
	{
		if(i >= nSkipFrom && i < nSkipTo)
			continue;
		if(pBody[i] != pExpect[i])
		{
			wchar_t szWhy[96];
			swprintf(szWhy, 96, L"body +%02Xh: %02X, expected %02X", i, pBody[i], pExpect[i]);
			Assert::Fail(szWhy);
		}
	}
}

struct CCountingDb : public IDatabase
{
	CCountingDb() : m_nQueries(0), m_nExecutes(0)	{}
	virtual IRecordset*	CreateNewRecordset(LPCTSTR szSQL, bool bNoEmpty)	{ m_nQueries++; return NULL; }
	virtual bool		ExecuteSQL(char* szSQL, bool bFlag)				{ m_nExecutes++; return false; }
	int		m_nQueries;
	int		m_nExecutes;
};

struct CTraceProbe : public CUserInfoTrace
{
	int		Count()								{ return (int)m_setTrace.size(); }
	bool	Get(OBJID id, USHORT* pTimes, USHORT* pState)
	{
		TRACE_SET::iterator it = m_setTrace.find(id);
		if(it == m_setTrace.end())
			return false;
		*pTimes	= it->second.usTimes;
		*pState	= it->second.usState;
		return it->second.idAccount == id;
	}
};
}

TEST_CLASS(WorldMessageTests)
{
public:
	TEST_METHOD(TalkNewRoleOn2101)
	{
		CMsgTalk msg;
		Assert::IsTrue(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, NEW_ROLE_STR, NULL, _COLOR_WHITE, _TXTATR_ENTRANCE) != FALSE);
		static const unsigned char setExpect[] = {
			0xFF, 0xFF, 0xFF, 0x00,
			0x35, 0x08, 0x00, 0x00,
			0x00, 0x00, 0x00, 0x00,
			0xFF, 0xFF, 0xFF, 0xFF,
			0x00, 0x00, 0x00, 0x00,
			0x04,
			0x06, 'S', 'Y', 'S', 'T', 'E', 'M',
			0x08, 'A', 'L', 'L', 'U', 'S', 'E', 'R', 'S',
			0x00,
			0x08, 'N', 'E', 'W', '_', 'R', 'O', 'L', 'E' };
		Assert::AreEqual((OBJID)_MSG_TALK, msg.GetType());
		Assert::AreEqual(0x17 + 27, msg.GetSize());
		AssertBody(msg, setExpect, sizeof(setExpect), 8, 12);
	}
	TEST_METHOD(TalkAnswerOkAsTheNpcLinkHasIt)
	{
		CMsgTalk msg;
		Assert::IsTrue(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, REPLAY_OK_STR, NULL, _COLOR_WHITE, _TXTATR_ENTRANCE) != FALSE);
		Assert::AreEqual((OBJID)_MSG_TALK, msg.GetType());
		Assert::AreEqual(TALK_ANSWER_OK_SIZE, msg.GetSize());
		AssertBody(msg, TALK_ANSWER_OK_BODY, TALK_ANSWER_OK_SIZE, TALK_ANSWER_OK_TIME_AT, TALK_ANSWER_OK_TIME_AT + 4);
	}
	TEST_METHOD(TalkDuplicateNameGbk)
	{
		CMsgTalk msg;
		Assert::IsTrue(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, STR_ERROR_DUPLICATE_NAME, NULL, _COLOR_WHITE, _TXTATR_REGISTER) != FALSE);
		const unsigned char* pBody = (const unsigned char*)msg.GetBuf();
		Assert::AreEqual((int)0x34, (int)pBody[4]);
		Assert::AreEqual((int)0x08, (int)pBody[5]);
		static const char setWords[] = "Error: the character has been existed!";
		const int nWords = (int)sizeof(setWords) - 1;
		int nAt = 0x14 + 1 + 7 + 9 + 1;
		Assert::AreEqual(nWords, (int)pBody[nAt]);
		Assert::AreEqual(0, memcmp(pBody + nAt + 1, setWords, nWords));
	}
	TEST_METHOD(NameMemberList)
	{
		CMsgName msg;
		Assert::IsTrue(msg.CreateHead(NAMEACT_MEMBERLIST, 3) != FALSE);
		Assert::IsTrue(msg.AppendString("abc 20 1", 5) != FALSE);
		static const unsigned char setExpect[] = {
			0x05, 0x00, 0x00, 0x00,
			0x0B, 0x00,
			0x01, 0x08, 'a', 'b', 'c', ' ', '2', '0', ' ', '1' };
		Assert::AreEqual((OBJID)_MSG_NAME, msg.GetType());
		Assert::AreEqual(7 + 10, msg.GetSize());
		AssertBody(msg, setExpect, sizeof(setExpect));
	}
	TEST_METHOD(ResumePlayerOffer)
	{
		CMsgResumePlayer msg;
		Assert::IsTrue(msg.Create(1001234, 42, 10, "BackOne"));
		static const unsigned char setExpect[0x18] = { 0x12, 0x47, 0x0F, 0x00, 0x2A, 0x00, 0x0A, 0x00, 'B', 'a', 'c', 'k', 'O', 'n', 'e' };
		Assert::AreEqual((OBJID)_MSG_RESUMEPLAYER, msg.GetType());
		Assert::AreEqual(0x18, msg.GetSize());
		AssertBody(msg, setExpect, sizeof(setExpect));
	}
	TEST_METHOD(NameDisableLoginHead)
	{
		CMsgName msg;
		Assert::IsTrue(msg.CreateHead(NAMEACT_DISABLE_LOGIN_BY_GIVEBACK_PROC,0) != FALSE);
		static const unsigned char setExpect[] = { 0x00, 0x00, 0x00, 0x00, 0x36, 0x00 };
		AssertBody(msg, setExpect, sizeof(setExpect));
		Assert::AreEqual(54, (int)NAMEACT_DISABLE_LOGIN_BY_GIVEBACK_PROC);
		Assert::AreEqual(57, (int)NAMEACT_SUBUSER_READYTOREGISTER);
	}
	TEST_METHOD(DialogTextLine)
	{
		CMsgDialog msg;
		Assert::IsTrue(msg.Create(MSGDIALOG_TEXT, "  1 abc              9", INDEX_NONE, 0) != FALSE);
		const unsigned char* pBody = (const unsigned char*)msg.GetBuf();
		Assert::AreEqual((OBJID)_MSG_DIALOG, msg.GetType());
		Assert::AreEqual(0, (int)*(USHORT*)(pBody + 0));
		Assert::AreEqual(0, (int)*(USHORT*)(pBody + 2));
		Assert::AreEqual(0, (int)*(USHORT*)(pBody + 4));
		Assert::AreEqual(0xFF, (int)pBody[6]);
		Assert::AreEqual((int)MSGDIALOG_TEXT, (int)pBody[7]);
		Assert::AreEqual(1, (int)pBody[8]);
		Assert::AreEqual(22, (int)pBody[9]);
		Assert::AreEqual(0, memcmp(pBody + 10, "  1 abc              9", 22));
	}
	TEST_METHOD(AccountLinkMessages)
	{
		CMsgAccount_A msgAccount;
		Assert::IsTrue(msgAccount.Create("server1", "pw", "name", 5816) != FALSE);
		Assert::AreEqual(56 - 4, msgAccount.GetSize());
		Assert::AreEqual((OBJID)_MSG_GAMESERVER_A, msgAccount.GetType());
		Assert::AreEqual((DWORD)5816, *(DWORD*)(msgAccount.GetBuf() + 0x30));
		CMsgLogin_A msgLogin;
		Assert::IsTrue(msgLogin.Create(7, 0x11223344, 129, "user") != FALSE);
		Assert::AreEqual(32 - 4, msgLogin.GetSize());
		Assert::AreEqual((DWORD)7, *(DWORD*)(msgLogin.GetBuf() + 0));
		Assert::AreEqual((DWORD)0x11223344, *(DWORD*)(msgLogin.GetBuf() + 4));
		Assert::AreEqual(129, (int)*(USHORT*)(msgLogin.GetBuf() + 8));
		CMsgFee_A msgFee;
		Assert::IsTrue(msgFee.Create(9, CMsgFee_A::SERVER_CLOSE) != FALSE);
		Assert::AreEqual(12 - 4, msgFee.GetSize());
		Assert::AreEqual(8, (int)(unsigned char)msgFee.GetBuf()[4]);
		CMsgQueryFee_A msgQuery;
		Assert::IsTrue(msgQuery.Create(ID_NONE, 103, 42, 0) != FALSE);
		Assert::AreEqual(20 - 4, msgQuery.GetSize());
		Assert::AreEqual((DWORD)42, *(DWORD*)(msgQuery.GetBuf() + 4));
		Assert::AreEqual(103, (int)(unsigned char)msgQuery.GetBuf()[0x0C]);
	}
};

TEST_CLASS(WorldTests)
{
public:
	TEST_METHOD(LoginInfoDefaults)
	{
		LOGIN_INFO info;
		Assert::AreEqual(0, info.nVipLevel);
		Assert::AreEqual((DWORD)0, info.dwIP);
		Assert::AreEqual(3, info.nData24);
		Assert::AreEqual(0, info.nData28 + info.nData2C);
		Assert::AreEqual((OBJID)ID_NONE, info.idPlayer);
		Assert::AreEqual(0, (int)info.ucType);
		Assert::AreEqual((DWORD)0, info.dwData);
	}
	TEST_METHOD(SupermanRanks)
	{
		Assert::AreEqual(0, RankOfIndex(-1));
		Assert::AreEqual(3, RankOfIndex(0));
		Assert::AreEqual(3, RankOfIndex(2));
		Assert::AreEqual(2, RankOfIndex(3));
		Assert::AreEqual(2, RankOfIndex(49));
		Assert::AreEqual(1, RankOfIndex(50));
		Assert::AreEqual(1, RankOfIndex(99));
		Assert::AreEqual(0, RankOfIndex(100));
	}
	TEST_METHOD(SynWorldManagerCreateIsEmpty)
	{
		CCountingDb db;
		CSynWorldManager* pManager = new CSynWorldManager;
		Assert::IsTrue(pManager->Create(&db));
		Assert::AreEqual(0, db.m_nQueries + db.m_nExecutes);
		Assert::AreEqual(0, pManager->GetSynAmount());
		Assert::IsNull(pManager->QuerySyndicate(1));
		pManager->Release();
	}
	TEST_METHOD(SyndicateMemberList)
	{
		CSyndicateWorld* pSyn = CSyndicateWorld::CreateNew();
		Assert::IsTrue(pSyn->AddMember("a", 20));
		Assert::IsTrue(pSyn->AddMember("b", 100));
		Assert::AreEqual(2, pSyn->GetMemberAmount());
		Assert::IsTrue(pSyn->SetMemberRank("b", 60));
		Assert::IsFalse(pSyn->SetMemberRank("c", 60));
		Assert::AreEqual(60, pSyn->QueryMemberList()[1].nRank);
		Assert::AreEqual(20, pSyn->QueryMemberList()[0].nRank);
		Assert::IsTrue(pSyn->DelMember("a"));
		Assert::IsFalse(pSyn->DelMember("a"));
		Assert::AreEqual(1, pSyn->GetMemberAmount());
		CSyndicateWorld* pOther = CSyndicateWorld::CreateNew();
		Assert::IsTrue(pOther->AddMember("x", 20));
		pSyn->CombineMemberList(pOther->QueryMemberList());
		Assert::AreEqual(2, pSyn->GetMemberAmount());
		Assert::AreEqual("x", pSyn->QueryMemberList()[1].szName.c_str());
		Assert::IsNotNull(pSyn->QueryMessageBoard());
		pOther->ReleaseByOwner();
		pSyn->ReleaseByOwner();
	}
	TEST_METHOD(UserTraceStates)
	{
		CTraceProbe* pTrace = new CTraceProbe;
		USHORT usTimes = 0, usState = 9;
		pTrace->FeeBegin(11);
		Assert::IsTrue(pTrace->Get(11, &usTimes, &usState));
		Assert::AreEqual(1, (int)usTimes);
		Assert::AreEqual(0, (int)usState);
		pTrace->FeeEnd(11);
		Assert::IsTrue(pTrace->Get(11, &usTimes, &usState));
		Assert::AreEqual(1, (int)usTimes);
		Assert::AreEqual(1, (int)usState);
		pTrace->FeeBegin(11);
		Assert::IsTrue(pTrace->Get(11, &usTimes, &usState));
		Assert::AreEqual(0, (int)usState);
		pTrace->FeeOffline(11);
		Assert::IsTrue(pTrace->Get(11, &usTimes, &usState));
		Assert::AreEqual(1, (int)usTimes);
		Assert::AreEqual(2, (int)usState);
		pTrace->FeeOffline(12);
		Assert::IsTrue(pTrace->Get(12, &usTimes, &usState));
		Assert::AreEqual(2, (int)usState);
		Assert::AreEqual(2, pTrace->Count());
		Assert::IsFalse(pTrace->Get(13, &usTimes, &usState));
	}
};
