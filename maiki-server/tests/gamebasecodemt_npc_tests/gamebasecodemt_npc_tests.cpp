#include "CppUnitTest.h"
#include <windows.h>
#include <stdio.h>
#include <string.h>
#include "I_mydb.h"
#include "I_MessagePort.h"
#include "GameDbCode\GameDatabase.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

#ifndef	MK_NPCSERVER
#error	the NPC server's build: MK_NPCSERVER
#endif

long	s_nDatabaseTimeSum	= 0;

class CTestInOut
{
public:
	CTestInOut()
	{
		::GetCurrentDirectoryA(MAX_PATH, m_szOld);
		char szDir[MAX_PATH];
		strcpy(szDir, __FILE__);
		char* p = strrchr(szDir, '\\');
		strcpy(p ? p+1 : szDir, "out");
		::CreateDirectoryA(szDir, NULL);
		::SetCurrentDirectoryA(szDir);
	}
	~CTestInOut()	{ ::SetCurrentDirectoryA(m_szOld); }
private:
	char	m_szOld[MAX_PATH];
};

class CTestPort : public IMessagePort
{
public:
	CTestPort() : m_nPort(-1), m_nPacket(-1), m_nVarType(0), m_pBuf(NULL), m_nSends(0)		{}
	virtual bool	Send	(int nPort, int nPacket, VAR_TYPE nVarType, const void* buf)
	{ m_nPort = nPort; m_nPacket = nPacket; m_nVarType = nVarType; m_pBuf = buf; m_nSends++; return true; }
	int			m_nPort;
	int			m_nPacket;
	int			m_nVarType;
	const void*	m_pBuf;
	int			m_nSends;
};

class CTestDatabase : public CGameDatabase
{
public:
	void	SetPort(IMessagePort* pPort)		{ m_pMsgPort = pPort; }
};

TEST_CLASS(NpcGameDatabaseTests)
{
public:
	TEST_METHOD(SendMsgGoesThroughThePort)
	{
		CTestPort port;
		CTestDatabase db;
		IDatabase* pDb = &db;
		Assert::IsFalse(pDb->SendMsg("x", 1));
		Assert::AreEqual(0, port.m_nSends);

		db.SetPort(&port);
		char buf[8] = "record";
		Assert::IsTrue(pDb->SendMsg(buf, 7));
		Assert::AreEqual(1, port.m_nSends);
		Assert::AreEqual(2, port.m_nPort);
		Assert::AreEqual(0x7540, port.m_nPacket);
		Assert::AreEqual(7, port.m_nVarType);
		Assert::IsTrue(port.m_pBuf == buf);
		db.SetPort(NULL);
	}

	TEST_METHOD(DbInfoFromShellIni)
	{
		CTestInOut out;
		::DeleteFileA("gameserver.cfg");
		FILE* fp = fopen("shell.ini", "w");
		fputs("[Database]\nDB_IP=127.0.0.1\nDB_USER=npcuser\nDB_PW=npcpw\nDB_DB=npcdb\n", fp);
		fclose(fp);
		DB_INFO* pInfo = GetDbInfo();
		::DeleteFileA("shell.ini");
		Assert::IsNotNull(pInfo);
		Assert::AreEqual("127.0.0.1", pInfo->szServer);
		Assert::AreEqual("npcuser", pInfo->szUser);
		Assert::AreEqual("npcpw", pInfo->szPassword);
		Assert::AreEqual("npcdb", pInfo->szDB);
		Assert::IsTrue(pInfo->bInit);
		Assert::IsTrue(GetDbInfo() == pInfo);
		Assert::AreEqual("npcuser", GetDbInfo()->szUser);
	}
};

#include "GameDbCode/DbFieldDef.h"
#include "GameDbCode/DbRecord.h"
#include "GameDbCode/GameRecord.h"

static void TestField(MYSQL_FIELD& f, char* szName, enum enum_field_types type, unsigned long nLength, unsigned int nFlags)
{
	memset(&f, 0, sizeof(f));
	f.name		= szName;
	f.type		= type;
	f.length	= nLength;
	f.flags		= nFlags;
}

static DbRecord* TestRecord(char* szId)
{
	static char szIdName[] = "id", szLevName[] = "lev";
	static MYSQL_FIELD set[2];
	TestField(set[0], szIdName, FIELD_TYPE_LONG, 10, PRI_KEY_FLAG | UNSIGNED_FLAG);
	TestField(set[1], szLevName, FIELD_TYPE_TINY, 3, 0);
	static char szLev[] = "7";
	char* row[2] = { szId, szLev };
	return CreateRecord("cq_test", row, set, 2, NULL);
}

struct CTestNpcDb : public IDatabase
{
	CTestNpcDb() : m_nExecute(0), m_nSends(0)	{ memset(&m_statis, 0, sizeof(m_statis)); m_szSQL[0] = 0; }
	virtual bool		ExecuteSQL(char* szSQL, bool bFlag)		{ strcpy(m_szSQL, szSQL); m_nExecute++; return true; }
	virtual DbStatis*	QueryStatis(LPCTSTR szTable)			{ strcpy(m_statis.szTable, szTable); return &m_statis; }
	virtual bool		SendMsg(const void* buf, int nVarType)	{ m_nSends++; return true; }
	DbStatis	m_statis;
	char		m_szSQL[4096];
	int			m_nExecute;
	int			m_nSends;
};

TEST_CLASS(NpcGameRecordTests)
{
public:
	TEST_METHOD(TheSendersNeverSend)
	{
		CTestNpcDb db;
		char szId[] = "1001";
		IRecord* pRec = CGameRecord::CreateNew(TestRecord(szId), &db);
		Assert::IsNotNull(pRec);
		Assert::IsFalse(pRec->NpcExtra71());
		Assert::IsFalse(pRec->NpcExtra72(true));
		Assert::IsFalse(pRec->NpcExtra73(true));
		Assert::IsFalse(pRec->NpcExtra74());
		Assert::AreEqual(0, db.m_nSends);
		pRec->SetInt(1, 9);
		Assert::IsTrue(pRec->UpdateRecord(true));
		Assert::AreEqual("UPDATE cq_test SET lev=9 WHERE id = 1001 LIMIT 1", db.m_szSQL);
		Assert::AreEqual((DWORD)1, db.m_statis.dwUpdate);
		Assert::AreEqual(0, db.m_nSends);
		pRec->Release();
	}

	TEST_METHOD(TheSetForwardsToItsRecord)
	{
		CTestNpcDb db;
		char szId[] = "1002";
		std::vector<IRecord*> setRec;
		setRec.push_back(CGameRecord::CreateNew(TestRecord(szId), &db));
		CGameRecordset* pSet = new CGameRecordset(&db);
		Assert::IsTrue(pSet->Create(setRec));
		IRecordset* pRes = pSet;
		Assert::IsFalse(pRes->NpcExtra71());
		Assert::IsFalse(pRes->NpcExtra72(true));
		Assert::IsFalse(pRes->NpcExtra73(true));
		Assert::IsFalse(pRes->NpcExtra74());
		Assert::AreEqual(0, db.m_nSends);
		pRes->Release();
	}
};

#include <time.h>
#include "BaseFunc.h"

TEST_CLASS(NpcBaseFuncTests)
{
public:
	TEST_METHOD(TimeTextInNpcServersForm)
	{
		time_t t = 1000000000;
		char buf[64];
		FormatTimeText(buf, sizeof(buf), &t);
		tm* p = localtime(&t);
		char szExpect[64];
		sprintf(szExpect, "%2d:%2d:%2d %4d-%2d-%2d", p->tm_hour, p->tm_min, p->tm_sec, 101, p->tm_mon+1, p->tm_mday);
		Assert::AreEqual(szExpect, buf);
		Assert::IsNull(strchr(buf, '\n'));

		char szSmall[20] = "untouched";
		FormatTimeText(szSmall, sizeof(szSmall), &t);
		Assert::AreEqual("untouched", szSmall);
	}
};

typedef	unsigned long	OBJID;
const OBJID	ID_NONE = 0;
#include "GameData.h"

char	szNpcTestTable[]	= "cq_test";
char	szNpcTestKey[]		= "id";
enum NPCTESTDATA { NPCTESTDATA_ID = 0 };

struct CNpcFakeRecord : public IRecord
{
	CNpcFakeRecord(int* pReleased) : m_pReleased(pReleased), m_n72(-1), m_n73(-1), m_n74(0), m_n78(0)	{}
	virtual IRecord*	CreateNewRecord(DWORD idNewKey)		{ return this; }
	virtual void	Release()								{ (*m_pReleased)++; }
	virtual UINT	LoadUInt(LPCTSTR szField)				{ return strcmp(szField, "id") == 0 ? 5 : 0; }
	virtual bool	NpcExtra72(bool bArg)					{ m_n72 = bArg; return true; }
	virtual bool	NpcExtra73(bool bArg)					{ m_n73 = bArg; return true; }
	virtual bool	NpcExtra74()							{ m_n74++; return true; }
	virtual DWORD	NpcExtra78()							{ m_n78++; return 77; }
	int*	m_pReleased;
	int		m_n72, m_n73, m_n74, m_n78;
};

typedef DWORD	(__thiscall *NPC_SLOT0)(void* pThis);
typedef void*	(__thiscall *NPC_SLOT1)(void* pThis, unsigned int nFlags);
static void* NpcSlot(void* pObj, int nSlot)		{ return (*(void***)pObj)[nSlot]; }

TEST_CLASS(NpcGameDataTests)
{
public:
	TEST_METHOD(TheFourMembersOnTheirSlots)
	{
		int nReleased = 0;
		CNpcFakeRecord rec(&nReleased);
		CGameData<NPCTESTDATA, szNpcTestTable, szNpcTestKey>* pData = CGameData<NPCTESTDATA, szNpcTestTable, szNpcTestKey>::CreateNew();
		Assert::IsTrue(pData->Create(&rec, 5));
		IGameData<NPCTESTDATA>* pI = pData->QueryInterface();
		Assert::AreEqual((DWORD)5, pI->GetID());

		Assert::AreEqual((DWORD)77, ((NPC_SLOT0)NpcSlot(pI, 13))(pI));
		Assert::AreEqual(1, rec.m_n78);
		Assert::AreEqual((DWORD)77, pI->GetID());
		Assert::AreEqual((DWORD)1, ((NPC_SLOT0)NpcSlot(pI, 16))(pI) & 0xFF);
		Assert::AreEqual(1, rec.m_n72);
		Assert::AreEqual((DWORD)1, ((NPC_SLOT0)NpcSlot(pI, 17))(pI) & 0xFF);
		Assert::AreEqual(0, rec.m_n73);
		Assert::AreEqual((DWORD)1, ((NPC_SLOT0)NpcSlot(pI, 18))(pI) & 0xFF);
		Assert::AreEqual(1, rec.m_n74);

		Assert::AreEqual(0, nReleased);
		((NPC_SLOT1)NpcSlot(pI, 19))(pI, 1);
		Assert::AreEqual(1, nReleased);
	}
};
