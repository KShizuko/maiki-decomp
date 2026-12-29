#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <string.h>
#include <time.h>
#include "CppUnitTest.h"
#include "define.h"
#include "I_mydb.h"
#include "StrChecker.h"
#include "WorldConfig.h"
#include "MessageBoard.h"
#include "ConnectUser.h"
#pragma comment(lib, "ws2_32.lib")

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
struct FAKE_ROW { int setInt[8]; const char* pszStr; };
struct CFakeRecordset : public IRecordset
{
	CFakeRecordset(const FAKE_ROW* pRows, int nRows) : m_pRows(pRows), m_nRows(nRows), m_nRow(0), m_nReleased(0) {}
	virtual UINT		RecordCount()							{ return m_nRows; }
	virtual bool		MoveNext()								{ m_nRow++; return m_nRow < m_nRows; }
	virtual void		Release()								{ m_nReleased++; }
	virtual int			GetInt(int nIdx)						{ return m_pRows[m_nRow].setInt[nIdx]; }
	virtual LPCTSTR		GetStr(int nIdx)						{ return m_pRows[m_nRow].pszStr; }
	virtual void		LoadString(char* szData, LPCTSTR szField, int nSize)	{ strncpy(szData, m_pRows[m_nRow].pszStr, nSize-1); szData[nSize-1] = 0; }
	const FAKE_ROW*	m_pRows;
	int		m_nRows;
	int		m_nRow;
	int		m_nReleased;
};
struct CFakeDb : public IDatabase
{
	CFakeDb(CFakeRecordset* pSet) : m_pSet(pSet), m_bNoEmpty(false), m_nQueries(0)	{ m_szSQL[0] = 0; }
	virtual IRecordset*	CreateNewRecordset(LPCTSTR szSQL, bool bNoEmpty)	{ strcpy(m_szSQL, szSQL); m_bNoEmpty = bNoEmpty; m_nQueries++; return m_pSet; }
	CFakeRecordset*	m_pSet;
	char	m_szSQL[1024];
	bool	m_bNoEmpty;
	int		m_nQueries;
};
}

TEST_CLASS(StrCheckerTests)
{
public:
	TEST_METHOD(ASetRefusesOnlyWhenEveryWordIsIn)
	{
		FAKE_ROW rows[] = { { {0}, "G_M" }, { {0}, "abc" }, { {0}, "x__y_" } };
		CFakeRecordset set(rows, 3);
		CFakeDb db(&set);
		CStrChecker* pChecker = new CStrChecker;
		Assert::IsTrue(pChecker->Create(&db));
		Assert::AreEqual("SELECT word FROM cq_unlawful_name LIMIT 1000", db.m_szSQL);
		Assert::IsTrue(db.m_bNoEmpty);
		Assert::AreEqual(1, set.m_nReleased);
		Assert::IsTrue(pChecker->IsLegal("hello"));
		Assert::IsFalse(pChecker->IsLegal("aGbMc"));
		Assert::IsTrue(pChecker->IsLegal("only G"));
		Assert::IsFalse(pChecker->IsLegal("zzabczz"));
		Assert::IsFalse(pChecker->IsLegal("y and x"));
		Assert::IsTrue(pChecker->IsLegal("x alone"));
		Assert::IsTrue(pChecker->IsLegal("g m ABC"));
		pChecker->Release();
	}
	TEST_METHOD(NoRowsRefusesNothing)
	{
		CFakeRecordset set(NULL, 0);
		CFakeDb db(&set);
		CStrChecker* pChecker = new CStrChecker;
		Assert::IsTrue(pChecker->Create(&db));
		Assert::AreEqual(1, set.m_nReleased);
		Assert::IsTrue(pChecker->IsLegal("G M abc"));
		pChecker->Release();
	}
};

TEST_CLASS(WorldConfigTests)
{
public:
	TEST_METHOD(TheThreeSettings)
	{
		FAKE_ROW rows[] = {
			{ { 1, 1031, 0, 0, 0 }, "127.0.0.1" },
			{ { 2, 4010, 1000, 50, 60 }, "" },
			{ { 3, 4011, 0, 70, 80 }, "" },
			{ { 4, 9999, 7, 7, 7 }, "" },
			{ { 5, 8000, 1, 0, 0 }, "" },
		};
		CFakeRecordset set(rows, 5);
		CFakeDb db(&set);
		CWorldConfig* pConfig = new CWorldConfig;
		Assert::IsTrue(pConfig->Create(&db));
		Assert::AreEqual("SELECT * FROM cq_config LIMIT 1000", db.m_szSQL);
		Assert::IsTrue(db.m_bNoEmpty);
		Assert::AreEqual(1, set.m_nReleased);
		Assert::IsTrue(pConfig->IsAllowedIP(inet_addr("127.0.0.1")));
		Assert::IsFalse(pConfig->IsAllowedIP(inet_addr("127.0.0.2")));
		BORNPOINT* pPoint = pConfig->GetBornPoint();
		Assert::IsNotNull(pPoint);
		Assert::AreEqual((OBJID)1000, pPoint->idMap);
		Assert::AreEqual(50, pPoint->nPosX);
		Assert::AreEqual(60, pPoint->nPosY);
		Assert::IsTrue(pConfig->IsOpen());
		pConfig->Release();
	}
	TEST_METHOD(NoRows)
	{
		CFakeRecordset set(NULL, 0);
		CFakeDb db(&set);
		CWorldConfig* pConfig = new CWorldConfig;
		Assert::IsTrue(pConfig->Create(&db));
		Assert::IsTrue(pConfig->IsOpen());
		Assert::IsNull(pConfig->GetBornPoint());
		Assert::IsFalse(pConfig->IsAllowedIP(inet_addr("127.0.0.1")));
		pConfig->Release();
	}
	TEST_METHOD(NotYetOpen)
	{
		FAKE_ROW rows[] = { { { 1, 8000, (int)0xFFFFFFFF, 0, 0 }, "" } };
		CFakeRecordset set(rows, 1);
		CFakeDb db(&set);
		CWorldConfig* pConfig = new CWorldConfig;
		Assert::IsTrue(pConfig->Create(&db));
		Assert::IsFalse(pConfig->IsOpen());
		pConfig->Release();
	}
};

TEST_CLASS(MessageBoardTests)
{
public:
	TEST_METHOD(NewestFirstBoundedOnePerSender)
	{
		CMessageBoard* pBoard = CMessageBoard::CreateNew(2201, 2);
		Assert::IsTrue(pBoard->AddMsg(1, "a", "w1"));
		Assert::IsTrue(pBoard->AddMsg(2, "b", "w2"));
		Assert::IsTrue(pBoard->AddMsg(3, "c", "w3"));
		Assert::IsTrue(pBoard->IsValid(1));
		Assert::IsFalse(pBoard->IsValid(2));
		Assert::IsFalse(pBoard->IsValid(-1));
		Assert::AreEqual("c", pBoard->GetMsgName(0));
		Assert::AreEqual("b", pBoard->GetMsgName(1));
		Assert::AreEqual("w2", pBoard->GetMsgWords(1));
		Assert::IsNull(pBoard->GetMsgName(2));
		Assert::AreEqual((OBJID)ID_NONE, pBoard->GetMsgID(5));
		Assert::IsNull(pBoard->GetMsgInfo("a"));
		CMessageBoard::MessageInfo* pInfo = pBoard->GetMsgInfo("b");
		Assert::IsNotNull(pInfo);
		Assert::AreEqual((OBJID)2, pInfo->id);
		Assert::IsTrue(pBoard->AddMsg(2, "b", "w4"));
		Assert::AreEqual("w4", pBoard->GetMsgWords(0));
		Assert::AreEqual("c", pBoard->GetMsgName(1));
		Assert::IsTrue(pBoard->DelMsg(3));
		Assert::IsFalse(pBoard->DelMsg(3));
		char szTime[16];
		Assert::IsFalse(pBoard->GetMsgTime(1, szTime));
		Assert::AreEqual('\0', szTime[0]);
		Assert::IsTrue(pBoard->GetMsgTime(0, szTime));
		pBoard->Release();
	}
};

TEST_CLASS(ConnectUserTests)
{
public:
	TEST_METHOD(SevenArguments)
	{
		CConnectUser* pUser = CConnectUser::CreateNew();
		Assert::IsTrue(pUser->Create(1001, 0x12345678, "0123456789abcdefXYZ", 7, 3, 4, 0x0100007F));
		Assert::AreEqual((OBJID)1001, pUser->GetID());
		Assert::IsTrue(pUser->CheckData(0x12345678));
		Assert::IsFalse(pUser->CheckData(0x12345679));
		Assert::AreEqual((SOCKET_ID)7, pUser->GetSocketID());
		Assert::AreEqual("0123456789abcde", pUser->GetInfo());
		Assert::AreEqual(3, pUser->GetVipLevel());
		Assert::AreEqual(4, pUser->GetState());
		Assert::AreEqual((DWORD)0x0100007F, pUser->GetIP());
		Assert::IsTrue(pUser->IsValid());
		pUser->ReleaseByOwner();
	}
};
