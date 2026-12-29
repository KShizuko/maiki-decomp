#include "CppUnitTest.h"
#include <windows.h>
#include "I_mydb.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct CTestRecord : public IRecord
{
	CTestRecord() : m_nLast(0), m_nLoads(0)			{}
	virtual UINT	LoadUInt	(LPCTSTR szField)				{ m_nLoads++; return 0x80000001; }
	virtual void	SetUInt		(LPCTSTR szField, UINT nData)	{ m_nLast = nData; }
	UINT	m_nLast;
	int		m_nLoads;
};

TEST_CLASS(MyDbInterfaceTests)
{
public:
	TEST_METHOD(DWordGoesThroughUInt)
	{
		CTestRecord rec;
		IRecord* pRec = &rec;
		Assert::AreEqual((DWORD)0x80000001, pRec->LoadDWord("f"));
		Assert::AreEqual(1, rec.m_nLoads);
		pRec->SetDWord("f", 0xFFFFFFFE);
		Assert::AreEqual((UINT)0xFFFFFFFE, rec.m_nLast);
	}
};

typedef	unsigned long	OBJID;
const OBJID	ID_NONE = 0;
#include <string.h>
#include "GameData.h"

char	szTestTable[]	= "cq_test";
char	szTestKey[]		= "id";
enum TESTDATA { TESTDATA_ID = 0 };

struct CFakeRecord : public IRecord
{
	virtual void	Release()						{ delete this; }
	virtual UINT	LoadUInt	(LPCTSTR szField)	{ return strcmp(szField, "id") == 0 ? 5 : 0; }
};
struct CFakeRecordset : public IRecordset
{
	CFakeRecordset() : m_nReleased(0), m_idAsked(0)				{}
	virtual IRecord*	CreateNewRecord(DWORD idNewKey)			{ m_idAsked = idNewKey; return new CFakeRecord; }
	virtual void		Release()								{ m_nReleased++; }
	int		m_nReleased;
	DWORD	m_idAsked;
};
struct CFakeDatabase : public IDatabase
{
	CFakeDatabase()			{ m_szSQL[0] = 0; m_bNoEmpty = true; }
	virtual IRecordset*	CreateNewRecordset(LPCTSTR szSQL, bool bNoEmpty)		{ strcpy(m_szSQL, szSQL); m_bNoEmpty = bNoEmpty; return &m_set; }
	char			m_szSQL[1024];
	bool			m_bNoEmpty;
	CFakeRecordset	m_set;
};

TEST_CLASS(GameDataTests)
{
public:
	TEST_METHOD(CreateByIdReadsTheRow)
	{
		CFakeDatabase db;
		CGameData<TESTDATA, szTestTable, szTestKey>* pData = CGameData<TESTDATA, szTestTable, szTestKey>::CreateNew();
		Assert::IsTrue(pData->Create(5, &db));
		Assert::AreEqual("SELECT * FROM cq_test WHERE id=5 LIMIT 1", db.m_szSQL);
		Assert::IsFalse(db.m_bNoEmpty);
		Assert::AreEqual((DWORD)NEWKEY_NONE, db.m_set.m_idAsked);
		Assert::AreEqual(1, db.m_set.m_nReleased);
		Assert::AreEqual((OBJID)5, pData->GetID());
		pData->Release();
	}
};

#include <stdlib.h>
#include "DbCommon\DbCommon.h"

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

TEST_CLASS(DbCommonTests)
{
public:
	TEST_METHOD(TableNameIsTheWordAfterFrom)
	{
		char sz[32];
		memset(sz, 'Q', sizeof(sz));
		Assert::IsTrue(GetTableName("SELECT * FROM   cq_user WHERE id=1", sz, sizeof(sz)));
		Assert::AreEqual("cq_user", sz);
		Assert::IsTrue(GetTableName("SELECT * FROM cq_map", sz, sizeof(sz)));
		Assert::AreEqual("cq_map", sz);
	}

	TEST_METHOD(LowerCaseFromIsTheFallback)
	{
		char sz[32];
		Assert::IsTrue(GetTableName("select * from cq_item where id=3", sz, sizeof(sz)));
		Assert::AreEqual("cq_item", sz);
		Assert::IsTrue(GetTableName("select a from x FROM cq_npc", sz, sizeof(sz)));
		Assert::AreEqual("cq_npc", sz);
	}

	TEST_METHOD(TheBufferMustHoldTheNameAndItsEnd)
	{
		char sz[8];
		Assert::IsTrue(GetTableName("DELETE FROM cq_user WHERE id=1", sz, 8));
		Assert::AreEqual("cq_user", sz);
#ifdef	NDEBUG
		CTestInOut out;
		Assert::IsFalse(GetTableName("DELETE FROM cq_user WHERE id=1", sz, 7));
		Assert::IsFalse(GetTableName("SELECT 1", sz, 8));
		Assert::IsFalse(GetTableName("", sz, 8));
		Assert::IsFalse(GetTableName(NULL, sz, 8));
#endif
	}

	TEST_METHOD(SelectAllUpperCasesItsArgument)
	{
		char sz[] = "select * from cq_user";
		Assert::IsTrue(IsSelectAll(sz));
		Assert::AreEqual("SELECT * FROM CQ_USER", sz);
		char sz2[] = "SELECT id FROM cq_user";
		Assert::IsFalse(IsSelectAll(sz2));
	}

	TEST_METHOD(CopyStringCopiesOnlyText)
	{
		Assert::IsNull(CopyString(NULL));
		Assert::IsNull(CopyString(""));
		const char* sz = "cq_user";
		char* p = CopyString(sz);
		Assert::IsNotNull(p);
		Assert::IsTrue(p != sz);
		Assert::AreEqual("cq_user", p);
		free(p);
	}

	TEST_METHOD(SolidStringsLieOneAfterTheOther)
	{
		char* p1 = solidString("ab");
		char* p2 = solidString("abcd");
		char* p3 = solidString("x");
		Assert::AreEqual("ab", p1);
		Assert::AreEqual("abcd", p2);
		Assert::AreEqual("x", p3);
		Assert::AreEqual(4, (int)(p2 - p1));
		Assert::AreEqual(8, (int)(p3 - p2));
	}

	TEST_METHOD(DbCallocIsZeroed)
	{
		int* p = (int*)DbCalloc(4, sizeof(int));
		Assert::IsNotNull(p);
		Assert::AreEqual(0, p[0] | p[1] | p[2] | p[3]);
		free(p);
	}
};

#include "GameDbCode/Svar.h"

static unsigned int TestSvarBucket(const char* sz)
{
	unsigned int n = 0;
	for(; *sz; sz++)
		n = (n * 0x1000193) ^ (int)*sz;
	return n & 0x3FF;
}

TEST_CLASS(SvarTests)
{
public:
	TEST_METHOD(OneCopyPerName)
	{
		char sz[] = "svar_test_one";
		const char* p1 = Svar_GetString(sz);
		Assert::IsNotNull(p1);
		Assert::IsTrue(p1 != sz);
		Assert::AreEqual("svar_test_one", p1);
		strcpy(sz, "changed_after");
		Assert::AreEqual("svar_test_one", p1);
		Assert::IsTrue(p1 == Svar_GetString("svar_test_one"));
	}

	TEST_METHOD(TheFirstValueStays)
	{
		SVAR* p = Svar_Get("svar_test_two", "first");
		Assert::IsNotNull(p);
		Assert::AreEqual("svar_test_two", p->szName);
		Assert::AreEqual("first", p->szValue);
		Assert::IsTrue(p == Svar_Get("svar_test_two", "second"));
		Assert::AreEqual("first", p->szValue);
		const char* szSame = "svar_test_three";
		SVAR* p3 = Svar_Get(szSame, szSame);
		Assert::IsTrue(p3->szName == p3->szValue);
	}

	TEST_METHOD(CaseIsFoldedOnlyWithinABucket)
	{
		Assert::IsTrue(TestSvarBucket("svar_test_case") != TestSvarBucket("SVAR_TEST_CASE"));
		const char* p1 = Svar_GetString("svar_test_case");
		const char* p2 = Svar_GetString("SVAR_TEST_CASE");
		Assert::IsTrue(p1 != p2);
		Assert::AreEqual("SVAR_TEST_CASE", p2);
	}

#ifdef	NDEBUG
	TEST_METHOD(NullGivesNull)
	{
		CTestInOut out;
		Assert::IsNull(Svar_Get(NULL, "x"));
		Assert::IsNull(Svar_Get("x", NULL));
		Assert::IsNull(Svar_GetString(NULL));
	}
#endif
};

#include "GameDbCode/DbFieldDef.h"

static void TestField(MYSQL_FIELD& f, char* szName, enum enum_field_types type, unsigned long nLength, unsigned int nFlags)
{
	memset(&f, 0, sizeof(f));
	f.name		= szName;
	f.type		= type;
	f.length	= nLength;
	f.flags		= nFlags;
}

TEST_CLASS(DbFieldDefTests)
{
public:
	TEST_METHOD(EachColumnHasItsPlace)
	{
		char szId[] = "id", szName[] = "name", szMoney[] = "money", szLev[] = "lev", szMate[] = "mate";
		MYSQL_FIELD set[5];
		TestField(set[0], szId, FIELD_TYPE_LONG, 10, PRI_KEY_FLAG | UNSIGNED_FLAG);
		TestField(set[1], szName, FIELD_TYPE_VAR_STRING, 15, 0);
		TestField(set[2], szMoney, FIELD_TYPE_LONGLONG, 20, 0);
		TestField(set[3], szLev, FIELD_TYPE_TINY, 3, UNSIGNED_FLAG);
		TestField(set[4], szMate, FIELD_TYPE_STRING, 16, AUTO_INCREMENT_FLAG);
		DbFieldDef* def = CreateFieldDef("cq_test", set, 5);
		Assert::IsNotNull(def);
		Assert::AreEqual(1, def->ref);
		Assert::AreEqual(5, def->numFields);
		const int nOffset[5]	= { 0, 4, 20, 28, 32 };
		const int nLength[5]	= { 4, 16, 8, 4, 20 };
		const int nType[5]		= { DB_TYPE_INT, DB_TYPE_STRING, DB_TYPE_INT64, DB_TYPE_INT, DB_TYPE_STRING };
		const DWORD dwFlags[5]	= { DB_FLAG_KEY | DB_FLAG_UNSIGNED, 0, 0, DB_FLAG_UNSIGNED, DB_FLAG_KEY };
		for(int i = 0; i < 5; i++)
		{
			Assert::AreEqual(nOffset[i], def->field[i].offset);
			Assert::AreEqual(nLength[i], def->field[i].length);
			Assert::AreEqual(nType[i], def->field[i].type);
			Assert::AreEqual(dwFlags[i], def->field[i].flags);
			Assert::AreEqual(0, def->field[i].unk04);
			Assert::IsTrue(def->field[i].name == Svar_GetString(set[i].name));
		}
		DestroyFieldDef(def);
	}

	TEST_METHOD(UnsupportedTypeGivesNone)
	{
		char szId[] = "id", szWhen[] = "when";
		MYSQL_FIELD set[2];
		TestField(set[0], szId, FIELD_TYPE_LONG, 10, 0);
		TestField(set[1], szWhen, FIELD_TYPE_DATE, 10, 0);
		Assert::IsNull(CreateFieldDef("cq_test", set, 0));
		CTestInOut out;
		Assert::IsNull(CreateFieldDef("cq_test", set, 2));
	}

	TEST_METHOD(FoundByItsExactText)
	{
		char szId[] = "id";
		MYSQL_FIELD set[1];
		TestField(set[0], szId, FIELD_TYPE_LONG, 10, PRI_KEY_FLAG);
		DbFieldDef* def = CreateFieldDef("t_fielddef_find", set, 1);
		Assert::IsNull(FindFieldDef("t_fielddef_find"));
		AddFieldDef("t_fielddef_find", def);
		char sz[] = "t_fielddef_find";
		Assert::IsTrue(def == FindFieldDef(sz));
		Assert::IsNull(FindFieldDef("T_FIELDDEF_FIND"));
	}
};

#include "GameDbCode/DbRecord.h"

static void TestRecordFields(MYSQL_FIELD* set)
{
	static char szId[] = "id", szName[] = "name", szMoney[] = "money", szLev[] = "lev";
	static char szDefId[] = "0", szDefName[] = "nobody", szDefMoney[] = "5", szDefLev[] = "1";
	TestField(set[0], szId, FIELD_TYPE_LONG, 10, PRI_KEY_FLAG | UNSIGNED_FLAG);
	TestField(set[1], szName, FIELD_TYPE_VAR_STRING, 15, 0);
	TestField(set[2], szMoney, FIELD_TYPE_LONGLONG, 20, 0);
	TestField(set[3], szLev, FIELD_TYPE_TINY, 3, 0);
	set[0].def = szDefId;	set[1].def = szDefName;	set[2].def = szDefMoney;	set[3].def = szDefLev;
}

static DbRecord* TestRecord(char* szId, DbFieldDef* def = NULL)
{
	static MYSQL_FIELD set[4];
	TestRecordFields(set);
	static char szName[] = "abc", szMoney[] = "9000000000", szLev[] = "7";
	char* row[4] = { szId, szName, szMoney, szLev };
	return CreateRecord("cq_test", row, set, 4, def);
}

TEST_CLASS(DbRecordTests)
{
public:
	TEST_METHOD(ARowIsReadIntoItsColumns)
	{
		int nBefore = g_nDbRecords;
		char szId[] = "1001";
		DbRecord* r = TestRecord(szId);
		Assert::IsNotNull(r);
		Assert::AreEqual(nBefore + 1, g_nDbRecords);
		Assert::IsTrue(r->table == Svar_GetString("cq_test"));
		Assert::AreEqual(4, r->numFields);
		Assert::AreEqual(0, r->keyIndex);
		Assert::AreEqual(32, r->recLength);
		Assert::IsTrue(r->bOwnDef);
		Assert::IsTrue(r->data == (char*)r + 0x20);
		Assert::IsTrue(r->updateFlags == (BYTE*)r->data + 32);
		Assert::AreEqual(1001, RecGetInt(r, 0));
		Assert::AreEqual("abc", RecGetStr(r, 1));
		Assert::IsTrue(RecGetInt64(r, 2) == 9000000000LL);
		Assert::AreEqual(7, RecGetInt(r, 3));
		Assert::AreEqual((BYTE)0, r->updateFlags[0]);
		FreeRecord(r);
		Assert::AreEqual(nBefore, g_nDbRecords);
	}

	TEST_METHOD(AnUnsignedColumnWraps)
	{
		char szId[] = "4294967295";
		DbRecord* r = TestRecord(szId);
		Assert::AreEqual(-1, RecGetInt(r, 0));
		FreeRecord(r);
	}

	TEST_METHOD(ASharedDefinitionIsCounted)
	{
		MYSQL_FIELD set[4];
		TestRecordFields(set);
		DbFieldDef* def = CreateFieldDef("cq_test", set, 4);
		char szId[] = "5";
		DbRecord* r = TestRecord(szId, def);
		Assert::IsFalse(r->bOwnDef);
		Assert::IsTrue(r->fieldDef == def);
		Assert::AreEqual(2, def->ref);
		FreeRecord(r);
		Assert::AreEqual(1, def->ref);
		DestroyFieldDef(def);
	}

	TEST_METHOD(ASetterMarksItsColumn)
	{
		char szId[] = "1001";
		DbRecord* r = TestRecord(szId);
		RecSetInt(r, 3, 9);
		Assert::AreEqual(9, RecGetInt(r, 3));
		Assert::AreEqual((BYTE)0x10, r->updateFlags[0]);
		RecSetStr(r, 1, "xyz", 16);
		Assert::AreEqual("xyz", RecGetStr(r, 1));
		Assert::AreEqual((BYTE)0x50, r->updateFlags[0]);
		RecClearUpdateFlags(r);
		Assert::AreEqual((BYTE)0, r->updateFlags[0]);
		RecSetIntByName(r, "LeV", 5);
		Assert::AreEqual(5, RecGetIntByName(r, "lev"));
		Assert::AreEqual((BYTE)0x10, r->updateFlags[0]);
		RecSetInt64ByName(r, "MONEY", 12LL);
		Assert::IsTrue(RecGetInt64ByName(r, "money") == 12LL);
		RecSetStrByName(r, "name", "q", 16);
		Assert::AreEqual("q", RecGetStrByName(r, "Name"));
		Assert::AreEqual((BYTE)0x70, r->updateFlags[0]);
		FreeRecord(r);
	}

	TEST_METHOD(UpdateHoldsTheChangedColumns)
	{
		char szId[] = "1001";
		DbRecord* r = TestRecord(szId);
		char szSQL[4096];
		Assert::IsFalse(RecBuildUpdateSQL(r, szSQL, sizeof(szSQL)));
		RecSetStr(r, 1, "xyz", 16);
		RecSetInt(r, 3, -9);
		Assert::IsTrue(RecBuildUpdateSQL(r, szSQL, sizeof(szSQL)));
		Assert::AreEqual("UPDATE cq_test SET name='xyz',lev=-9 WHERE id = 1001 LIMIT 1", szSQL);
		FreeRecord(r);
	}

	TEST_METHOD(InsertHoldsEveryColumn)
	{
		char szId[] = "1001";
		DbRecord* r = TestRecord(szId);
		char szSQL[4096];
		Assert::IsTrue(RecBuildInsertSQL(r, szSQL, sizeof(szSQL)));
		Assert::AreEqual("INSERT cq_test SET id=1001,name='abc',money=9000000000,lev=7 ", szSQL);
		RecSetStr(r, 1, "", 16);
		Assert::IsTrue(RecBuildInsertSQL(r, szSQL, sizeof(szSQL)));
		Assert::AreEqual("INSERT cq_test SET id=1001,money=9000000000,lev=7 ", szSQL);
		FreeRecord(r);
	}

	TEST_METHOD(DeleteHoldsTheKey)
	{
		char szId[] = "4294967295";
		DbRecord* r = TestRecord(szId);
		char szSQL[4096];
		Assert::IsTrue(RecBuildDeleteSQL(r, szSQL, sizeof(szSQL)));
		Assert::AreEqual("DELETE FROM cq_test WHERE id = 4294967295", szSQL);
		FreeRecord(r);
	}

	TEST_METHOD(ACloneHasTheNewKey)
	{
		char szId[] = "1001";
		DbRecord* r = TestRecord(szId);
		RecSetInt(r, 3, 9);
		DbRecord* p = CloneRecord(r, 2002);
		Assert::IsNotNull(p);
		Assert::AreEqual(2002, RecGetInt(p, 0));
		Assert::AreEqual("abc", RecGetStr(p, 1));
		Assert::AreEqual(9, RecGetInt(p, 3));
		Assert::AreEqual((BYTE)0x10, p->updateFlags[0]);
		Assert::IsTrue(p->bOwnDef);
		Assert::IsTrue(p->fieldDef != r->fieldDef);
		Assert::AreEqual(r->fieldDef->numFields, p->fieldDef->numFields);
		DbRecord* p2 = CloneRecord(r, -1);
		Assert::AreEqual(1001, RecGetInt(p2, 0));
		FreeRecord(p2);
		FreeRecord(p);
		FreeRecord(r);
	}

	TEST_METHOD(AnEmptyRecordHoldsTheDefaults)
	{
		MYSQL_FIELD set[4];
		TestRecordFields(set);
		DbRecord* r = CreateEmptyRecord("cq_test", set, 4, NULL);
		Assert::IsNotNull(r);
		Assert::AreEqual(0, RecGetInt(r, 0));
		Assert::AreEqual("nobody", RecGetStr(r, 1));
		Assert::IsTrue(RecGetInt64(r, 2) == 5LL);
		Assert::AreEqual(1, RecGetInt(r, 3));
		Assert::AreEqual(0, r->keyIndex);
		FreeRecord(r);
	}

	TEST_METHOD(AWrongReadGivesNothing)
	{
		CTestInOut out;
		char szId[] = "1001";
		DbRecord* r = TestRecord(szId);
		Assert::AreEqual(0, RecGetInt(r, 9));
		Assert::AreEqual(0, RecGetInt(r, -1));
		Assert::AreEqual(0, RecGetInt(r, 1));
		Assert::IsNull(RecGetStr(r, 0));
		Assert::IsTrue(RecGetInt64(r, 0) == 0);
		Assert::AreEqual(0, RecGetIntByName(r, "nothere"));
		RecSetInt(r, 1, 5);
		Assert::AreEqual((BYTE)0, r->updateFlags[0]);
		FreeRecord(r);
	}
};

#include "GameDbCode/GameRecord.h"

struct CTestStatisDb : public IDatabase
{
	CTestStatisDb() : m_nExecute(0), m_bLastFlag(false), m_idInsert(0), m_bFail(false)
								{ memset(&m_statis, 0, sizeof(m_statis)); m_szSQL[0] = 0; }
	virtual bool		ExecuteSQL(char* szSQL, bool bFlag)		{ strcpy(m_szSQL, szSQL); m_bLastFlag = bFlag; m_nExecute++; return !m_bFail; }
	virtual int			GetInsertId()							{ return m_idInsert; }
	virtual DbStatis*	QueryStatis(LPCTSTR szTable)			{ strcpy(m_statis.szTable, szTable); return &m_statis; }
	DbStatis	m_statis;
	char		m_szSQL[4096];
	int			m_nExecute;
	bool		m_bLastFlag;
	int			m_idInsert;
	bool		m_bFail;
};

TEST_CLASS(GameRecordTests)
{
public:
	TEST_METHOD(UpdateRunsTheChangedColumns)
	{
		CTestStatisDb db;
		char szId[] = "1001";
		IRecord* pRec = CGameRecord::CreateNew(TestRecord(szId), &db);
		Assert::IsNotNull(pRec);
		Assert::IsFalse(pRec->UpdateRecord(true));
		Assert::AreEqual(0, db.m_nExecute);
		pRec->SetInt(3, 9);
		Assert::IsTrue(pRec->UpdateRecord(true));
		Assert::AreEqual("UPDATE cq_test SET lev=9 WHERE id = 1001 LIMIT 1", db.m_szSQL);
		Assert::IsTrue(db.m_bLastFlag);
		Assert::AreEqual((DWORD)1, db.m_statis.dwUpdate);
		Assert::AreEqual("cq_test", db.m_statis.szTable);
		Assert::IsFalse(pRec->UpdateRecord(false));
		pRec->Release();
	}

	TEST_METHOD(InsertTakesTheServersId)
	{
		CTestStatisDb db;
		db.m_idInsert = 77;
		char szId[] = "0";
		IRecord* pRec = CGameRecord::CreateNew(TestRecord(szId), &db);
		Assert::AreEqual((DWORD)77, pRec->InsertRecord());
		Assert::AreEqual("INSERT cq_test SET id=0,name='abc',money=9000000000,lev=7 ", db.m_szSQL);
		Assert::IsFalse(db.m_bLastFlag);
		Assert::AreEqual((DWORD)1, db.m_statis.dwInsert);
		Assert::AreEqual(77, pRec->GetInt(0));
		db.m_idInsert = 0;
		Assert::AreEqual((DWORD)77, pRec->InsertRecord());
		db.m_bFail = true;
		Assert::AreEqual((DWORD)0, pRec->InsertRecord());
		pRec->Release();
	}

	TEST_METHOD(DeleteRunsTheKey)
	{
		CTestStatisDb db;
		char szId[] = "1001";
		IRecord* pRec = CGameRecord::CreateNew(TestRecord(szId), &db);
		Assert::IsTrue(pRec->DeleteRecord(true));
		Assert::AreEqual("DELETE FROM cq_test WHERE id = 1001", db.m_szSQL);
		Assert::IsTrue(db.m_bLastFlag);
		Assert::AreEqual((DWORD)1, db.m_statis.dwDelete);
		pRec->Release();
	}

	TEST_METHOD(ColumnsByName)
	{
		CTestStatisDb db;
		char szId[] = "4294967295";
		IRecord* pRec = CGameRecord::CreateNew(TestRecord(szId), &db);
		Assert::AreEqual(7, pRec->LoadInt("lev"));
		Assert::AreEqual(0xFFFFFFFFu, pRec->LoadUInt("id"));
		Assert::AreEqual((DWORD)0xFFFFFFFF, pRec->LoadDWord("id"));
		Assert::IsTrue(pRec->LoadInt64("money") == 9000000000LL);
		char sz[16] = "untouched";
		pRec->LoadString(sz, "name", sizeof(sz));
		Assert::AreEqual("abc", sz);
		pRec->SetString("name", "xy", 16);
		pRec->LoadString(sz, "name", sizeof(sz));
		Assert::AreEqual("xy", sz);
		pRec->SetDWord("lev", 3);
		Assert::AreEqual(3, pRec->GetInt(3));
		pRec->Release();
	}

	TEST_METHOD(ACopyHasItsOwnKey)
	{
		CTestStatisDb db;
		char szId[] = "1001";
		IRecord* pRec = CGameRecord::CreateNew(TestRecord(szId), &db);
		IRecord* pCopy = pRec->CreateNewRecord(2002);
		Assert::IsNotNull(pCopy);
		Assert::AreEqual(2002, pCopy->GetInt(0));
		Assert::AreEqual(1001, pRec->GetInt(0));
		IRecord* pConst = ((CGameRecord*)pRec)->CreateNewConstRecord(3003);
		Assert::IsNotNull(pConst);
		Assert::AreEqual(3003, pConst->LoadInt("id"));
		Assert::AreEqual("abc", pConst->GetStr(1));
		pConst->Release();
		pCopy->Release();
		pRec->Release();
	}

	TEST_METHOD(ASetWalksItsRecords)
	{
		CTestStatisDb db;
		char szId1[] = "1", szId2[] = "2";
		int nBefore = g_nDbRecords;
		std::vector<IRecord*> setRec;
		setRec.push_back(CGameRecord::CreateNew(TestRecord(szId1), &db));
		setRec.push_back(CGameRecord::CreateNew(TestRecord(szId2), &db));
		CGameRecordset* pSet = new CGameRecordset(&db);
		Assert::IsTrue(pSet->Create(setRec));
		IRecordset* pRes = pSet;
		Assert::AreEqual((UINT)2, pRes->RecordCount());
		Assert::AreEqual(1, pRes->GetInt(0));
		Assert::IsTrue(pRes->MoveNext());
		Assert::AreEqual(2, pRes->LoadInt("id"));
		Assert::IsFalse(pRes->MoveNext());
		Assert::AreEqual(2, pRes->GetInt(0));
		IRecord* pCopy = pRes->CreateNewRecord(9);
		Assert::AreEqual(9, pCopy->GetInt(0));
		pCopy->Release();
		pRes->Release();
		Assert::AreEqual(nBefore, g_nDbRecords);
	}
};

#include "GameDbCode/GameDatabase.h"

long	s_nDatabaseTimeSum	= 0;
static char	s_bufTestSetting[200];
char* GetServerSetting()		{ return s_bufTestSetting; }

static bool TestReadText(const char* pszFile, char* szBuf, int nSize)
{
	FILE* fp = fopen(pszFile, "rb");
	if(!fp)
		return false;
	int n = (int)fread(szBuf, 1, nSize-1, fp);
	fclose(fp);
	szBuf[n] = 0;
	return true;
}

struct CTestDatabase : public CGameDatabase
{
	static bool	TestCheckSQL(const char* psz)		{ return CheckSQL(psz); }
};

TEST_CLASS(GameDatabaseTests)
{
public:
	TEST_METHOD(CheckSqlRefusesAnOpenUpdate)
	{
		CTestInOut out;
		::CreateDirectoryA("syslog", NULL);
		Assert::IsTrue(CTestDatabase::TestCheckSQL("SELECT * FROM cq_user"));
		Assert::IsTrue(CTestDatabase::TestCheckSQL("UPDATE cq_user SET a=1 WHERE id=1 LIMIT 1"));
		Assert::IsFalse(CTestDatabase::TestCheckSQL("UPDATE cq_user SET a=1 WHERE id=1"));
		Assert::IsFalse(CTestDatabase::TestCheckSQL("UPDATE cq_user SET a=1"));
		Assert::IsTrue(CTestDatabase::TestCheckSQL("DELETE FROM cq_user WHERE id=1"));
		Assert::IsFalse(CTestDatabase::TestCheckSQL("DELETE FROM cq_user"));
		Assert::IsTrue(CTestDatabase::TestCheckSQL("delete from cq_user"));
		Assert::IsFalse(CTestDatabase::TestCheckSQL(NULL));
	}

	TEST_METHOD(NoConnectionRunsNothing)
	{
		CTestInOut out;
		::CreateDirectoryA("syslog", NULL);
		CGameDatabase* pDb = CGameDatabase::CreateNew();
		char szSQL[] = "SELECT * FROM cq_user";
		Assert::IsFalse(pDb->ExecuteSQL(szSQL, true));
		Assert::AreEqual(-1, pDb->CountRecord(NULL));
		Assert::AreEqual(-1, pDb->CountRecord("DELETE FROM cq_user WHERE id=1"));
		Assert::AreEqual(-1, pDb->CountRecord("SELECT id FROM cq_user"));
		Assert::AreEqual(0, pDb->GetInsertId());
		pDb->Release();
	}

	TEST_METHOD(EachTableHasItsCounts)
	{
		CTestInOut out;
		::CreateDirectoryA("syslog", NULL);
		time_t t = time(NULL);
		tm* pTm = localtime(&t);
		char szFile[MAX_PATH];
		sprintf(szFile, "syslog/DbAnalyst %04d-%02d-%02d.LOG", pTm->tm_year+1900, pTm->tm_mon+1, pTm->tm_mday);
		::DeleteFileA(szFile);

		CGameDatabase* pDb = CGameDatabase::CreateNew();
		char szName[] = "cq_a";
		DbStatis* p = pDb->QueryStatis(szName);
		Assert::IsNotNull(p);
		Assert::IsTrue(p->szTable != szName);
		Assert::AreEqual("cq_a", p->szTable);
		Assert::AreEqual((DWORD)0, p->dwSelect | p->dwUpdate | p->dwDelete | p->dwInsert);
		Assert::IsTrue(p == pDb->QueryStatis("cq_a"));
		p->dwSelect = 3;
		p->dwInsert = 1;
		DbStatis* p2 = pDb->QueryStatis("cq_b");
		Assert::IsTrue(p2 != p);
		p2->dwUpdate = 2;
		pDb->Release();

		static char szText[4096];
		Assert::IsTrue(TestReadText(szFile, szText, sizeof(szText)));
		Assert::IsNotNull(strstr(szText, "\r\nstart ==========================\r\n"));
		Assert::IsNotNull(strstr(szText, "[cq_a] select:3 update:0 delete:0 insert:1\r\n"));
		Assert::IsNotNull(strstr(szText, "[cq_b] select:0 update:2 delete:0 insert:0\r\n"));
	}

	TEST_METHOD(GameServerCfgGivesTodaysNumber)
	{
		CTestInOut out;
		FILE* fp = fopen("gameserver.cfg", "w");
		fprintf(fp, "11 12 13 14 15 16 10 99 \n127.0.0.1 user pass my\n");
		fclose(fp);
		DWORD dwMax = 0, dwId = 0;
		char szInfo[0x80];
		memset(szInfo, 0, sizeof(szInfo));
		ReadGameServerCfg(&dwMax, &dwId, szInfo);
		time_t t = time(NULL);
		int nWeekday = localtime(&t)->tm_wday;
		Assert::AreEqual((DWORD)(10 + nWeekday), dwMax);
		Assert::AreEqual((DWORD)99, dwId);
		Assert::AreEqual("127.0.0.1", szInfo);
		Assert::AreEqual("user", szInfo + 0x20);
		Assert::AreEqual("pass", szInfo + 0x40);
		Assert::AreEqual("my", szInfo + 0x60);
		::DeleteFileA("gameserver.cfg");
	}

	TEST_METHOD(DbInfoComesFromTheSettings)
	{
		memset(s_bufTestSetting, 0, sizeof(s_bufTestSetting));
		strcpy(s_bufTestSetting + 0x44, "127.0.0.1");
		strcpy(s_bufTestSetting + 0x54, "user");
		strcpy(s_bufTestSetting + 0x74, "pass");
		strcpy(s_bufTestSetting + 0x94, "my");
		for(int i = 0; i < 7; i++)
			((DWORD*)(s_bufTestSetting + 0xA4))[i] = 500 + i;
		DB_INFO* pInfo = GetDbInfo();
		Assert::AreEqual("127.0.0.1", pInfo->szServer);
		Assert::AreEqual("user", pInfo->szUser);
		Assert::AreEqual("pass", pInfo->szPassword);
		Assert::AreEqual("my", pInfo->szDB);
		time_t t = time(NULL);
		Assert::AreEqual((DWORD)(500 + localtime(&t)->tm_wday), g_dwMaxPlayer);
		strcpy(s_bufTestSetting + 0x44, "changed");
		Assert::IsTrue(pInfo == GetDbInfo());
		Assert::AreEqual("127.0.0.1", pInfo->szServer);
	}
};

#include "MemDb/MD_Server.h"

struct CTestMServer : public I_MDatabase
{
	CTestMServer() : m_id(0), m_type(0), m_pConnect(NULL)		{}
	virtual IRecordset*	GetRecordset(int id, int type, IDatabase* pConnect)	{ m_id = id; m_type = type; m_pConnect = pConnect; return NULL; }
	int			m_id, m_type;
	IDatabase*	m_pConnect;
};

TEST_CLASS(MemDbTests)
{
public:
	TEST_METHOD(TheLockIsAMutexInABox)
	{
		LOCK* p = LockCreate();
		Assert::IsNotNull(p);
		Assert::IsNotNull(p->hMutex);
		Assert::AreEqual(0, LockAcquire(p));
		Assert::AreEqual(0, LockAcquire(p));
		Assert::AreEqual(0, LockRelease(p));
		Assert::AreEqual(0, LockRelease(p));
		Assert::AreEqual(-1, LockRelease(p));
		Assert::AreEqual(-1, LockAcquire(NULL));
		Assert::AreEqual(-1, LockRelease(NULL));
		LockDestroy(p);
		LockDestroy(NULL);
	}

	TEST_METHOD(ARecordSetHoldsItsRows)
	{
		Assert::IsNull(RECSET_Create(0));
		Assert::IsNull(RECSET_Create(-1));
		RECSET* p = RECSET_Create(3);
		Assert::IsNotNull(p);
		Assert::AreEqual(3, p->numRecs);
		Assert::IsNull(p->recs[2]);
		int nBefore = g_nDbRecords;
		char szId[] = "7";
		p->recs[1] = TestRecord(szId);
		Assert::AreEqual(nBefore + 1, g_nDbRecords);
		RECSET_Free(p);
		Assert::AreEqual(nBefore, g_nDbRecords);
	}

	TEST_METHOD(TheWrapperHandsOnItsDatabase)
	{
		CTestMServer server;
		CTestStatisDb db;
		I_MemDb* p = CreateMemDb(&server, &db);
		Assert::IsNotNull(p);
		Assert::IsNull(p->GetRecordset(42, 7));
		Assert::AreEqual(42, server.m_id);
		Assert::AreEqual(7, server.m_type);
		Assert::IsTrue(server.m_pConnect == &db);
		p->Release();
	}

	TEST_METHOD(OneServer)
	{
		Assert::IsNotNull(CMD_Server::Instance());
		Assert::IsTrue(CMD_Server::Instance() == CMD_Server::Instance());
	}
};
