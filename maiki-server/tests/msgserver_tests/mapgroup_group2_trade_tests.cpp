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
#include "DropRuleData.h"
#include "BusinessBankData.h"
#include "LotteryData.h"
#include "DisdainDataSet.h"
#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

#ifdef	NDEBUG
static_assert(sizeof(BUSINESSINFO) == 0x1C, "");
static_assert(offsetof(BUSINESSINFO, nType) == 0x04 && offsetof(BUSINESSINFO, nAmount) == 0x08 && offsetof(BUSINESSINFO, nPrice) == 0x0C
		&& offsetof(BUSINESSINFO, ucSendFlag) == 0x10 && offsetof(BUSINESSINFO, idUser) == 0x14 && offsetof(BUSINESSINFO, nTime) == 0x18, "");
static_assert(offsetof(CDropRuleDataSet, m_map) == 4 && offsetof(CShopPriceDataSet, m_map) == 4 && offsetof(CBusinessBankDataSet, m_map) == 4
		&& offsetof(CLotteryDataSet, m_map) == 4 && offsetof(CDisdainDataSet, m_map) == 4, "");
static_assert(offsetof(CBusinessDataSet, m_map) == 4 && offsetof(CBusinessDataSet, m_pDb) - sizeof(CBusinessDataSet::MAP_DATA) == 0x10 - 0x0C, "");
static_assert(sizeof(CDisdainDataSet::MAP_DATA::key_type) == 8, "");
static_assert(sizeof(CDropRuleData) == 0x0C && sizeof(CShopPriceData) == 0x0C && sizeof(CBankData) == 0x0C && sizeof(CBusinessData) == 0x0C
		&& sizeof(CLotteryData) == 0x0C && sizeof(CDisdainData) == 0x0C, "");
#endif

struct CTradeFakeRecord : public IRecord
{
	CTradeFakeRecord(const int* pRow)						{ memcpy(m_row, pRow, sizeof(m_row)); s_nLive++; }
	virtual ~CTradeFakeRecord()								{ s_nLive--; }
	virtual void	Release()								{ delete this; }
	virtual UINT	LoadUInt(LPCTSTR szField)				{ return strcmp(szField, "id") == 0 ? m_row[0] : 0; }
	virtual int		GetInt(int nIdx)						{ return m_row[nIdx]; }
	virtual void	SetInt(int nIdx, int nData)				{ m_row[nIdx] = nData; }
	virtual DWORD	InsertRecord()							{ m_row[0] = s_idNext++; return m_row[0]; }
	virtual bool	UpdateRecord(bool bFlag)				{ s_nUpdated++; return true; }
	virtual bool	DeleteRecord(bool bFlag)				{ s_nDeleted++; return true; }
	int		m_row[30];
	static int		s_nLive;
	static int		s_nUpdated;
	static int		s_nDeleted;
	static DWORD	s_idNext;
};
int		CTradeFakeRecord::s_nLive		= 0;
int		CTradeFakeRecord::s_nUpdated	= 0;
int		CTradeFakeRecord::s_nDeleted	= 0;
DWORD	CTradeFakeRecord::s_idNext		= 900;

struct CTradeFakeRecordset : public IRecordset
{
	CTradeFakeRecordset(const int (*pRows)[30], int nRows) : m_pRows(pRows), m_nRows(nRows), m_nRow(0), m_nReleased(0)	{}
	virtual IRecord*	CreateNewRecord(DWORD idNewKey)		{ static const int zero[30] = { 0 }; return new CTradeFakeRecord(m_nRow < m_nRows ? m_pRows[m_nRow] : zero); }
	virtual void		Release()							{ m_nReleased++; }
	virtual int			GetInt(int nIdx)					{ return m_pRows[m_nRow][nIdx]; }
	virtual UINT		RecordCount()						{ return m_nRows; }
	virtual bool		MoveNext()							{ m_nRow++; return m_nRow < m_nRows; }
	const int (*m_pRows)[30];
	int		m_nRows, m_nRow, m_nReleased;
};
struct CTradeFakeDb : public IDatabase
{
	CTradeFakeDb(IRecordset* pSet) : m_pSet(pSet), m_bNoEmpty(false)	{ m_szSQL[0] = 0; }
	virtual IRecordset*	CreateNewRecordset(LPCTSTR szSQL, bool bNoEmpty)	{ strcpy(m_szSQL, szSQL); m_bNoEmpty = bNoEmpty; return m_pSet; }
	IRecordset*	m_pSet;
	char		m_szSQL[1024];
	bool		m_bNoEmpty;
};

TEST_CLASS(MapGroupGroup2TradeTests)
{
public:
	TEST_METHOD(DropRulesPickedByChance)
	{
		static const int rows[4][30] = { { 4, 10, 50, 1004 }, { 1, 10, 30, 1001 }, { 2, 10, 20, 1002 }, { 3, 20, 50, 1003 } };
		CTradeFakeRecordset res(rows, 4);
		CTradeFakeDb db(&res);
		int nLive = CTradeFakeRecord::s_nLive;
		CDropRuleDataSet* pSet = new CDropRuleDataSet;
		Assert::IsNull(pSet->Pick(10, 0));
		Assert::AreEqual(0, pSet->SumChance(10));
		Assert::IsTrue(pSet->Create(&db));
		Assert::AreEqual("SELECT * FROM drop_rule", db.m_szSQL);
		Assert::IsTrue(db.m_bNoEmpty);
		Assert::AreEqual(1, res.m_nReleased);
		Assert::AreEqual(nLive + 4, CTradeFakeRecord::s_nLive);
		Assert::AreEqual(100, pSet->SumChance(10));
		Assert::AreEqual(50, pSet->SumChance(20));
		Assert::AreEqual(0, pSet->SumChance(30));
		Assert::AreEqual((OBJID)1, pSet->Pick(10, 0)->GetID());
		Assert::AreEqual((OBJID)1, pSet->Pick(10, 29)->GetID());
		Assert::AreEqual((OBJID)2, pSet->Pick(10, 30)->GetID());
		Assert::AreEqual((OBJID)4, pSet->Pick(10, 99)->GetID());
		Assert::AreEqual(1004, pSet->Pick(10, 99)->GetInt(DROPRULEDATA_ITEMTYPE_ID));
		Assert::IsNull(pSet->Pick(10, 100));
		Assert::IsNull(pSet->Pick(30, 0));
		pSet->Release();
		Assert::AreEqual(nLive, CTradeFakeRecord::s_nLive);
	}

	TEST_METHOD(LotteryPickedByTypeAndRank)
	{
		static const int rows[4][30] = { { 1, 1, 1, 10 }, { 2, 1, 2, 40 }, { 3, 1, 1, 90 }, { 4, 2, 1, 5 } };
		CTradeFakeRecordset res(rows, 4);
		CTradeFakeDb db(&res);
		int nLive = CTradeFakeRecord::s_nLive;
		CLotteryDataSet* pSet = new CLotteryDataSet;
		Assert::AreEqual(0, pSet->SumChance(1, 1));
		Assert::IsTrue(pSet->Create(&db));
		Assert::AreEqual("SELECT * FROM cq_lottery", db.m_szSQL);
		Assert::AreEqual(100, pSet->SumChance(1, 1));
		Assert::AreEqual(40, pSet->SumChance(1, 2));
		Assert::AreEqual(0, pSet->SumChance(2, 2));
		Assert::AreEqual((OBJID)1, pSet->Pick(1, 1, 9)->GetID());
		Assert::AreEqual((OBJID)3, pSet->Pick(1, 1, 10)->GetID());
		Assert::AreEqual((OBJID)2, pSet->Pick(1, 2, 0)->GetID());
		Assert::IsNull(pSet->Pick(1, 1, 100));
		Assert::IsNull(pSet->Pick(3, 1, 0));
		pSet->Release();
		Assert::AreEqual(nLive, CTradeFakeRecord::s_nLive);
	}

	TEST_METHOD(DisdainKeyedByTypeAndLevel)
	{
		static const int rows[4][30] = { { 1, 0, -5, 11 }, { 2, 0, 5, 12 }, { 3, 5400, -5, 13 }, { 4, 5400, 0, 14 } };
		CTradeFakeRecordset res(rows, 4);
		CTradeFakeDb db(&res);
		int nLive = CTradeFakeRecord::s_nLive;
		CDisdainDataSet* pSet = new CDisdainDataSet;
		Assert::IsTrue(pSet->Create(&db));
		Assert::AreEqual("SELECT * FROM cq_disdain", db.m_szSQL);
		Assert::AreEqual(nLive + 4, CTradeFakeRecord::s_nLive);
		Assert::AreEqual(11, pSet->QueryDisdain(0, -5)->GetInt(DISDAINDATA_USR_ATK_MST));
		Assert::AreEqual(12, pSet->QueryDisdain(0, 5)->GetInt(DISDAINDATA_USR_ATK_MST));
		Assert::AreEqual(13, pSet->QueryDisdain(5400, -5)->GetInt(DISDAINDATA_USR_ATK_MST));
		Assert::AreEqual(14, pSet->QueryDisdain(5400, 0)->GetInt(DISDAINDATA_USR_ATK_MST));
		Assert::IsNull(pSet->QueryDisdain(0, 7));
		Assert::IsNull(pSet->QueryDisdain(0, 7));
		pSet->Release();
		Assert::AreEqual(nLive, CTradeFakeRecord::s_nLive);
	}

	TEST_METHOD(ShopPricesByProvinceAndBank)
	{
		static const int rows[5][30] = { { 1, 1, 100, 0 }, { 2, 1, 90, 1000 }, { 3, 1, 80, 5000 }, { 4, 2, 70, 0 }, { 5, 1, 60, 2000 } };
		CTradeFakeRecordset res(rows, 5);
		CTradeFakeDb db(&res);
		int nLive = CTradeFakeRecord::s_nLive;
		CShopPriceDataSet* pSet = new CShopPriceDataSet;
		Assert::IsTrue(pSet->Create(&db));
		Assert::AreEqual("SELECT * FROM cq_sys_shop_price", db.m_szSQL);
		Assert::AreEqual((OBJID)1, pSet->QueryPrice(1, 0)->GetID());
		Assert::AreEqual((OBJID)2, pSet->QueryPrice(1, 3000)->GetID());
		Assert::AreEqual((OBJID)5, pSet->QueryPrice(1, 10000)->GetID());
		Assert::AreEqual(70, pSet->QueryPrice(2, 0)->GetInt(SHOPPRICEDATA_PRICE));
		Assert::IsNull(pSet->QueryPrice(3, 10000));
		pSet->Release();
		Assert::AreEqual(nLive, CTradeFakeRecord::s_nLive);
	}

	TEST_METHOD(BanksKeyedByProvinceAndSaved)
	{
		static const int rows[2][30] = { { 10, 1, 500 }, { 11, 2, 600 } };
		CTradeFakeRecordset res(rows, 2);
		CTradeFakeDb db(&res);
		int nLive = CTradeFakeRecord::s_nLive;
		CBusinessBankDataSet* pSet = new CBusinessBankDataSet;
		Assert::IsTrue(pSet->Create(&db));
		Assert::AreEqual("SELECT * FROM cq_sys_bank", db.m_szSQL);
		Assert::AreEqual((OBJID)11, pSet->QueryBank(2)->GetID());
		Assert::AreEqual((OBJID)10, pSet->QueryBank(1)->GetID());
		Assert::IsNull(pSet->QueryBank(10));
		int nUpdated = CTradeFakeRecord::s_nUpdated;
		pSet->SaveAll();
		Assert::AreEqual(nUpdated + 2, CTradeFakeRecord::s_nUpdated);
		pSet->Release();
		Assert::AreEqual(nUpdated + 4, CTradeFakeRecord::s_nUpdated);
		Assert::AreEqual(nLive, CTradeFakeRecord::s_nLive);
	}

	TEST_METHOD(OrdersAddedQueriedAndDeleted)
	{
		static const int rows[3][30] = { { 1, 1, 10, 100, 0, 500, 0 }, { 2, 2, 5, 50, 1, 500, 0 }, { 3, 1, 7, 70, 1, 600, 0 } };
		CTradeFakeRecordset res(rows, 3);
		CTradeFakeDb db(&res);
		int nLive = CTradeFakeRecord::s_nLive;
		CBusinessDataSet* pSet = new CBusinessDataSet;
		Assert::IsNull(pSet->AddBusiness(NULL));
		Assert::IsTrue(pSet->Create(&db));
		Assert::AreEqual("SELECT * FROM cq_business", db.m_szSQL);
		Assert::AreEqual((OBJID)1, pSet->QueryBusiness(500, 1)->GetID());
		Assert::IsNull(pSet->QueryBusiness(0, 1));
		Assert::IsNull(pSet->QueryBusiness(500, 3));
		Assert::AreEqual((OBJID)2, pSet->QueryBusiness(500, 2, true)->GetID());
		Assert::IsNull(pSet->QueryBusiness(500, 2, false));
		Assert::AreEqual((OBJID)2, pSet->QuerySending(500)->GetID());
		Assert::AreEqual((OBJID)3, pSet->QuerySending(600)->GetID());
		Assert::IsNull(pSet->QuerySending(700));
		Assert::IsNull(pSet->QuerySending(0));

		static const int defrow[1][30] = { { 0 } };
		CTradeFakeRecordset* pDefault = new CTradeFakeRecordset(defrow, 1);
		db.m_pSet = pDefault;
		BUSINESSINFO info;
		memset(&info, 0, sizeof(info));
		info.idUser = 500;
		info.nType = 1;
		Assert::AreEqual((OBJID)1, pSet->AddBusiness(&info)->GetID());
		info.idUser = 800;
		info.nType = 3;
		info.nAmount = 4;
		info.nPrice = 40;
		info.ucSendFlag = 1;
		info.nTime = 1234;
		CTradeFakeRecord::s_idNext = 900;
		CBusinessData* pData = pSet->AddBusiness(&info);
		Assert::AreEqual("SELECT * FROM cq_business WHERE id=0 LIMIT 1", db.m_szSQL);
		Assert::IsFalse(db.m_bNoEmpty);
		Assert::AreEqual((OBJID)900, pData->GetID());
		Assert::IsTrue(pData == pSet->QueryBusiness(800, 3));
		Assert::IsTrue(pData == pSet->QuerySending(800));
		Assert::AreEqual(40, pData->GetInt(BUSINESSDATA_PRICE));
		Assert::AreEqual(1234, pData->GetInt(BUSINESSDATA_TIME));

		int nDeleted = CTradeFakeRecord::s_nDeleted;
		Assert::IsFalse(pSet->DeleteBusiness(0, 1));
		Assert::IsTrue(pSet->DeleteBusiness(999, 1));
		Assert::AreEqual(nDeleted, CTradeFakeRecord::s_nDeleted);
		Assert::IsTrue(pSet->DeleteBusiness(500, 1));
		Assert::AreEqual(nDeleted + 1, CTradeFakeRecord::s_nDeleted);
		Assert::IsNull(pSet->QueryBusiness(500, 1));
		Assert::AreEqual(nLive + 3, CTradeFakeRecord::s_nLive);
		pSet->Release();
		Assert::AreEqual(nLive, CTradeFakeRecord::s_nLive);
	}
};
