#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <vector>
#include <map>
#include "CppUnitTest.h"

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif
#include "MapGroup.h"
#include "EudDmgDataSet.h"
#include "EudemonPrizeDataSet.h"
#include "EudemonRbnRqrSet.h"
#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

extern IDatabase*	g_pDb;

#ifdef	NDEBUG
static_assert(offsetof(CEudDmgDataSet, m_setMst) == 4 && offsetof(CEudDmgDataSet, m_setPair) - sizeof(CEudDmgDataSet::MAP_MST) == 0x10 - 0x0C, "");
static_assert(offsetof(CEudemonPrizeSet, m_setPrize) == 0 && offsetof(CEudemonRbnRqrSet, m_map) == 0, "");
static_assert(sizeof(CEudDmgData) == 0x0C && sizeof(CEudPrizeData) == 0x0C && sizeof(CRbnRqrData) == 0x0C, "");
#endif

struct CEudFakeRecord : public IRecord
{
	CEudFakeRecord(const int* pRow)							{ memcpy(m_row, pRow, sizeof(m_row)); s_nLive++; }
	virtual ~CEudFakeRecord()								{ s_nLive--; }
	virtual void	Release()								{ delete this; }
	virtual UINT	LoadUInt(LPCTSTR szField)				{ return strcmp(szField, "id") == 0 ? m_row[0] : 0; }
	virtual int		GetInt(int nIdx)						{ return m_row[nIdx]; }
	int		m_row[13];
	static int		s_nLive;
};
int		CEudFakeRecord::s_nLive		= 0;

struct CEudFakeRecordset : public IRecordset
{
	CEudFakeRecordset(const int (*pRows)[13], int nRows) : m_pRows(pRows), m_nRows(nRows), m_nRow(0), m_nReleased(0)	{}
	virtual IRecord*	CreateNewRecord(DWORD idNewKey)		{ static const int zero[13] = { 0 }; return new CEudFakeRecord(m_nRow < m_nRows ? m_pRows[m_nRow] : zero); }
	virtual void		Release()							{ m_nReleased++; }
	virtual int			GetInt(int nIdx)					{ return m_pRows[m_nRow][nIdx]; }
	virtual UINT		RecordCount()						{ return m_nRows; }
	virtual bool		MoveNext()							{ m_nRow++; return m_nRow < m_nRows; }
	const int (*m_pRows)[13];
	int		m_nRows, m_nRow, m_nReleased;
};
struct CEudFakeDb : public IDatabase
{
	CEudFakeDb(IRecordset* pSet) : m_pSet(pSet), m_bNoEmpty(false)	{ m_szSQL[0] = 0; }
	virtual IRecordset*	CreateNewRecordset(LPCTSTR szSQL, bool bNoEmpty)	{ strcpy(m_szSQL, szSQL); m_bNoEmpty = bNoEmpty; return m_pSet; }
	IRecordset*	m_pSet;
	char		m_szSQL[1024];
	bool		m_bNoEmpty;
};

TEST_CLASS(MapGroupGroup2EudemonTests)
{
public:
	TEST_METHOD(EudemonDamageByMonsterAndEudemon)
	{
		static const int rows[3][13] = { { 1, 100, 71340, 0, 0, 55 }, { 2, 200, 71000, 0, 0, 66 }, { 3, (int)0x80000000, 71990, 0, 0, 77 } };
		CEudFakeRecordset res(rows, 3);
		CEudFakeDb db(&res);
		int nLive = CEudFakeRecord::s_nLive;
		CEudDmgDataSet* pSet = new CEudDmgDataSet;
		Assert::IsTrue(pSet->Create(&db));
		Assert::AreEqual("SELECT * FROM cq_eudemon_pk_type", db.m_szSQL);
		Assert::IsTrue(db.m_bNoEmpty);
		Assert::AreEqual(1, res.m_nReleased);
		Assert::AreEqual(nLive + 3, CEudFakeRecord::s_nLive);
		Assert::AreEqual((OBJID)1, pSet->QueryData(100)->GetID());
		Assert::IsNull(pSet->QueryData(300));
		Assert::AreEqual((OBJID)1, pSet->QueryData(100, 72345)->GetID());
		Assert::AreEqual((OBJID)1, pSet->QueryData(100, 71349)->GetID());
		Assert::AreEqual((OBJID)2, pSet->QueryData(200, 79000)->GetID());
		Assert::AreEqual((OBJID)3, pSet->QueryData(0x80000000, 70999)->GetID());
		Assert::IsNull(pSet->QueryData(100, 71000));
		Assert::IsNull(pSet->QueryData(200, 71340));
		pSet->Release();
		Assert::AreEqual(nLive, CEudFakeRecord::s_nLive);
	}

	TEST_METHOD(EudemonPrizesByWinner)
	{
		static const int rows[2][13] = { { 1, 3002, 500, 3 }, { 2, 1000, 600, 4 } };
		CEudFakeRecordset res(rows, 2);
		CEudFakeDb db(&res);
		int nLive = CEudFakeRecord::s_nLive;
		CEudemonPrizeSet* pSet = new CEudemonPrizeSet;
		Assert::IsTrue(pSet->Create(&db));
		Assert::AreEqual("SELECT * FROM cq_eudemon_prize_list", db.m_szSQL);
		Assert::AreEqual(1, res.m_nReleased);
		Assert::AreEqual(3002, pSet->QueryPrize(500)->GetInt(EUDPRIZEDATA_BONUS_TYPE));
		Assert::AreEqual((OBJID)2, pSet->QueryPrize(600)->GetID());
		Assert::IsNull(pSet->QueryPrize(700));
		pSet->Release();
		Assert::AreEqual(nLive, CEudFakeRecord::s_nLive);

		static const int types[]	= { 1000, 2000, 3001, 3002, 3003, 3004, 3010, 3011, 3020, 3021, 3100, 3101, 999, 2500, 3000, -1 };
		static const int amounts[]	= { 270000, 81000, 13500, 5400, 2700, 1350, 1350, 810, 810, 540, 540, 0, 0, 0, 0, 0 };
		for(int i = 0; i < sizeof(types)/sizeof(types[0]); i++)
			Assert::AreEqual(amounts[i], CEudemonPrizeSet::GetPrizeAmount(types[i]));
	}

	TEST_METHOD(RebirthRequirementsByTypeAndValue)
	{
		static const int rows[5][13] = { { 900, 1, 2, 0, 0, 0, 0, 0, 0, 0 }, { 901, 3, 4, 0, 0, 0, 0, 0, 0, 0 }, { 902, 5, 6, 0, 0, 0, 0, 0, 0, 0 },
										 { 900, 7, 8, 0, 0, 0, 0, 0, 0, 1 }, { 901, 9, 10, 0, 0, 0, 0, 0, 0, 1 } };
		CEudFakeRecordset res(rows, 5);
		CEudFakeDb db(&res);
		g_pDb = &db;
		int nLive = CEudFakeRecord::s_nLive;
		CEudemonRbnRqrSet* pSet = new CEudemonRbnRqrSet;
		Assert::IsTrue(pSet->Create());
		Assert::AreEqual("SELECT * FROM cq_eudemon_rbn_rqr ORDER BY rbn_rqr_type, id", db.m_szSQL);
		Assert::AreEqual(1, res.m_nReleased);
		Assert::AreEqual(nLive + 5, CEudFakeRecord::s_nLive);
		Assert::AreEqual(3, pSet->QuerySet(0)->GetAmount());
		Assert::AreEqual(2, pSet->QuerySet(1)->GetAmount());
		Assert::IsNull(pSet->QuerySet(2));
		Assert::AreEqual(3, pSet->QueryRbnRqr(0, 901)->GetInt(RBNRQRDATA_MIN));
		Assert::AreEqual(1, pSet->QueryRbnRqr(0, 5)->GetInt(RBNRQRDATA_MIN));
		Assert::AreEqual(5, pSet->QueryRbnRqr(0, 2000)->GetInt(RBNRQRDATA_MIN));
		Assert::AreEqual(9, pSet->QueryRbnRqr(1, 901)->GetInt(RBNRQRDATA_MIN));
		Assert::AreEqual(9, pSet->QueryRbnRqr(1, 902)->GetInt(RBNRQRDATA_MIN));
		pSet->Release();
		Assert::AreEqual(nLive, CEudFakeRecord::s_nLive);
		g_pDb = NULL;
	}
};
