#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "TotemTypeDataSet.h"
#include "TotemGroup.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

extern CTotemTypeDataSet* g_pTotemTypeDataSet;

struct CTotemGroupTest : CTotemGroup
{
	using CTotemGroup::InsertSorted;
	using CTotemGroup::FindMember;
	using CTotemGroup::AddBattle;
	using CTotemGroup::TotalBattle;
	using CTotemGroup::m_i64EnableMask;
	using CTotemGroup::m_setBattle;
};

struct CTotemFakeRecord : public IRecord
{
	CTotemFakeRecord(const int* pRow) { memcpy(m_row, pRow, sizeof(m_row)); }
	virtual void	Release()								{ delete this; }
	virtual UINT	LoadUInt(LPCTSTR szField)				{ return strcmp(szField, "id") == 0 ? m_row[0] : 0; }
	virtual int		GetInt(int nIdx)						{ return nIdx < 3 ? m_row[nIdx] : 0; }
	int		m_row[3];
};
struct CTotemFakeSet : public IRecordset
{
	CTotemFakeSet(const int (*pRows)[3], int nRows) : m_pRows(pRows), m_nRows(nRows), m_nRow(0)	{}
	virtual IRecord*	CreateNewRecord(DWORD idNewKey)		{ return new CTotemFakeRecord(m_pRows[m_nRow]); }
	virtual int			GetInt(int nIdx)					{ return nIdx < 3 ? m_pRows[m_nRow][nIdx] : 0; }
	virtual UINT		RecordCount()						{ return m_nRows; }
	virtual bool		MoveNext()							{ m_nRow++; return m_nRow < m_nRows; }
	virtual void		Release()							{}
	const int (*m_pRows)[3];
	int		m_nRows, m_nRow;
};
struct CTotemFakeDb : public IDatabase
{
	CTotemFakeDb(CTotemFakeSet* pSet) : m_pSet(pSet)		{}
	virtual IRecordset*	CreateNewRecordset(LPCTSTR szSQL, bool bNoEmpty)	{ return m_pSet; }
	CTotemFakeSet*	m_pSet;
};

static void MkTotemTypes()
{
	static const int rows[2][3] = { { 1, 1071010, 1 }, { 2, 1071020, 2 } };
	if(g_pTotemTypeDataSet)
		return;
	CTotemFakeSet set(rows, 2);
	CTotemFakeDb db(&set);
	g_pTotemTypeDataSet = CTotemTypeDataSet::CreateNew();
	g_pTotemTypeDataSet->Create(&db);
}

static TOTEM_MEMBER* MkMember(OBJID idUser, OBJID idEud, int nStar, DWORD dwCard)
{
	TOTEM_MEMBER* p = new TOTEM_MEMBER;
	memset(p, 0, sizeof(*p));
	p->idUser = idUser;		p->idEudemon = idEud;		p->dwItemType = 1071010;
	p->nStar = nStar;		p->dwCard = dwCard;
	return p;
}

TEST_CLASS(CoreTotemGroupTests)
{
public:
	TEST_METHOD(RegLimitByLevel)
	{
		Assert::AreEqual(20, CTotemGroup::GetRegLimit(130));
		Assert::AreEqual(20, CTotemGroup::GetRegLimit(120));
		Assert::AreEqual(15, CTotemGroup::GetRegLimit(119));
		Assert::AreEqual(15, CTotemGroup::GetRegLimit(110));
		Assert::AreEqual(10, CTotemGroup::GetRegLimit(109));
		Assert::AreEqual(10, CTotemGroup::GetRegLimit(100));
		Assert::AreEqual(6, CTotemGroup::GetRegLimit(99));
		Assert::AreEqual(6, CTotemGroup::GetRegLimit(90));
		Assert::AreEqual(3, CTotemGroup::GetRegLimit(89));
		Assert::AreEqual(3, CTotemGroup::GetRegLimit(70));
		Assert::AreEqual(0, CTotemGroup::GetRegLimit(69));
		Assert::AreEqual(0, CTotemGroup::GetRegLimit(-5));
	}

	TEST_METHOD(TotemTypeOfItem)
	{
		Assert::AreEqual(1071010, CTotemGroup::GetTotemTypeOfItem(1071010));
		Assert::AreEqual(1071230, CTotemGroup::GetTotemTypeOfItem(2051234));
		Assert::AreEqual(1071000, CTotemGroup::GetTotemTypeOfItem(1000));
		Assert::AreEqual(1071290, CTotemGroup::GetTotemTypeOfItem(0xFFFFFFFF));
	}

	TEST_METHOD(PosShareBands)
	{
		Assert::AreEqual(260000, CTotemGroup::GetPosShare(600, 1));
		Assert::AreEqual(250000, CTotemGroup::GetPosShare(600, 2));
		Assert::AreEqual(240000, CTotemGroup::GetPosShare(600, 3));
		Assert::AreEqual(210000, CTotemGroup::GetPosShare(600, 4));
		Assert::AreEqual(210000, CTotemGroup::GetPosShare(600, 10));
		Assert::AreEqual(190000, CTotemGroup::GetPosShare(600, 11));
		Assert::AreEqual(190000, CTotemGroup::GetPosShare(600, 20));
		Assert::AreEqual(180000, CTotemGroup::GetPosShare(600, 21));
		Assert::AreEqual(180000, CTotemGroup::GetPosShare(600, 50));
		Assert::AreEqual(0, CTotemGroup::GetPosShare(600, 51));
		Assert::AreEqual(0, CTotemGroup::GetPosShare(600, 0));
		Assert::AreEqual(250000, CTotemGroup::GetPosShare(599, 1));
		Assert::AreEqual(190000, CTotemGroup::GetPosShare(-150, 1));
	}

	TEST_METHOD(OpenCostByOpenPoles)
	{
		Assert::AreEqual((DWORD)5000000, CTotemGroup::GetOpenCost(-1));
		Assert::AreEqual((DWORD)5000000, CTotemGroup::GetOpenCost(1));
		Assert::AreEqual((DWORD)5000000, CTotemGroup::GetOpenCost(8));
		Assert::AreEqual((DWORD)10000000, CTotemGroup::GetOpenCost(9));
		Assert::AreEqual((DWORD)10000000, CTotemGroup::GetOpenCost(13));
		Assert::AreEqual((DWORD)15000000, CTotemGroup::GetOpenCost(14));
		Assert::AreEqual((DWORD)15000000, CTotemGroup::GetOpenCost(19));
		Assert::AreEqual((DWORD)20000000, CTotemGroup::GetOpenCost(20));
		Assert::AreEqual((DWORD)20000000, CTotemGroup::GetOpenCost(25));
		Assert::AreEqual((DWORD)25000000, CTotemGroup::GetOpenCost(26));
		Assert::AreEqual((DWORD)25000000, CTotemGroup::GetOpenCost(29));
		Assert::AreEqual((DWORD)30000000, CTotemGroup::GetOpenCost(30));
	}

	TEST_METHOD(AddCostTable)
	{
		Assert::AreEqual((DWORD)0, CTotemGroup::GetAddCost(0));
		Assert::AreEqual((DWORD)100000000, CTotemGroup::GetAddCost(1));
		Assert::AreEqual((DWORD)130000000, CTotemGroup::GetAddCost(2));
		Assert::AreEqual((DWORD)160000000, CTotemGroup::GetAddCost(3));
		Assert::AreEqual((DWORD)200000000, CTotemGroup::GetAddCost(4));
		Assert::AreEqual((DWORD)250000000, CTotemGroup::GetAddCost(5));
		Assert::AreEqual((DWORD)300000000, CTotemGroup::GetAddCost(6));
		Assert::AreEqual((DWORD)0, CTotemGroup::GetAddCost(7));
		Assert::AreEqual((DWORD)0, CTotemGroup::GetAddCost(-1));
	}

	TEST_METHOD(InsertSortedOrderAndShares)
	{
		MkTotemTypes();
		CTotemGroupTest group;
		group.m_i64EnableMask = 1;
		int nPos = 0;
		Assert::IsTrue(group.InsertSorted(1, MkMember(11, 101, 600, 5), &nPos, false));		Assert::AreEqual(1, nPos);
		Assert::IsTrue(group.InsertSorted(1, MkMember(12, 102, 700, 9), &nPos, false));		Assert::AreEqual(1, nPos);
		Assert::IsTrue(group.InsertSorted(1, MkMember(11, 103, 600, 2), &nPos, false));		Assert::AreEqual(2, nPos);
		Assert::IsTrue(group.InsertSorted(1, MkMember(13, 104, 600, 0), &nPos, false));		Assert::AreEqual(4, nPos);
		Assert::AreEqual(4, group.GetPoleSize(0));
		Assert::AreEqual((OBJID)102, group.GetPoleEntry(0, 0)->idEudemon);
		Assert::AreEqual((OBJID)103, group.GetPoleEntry(0, 1)->idEudemon);
		Assert::AreEqual((OBJID)101, group.GetPoleEntry(0, 2)->idEudemon);
		Assert::AreEqual((OBJID)104, group.GetPoleEntry(0, 3)->idEudemon);
		Assert::IsNull(group.GetPoleEntry(0, 4));
		Assert::IsNull(group.GetPoleEntry(64, 0));
		Assert::AreEqual(0, group.GetPoleSize(-1));

		Assert::IsNotNull(group.FindMember(1, 101, &nPos));		Assert::AreEqual(3, nPos);
		Assert::AreEqual(250000, group.GetEudShare(103, 1071010));
		Assert::AreEqual(250000 + 240000, group.GetUserShare(11));
		Assert::AreEqual(0, group.GetEudShare(103, 1071020));
	}

	TEST_METHOD(BattleListOrderAndTotal)
	{
		MkTotemTypes();
		CTotemGroupTest group;
		group.m_i64EnableMask = 1;
		Assert::IsTrue(group.AddBattle(1, 3, 10));
		Assert::IsTrue(group.AddBattle(2, 5, 4));
		Assert::AreEqual(2, (int)group.m_setBattle[0]->nTypeID);
		Assert::AreEqual(8, group.TotalBattle());
		Assert::AreEqual(1, group.CountOpenPoles(false));
		Assert::AreEqual(0, group.CountOpenPoles(true));

		CTotemGroupTest group2;
		group2.m_i64EnableMask = 1;
		Assert::IsTrue(group2.AddBattle(2, 3, 10));
		Assert::IsTrue(group2.AddBattle(1, 3, 10));
		Assert::AreEqual(1, (int)group2.m_setBattle[0]->nTypeID);
		Assert::IsTrue(group2.AddBattle(1, 9, 99));
		Assert::AreEqual(2, (int)group2.m_setBattle.size());
	}
};
