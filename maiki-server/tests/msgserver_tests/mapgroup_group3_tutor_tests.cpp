#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <vector>
#include <map>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "TutorexpManager.h"
#include "UserWeaponSkill.h"
#include "Tutor.h"
#include "TutorData.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

extern IDatabase*	g_pDb;

#ifdef	NDEBUG
struct CTutorDataLayout : CTutorData { using CTutorData::m_Info; };
struct CTutorexpManagerLayout : CTutorexpManager { using CTutorexpManager::m_setTutorexp; };
static_assert(sizeof(TutorInfoStruct) == 0x34 && offsetof(TutorInfoStruct, idUser) == 0x04 && offsetof(TutorInfoStruct, idTutor) == 0x08
		&& offsetof(TutorInfoStruct, szUserName) == 0x0C && offsetof(TutorInfoStruct, szTutorName) == 0x1C
		&& offsetof(TutorInfoStruct, dwBetrayalFlag) == 0x2C && offsetof(TutorInfoStruct, dwJoinDate) == 0x30, "");
static_assert(sizeof(CTutorData) == 0x3C && offsetof(CTutorDataLayout, m_Info) == 0x08 && sizeof(CTutor) == 0x3C, "");
static_assert(sizeof(TUTOREXP_INFO) == 0x10 && offsetof(TUTOREXP_INFO, pData) == 0 && offsetof(TUTOREXP_INFO, setUser) == 4, "");
static_assert(offsetof(CTutorexpManagerLayout, m_setTutorexp) == 0, "");
static_assert(sizeof(TUTOREXP_USERDATA) == 8 && offsetof(TUTOREXP_USERDATA, nPart2) == 4, "");
static_assert(sizeof(TUTOREXP_ST) == 8 && offsetof(TUTOREXP_ST, nTutorLev) == 4, "");
static_assert(sizeof(UserWeaponSkillInfoStruct) == 0x18 && offsetof(UserWeaponSkillInfoStruct, nType) == 0x08
		&& offsetof(UserWeaponSkillInfoStruct, ucLevel) == 0x0C && offsetof(UserWeaponSkillInfoStruct, nExp) == 0x10
		&& offsetof(UserWeaponSkillInfoStruct, ucOldLev) == 0x14, "");
#endif

struct CTutorFakeRecord : public IRecord
{
	CTutorFakeRecord()		{ memset(m_nIdx, 0, sizeof(m_nIdx)); m_nType = m_nLevel = m_nExp = m_nOldLev = m_nUnlearn = m_idOwner = m_id = 0;
							  m_nUpdate = m_nRelease = m_nInsert = m_nClear = 0; m_idKey = 0; m_idInsert = 0; }
	virtual void	Release()								{ m_nRelease++; s_nReleased++; }
	virtual DWORD	InsertRecord()							{ m_nInsert++; return m_idInsert; }
	virtual bool	UpdateRecord(bool bFlag)				{ m_nUpdate++; return true; }
	virtual int		LoadInt(LPCTSTR szField)				{ return *Field(szField); }
	virtual void	SetInt(LPCTSTR szField, int nData)		{ *Field(szField) = nData; }
	virtual UINT	LoadUInt(LPCTSTR szField)				{ if(strcmp(szField, "tutor_id") == 0) return m_idKey; return *Field(szField); }
	virtual void	SetUInt(LPCTSTR szField, UINT nData)	{ *Field(szField) = nData; }
	virtual int		GetInt(int nIdx)						{ return m_nIdx[nIdx]; }
	virtual void	SetInt(int nIdx, int nData)				{ m_nIdx[nIdx] = nData; }
	virtual void	ClearUpdateFlags()						{ m_nClear++; }
	int*	Field(LPCTSTR sz)	{ if(!strcmp(sz, "type")) return &m_nType; if(!strcmp(sz, "level")) return &m_nLevel; if(!strcmp(sz, "exp")) return &m_nExp;
								  if(!strcmp(sz, "old_level")) return &m_nOldLev; if(!strcmp(sz, "unlearn")) return &m_nUnlearn;
								  if(!strcmp(sz, "owner_id")) return &m_idOwner; return &m_id; }
	int		m_nType, m_nLevel, m_nExp, m_nOldLev, m_nUnlearn, m_idOwner, m_id;
	int		m_nIdx[8];
	DWORD	m_idKey, m_idInsert;
	int		m_nUpdate, m_nRelease, m_nInsert, m_nClear;
	static int	s_nReleased;
};
int	CTutorFakeRecord::s_nReleased = 0;

struct CTutorFakeRecordset : public IRecordset
{
	CTutorFakeRecordset(CTutorFakeRecord* pRecord) : m_pRecord(pRecord), m_nReleased(0), m_idAsked(0)		{}
	virtual IRecord*	CreateNewRecord(DWORD idNewKey)		{ m_idAsked = idNewKey; return m_pRecord; }
	virtual void		Release()							{ m_nReleased++; }
	CTutorFakeRecord*	m_pRecord;
	int		m_nReleased;
	DWORD	m_idAsked;
};

struct CTutorFakeDb : public IDatabase
{
	CTutorFakeDb() : m_nSets(0), m_nQuery(0)		{}
	void	Add(IRecordset* pSet)		{ m_pSet[m_nSets++] = pSet; }
	virtual IRecordset*	CreateNewRecordset(LPCTSTR szSQL, bool bNoEmpty)	{ strcpy(m_szSQL[m_nQuery], szSQL); m_bNoEmpty[m_nQuery] = bNoEmpty; return m_nQuery < m_nSets ? m_pSet[m_nQuery++] : (m_nQuery++, (IRecordset*)NULL); }
	IRecordset*	m_pSet[8];
	int		m_nSets, m_nQuery;
	char	m_szSQL[8][256];
	bool	m_bNoEmpty[8];
};

TEST_CLASS(MapGroupGroup3TutorTests)
{
public:
	TEST_METHOD(TutorexpRefCountsUsersAndReleasesWithTheLast)
	{
		CTutorFakeRecord rec;	rec.m_idKey = 9001;
		CTutorFakeRecordset set(&rec);
		CTutorFakeDb db;	db.Add(&set);
		IDatabase* pOld = g_pDb;	g_pDb = &db;
		{
			CTutorexpManager mgr;
			Assert::IsNull((void*)mgr.QueryTutorexp(9001));
			CTutorexpData* pData = mgr.AddTutorexpRef(501, 9001);
			Assert::IsNotNull((void*)pData);
			Assert::AreEqual(std::string("SELECT * FROM cq_tutorexp WHERE tutor_id=9001"), std::string(db.m_szSQL[0]));
			Assert::IsTrue(db.m_bNoEmpty[0]);
			Assert::AreEqual(1, set.m_nReleased);
			Assert::AreEqual((DWORD)9001, (DWORD)pData->GetID());
			Assert::IsTrue(mgr.AddTutorexpRef(502, 9001) == pData);
			Assert::IsTrue(mgr.AddTutorexpRef(502, 9001) == pData);
			Assert::AreEqual(1, db.m_nQuery);
			Assert::IsTrue(mgr.QueryTutorexp(9001) == pData);
			mgr.ReleaseTutorexpRef(501, 9001);
			Assert::IsTrue(mgr.QueryTutorexp(9001) == pData);
			Assert::AreEqual(0, rec.m_nRelease);
			mgr.ReleaseTutorexpRef(777, 9001);
			Assert::IsTrue(mgr.QueryTutorexp(9001) == pData);
			mgr.ReleaseTutorexpRef(502, 9001);
			Assert::IsNull((void*)mgr.QueryTutorexp(9001));
			Assert::AreEqual(1, rec.m_nRelease);
		}
		g_pDb = pOld;
	}

	TEST_METHOD(CreateTutorexpInsertsANewRow)
	{
		CTutorFakeRecord rec;	rec.m_idKey = 0;	rec.m_idInsert = 9002;
		CTutorFakeRecordset set(&rec);
		CTutorFakeDb db;	db.Add(&set);
		IDatabase* pOld = g_pDb;	g_pDb = &db;
		{
			CTutorexpManager mgr;
			TUTOREXP_ST st = { 9002, 55 };
			CTutorexpData* pData = mgr.CreateTutorexp(&st);
			Assert::IsNotNull((void*)pData);
			Assert::AreEqual(std::string("SELECT * FROM cq_tutorexp WHERE tutor_id=9002 LIMIT 1"), std::string(db.m_szSQL[0]));
			Assert::IsFalse(db.m_bNoEmpty[0]);
			Assert::AreEqual(9002, rec.m_nIdx[TUTOREXPDATA_ID]);
			Assert::AreEqual(55, rec.m_nIdx[TUTOREXPDATA_TUTOR_LEV]);
			Assert::AreEqual(1, rec.m_nInsert);
			Assert::IsTrue(mgr.QueryTutorexp(9002) == pData);
			mgr.ReleaseTutorexpRef(9002, 9002);
			Assert::IsNull((void*)mgr.QueryTutorexp(9002));
			Assert::AreEqual(1, rec.m_nRelease);
		}
		g_pDb = pOld;
	}

	TEST_METHOD(UsersMapKeepsTwoValues)
	{
		Assert::IsNull((void*)CTutorexpManager::QueryUserData(880001));
		CTutorexpManager::SetUserData0(5, 880001);
		TUTOREXP_USERDATA* p = CTutorexpManager::QueryUserData(880001);
		Assert::IsNotNull((void*)p);
		Assert::AreEqual(5, p->nPart1);		Assert::AreEqual(0, p->nPart2);
		CTutorexpManager::SetUserData1(9, 880001);
		Assert::AreEqual(5, p->nPart1);		Assert::AreEqual(9, p->nPart2);
		CTutorexpManager::SetUserData0(6, 880001);
		Assert::AreEqual(6, p->nPart1);		Assert::AreEqual(0, p->nPart2);
		CTutorexpManager::SetUserData1(3, 880002);
		TUTOREXP_USERDATA* p2 = CTutorexpManager::QueryUserData(880002);
		Assert::IsNotNull((void*)p2);
		Assert::AreEqual(0, p2->nPart1);	Assert::AreEqual(3, p2->nPart2);
	}

	TEST_METHOD(WeaponSkillLoadsByNameAndRefusesArrows)
	{
#ifndef	NDEBUG
		return;
#endif
		CTutorFakeRecord rec;	rec.m_id = 31;	rec.m_idOwner = 1000020;	rec.m_nType = 410;	rec.m_nLevel = 7;	rec.m_nExp = 1234;	rec.m_nOldLev = 2;
		CTutorFakeRecordset set(&rec);
		CUserWeaponSkill* pSkill = CUserWeaponSkill::CreateNew(&set);
		Assert::IsNotNull((void*)pSkill);
		Assert::AreEqual((DWORD)NEWKEY_NONE, set.m_idAsked);
		Assert::AreEqual((OBJID)31, pSkill->GetID());
		Assert::AreEqual((OBJID)1000020, pSkill->GetOwnerID());
		Assert::AreEqual(410, pSkill->GetType());
		Assert::AreEqual(7, pSkill->GetLevel());
		Assert::AreEqual(1234, pSkill->GetExp());
		Assert::AreEqual(2, pSkill->GetOldLev());
		pSkill->SetLevel(8, TRUE);
		Assert::AreEqual(8, rec.m_nLevel);		Assert::AreEqual(1, rec.m_nUpdate);
		pSkill->SetExp(99);
		Assert::AreEqual(99, rec.m_nExp);		Assert::AreEqual(1, rec.m_nUpdate);
		pSkill->ReleaseByOwner();
		Assert::AreEqual(2, rec.m_nUpdate);		Assert::AreEqual(1, rec.m_nRelease);

		CTutorFakeRecord arrow;	arrow.m_id = 32;	arrow.m_nType = 50;
		CTutorFakeRecordset set2(&arrow);
		Assert::IsNull((void*)CUserWeaponSkill::CreateNew(&set2));
		Assert::AreEqual(1, arrow.m_nUpdate);	Assert::AreEqual(1, arrow.m_nRelease);
	}

	TEST_METHOD(WeaponSkillInsertsANewRecord)
	{
		CTutorFakeRecord rec;	rec.m_idInsert = 77;	rec.m_nUnlearn = 5;
		CTutorFakeRecordset def(&rec);
		UserWeaponSkillInfoStruct info = { 0, 1000021, 420, 3, 600, 1 };
		CUserWeaponSkill* pSkill = CUserWeaponSkill::InsertNewRecord(&info, &def, ID_NONE);
		Assert::IsNotNull((void*)pSkill);
		Assert::AreEqual(420, rec.m_nType);		Assert::AreEqual(3, rec.m_nLevel);	Assert::AreEqual(600, rec.m_nExp);
		Assert::AreEqual(1000021, rec.m_idOwner);	Assert::AreEqual(0, rec.m_nUnlearn);	Assert::AreEqual(1, rec.m_nOldLev);
		Assert::AreEqual(1, rec.m_nInsert);		Assert::AreEqual((OBJID)77, info.id);	Assert::AreEqual((OBJID)77, pSkill->GetID());
		pSkill->ReleaseByOwner();

		CTutorFakeRecord rec2;
		CTutorFakeRecordset def2(&rec2);
		UserWeaponSkillInfoStruct info2 = { 88, 1000022, 430, 4, 700, 2 };
		CUserWeaponSkill* pSkill2 = CUserWeaponSkill::CreateNew(&info2, &def2);
		Assert::IsNotNull((void*)pSkill2);
		Assert::AreEqual((DWORD)88, def2.m_idAsked);
		Assert::AreEqual(430, rec2.m_nType);	Assert::AreEqual(4, rec2.m_nLevel);	Assert::AreEqual(2, rec2.m_nOldLev);
		Assert::AreEqual(1, rec2.m_nClear);		Assert::AreEqual(0, rec2.m_nInsert);
		Assert::AreEqual(700, pSkill2->GetExp());
		pSkill2->ReleaseByOwner();
	}
};
