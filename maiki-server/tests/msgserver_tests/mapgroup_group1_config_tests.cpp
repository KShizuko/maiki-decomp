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
#include "LevExp.h"
#include "GameConfig.h"
#include "VarData.h"
#include "VirtualTime.h"
#include "CounterMgr.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

extern IDatabase*	g_pDb;
extern CConfigSet*	g_pConfigSet;

#ifdef	NDEBUG
static_assert(sizeof(VTIME_DAY) == 0x0A, "");
static_assert(offsetof(VTIME_DAY, ucMonth) == 2 && offsetof(VTIME_DAY, ucDay) == 3 && offsetof(VTIME_DAY, ucSolarTerm) == 4
		&& offsetof(VTIME_DAY, usSunrise) == 6 && offsetof(VTIME_DAY, usSunset) == 8, "");
static_assert(sizeof(CVirtualTimeOut) == 0x0C, "");
static_assert(sizeof(COUNTERINFO) == 0x10 && offsetof(COUNTERINFO, dwData1) == 4 && offsetof(COUNTERINFO, dwData2) == 8
		&& offsetof(COUNTERINFO, dwData3) == 0x0C, "");
static_assert(sizeof(CONFIG_AREA) == 0x14 && sizeof(CONFIG_LEVBAND) == 0x10 && sizeof(CONFIG_DATA3) == 0x0C && sizeof(CONFIG_GROUP) == 0x10, "");
static_assert(offsetof(CONFIG_GROUP, nData1) == 4 && offsetof(CONFIG_GROUP, dwData2) == 8 && offsetof(CONFIG_GROUP, nData3) == 0x0C, "");
struct CVarDataSetLayout : CVarDataSet { using CVarDataSet::m_setVar; };
static_assert(offsetof(CVarDataSetLayout, m_setVar) == 4, "");
static_assert(sizeof(CTimeOut) == 8, "");
static_assert(LEVEXPDATA_TYPE == 1 && LEVEXPDATA_LEVEL == 2 && LEVEXPDATA_PERATK == 6 && LEVEXPDATA_OVERADJKILLBONUS == 13, "");
static_assert(OVERADJUST_LAST == 5 && OVERADJUST_KILLBONUS == 4, "");
static_assert(CONFIGDATA_TYPE == 1 && CONFIGDATA_DATA1 == 2 && CONFIGDATA_STR == 7 && CONFIGDATA_DESC == 8, "");
static_assert(COUNTERDATA_REQ_DATA0 == 2 && COUNTERDATA_AMOUNT == 4 && CONTROLDATA_OPEN_FLAG == 1 && CONTROLDATA_REQUIREMENT2 == 7, "");
#endif

struct CCfgFakeRow
{
	int			n[12];
	const char*	sz[12];
};
struct CCfgFakeRecord : public IRecord
{
	CCfgFakeRecord(const CCfgFakeRow& row) : m_nUpdate(0)	{ for(int i = 0; i < 12; i++) { m_n[i] = row.n[i]; m_sz[i] = row.sz[i] ? row.sz[i] : ""; } s_nLive++; }
	virtual ~CCfgFakeRecord()								{ s_nLive--; }
	virtual void	Release()								{ delete this; }
	virtual UINT	LoadUInt(LPCTSTR szField)				{ return strcmp(szField, "id") == 0 ? m_n[0] : 0; }
	virtual int		GetInt(int nIdx)						{ return m_n[nIdx]; }
	virtual LPCTSTR	GetStr(int nIdx)						{ return m_sz[nIdx].c_str(); }
	virtual void	SetInt(int nIdx, int nData)				{ m_n[nIdx] = nData; }
	virtual bool	UpdateRecord(bool bFlag)				{ m_nUpdate++; s_nUpdate++; return true; }
	int				m_n[12];
	std::string		m_sz[12];
	int				m_nUpdate;
	static int		s_nLive;
	static int		s_nUpdate;
};
int		CCfgFakeRecord::s_nLive		= 0;
int		CCfgFakeRecord::s_nUpdate	= 0;

struct CCfgFakeRecordset : public IRecordset
{
	CCfgFakeRecordset(const CCfgFakeRow* pRows, int nRows) : m_pRows(pRows), m_nRows(nRows), m_nRow(0), m_nReleased(0)	{}
	virtual IRecord*	CreateNewRecord(DWORD idNewKey)		{ return new CCfgFakeRecord(m_pRows[m_nRow]); }
	virtual void		Release()							{ m_nReleased++; }
	virtual int			GetInt(int nIdx)					{ return m_pRows[m_nRow].n[nIdx]; }
	virtual LPCTSTR		GetStr(int nIdx)					{ return m_pRows[m_nRow].sz[nIdx] ? m_pRows[m_nRow].sz[nIdx] : ""; }
	virtual UINT		RecordCount()						{ return m_nRows; }
	virtual bool		MoveNext()							{ m_nRow++; return m_nRow < m_nRows; }
	const CCfgFakeRow*	m_pRows;
	int		m_nRows, m_nRow, m_nReleased;
};

struct CCfgFakeDb : public IDatabase
{
	CCfgFakeDb()		{}
	void	Add(const char* pszTable, IRecordset* pSet)		{ m_setTable.push_back(std::make_pair(std::string(pszTable), pSet)); }
	virtual IRecordset*	CreateNewRecordset(LPCTSTR szSQL, bool bNoEmpty)
	{
		m_setSelect.push_back(szSQL);
		for(UINT i = 0; i < m_setTable.size(); i++)
		{
			std::string strName = std::string(" ") + m_setTable[i].first;
			const char* p = strstr(szSQL, strName.c_str());
			if(p && (p[strName.size()] == 0 || p[strName.size()] == ' '))
				return m_setTable[i].second;
		}
		return NULL;
	}
	virtual bool	ExecuteSQL(char* szSQL, bool bFlag)		{ m_setExec.push_back(szSQL); return true; }
	std::vector<std::pair<std::string, IRecordset*> >	m_setTable;
	std::vector<std::string>	m_setSelect;
	std::vector<std::string>	m_setExec;
};

TEST_CLASS(MapGroupGroup1ConfigTests)
{
public:
	TEST_METHOD(LevExpKeyedByTypeAndLevel)
	{
		static const CCfgFakeRow rows[3] = { { { 11, 0, 1, 100 } }, { { 12, 0, 2, 250 } }, { { 13, 1, 1, 400 } } };
		CCfgFakeRecordset res(rows, 3);
		CCfgFakeDb db;
		db.Add("cq_levexp", &res);
		int nLive = CCfgFakeRecord::s_nLive;
		CLevExpSet* pSet = new CLevExpSet;
		Assert::IsTrue(pSet->Create(&db));
		Assert::AreEqual(std::string("SELECT * FROM cq_levexp"), db.m_setSelect[0]);
		Assert::AreEqual(1, res.m_nReleased);
		Assert::AreEqual(nLive + 3, CCfgFakeRecord::s_nLive);
		Assert::AreEqual(250, pSet->QueryLevExp(0, 2)->GetInt(LEVEXPDATA_USRUPLEVEXP));
		Assert::AreEqual(400, pSet->QueryLevExp(1, 1)->GetInt(LEVEXPDATA_USRUPLEVEXP));
		Assert::IsNull(pSet->QueryLevExp(2, 1));
		Assert::IsNull(pSet->QueryLevExp(0, 3));
		pSet->Release();
		Assert::AreEqual(nLive, CCfgFakeRecord::s_nLive);
	}

	TEST_METHOD(ConfigSetByType)
	{
		static const CCfgFakeRow rows[] = {
			{ { 1, 2001, 137 } },
			{ { 2, 1022, 1000, 10, 20, 5, 6 } },
			{ { 3, 8020 }, { 0, 0, 0, 0, 0, 0, 0, 0, "813000 813002 0" } },
			{ { 4, 6005, 1 } },
			{ { 5, 1031 }, { 0, 0, 0, 0, 0, 0, 0, "127.0.0.1" } },
			{ { 6, 900, 1 } },
			{ { 7, 4010, 1, 2, 3 } },
			{ { 8, 10001, 77 } },
			{ { 9, 10500, 77 } },
			{ { 10, 11005, 77, 30 } },
			{ { 11, 11006, 77, 70 } },
			{ { 12, 10002, 78, 5 } },
			{ { 13, 10003, 79 } },
			{ { 14, 10004, 79 } },
			{ { 15, 11000, 79, 40 } },
		};
		static const CCfgFakeRow rowsValue[] = {
			{ { 1, 1, 0, 0, 1000 } },
			{ { 2, 2, 5, 0, 77 } },
			{ { 3, 7, 3, 2, 99 } },
			{ { 4, 150, 50, 7, 11 } },
			{ { 5, 6, 0, 0, 42 } },
		};
		CCfgFakeRecordset res(rows, sizeof(rows) / sizeof(rows[0]));
		CCfgFakeRecordset resValue(rowsValue, sizeof(rowsValue) / sizeof(rowsValue[0]));
		CCfgFakeDb db;
		db.Add("cq_config", &res);
		db.Add("cq_item_value_type", &resValue);
		int nLive = CCfgFakeRecord::s_nLive;
		CConfigSet* pSet = new CConfigSet;
		Assert::IsTrue(pSet->Create(&db));
		Assert::AreEqual(std::string("SELECT * FROM cq_config"), db.m_setSelect[0]);
		Assert::AreEqual(std::string("SELECT * FROM cq_item_value_type"), db.m_setSelect[1]);
		Assert::AreEqual(nLive + 13, CCfgFakeRecord::s_nLive);

		Assert::IsFalse(pSet->IsOpen(6005));
		Assert::IsTrue(pSet->IsOpen(900));
		Assert::IsFalse(pSet->IsOpen(901));
		Assert::AreEqual(137, pSet->QueryConfig(2001)->GetInt(CONFIGDATA_DATA1));
		Assert::IsTrue(pSet->IsInArea(1000, 10, 20));
		Assert::IsTrue(pSet->IsInArea(1000, 14, 25));
		Assert::IsFalse(pSet->IsInArea(1000, 15, 25));
		Assert::IsFalse(pSet->IsInArea(1000, 14, 26));
		Assert::IsFalse(pSet->IsInArea(1001, 12, 22));
		Assert::AreEqual(813000, pSet->GetListValue(0));
		Assert::AreEqual(813002, pSet->GetListValue(1));
		Assert::AreEqual(0, pSet->GetListValue(2));
		Assert::AreEqual(0, pSet->GetListValue(3));
		Assert::AreEqual(0, pSet->GetListValue(-1));
		Assert::IsTrue(pSet->IsAllowedIP(inet_addr("127.0.0.1")));
		Assert::IsFalse(pSet->IsAllowedIP(inet_addr("127.0.0.2")));
		Assert::AreEqual(0, pSet->GetLevBandAmount());
		Assert::IsNull(pSet->GetLevBand(0));
		Assert::IsNotNull(pSet->RandData3());

		Assert::IsTrue(pSet->BuildGroup(77));
		Assert::AreEqual((DWORD)30, pSet->QueryGroup(11005)->dwData2);
		Assert::IsNull(pSet->QueryGroup(10002));
		DWORD setRange[3] = { 0 };
		Assert::IsTrue(pSet->GetGroupRange(77, setRange));
		Assert::AreEqual((DWORD)10001, setRange[0]);
		Assert::AreEqual((DWORD)10500, setRange[1]);
		Assert::AreEqual((DWORD)100, setRange[2]);
		Assert::AreEqual((DWORD)11005, pSet->RandGroupType(77, 10));
		Assert::AreEqual((DWORD)11006, pSet->RandGroupType(77, 50));
		Assert::AreEqual((DWORD)0, pSet->RandGroupType(77, 100));
		Assert::IsTrue(pSet->ClearGroup());
		Assert::IsNull(pSet->QueryGroup(11005));
		Assert::IsTrue(pSet->BuildGroup(79));
		DWORD setRange79[3] = { 0 };
		Assert::IsTrue(pSet->GetGroupRange(79, setRange79));
		Assert::AreEqual((DWORD)10003, setRange79[0]);
		Assert::AreEqual((DWORD)10004, setRange79[1]);
		Assert::AreEqual((DWORD)40, setRange79[2]);
		Assert::IsTrue(pSet->ClearGroup());

		Assert::AreEqual((DWORD)5, CConfigSet::GetValueTypeRate(5000));
		Assert::AreEqual(42, CConfigSet::GetValueType6());
		Assert::AreEqual(77, CConfigSet::GetValueType2(5));
		Assert::AreEqual(0, CConfigSet::GetValueType2(6));
		Assert::AreEqual(99, CConfigSet::GetValueType7(25, 3));
		Assert::AreEqual(11, CConfigSet::GetValueTypeEx(500, 7));
		pSet->Release();
		Assert::AreEqual(nLive, CCfgFakeRecord::s_nLive);
	}

	TEST_METHOD(VarDataSavedWhole)
	{
		static const CCfgFakeRow rows[3] = { { { 1, 100, 1, 5 } }, { { 2, 0, 1, 9 } }, { { 3, 200, 2, 7 } } };
		CCfgFakeRecordset res(rows, 3);
		CCfgFakeDb db;
		db.Add("cq_vardata", &res);
		CVarDataSet* pSet = CVarDataSet::CreateNew();
		Assert::IsTrue(pSet->Create(&db));
		Assert::AreEqual(std::string("SELECT * FROM cq_vardata"), db.m_setSelect[0]);
		Assert::AreEqual((size_t)1, db.m_setExec.size());
		Assert::AreEqual(std::string("DELETE FROM cq_vardata WHERE id>=0"), db.m_setExec[0]);
		Assert::AreEqual(5, *pSet->QueryData(100, 1));
		Assert::IsNull(pSet->QueryData(0, 1));
		Assert::IsNull(pSet->QueryData(200, 1));
		pSet->SetData(100, 1, 6);
		pSet->SetData(300, 3, 8);
		pSet->SetData(0, 3, 1);
		Assert::AreEqual(6, *pSet->QueryData(100, 1));
		Assert::AreEqual(8, *pSet->QueryData(300, 3));

		int setNoon[3] = { 12, 0, 1 };
		pSet->OnTimer(setNoon);
		Assert::IsNotNull(pSet->QueryData(100, 1));
		int setMidnight[3] = { 0, 0, 1 };
		pSet->OnTimer(setMidnight);
		Assert::IsNull(pSet->QueryData(100, 1));
		Assert::AreEqual(7, *pSet->QueryData(200, 2));

		pSet->Release();
		Assert::AreEqual((size_t)4, db.m_setExec.size());
		Assert::AreEqual(std::string("DELETE FROM cq_vardata WHERE id>=0"), db.m_setExec[1]);
		Assert::AreEqual(std::string("INSERT INTO cq_vardata set obj_id=200,type=2,data0=7"), db.m_setExec[2]);
		Assert::AreEqual(std::string("INSERT INTO cq_vardata set obj_id=300,type=3,data0=8"), db.m_setExec[3]);
	}

	TEST_METHOD(CounterSwitchOpensOnItsCounts)
	{
		static const CCfgFakeRow rowsCounter[1] = { { { 1, 2, 900001, 0, 4 } } };
		static const CCfgFakeRow rowsControl[1] = { { { 10, 0, 2, 0, 5, 0, 7, 0 }, { 0, 0, 0, "900001,5", 0, "30,2", 0, "1071000,500,1" } } };
		CCfgFakeRecordset resCounter(rowsCounter, 1);
		CCfgFakeRecordset resControl(rowsControl, 1);
		CCfgFakeDb db;
		db.Add("cq_counter", &resCounter);
		db.Add("cq_control", &resControl);
		g_pDb = &db;
		int nLive = CCfgFakeRecord::s_nLive;
		int nUpdate = CCfgFakeRecord::s_nUpdate;
		CCounterMgr* pMgr = new CCounterMgr;
		Assert::IsTrue(pMgr->Create());
		Assert::AreEqual(std::string("SELECT * FROM cq_counter"), db.m_setSelect[0]);
		Assert::AreEqual(std::string("SELECT * FROM cq_control"), db.m_setSelect[1]);
		Assert::AreEqual(nLive + 2, CCfgFakeRecord::s_nLive);
		Assert::AreEqual((size_t)2, db.m_setSelect.size());

		DWORD setCount[3] = { 9, 9, 9 };
		Assert::IsFalse(pMgr->IsOpen(10, true, setCount));
		Assert::AreEqual((DWORD)4, setCount[0]);
		Assert::AreEqual((DWORD)0, setCount[1]);
		Assert::AreEqual((DWORD)0, setCount[2]);
		Assert::AreEqual(nUpdate, CCfgFakeRecord::s_nUpdate);
		Assert::IsFalse(pMgr->IsOpen(11, true, setCount));
		Assert::AreEqual((DWORD)0, setCount[0]);

		pMgr->AddKillCount(900001);
		pMgr->UserEnter(40);
		pMgr->UserEnter(30);
		pMgr->UserEnter(29);
		pMgr->MemEudAddAll(1071003, 6);
		Assert::IsFalse(pMgr->IsOpen(10, false, setCount));
		Assert::IsTrue(pMgr->IsOpen(10, true, setCount));
		Assert::AreEqual((DWORD)5, setCount[0]);
		Assert::AreEqual((DWORD)2, setCount[1]);
		Assert::AreEqual((DWORD)1, setCount[2]);
		Assert::AreEqual(nUpdate + 1, CCfgFakeRecord::s_nUpdate);
		Assert::IsTrue(pMgr->IsOpen(10, false, setCount));

		pMgr->UserLeave(40);
		Assert::IsFalse(pMgr->IsOpen(10, true, setCount));
		Assert::AreEqual((DWORD)1, setCount[1]);
		Assert::AreEqual(nUpdate + 2, CCfgFakeRecord::s_nUpdate);

		pMgr->Release();
		Assert::AreEqual(nUpdate + 3, CCfgFakeRecord::s_nUpdate);
		Assert::AreEqual(nLive, CCfgFakeRecord::s_nLive);
		g_pDb = NULL;
	}
};
