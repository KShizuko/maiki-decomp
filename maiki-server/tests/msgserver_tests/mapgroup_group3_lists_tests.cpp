#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <string>
#include <vector>
#include <map>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "WantedList.h"
#include "Statistic.h"
#include "NetMsg.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

extern IDatabase*	g_pDb;

#ifdef	NDEBUG
struct CStatisticLayout : CStatistic { using CStatistic::m_idProcess; using CStatistic::m_pOwner; using CStatistic::m_setEvent; };
static_assert(offsetof(CStatisticLayout, m_idProcess) == 4 && offsetof(CStatisticLayout, m_pOwner) == 8 && offsetof(CStatisticLayout, m_setEvent) == 0x0C, "");
static_assert(sizeof(EVENTDATA) == 0x10 && offsetof(EVENTDATA, nSaveData) == 4 && offsetof(EVENTDATA, nAddData) == 8 && offsetof(EVENTDATA, nMaxAdd) == 0x0C, "");
static_assert(sizeof(TEMPDATA) == 8 && offsetof(TEMPDATA, nData) == 4, "");
static_assert(sizeof(CWantedList) == 0x14 && sizeof(CWantedData) == 0x0C, "");
static_assert(DATA_ID == 0 && DATA_TARGET_NAME == 1 && DATA_PAYER == 5 && DATA_BOUNTY == 6 && DATA_ORDER_TIME == 7 && DATA_FINISH_TIME == 9, "");
#endif

struct CListsFakeRecord : public IRecord
{
	CListsFakeRecord(const int* pRow)						{ memcpy(m_row, pRow, sizeof(m_row)); s_nLive++; }
	virtual ~CListsFakeRecord()								{ s_nLive--; }
	virtual void	Release()								{ delete this; }
	virtual UINT	LoadUInt(LPCTSTR szField)				{ return strcmp(szField, "id") == 0 ? m_row[0] : 0; }
	virtual int		GetInt(int nIdx)						{ return m_row[nIdx]; }
	int		m_row[10];
	static int		s_nLive;
};
int		CListsFakeRecord::s_nLive	= 0;

struct CListsFakeRecordset : public IRecordset
{
	CListsFakeRecordset(const int (*pRows)[10], int nRows) : m_pRows(pRows), m_nRows(nRows), m_nRow(0), m_nReleased(0)	{}
	virtual IRecord*	CreateNewRecord(DWORD idNewKey)		{ static const int zero[10] = { 0 }; return new CListsFakeRecord(m_nRow < m_nRows ? m_pRows[m_nRow] : zero); }
	virtual void		Release()							{ m_nReleased++; }
	virtual int			GetInt(int nIdx)					{ return m_pRows[m_nRow][nIdx]; }
	virtual UINT		RecordCount()						{ return m_nRows; }
	virtual bool		MoveNext()							{ m_nRow++; return m_nRow < m_nRows; }
	const int (*m_pRows)[10];
	int		m_nRows, m_nRow, m_nReleased;
};

struct CListsFakeDb : public IDatabase
{
	CListsFakeDb() : m_nSets(0), m_nQuery(0), m_nExec(0)		{}
	void	Add(IRecordset* pSet)		{ m_pSet[m_nSets++] = pSet; }
	virtual IRecordset*	CreateNewRecordset(LPCTSTR szSQL, bool bNoEmpty)	{ strcpy(m_szSQL[m_nQuery], szSQL); m_bNoEmpty[m_nQuery] = bNoEmpty; return m_nQuery < m_nSets ? m_pSet[m_nQuery++] : (m_nQuery++, (IRecordset*)NULL); }
	virtual bool		ExecuteSQL(char* szSQL, bool bFlag)		{ strcpy(m_szExec[m_nExec], szSQL); m_bExec[m_nExec] = bFlag; m_nExec++; return true; }
	IRecordset*	m_pSet[8];
	int		m_nSets, m_nQuery, m_nExec;
	char	m_szSQL[8][256];
	bool	m_bNoEmpty[8];
	char	m_szExec[8][256];
	bool	m_bExec[8];
};

struct CListsFakeRoleSink
{
	void**	m_pTable;
	bool	Send(CNetMsg* pMsg);
};
static std::vector<std::string>	s_setListsSent;
bool CListsFakeRoleSink::Send(CNetMsg* pMsg)	{ s_setListsSent.push_back(std::string(pMsg->GetBuf(), pMsg->GetSize())); return true; }
static void*	s_setListsRoleTable[400];

struct CListsFakeOwner
{
	virtual ~CListsFakeOwner()		{}
	virtual OBJID	GetID()			{ return 4711; }
	DWORD				m_dwPad;
	CListsFakeRoleSink	m_role;
	CListsFakeOwner()
	{
		bool (CListsFakeRoleSink::*pf)(CNetMsg*) = &CListsFakeRoleSink::Send;
		static_assert(sizeof(pf) == 4, "");
		void* pv;	memcpy(&pv, &pf, 4);
		for(int i = 0; i < 400; i++)
			s_setListsRoleTable[i] = pv;
		m_role.m_pTable	= s_setListsRoleTable;
		m_dwPad			= 0;
		s_setListsSent.clear();
	}
};

TEST_CLASS(MapGroupGroup3ListsTests)
{
public:
	TEST_METHOD(WantedListLoadsByBountyAndFinds)
	{
		static const int rows[3][10] = { { 11, 0, 0, 0, 0, 0, 200000 }, { 12, 0, 0, 0, 0, 0, 900000 }, { 13, 0, 0, 0, 0, 0, 200000 } };
		CListsFakeRecordset set(rows, 3);
		CListsFakeRecordset def(rows, 0);
		CListsFakeDb db;	db.Add(&set);	db.Add(&def);
		int nLive = CListsFakeRecord::s_nLive;
		{
			CWantedList list;
			Assert::IsTrue(list.Create(&db));
			Assert::AreEqual(std::string("SELECT * FROM cq_wanted"), std::string(db.m_szSQL[0]));
			Assert::IsTrue(db.m_bNoEmpty[0]);
			Assert::AreEqual(std::string("SELECT * FROM cq_wanted WHERE id=0 LIMIT 1"), std::string(db.m_szSQL[1]));
			Assert::IsFalse(db.m_bNoEmpty[1]);
			Assert::AreEqual(1, set.m_nReleased);
			Assert::AreEqual(3, list.GetWantedAmount());
			Assert::AreEqual(12, list.GetWantedByIndex(0)->GetInt(DATA_ID));
			Assert::AreEqual(13, list.GetWantedByIndex(1)->GetInt(DATA_ID));
			Assert::AreEqual(11, list.GetWantedByIndex(2)->GetInt(DATA_ID));
			Assert::IsNull((void*)list.GetWantedByIndex(3));
			Assert::IsNull((void*)list.GetWantedByIndex(-1));
			Assert::IsTrue(list.GetWanted(11) == list.GetWantedByIndex(2));
			Assert::IsNull((void*)list.GetWanted(99));
			Assert::IsNull((void*)list.GetWanted(ID_NONE));
			Assert::AreEqual(nLive + 3, CListsFakeRecord::s_nLive);
			Assert::AreEqual(0UL, list.Release());
			Assert::AreEqual(nLive, CListsFakeRecord::s_nLive);
			Assert::AreEqual(1, def.m_nReleased);
			Assert::AreEqual(0, list.GetWantedAmount());
		}
	}

	TEST_METHOD(StatisticCountsAndSavesPastTheMax)
	{
		static const int rows[2][10] = { { 1, 0, 1000000001, 40 }, { 2, 0, 1000000002, 7 } };
		CListsFakeRecordset set(rows, 2);
		CListsFakeDb db;
		IDatabase* pOld = g_pDb;	g_pDb = &db;
		CListsFakeOwner owner;
		{
			CStatistic stat;
			Assert::IsTrue(stat.Create(3, (CUser*)(void*)&owner, &set));
			Assert::AreEqual(40, stat.GetEventData(1000000001));
			Assert::AreEqual(7, stat.GetEventData(1000000002));
			Assert::AreEqual(0, stat.GetEventData(999));
			Assert::IsFalse(stat.IsValidEvent(999999999));
			Assert::IsTrue(stat.IsValidEvent(1000000000));
			stat.AddEvent(1000000001, 9999);
			Assert::AreEqual(10039, stat.GetEventData(1000000001));
			Assert::AreEqual(9999, stat.GetAddData(1000000001));
			Assert::AreEqual(0, db.m_nExec);
			stat.AddEvent(1000000001, 1);
			Assert::AreEqual(1, db.m_nExec);
			Assert::AreEqual(std::string("UPDATE cq_statistic SET data=10040 WHERE player_id=4711 AND event_type =1000000001  LIMIT 1"), std::string(db.m_szExec[0]));
			Assert::IsTrue(db.m_bExec[0]);
			Assert::AreEqual(0, stat.GetAddData(1000000001));
			stat.AddEvent(1000000003, 5);
			Assert::AreEqual(2, db.m_nExec);
			Assert::AreEqual(std::string("INSERT cq_statistic SET player_id = 4711,event_type =1000000003,data = 5"), std::string(db.m_szExec[1]));
			Assert::AreEqual(5, stat.GetEventData(1000000003));
			stat.AddEvent(1000000002, 0);
			Assert::AreEqual(7, stat.GetEventData(1000000002));
			Assert::AreEqual(2, db.m_nExec);
		}
		g_pDb = pOld;
	}

	TEST_METHOD(StatisticTempCountsFlushIntoEvents)
	{
		static const int rows[2][10] = { { 1, 0, 1000000000, 10 }, { 2, 0, 1000000004, 20 } };
		CListsFakeRecordset set(rows, 2);
		CListsFakeDb db;
		IDatabase* pOld = g_pDb;	g_pDb = &db;
		CListsFakeOwner owner;
		Assert::AreEqual(8, (int)((char*)&owner.m_role - (char*)&owner));
		{
			CStatistic stat;
			Assert::IsTrue(stat.Create(3, (CUser*)(void*)&owner, &set));
			Assert::IsTrue(stat.AddTemp(1000000004, 6, 2));
			Assert::IsTrue(stat.AddTemp(1000000004, 4, 2));
			Assert::IsFalse(stat.AddTemp(1000000004, 0, 2));
			Assert::AreEqual(20, stat.GetEventData(1000000004));
			Assert::IsTrue(stat.FlushTemp(3));
			Assert::AreEqual(20, stat.GetEventData(1000000004));
			Assert::IsTrue(stat.FlushTemp(2));
			Assert::AreEqual(30, stat.GetEventData(1000000004));
			Assert::IsTrue(stat.FlushTemp(2));
			Assert::AreEqual(30, stat.GetEventData(1000000004));
			Assert::IsTrue(stat.AddTemp(1000000000, 299, 1));
			Assert::AreEqual(10, stat.GetEventData(1000000000));
			Assert::IsTrue(stat.AddTemp(1000000000, 1, 1));
			Assert::AreEqual(310, stat.GetEventData(1000000000));
			Assert::AreEqual(1, (int)s_setListsSent.size());
			const std::string& s = s_setListsSent[0];
			Assert::AreEqual(16, (int)s.size());
			DWORD dw;	WORD w;
			memcpy(&dw, s.data(), 4);		Assert::AreEqual((DWORD)4711, dw);
			Assert::AreEqual(7, (int)(BYTE)s[4]);
			Assert::AreEqual(1, (int)(BYTE)s[5]);
			memcpy(&w, s.data() + 6, 2);	Assert::AreEqual((WORD)1, w);
			memcpy(&dw, s.data() + 8, 4);	Assert::AreEqual((DWORD)1000000000, dw);
			memcpy(&dw, s.data() + 12, 4);	Assert::AreEqual((DWORD)300, dw);
			Assert::AreEqual(0, db.m_nExec);
			Assert::IsTrue(stat.ClearTemp());
		}
		g_pDb = pOld;
	}
};
