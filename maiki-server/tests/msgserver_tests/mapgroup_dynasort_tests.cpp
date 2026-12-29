#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include "CppUnitTest.h"

#define	private		public
#define	protected	public
#include "MapGroup.h"
#include "DonationDynaSortMgr.h"
#include "DynaSort.h"
#undef	private
#undef	protected

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

#define	OFS(T, a)		((int)offsetof(T, a))
static_assert(sizeof(DONATION_INFO) == 0x20 && OFS(DONATION_INFO, szName) == 0x04 && OFS(DONATION_INFO, i64Value) == 0x18, "");
static_assert(sizeof(DONATION_MEMBER) == 0x28 && OFS(DONATION_MEMBER, usNobility) == 0x20 && OFS(DONATION_MEMBER, nRank) == 0x24, "");
static_assert(sizeof(SORT_DATA) == 0x38 && OFS(SORT_DATA, nValue) == 0x08 && OFS(SORT_DATA, idObj) == 0x0C && OFS(SORT_DATA, szData) == 0x10
			&& OFS(SORT_DATA, idUser) == 0x20 && OFS(SORT_DATA, szUserName) == 0x24 && OFS(SORT_DATA, bInsert) == 0x34 && OFS(SORT_DATA, bUpdate) == 0x35, "");
static_assert(OFS(SORT_BLOCK, setData) == 0x08, "");
static_assert(OFS(CDynaSort, m_pDb) == 0x04 && OFS(CDynaSort, m_setData) == 0x08, "");
static_assert(OFS(CDynaSortMgr, m_setSort) == 0x00, "");
static_assert(DSTYPE_EUD_STAR == 40 && DSTYPE_EUD_OFFICIAL == 60 && DSTYPE_SUPERIOR == 3000000 && MAX_SUPERIOR_DATA_ARRAY == 5 && DYNASORT_STARLEV_LIMIT == 11000, "");
static_assert(DONATION_NOBILITY_KING == 1 && DONATION_NOBILITY_QUEEN == 2 && DONATION_NOBILITY_DUKE == 3 && DONATION_NOBILITY_MARQUIS == 4 && DONATION_NOBILITY_LORD3 == 7, "");

namespace
{
	class CFakeDb : public IDatabase
	{
	public:
		virtual IRecordset*	CreateNewRecordset(LPCTSTR, bool)	{ return NULL; }
		virtual void		Release()							{}
		virtual bool		ExecuteSQL(char*, bool)				{ return true; }
		virtual int			GetInsertId()						{ return 0; }
		virtual int			CountRecord(const char*)			{ return 0; }
		virtual DbStatis*	QueryStatis(LPCTSTR)				{ return NULL; }
		virtual void		DumpStatis()						{}
	};

	void Empty(CDynaSort* pSort)
	{
		for(int i = 0; i < pSort->m_setData.size(); i++)
			pSort->m_setData[i] = NULL;
	}
}

TEST_CLASS(CoreDonationDynaSortTests)
{
public:
	TEST_METHOD(CalcNobilityByPlace)
	{
		Assert::AreEqual(1, CDonationDynaSortMgr::CalcNobility(0, 0));
		Assert::AreEqual(1, CDonationDynaSortMgr::CalcNobility(2, 0));
		Assert::AreEqual(3, CDonationDynaSortMgr::CalcNobility(3, 0));
		Assert::AreEqual(3, CDonationDynaSortMgr::CalcNobility(14, 0));
		Assert::AreEqual(4, CDonationDynaSortMgr::CalcNobility(15, 0));
		Assert::AreEqual(4, CDonationDynaSortMgr::CalcNobility(49, 0));
	}
	TEST_METHOD(CalcNobilityByValue)
	{
		Assert::AreEqual(0, CDonationDynaSortMgr::CalcNobility(50, 29999999));
		Assert::AreEqual(7, CDonationDynaSortMgr::CalcNobility(-1, 30000000));
		Assert::AreEqual(6, CDonationDynaSortMgr::CalcNobility(50, 100000000));
		Assert::AreEqual(5, CDonationDynaSortMgr::CalcNobility(-1, 200000000));
		Assert::AreEqual(5, CDonationDynaSortMgr::CalcNobility(-1, 0x8000000000000000ui64));
	}
	TEST_METHOD(NobilityToValueTable)
	{
		const int nExpect[9] = { 0, 6, 6, 5, 4, 3, 2, 1, 0 };
		for(int i = 0; i < 9; i++)
			Assert::AreEqual(nExpect[i], CDonationDynaSortMgr::NobilityToValue(i));
	}
	TEST_METHOD(RankToValueTable)
	{
		const int nRank[17]		= { 0, 1, 2, 3, 4, 10, 11, 20, 21, 50, 51, 80, 81, 90, 91, 100, 101 };
		const int nExpect[17]	= { 0, 20, 19, 18, 15, 15, 13, 13, 12, 12, 10, 10, 8, 8, 5, 5, 0 };
		for(int i = 0; i < 17; i++)
			Assert::AreEqual(nExpect[i], CDynaSortMgr::RankToValue(nRank[i]));
		Assert::AreEqual(20, CDynaSortMgr::RankToValue(-5));
	}
	TEST_METHOD(CalcTypeIdFormula)
	{
		CDynaSortMgr mgr;
		Assert::AreEqual((123 - 3 + 21000) * 100 + 40, mgr.CalcTypeId(90123, 40));
		Assert::AreEqual((999 - 9 + 21000) * 100 + 10, mgr.CalcTypeId(1999, 10));
	}
	TEST_METHOD(SortListMoves)
	{
		CFakeDb db;
		CDynaSort* pSort = new CDynaSort;
		Assert::IsTrue(pSort->Create(&db, 99901, 3));
		Assert::AreEqual(0, pSort->GetAmount());

		int nRank = -1;
		SORT_DATA* p1 = pSort->AddToSort(11, 100, &nRank);
		Assert::IsNotNull(p1);	Assert::AreEqual(1, nRank);	Assert::AreEqual(1, (int)p1->bInsert);
		p1->idObj = 11;	p1->nValue = 100;
		SORT_DATA* p2 = pSort->AddToSort(22, 200, &nRank);
		Assert::AreEqual(1, nRank);
		p2->idObj = 22;	p2->nValue = 200;
		Assert::AreEqual(2, pSort->GetAmount());
		Assert::AreEqual(1, pSort->GetIndexByObj(11));
		Assert::AreEqual(200, pSort->GetValueByIndex(0));

		SORT_DATA* p3 = pSort->AddToSort(11, 300, &nRank);
		Assert::IsTrue(p3 == p1);	Assert::AreEqual(1, nRank);
		p3->nValue = 300;
		Assert::AreEqual(0, pSort->GetIndexByObj(11));

		SORT_DATA* p4 = pSort->AddToSort(22, 200, &nRank);
		Assert::IsTrue(p4 == p2);	Assert::AreEqual(2, nRank);

		SORT_DATA* p5 = pSort->AddToSort(33, 250, &nRank);
		Assert::AreEqual(2, nRank);
		p5->idObj = 33;	p5->nValue = 250;	p5->idUser = 7;
		Assert::AreEqual(3, pSort->GetAmount());
		Assert::AreEqual(250, pSort->GetValueByUser(7));
		OBJID idUser = 0;
		Assert::AreEqual((OBJID)33, pSort->GetObjByIndex(1, &idUser));	Assert::AreEqual((OBJID)7, idUser);
		Assert::AreEqual((OBJID)0, pSort->GetObjByIndex(-1, &idUser));
		Assert::AreEqual((OBJID)0, pSort->GetObjByIndex(3, &idUser));

		SORT_DATA* p6 = pSort->AddToSort(44, 260, &nRank);
		Assert::IsTrue(p6 == p2);	Assert::AreEqual(2, nRank);	Assert::AreEqual(3u, (UINT)pSort->m_setData.size());
		p6->idObj = 44;	p6->nValue = 260;

		pSort->RemoveByObj(11);
		Assert::AreEqual(-1, pSort->GetIndexByObj(11));
		Assert::AreEqual(2, pSort->GetAmount());
		Assert::IsTrue(pSort->m_setData[2] == p1);	Assert::AreEqual(0, p1->nValue);

		Empty(pSort);
		pSort->Release();
	}
};
