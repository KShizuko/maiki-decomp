#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <vector>
#include <map>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "DropRuleGroup.h"
#include "DropRuleMap.h"
#include "SkillTypeSet.h"
#include "SkillData.h"
#include "ControlCenterData.h"
#include "AnnounceData.h"
#include "TaskDetailData.h"
#include "TutorDataSet.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

extern IDatabase*	g_pDb;
extern CSkillType*	g_pSkillType;

#ifdef	NDEBUG
struct CDropRuleGroupLayout : CDropRuleGroup { using CDropRuleGroup::m_idRuleGroup; using CDropRuleGroup::m_setRule; };
struct CSkillDataLayout : CSkillData { using CSkillData::m_pData; using CSkillData::m_pType; using CSkillData::m_dwPart76; using CSkillData::m_dwPart19; };
struct CControlCenterDataLayout : CControlCenterData { using CControlCenterData::m_setData; using CControlCenterData::m_dwPart19; using CControlCenterData::m_pDb; using CControlCenterData::m_pOwner; typedef CControlCenterData::MAP_DATA MAP; };
struct CAnnounceDataLayout : CAnnounceData { using CAnnounceData::m_pData; };
struct CTaskDetailDataLayout : CTaskDetailData { using CTaskDetailData::m_pData; };
struct CStudentTypeSetLayout : CStudentTypeSet { using CStudentTypeSet::m_setType0; using CStudentTypeSet::m_setType1; };
static_assert(sizeof(CDropRuleGroup) == 0x0C && offsetof(CDropRuleGroupLayout, m_idRuleGroup) == 4 && offsetof(CDropRuleGroupLayout, m_setRule) == 8, "");
static_assert(sizeof(CSkillData) == 0x14 && offsetof(CSkillDataLayout, m_pData) == 4 && offsetof(CSkillDataLayout, m_pType) == 8
		&& offsetof(CSkillDataLayout, m_dwPart76) == 0x0C && offsetof(CSkillDataLayout, m_dwPart19) == 0x10, "");
static_assert(offsetof(CControlCenterDataLayout, m_setData) == 4 && offsetof(CControlCenterDataLayout, m_dwPart19) - sizeof(CControlCenterDataLayout::MAP) == 0x10 - 0x0C
		&& offsetof(CControlCenterDataLayout, m_pDb) - sizeof(CControlCenterDataLayout::MAP) == 0x2C - 0x0C
		&& offsetof(CControlCenterDataLayout, m_pOwner) - sizeof(CControlCenterDataLayout::MAP) == 0x30 - 0x0C, "");
static_assert(sizeof(CONTROLCENTERINFO) == 0x1C && offsetof(CONTROLCENTERINFO, nType) == 4 && offsetof(CONTROLCENTERINFO, idItem) == 8
		&& offsetof(CONTROLCENTERINFO, nData) == 0x0C, "");
static_assert(sizeof(CAnnounceData) == 0x0C && offsetof(CAnnounceDataLayout, m_pData) == 8, "");
static_assert(sizeof(CTaskDetailData) == 0x0C && offsetof(CTaskDetailDataLayout, m_pData) == 8, "");
static_assert(sizeof(ST_ANNOUNCE_DATA) == 0xC4 && offsetof(ST_ANNOUNCE_DATA, user_id) == 4 && offsetof(ST_ANNOUNCE_DATA, name) == 8
		&& offsetof(ST_ANNOUNCE_DATA, level) == 0x18 && offsetof(ST_ANNOUNCE_DATA, teacherlevel) == 0x1C && offsetof(ST_ANNOUNCE_DATA, profession) == 0x20
		&& offsetof(ST_ANNOUNCE_DATA, title) == 0x24 && offsetof(ST_ANNOUNCE_DATA, content) == 0x44, "");
static_assert(sizeof(ST_TASKDETAILDATA) == 0x10 && offsetof(ST_TASKDETAILDATA, nCompleteNum) == 0x0C, "");
static_assert(sizeof(CBattleLimitSet) == 4 && sizeof(CTutorTypeSet) == 4, "");
static_assert(sizeof(CStudentTypeSet) == 0x18 && offsetof(CStudentTypeSetLayout, m_setType0) == 0 && offsetof(CStudentTypeSetLayout, m_setType1) == 0x0C, "");
static_assert(sizeof(STUDENTTYPE) == 0x1C && offsetof(STUDENTTYPE, nType) == 4 && offsetof(STUDENTTYPE, nUserLevMin) == 8
		&& offsetof(STUDENTTYPE, nUserLevMax) == 0x0C && offsetof(STUDENTTYPE, nRebornTimes) == 0x18, "");
static_assert(sizeof(CDropItemRuleData) == 0x0C && sizeof(CGameSkillData) == 0x0C && sizeof(CGameControlCenterData) == 0x0C
		&& sizeof(CBattleLimitData) == 0x0C && sizeof(CTutorTypeData) == 0x0C, "");
#endif

struct CMembersFakeRecord : public IRecord
{
	CMembersFakeRecord(const int* pRow)						{ memcpy(m_row, pRow, sizeof(m_row)); s_nLive++; }
	virtual ~CMembersFakeRecord()							{ s_nLive--; }
	virtual void	Release()								{ delete this; }
	virtual UINT	LoadUInt(LPCTSTR szField)				{ return strcmp(szField, "id") == 0 ? m_row[0] : 0; }
	virtual int		GetInt(int nIdx)						{ return m_row[nIdx]; }
	virtual void	SetInt(int nIdx, int nData)				{ m_row[nIdx] = nData; }
	virtual DWORD	InsertRecord()							{ m_row[0] = s_idNext++; return m_row[0]; }
	virtual bool	DeleteRecord(bool bFlag)				{ s_nDeleted++; return true; }
	int		m_row[20];
	static int		s_nLive;
	static int		s_nDeleted;
	static DWORD	s_idNext;
};
int		CMembersFakeRecord::s_nLive		= 0;
int		CMembersFakeRecord::s_nDeleted	= 0;
DWORD	CMembersFakeRecord::s_idNext	= 700;

struct CMembersFakeRecordset : public IRecordset
{
	CMembersFakeRecordset(const int (*pRows)[20], int nRows) : m_pRows(pRows), m_nRows(nRows), m_nRow(0), m_nReleased(0)	{}
	virtual IRecord*	CreateNewRecord(DWORD idNewKey)		{ static const int zero[20] = { 0 }; return new CMembersFakeRecord(m_nRow < m_nRows ? m_pRows[m_nRow] : zero); }
	virtual void		Release()							{ m_nReleased++; }
	virtual UINT		LoadUInt(LPCTSTR szField)			{ return strcmp(szField, "group_id") == 0 ? m_pRows[m_nRow][1] : m_pRows[m_nRow][0]; }
	virtual int			GetInt(int nIdx)					{ return m_pRows[m_nRow][nIdx]; }
	virtual UINT		RecordCount()						{ return m_nRows; }
	virtual bool		MoveNext()							{ m_nRow++; return m_nRow < m_nRows; }
	const int (*m_pRows)[20];
	int		m_nRows, m_nRow, m_nReleased;
};
struct CMembersFakeDb : public IDatabase
{
	CMembersFakeDb() : m_nSets(0), m_nQuery(0)		{}
	void	Add(IRecordset* pSet)		{ m_pSet[m_nSets++] = pSet; }
	virtual IRecordset*	CreateNewRecordset(LPCTSTR szSQL, bool bNoEmpty)	{ strcpy(m_szSQL[m_nQuery], szSQL); m_bNoEmpty[m_nQuery] = bNoEmpty; return m_nQuery < m_nSets ? m_pSet[m_nQuery++] : (m_nQuery++, (IRecordset*)NULL); }
	IRecordset*	m_pSet[8];
	int		m_nSets, m_nQuery;
	char	m_szSQL[8][256];
	bool	m_bNoEmpty[8];
};
struct CMembersControlCenter : public CControlCenterData
{
	void	SetLink(IDatabase* pDb, CUser* pOwner)		{ m_pDb = pDb; m_pOwner = pOwner; }
};

TEST_CLASS(MapGroupGroup2MembersTests)
{
public:
	TEST_METHOD(DropRuleGroupPicksTheRuleByItsScaledChance)
	{
		static const int rows[2][20] = { { 1, 7, 1, 0, 111 }, { 2, 7, 2, 10000000, 0, 555 } };
		CMembersFakeRecordset res(rows, 2);
		CMembersFakeDb db;
		db.Add(&res);
		int nLive = CMembersFakeRecord::s_nLive;
		CDropRuleGroup* pGroup = CDropRuleGroup::CreateNew();
		Assert::IsTrue(pGroup->Create(7, &db));
		Assert::AreEqual("SELECT * FROM cq_dropitemrule where group_id=7 order by ruleid", db.m_szSQL[0]);
		Assert::IsTrue(db.m_bNoEmpty[0]);
		Assert::AreEqual(1, res.m_nReleased);
		Assert::AreEqual(nLive + 2, CMembersFakeRecord::s_nLive);
		Assert::AreEqual((OBJID)555, pGroup->GetDropItem(100));
		Assert::AreEqual((OBJID)ID_NONE, pGroup->GetDropItem(0));
		pGroup->Release();
		Assert::AreEqual(nLive, CMembersFakeRecord::s_nLive);
	}

	TEST_METHOD(DropRuleGroupWithoutRowsDropsNothing)
	{
		CMembersFakeRecordset res(NULL, 0);
		CMembersFakeDb db;
		db.Add(&res);
		CDropRuleGroup* pGroup = CDropRuleGroup::CreateNew();
		Assert::IsTrue(pGroup->Create(3, &db));
		Assert::AreEqual((OBJID)ID_NONE, pGroup->GetDropItem(100));
		pGroup->Release();
		CMembersFakeDb dbNone;
		pGroup = CDropRuleGroup::CreateNew();
		Assert::IsTrue(pGroup->Create(4, &dbNone));
		Assert::AreEqual((OBJID)ID_NONE, pGroup->GetDropItem(100));
		pGroup->Release();
	}

	TEST_METHOD(DropRuleMapBuildsOneGroupPerGroupId)
	{
		static const int groups[2][20] = { { 0, 7 }, { 0, 9 } };
		static const int rules7[1][20] = { { 1, 7, 1, 10000000, 0, 0, 321 } };
		static const int rules9[1][20] = { { 2, 9, 1, 10000000, 654 } };
		CMembersFakeRecordset resGroups(groups, 2), res7(rules7, 1), res9(rules9, 1);
		CMembersFakeDb db;
		db.Add(&resGroups);
		db.Add(&res7);
		db.Add(&res9);
		int nLive = CMembersFakeRecord::s_nLive;
		CDropRuleMap* pMap = CDropRuleMap::CreateNew();
		Assert::IsTrue(pMap->Create(&db));
		Assert::AreEqual("SELECT DISTINCT group_id FROM cq_dropitemrule ORDER BY group_id", db.m_szSQL[0]);
		Assert::AreEqual("SELECT * FROM cq_dropitemrule where group_id=7 order by ruleid", db.m_szSQL[1]);
		Assert::AreEqual("SELECT * FROM cq_dropitemrule where group_id=9 order by ruleid", db.m_szSQL[2]);
		Assert::AreEqual((OBJID)321, pMap->GetObjByIndex(7)->GetDropItem(100));
		Assert::AreEqual((OBJID)654, pMap->GetObjByIndex(9)->GetDropItem(100));
		pMap->Release();
		Assert::AreEqual(nLive, CMembersFakeRecord::s_nLive);
	}

	TEST_METHOD(SkillDataReadsItsTypeThroughSkillType)
	{
		static const int types[2][20] = { { 10, 3, 1, 0, 0, 0, 2 }, { 11, 510, 2, 0, 0, 0, 0 } };
		CMembersFakeRecordset resTypes(types, 2);
		CMembersFakeDb db;
		db.Add(&resTypes);
		CSkillType* pTypes = new CSkillType;
		Assert::IsTrue(pTypes->Create(&db));
		g_pSkillType = pTypes;
		int nLive = CMembersFakeRecord::s_nLive;

		static const int skill[1][20] = { { 1, 9, 3, 2, 50 } };
		CMembersFakeRecordset res(skill, 1);
		CSkillData* pSkill = CSkillData::CreateNew();
		Assert::IsTrue(pSkill->Create(&res));
		Assert::AreEqual(50, pSkill->GetInt(SKILLDATA_EXP));
		Assert::AreEqual(1, pSkill->GetInt(SKILLTYPEDATA_OFFSET + SKILLTYPEDATA_SORT));
		Assert::AreEqual(2, pSkill->GetInt(SKILLTYPEDATA_OFFSET + SKILLTYPEDATA_LEVEL));
		pSkill->SetInt(SKILLDATA_EXP, 70);
		Assert::AreEqual(70, pSkill->GetInt(SKILLDATA_EXP));
		pSkill->Release();

		static const int skill2[1][20] = { { 2, 9, 510, 4, 0 } };
		CMembersFakeRecordset res2(skill2, 1);
		pSkill = CSkillData::CreateNew();
		Assert::IsTrue(pSkill->Create(&res2));
		Assert::AreEqual(2, pSkill->GetInt(SKILLTYPEDATA_OFFSET + SKILLTYPEDATA_SORT));
		Assert::AreEqual((OBJID)2, pSkill->GetID());
		pSkill->Release();
		Assert::AreEqual(nLive, CMembersFakeRecord::s_nLive);

		g_pSkillType = NULL;
		pTypes->Release();
	}

	TEST_METHOD(ControlCenterDataAddsFindsAndDeletesByType)
	{
		CMembersFakeRecordset* pDefault = new CMembersFakeRecordset(NULL, 0);
		CMembersFakeDb db;
		db.Add(pDefault);
		int nOwner = 0;
		int nLive = CMembersFakeRecord::s_nLive;
		int nDeleted = CMembersFakeRecord::s_nDeleted;
		CMembersControlCenter* pSet = new CMembersControlCenter;
		Assert::IsNull(pSet->AddData(NULL));
		CONTROLCENTERINFO info = { 9, 0, 1234, { 1, 2, 3, 4 } };
		Assert::IsNull(pSet->AddData(&info));
		pSet->SetLink(&db, (CUser*)&nOwner);
		CGameControlCenterData* pData0 = pSet->AddData(&info);
		Assert::IsNotNull(pData0);
		Assert::AreEqual("SELECT * FROM cq_controlcenter WHERE id=0 LIMIT 1", db.m_szSQL[0]);
		Assert::IsFalse(db.m_bNoEmpty[0]);
		Assert::AreEqual(1234, pData0->GetInt(CONTROLCENTERDATA_ITEMID));
		Assert::AreEqual(4, pData0->GetInt(CONTROLCENTERDATA_DATA3));
		Assert::IsTrue(pData0->GetID() >= 700);
		info.nType = 1;
		info.idItem = 99;
		CGameControlCenterData* pData1 = pSet->AddData(&info);
		Assert::IsTrue(pData1 != pData0);
		info.nType = 0;
		Assert::IsTrue(pSet->AddData(&info) == pData0);
		Assert::AreEqual(1234, pData0->GetInt(CONTROLCENTERDATA_ITEMID));
		Assert::IsTrue(pSet->QueryData(1) == pData1);
		Assert::IsTrue(pSet->DelData(1));
		Assert::AreEqual(nDeleted + 1, CMembersFakeRecord::s_nDeleted);
		Assert::IsNull(pSet->QueryData(1));
		Assert::IsFalse(pSet->DelData(5));
		Assert::AreEqual(nLive + 1, CMembersFakeRecord::s_nLive);
		delete pSet;
		Assert::AreEqual(nLive, CMembersFakeRecord::s_nLive);
	}

	TEST_METHOD(TutorTypesFoundByLevelPlusOne)
	{
		static const int limits[2][20] = { { 1, 3, 5 }, { 2, 4, 6 } };
		CMembersFakeRecordset resLimits(limits, 2);
		CMembersFakeDb db;
		db.Add(&resLimits);
		g_pDb = &db;
		int nLive = CMembersFakeRecord::s_nLive;
		CBattleLimitSet* pLimits = new CBattleLimitSet;
		Assert::IsTrue(pLimits->Create());
		Assert::AreEqual("SELECT * FROM cq_battle_limit_type", db.m_szSQL[0]);
		Assert::AreEqual(4, pLimits->GetBattleLimit(2)->GetInt(BATTLELIMITDATA_TUTOR_LIMIT));
		Assert::AreEqual(5, pLimits->GetBattleLimit(1)->GetInt(BATTLELIMITDATA_FAMILY_BATTLE_LIMIT));
		pLimits->Release();
		Assert::AreEqual(nLive, CMembersFakeRecord::s_nLive);

		static const int tutors[3][20] = { { 1, 20, 1 }, { 2, 40, 2 }, { 3, 60, 3 } };
		CMembersFakeRecordset resTutors(tutors, 3);
		CMembersFakeDb db2;
		db2.Add(&resTutors);
		g_pDb = &db2;
		CTutorTypeSet* pTutors = new CTutorTypeSet;
		Assert::IsTrue(pTutors->Create());
		Assert::AreEqual("SELECT * FROM cq_tutor_type", db2.m_szSQL[0]);
		Assert::AreEqual(20, pTutors->QueryTutorType(0)->GetInt(TUTORTYPEDATA_USER_LEV));
		Assert::AreEqual(40, pTutors->QueryTutorType(1)->GetInt(TUTORTYPEDATA_USER_LEV));
		Assert::AreEqual(60, pTutors->QueryTutorType(7)->GetInt(TUTORTYPEDATA_USER_LEV));
		Assert::AreEqual(2, pTutors->GetTutorType(2)->GetInt(TUTORTYPEDATA_STUDENT_NUM));
		pTutors->Release();
		Assert::AreEqual(nLive, CMembersFakeRecord::s_nLive);
		g_pDb = NULL;
	}

	TEST_METHOD(StudentTypesSplitByType)
	{
		static const int rows[3][20] = { { 1, 1, 0, 1, 10, 5 }, { 2, 2, 0, 11, 20, 6 }, { 3, 1, 1, 5, 9, 7 } };
		CMembersFakeRecordset res(rows, 3);
		CMembersFakeDb db;
		db.Add(&res);
		g_pDb = &db;
		CStudentTypeSet* pSet = new CStudentTypeSet;
		Assert::IsTrue(pSet->Create());
		Assert::AreEqual("SELECT * FROM cq_student_type ORDER BY student_type, student_rank", db.m_szSQL[0]);
		Assert::AreEqual(1, res.m_nReleased);
		Assert::AreEqual(2, pSet->QueryByLev(0, 15)->nRank);
		Assert::AreEqual(6, pSet->QueryByLev(0, 20)->nUplevTime);
		Assert::AreEqual(7, pSet->QueryByLev(1, 5)->nUplevTime);
		Assert::IsNull(pSet->QueryByLev(0, 25));
		Assert::IsNull(pSet->QueryByLev(1, 10));
		Assert::IsNull(pSet->QueryByLev(2, 5));
		Assert::AreEqual(9, pSet->QueryByRank(1, 1)->nUserLevMax);
		Assert::IsNull(pSet->QueryByRank(0, 3));
		pSet->Release();
		g_pDb = NULL;
	}
};
