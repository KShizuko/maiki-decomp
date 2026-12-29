#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <map>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "DBTblMission.h"
#include "DBTblMissionData.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

extern IDatabase*	g_pDb;

static_assert(sizeof(FIELD_BIND_INFO) == 0x50, "");
static_assert(offsetof(FIELD_BIND_INFO, sFieldIndex) == 0x00 && offsetof(FIELD_BIND_INFO, sFieldOffset) == 0x02
		&& offsetof(FIELD_BIND_INFO, nFieldType) == 0x04 && offsetof(FIELD_BIND_INFO, sFieldBufSize) == 0x08
		&& offsetof(FIELD_BIND_INFO, sBindIndex) == 0x0A && offsetof(FIELD_BIND_INFO, bDateTime) == 0x0C
		&& offsetof(FIELD_BIND_INFO, szFieldName) == 0x0D, "");
static_assert(sizeof(MISSION_INFO) == 0x3C, "");
static_assert(offsetof(MISSION_INFO, idOwnerNpc) == 0x00 && offsetof(MISSION_INFO, idMission) == 0x04 && offsetof(MISSION_INFO, nStatus) == 0x08
		&& offsetof(MISSION_INFO, szBeginTime) == 0x0C && offsetof(MISSION_INFO, szEndTime) == 0x20
		&& offsetof(MISSION_INFO, idAcceptAction) == 0x34 && offsetof(MISSION_INFO, nReqMercenaryLevel) == 0x38, "");
static_assert(FIELDTYPE_CHAR == 1 && FIELDTYPE_SHORT == 2 && FIELDTYPE_INT == 4 && FIELDTYPE_END == 10 && FIELDTYPE_STRING == 100, "");
static_assert(MISSION_FIELD_OWNER_NPC == 1 && MISSION_FIELD_MISSION_ID == 2 && MISSION_FIELD_STATUS == 3 && MISSION_FIELD_BEGIN_TIME == 4
		&& MISSION_FIELD_END_TIME == 5 && MISSION_FIELD_ACCEPT_ACTION == 6 && MISSION_FIELD_REQ_MERCENARY_LEVEL == 7, "");

namespace
{
	struct MsRow { UINT id; int nField[8]; const char* szText; };

	struct CMsFakeRecord : public IRecord
	{
		CMsFakeRecord(const MsRow& row, int* pReleased) : m_row(row), m_pReleased(pReleased)	{}
		virtual void		Release()						{ (*m_pReleased)++; delete this; }
		virtual UINT		LoadUInt(LPCTSTR szField)		{ return strcmp(szField, "id") == 0 ? m_row.id : 0xDEADBEEF; }
		virtual int			GetInt(int nIdx)				{ return nIdx == 0 ? (int)m_row.id : m_row.nField[nIdx]; }
		virtual LPCTSTR		GetStr(int nIdx)				{ return m_row.szText; }
		MsRow	m_row;
		int*	m_pReleased;
	};

	struct CMsFakeRecordset : public IRecordset
	{
		CMsFakeRecordset(const MsRow* pRows, int nRows) : m_pRows(pRows), m_nRows(nRows), m_nRow(0), m_nReleased(0), m_nRecordReleased(0)	{}
		virtual IRecord*	CreateNewRecord(DWORD idNewKey)	{ return new CMsFakeRecord(m_pRows[m_nRow], &m_nRecordReleased); }
		virtual void		Release()						{ m_nReleased++; }
		virtual UINT		RecordCount()					{ return m_nRows; }
		virtual bool		MoveNext()						{ m_nRow++; return m_nRow < m_nRows; }
		const MsRow*	m_pRows;
		int		m_nRows, m_nRow, m_nReleased, m_nRecordReleased;
	};

	struct CMsFakeDb : public IDatabase
	{
		CMsFakeDb(IRecordset* pSet) : m_pSet(pSet), m_nQuery(0), m_bNoEmpty(false)	{ m_szSQL[0] = 0; }
		virtual IRecordset*	CreateNewRecordset(LPCTSTR szSQL, bool bNoEmpty)	{ strcpy(m_szSQL, szSQL); m_bNoEmpty = bNoEmpty; m_nQuery++; return m_pSet; }
		IRecordset*	m_pSet;
		int		m_nQuery;
		bool	m_bNoEmpty;
		char	m_szSQL[1024];
	};

	const MsRow	ROWS[3]	= {
		{ 13, { 0, 3001, 503, 0, 0, 0, 9003, 1 }, "c" },
		{ 11, { 0, 3001, 501, 0, 0, 0, 9001, 1 }, "a" },
		{ 12, { 0, 3001, 502, 1, 0, 0, 9002, 2 }, "b" },
	};

}

TEST_CLASS(DBTblMissionTests)
{
public:
	TEST_METHOD(FieldTableAsBuilt)
	{
		FIELD_BIND_INFO* p = CDBTblMissionData::GetFieldBindInfo();
		Assert::IsNotNull(p);
		const short	sOffset[7]	= { 0x00, 0x04, 0x08, 0x0C, 0x20, 0x34, 0x38 };
		const int	nType[7]	= { 4, 4, 4, 100, 100, 4, 4 };
		const short	sSize[7]	= { 4, 4, 4, 20, 20, 4, 4 };
		const bool	bDate[7]	= { false, false, false, true, true, false, false };
		const char*	szName[7]	= { "Owner_npc", "mission_id", "status", "begin_time", "end_time", "accept_action", "req_mercynary_level" };
		for(int i = 0; i < 7; i++)
		{
			Assert::AreEqual((int)(i + 1), (int)p[i].sFieldIndex);
			Assert::AreEqual((int)sOffset[i], (int)p[i].sFieldOffset);
			Assert::AreEqual(nType[i], p[i].nFieldType);
			Assert::AreEqual((int)sSize[i], (int)p[i].sFieldBufSize);
			Assert::AreEqual(i, (int)p[i].sBindIndex);
			Assert::AreEqual(bDate[i], p[i].bDateTime);
			Assert::AreEqual(szName[i], p[i].szFieldName);
		}
		Assert::AreEqual(-1, (int)p[7].sFieldIndex);
		Assert::AreEqual(-1, (int)p[7].sFieldOffset);
		Assert::AreEqual(10, p[7].nFieldType);
		Assert::AreEqual(-1, (int)p[7].sFieldBufSize);
		Assert::AreEqual(-1, (int)p[7].sBindIndex);
		Assert::AreEqual("", p[7].szFieldName);
		Assert::IsTrue(CDBTblMissionData::GetFieldBindInfo() == p);
	}

	TEST_METHOD(LoadQueryAndCursor)
	{
		CMsFakeRecordset set(ROWS, 3);
		CMsFakeDb db(&set);
		IDatabase* pOld = g_pDb;
		g_pDb = &db;
		CDBTblMission* pTbl = CDBTblMission::CreateNew();
		Assert::IsNotNull(pTbl);
		Assert::IsTrue(pTbl->Create(7, 3001));
		g_pDb = pOld;
		Assert::AreEqual("SELECT * FROM cq_mission WHERE Owner_npc=3001", db.m_szSQL);
		Assert::IsTrue(db.m_bNoEmpty);
		Assert::AreEqual(1, set.m_nReleased);
		Assert::AreEqual((int)3, (int)pTbl->GetRecordCount());

		CDBTblMissionData* p = pTbl->GetFirst();
		Assert::IsNotNull(p);
		Assert::AreEqual((DWORD)11, (DWORD)p->GetID());
		Assert::AreEqual(501, p->GetInt(MISSION_FIELD_MISSION_ID));
		p = pTbl->GetNext();
		Assert::IsNotNull(p);
		Assert::AreEqual((DWORD)12, (DWORD)p->GetID());
		p = pTbl->GetNext();
		Assert::IsNotNull(p);
		Assert::AreEqual((DWORD)13, (DWORD)p->GetID());
		Assert::IsNull(pTbl->GetNext());
		Assert::IsNull(pTbl->GetNext());

		Assert::AreEqual((DWORD)12, (DWORD)pTbl->FindByField(MISSION_FIELD_MISSION_ID, 502)->GetID());
		Assert::AreEqual((DWORD)11, (DWORD)pTbl->FindByField(MISSION_FIELD_REQ_MERCENARY_LEVEL, 1)->GetID());
		Assert::IsNull(pTbl->FindByField(MISSION_FIELD_MISSION_ID, 504));

		pTbl->Release();
		Assert::AreEqual(3, set.m_nRecordReleased);
	}

	TEST_METHOD(EmptyLoadIsSuccess)
	{
		CMsFakeDb db(NULL);
		IDatabase* pOld = g_pDb;
		g_pDb = &db;
		CDBTblMission* pTbl = CDBTblMission::CreateNew();
		Assert::IsTrue(pTbl->Create(7, 42));
		g_pDb = pOld;
		Assert::AreEqual("SELECT * FROM cq_mission WHERE Owner_npc=42", db.m_szSQL);
		Assert::AreEqual((int)0, (int)pTbl->GetRecordCount());
		Assert::IsNull(pTbl->GetFirst());
		Assert::IsNull(pTbl->GetNext());
		pTbl->Release();
	}

	TEST_METHOD(FieldExchangeLoads)
	{
		CMsFakeRecordset set(ROWS, 1);
		CDBTblMissionData* pRow = CDBTblMissionData::CreateNew();
		Assert::IsTrue(pRow->Create(&set));
		FIELD_BIND_INFO* pInfo = CDBTblMissionData::GetFieldBindInfo();
		int n = 0;
		Assert::IsTrue(pRow->DoFieldExchange(MISSION_FIELD_ACCEPT_ACTION, &n, &pInfo[5], false));
		Assert::AreEqual(9003, n);
		char sz[20];
		memset(sz, 'x', sizeof(sz));
		Assert::IsTrue(pRow->DoFieldExchange(MISSION_FIELD_BEGIN_TIME, sz, &pInfo[3], false));
		Assert::AreEqual("c", sz);
		Assert::AreEqual(0, (int)sz[19]);
		pRow->Release();
		Assert::AreEqual(1, set.m_nRecordReleased);
	}

};
