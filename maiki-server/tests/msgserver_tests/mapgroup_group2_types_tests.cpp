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
#include "SkillTypeSet.h"
#include "CastleLevReq.h"
#include "CastleBuildType.h"
#include "QuizData.h"
#include "PKItemData.h"
#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

#ifdef	NDEBUG
static_assert(offsetof(CSkillType, m_setType) == 4, "");
static_assert(offsetof(CCastleLevReqSet, m_setLevReq) == 0 && offsetof(CCastleBuildTypeSet, m_setBuildType) == 0, "");
static_assert(sizeof(CQuizDataSet) == 0x28 && offsetof(CQuizDataSet, m_setQuiz) == 0x04 && offsetof(CQuizDataSet, m_setQuizTemp) == 0x10
		&& offsetof(CQuizDataSet, m_setExpballQuiz) == 0x1C, "");
static_assert(sizeof(PKITEMINFO) == 0x38 && offsetof(PKITEMINFO, idItem) == 0x04 && offsetof(PKITEMINFO, idTarget) == 0x08
		&& offsetof(PKITEMINFO, szTargetName) == 0x0C && offsetof(PKITEMINFO, idHunter) == 0x1C && offsetof(PKITEMINFO, szHunterName) == 0x20
		&& offsetof(PKITEMINFO, dwManhuntTime) == 0x30 && offsetof(PKITEMINFO, nBonus) == 0x34, "");
static_assert(sizeof(CPkItemDataSet) == 0x14 && offsetof(CPkItemDataSet, m_setData) == 0x04 && offsetof(CPkItemDataSet, m_pDb) == 0x10, "");
static_assert(sizeof(CPKItemDataDetail) == 0x10 && offsetof(CPKItemDataDetail, m_pDb) == 0x04 && offsetof(CPKItemDataDetail, m_setItem) == 0x08
		&& offsetof(CPKItemDataDetail, m_idOwner) == 0x0C, "");
static_assert(sizeof(CSkillTypeData) == 0x0C && sizeof(CCastleLevReqData) == 0x0C && sizeof(CBuildTypeData) == 0x0C && sizeof(CQuizData) == 0x0C
		&& sizeof(CPkItemData) == 0x0C, "");
#endif

struct CTypesFakeRecord : public IRecord
{
	CTypesFakeRecord(const int* pRow)						{ memcpy(m_row, pRow, sizeof(m_row)); s_nLive++; }
	virtual ~CTypesFakeRecord()								{ s_nLive--; }
	virtual void	Release()								{ delete this; }
	virtual UINT	LoadUInt(LPCTSTR szField)				{ return strcmp(szField, "id") == 0 ? m_row[0] : 0; }
	virtual int		GetInt(int nIdx)						{ return m_row[nIdx]; }
	int		m_row[20];
	static int		s_nLive;
};
int		CTypesFakeRecord::s_nLive		= 0;

struct CTypesFakeRecordset : public IRecordset
{
	CTypesFakeRecordset(const int (*pRows)[20], int nRows) : m_pRows(pRows), m_nRows(nRows), m_nRow(0), m_nReleased(0)	{}
	virtual IRecord*	CreateNewRecord(DWORD idNewKey)		{ static const int zero[20] = { 0 }; return new CTypesFakeRecord(m_nRow < m_nRows ? m_pRows[m_nRow] : zero); }
	virtual void		Release()							{ m_nReleased++; }
	virtual int			GetInt(int nIdx)					{ return m_pRows[m_nRow][nIdx]; }
	virtual UINT		RecordCount()						{ return m_nRows; }
	virtual bool		MoveNext()							{ m_nRow++; return m_nRow < m_nRows; }
	const int (*m_pRows)[20];
	int		m_nRows, m_nRow, m_nReleased;
};
struct CTypesFakeDb : public IDatabase
{
	CTypesFakeDb(IRecordset* pSet) : m_pSet(pSet), m_bNoEmpty(false)	{ m_szSQL[0] = 0; }
	virtual IRecordset*	CreateNewRecordset(LPCTSTR szSQL, bool bNoEmpty)	{ strcpy(m_szSQL, szSQL); m_bNoEmpty = bNoEmpty; return m_pSet; }
	IRecordset*	m_pSet;
	char		m_szSQL[1024];
	bool		m_bNoEmpty;
};

struct CSkillTypeProbe : public CSkillType				{ size_t Size()		{ return m_setType.size(); } };
struct CCastleLevReqProbe : public CCastleLevReqSet		{ size_t Size()		{ return m_setLevReq.size(); } };
struct CCastleBuildTypeProbe : public CCastleBuildTypeSet	{ OBJID First()		{ return m_setBuildType.begin()->first; } };
struct CQuizProbe : public CQuizDataSet
{
	size_t	Quiz()		{ return m_setQuiz.size(); }
	size_t	Temp()		{ return m_setQuizTemp.size(); }
	size_t	Expball()	{ return m_setExpballQuiz.size(); }
};

TEST_CLASS(MapGroupGroup2TypesTests)
{
public:
	TEST_METHOD(SkillTypesKeyedByTypeAndLevel)
	{
		static const int rows[3][20] = { { 30000, 300, 51, 0, 0, 8, 0 }, { 30001, 300, 51, 0, 0, 8, 1 }, { 30100, 301, 52, 0, 0, 8, 1 } };
		CTypesFakeRecordset res(rows, 3);
		CTypesFakeDb db(&res);
		int nLive = CTypesFakeRecord::s_nLive;
		CSkillTypeProbe* pSet = new CSkillTypeProbe;
		Assert::IsTrue(pSet->Create(&db));
		Assert::AreEqual("SELECT * FROM cq_lifeskilltype", db.m_szSQL);
		Assert::IsTrue(db.m_bNoEmpty);
		Assert::AreEqual(1, res.m_nReleased);
		Assert::AreEqual(nLive + 3, CTypesFakeRecord::s_nLive);
		Assert::AreEqual((OBJID)30001, pSet->QuerySkillType(300, 1)->GetID());
		Assert::AreEqual((OBJID)30100, pSet->QuerySkillType(301, 1)->GetID());
		Assert::IsNull(pSet->QuerySkillType(301, 0));
		Assert::AreEqual((size_t)4, pSet->Size());
		pSet->Release();
		Assert::AreEqual(nLive, CTypesFakeRecord::s_nLive);
	}

	TEST_METHOD(CastleLevelsKeyedByLevel)
	{
		static const int rows[2][20] = { { 1, 1, 100000 }, { 2, 2, 300000 } };
		CTypesFakeRecordset res(rows, 2);
		CTypesFakeDb db(&res);
		CCastleLevReqProbe* pSet = new CCastleLevReqProbe;
		Assert::IsTrue(pSet->Create(&db));
		Assert::AreEqual("SELECT * FROM cq_castle_lev_req", db.m_szSQL);
		Assert::AreEqual(1, res.m_nReleased);
		Assert::AreEqual(300000, pSet->QueryLevReq(2)->GetInt(CASTLELEVREQDATA_MONEY));
		Assert::IsNull(pSet->QueryLevReq(3));
		Assert::AreEqual((size_t)2, pSet->Size());
	}

	TEST_METHOD(CastleBuildTypesKeyedById)
	{
		static const int rows[2][20] = { { 110011, 1, 5 }, { (int)0x80000001, 2, 7 } };
		CTypesFakeRecordset res(rows, 2);
		CTypesFakeDb db(&res);
		CCastleBuildTypeProbe* pSet = new CCastleBuildTypeProbe;
		Assert::IsTrue(pSet->Create(&db));
		Assert::AreEqual("SELECT * FROM cq_buildingtype", db.m_szSQL);
		Assert::AreEqual(5, pSet->QueryBuildType(110011)->GetInt(BUILDTYPEDATA_EFFECT));
		Assert::AreEqual(7, pSet->QueryBuildType(0x80000001)->GetInt(BUILDTYPEDATA_EFFECT));
		Assert::IsNull(pSet->QueryBuildType(110012));
		Assert::AreEqual((OBJID)110011, pSet->First());
	}

	TEST_METHOD(QuizListsBuiltAndDrawn)
	{
		static const int rows[4][20] = { { 1, 1, 10 }, { 2, 1, 20 }, { 3, 2, -5 }, { 4, 255, 0 } };
		CTypesFakeRecordset res(rows, 4);
		CTypesFakeDb db(&res);
		int nLive = CTypesFakeRecord::s_nLive;
		CQuizProbe* pSet = new CQuizProbe;
		Assert::IsTrue(pSet->Create(&db));
		Assert::AreEqual("SELECT * FROM cq_quiz", db.m_szSQL);
		Assert::AreEqual((size_t)4, pSet->Quiz());

		int index = -1;
		Assert::IsNull(pSet->RandQuizTemp(&index));
		static const int condBad[4] = { 1, 10, 20, 0 };
		Assert::IsFalse(pSet->BuildQuizTemp(0, condBad));
		Assert::IsFalse(pSet->BuildQuizTemp(4, condBad));
		static const int condNone[9] = { 1, 11, 19, 255, 0, 0, 2, -4, 100 };
		Assert::IsFalse(pSet->BuildQuizTemp(9, condNone));
		Assert::AreEqual((size_t)0, pSet->Temp());
		static const int condAll[6] = { 2, 0, 0, 0, 0, 0 };
		Assert::IsTrue(pSet->BuildQuizTemp(6, condAll));
		Assert::AreEqual((size_t)4, pSet->Temp());
		Assert::IsTrue(pSet->DelQuizTemp(0));
		Assert::IsTrue(pSet->DelQuizTemp(1));
		Assert::IsTrue(pSet->DelQuizTemp(1));
		Assert::AreEqual((OBJID)2, pSet->RandQuizTemp(&index)->GetID());
		Assert::AreEqual(0, index);

		pSet->BuildExpballQuiz();
		Assert::AreEqual((size_t)4, pSet->Expball());
		Assert::IsTrue(pSet->DelExpballQuiz(2));
		Assert::IsTrue(pSet->DelExpballQuiz(0));
		Assert::IsTrue(pSet->DelExpballQuiz(1));
		Assert::AreEqual((OBJID)2, pSet->RandExpballQuiz(&index)->GetID());
		Assert::AreEqual(0, index);
		Assert::AreEqual((size_t)4, pSet->Quiz());
		pSet->Release();
		Assert::AreEqual(nLive, CTypesFakeRecord::s_nLive);
	}
};
