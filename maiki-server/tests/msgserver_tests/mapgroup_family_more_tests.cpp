#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <map>
#include <string>
#include "CppUnitTest.h"

#define	private		public
#define	protected	public
#include "Family.h"
#include "FamilyMgr.h"
#undef	private
#undef	protected

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(FamilyMemberMapTests)
{
public:
	TEST_METHOD(AddMemberKeepsTheFirstEntry)
	{
		CFamily family;
		Assert::IsTrue(family.AddMember(101, "Alpha", FAMILY_MBRANK_LEADER));
		Assert::IsTrue(family.AddMember(101, "Other", FAMILY_MBRANK_MATE));
		MK_FAMILY_MEMBER info;
		Assert::IsTrue(family.QueryMember(101, &info));
		Assert::AreEqual(std::string("Alpha"), std::string(info.szName));
		Assert::AreEqual(FAMILY_MBRANK_LEADER, info.nRank);
		Assert::AreEqual(1, family.GetMemberAmount(false));
	}
	TEST_METHOD(MateRankCountsAndTests)
	{
		CFamily family;
		family.AddMember(101, "Alpha", FAMILY_MBRANK_LEADER);
		family.AddMember(202, "Beta", FAMILY_MBRANK_MATE);
		Assert::AreEqual(2, family.GetMemberAmount(false));
		Assert::AreEqual(1, family.GetMemberAmount(true));
		Assert::IsTrue(family.IsMateMember(202));
		Assert::IsFalse(family.IsMateMember(101));
		Assert::IsTrue(family.IsNormalMember(101));
		Assert::IsFalse(family.IsNormalMember(303));
		Assert::IsTrue(family.IsMateMemberByName("Beta"));
		Assert::IsTrue(family.IsNormalMemberByName("Alpha"));
		Assert::IsFalse(family.IsNormalMemberByName("alpha"));
		Assert::IsTrue(family.IsMember(202));
	}
	TEST_METHOD(QueryByNameAndDelete)
	{
		CFamily family;
		family.AddMember(101, "Alpha", FAMILY_MBRANK_LEADER);
		family.AddMember(202, "Beta", FAMILY_MBRANK_MATE);
		MK_FAMILY_MEMBER info;
		Assert::AreEqual((OBJID)202, family.QueryMemberByName("Beta", &info));
		Assert::AreEqual(FAMILY_MBRANK_MATE, info.nRank);
		Assert::AreEqual((OBJID)ID_NONE, family.QueryMemberByName("", NULL));
		Assert::IsTrue(family.DelMember(202));
		Assert::IsFalse(family.DelMember(202));
		Assert::IsFalse(family.QueryMember(202, NULL));
		Assert::AreEqual(1, family.GetMemberAmount(false));
	}
};

struct CFamilyTestRecord : public IRecord
{
	CFamilyTestRecord() : m_i64Money(0)					{}
	virtual void	Release()							{ delete this; }
	virtual UINT	LoadUInt(LPCTSTR szField)			{ return 1; }
	virtual __int64	GetInt64(int nIdx)					{ return m_i64Money; }
	virtual void	SetInt64(int nIdx, __int64 i64Data)	{ m_i64Money = i64Data; }
	virtual bool	UpdateRecord(bool bFlag)			{ return true; }
	__int64			m_i64Money;
};
struct CFamilyTestRecordset : public IRecordset
{
	virtual IRecord*	CreateNewRecord(DWORD idNewKey)	{ return new CFamilyTestRecord; }
	virtual void		Release()						{}
};

TEST_CLASS(FamilyMoneyTests)
{
public:
	TEST_METHOD(AFeeLowersTheFund)
	{
		CFamily family;
		CFamilyTestRecordset res;
		family.m_pData = CFamilyData::CreateNew();
		family.m_pData->Create(&res);
		family.m_pData->SetInt64(FAMILYDATA_MONEY, 5000000);
		__int64 nCost = 1000000;
		family.AddMoney(-nCost, false, false);
		Assert::AreEqual((long long)4000000, (long long)family.GetMoney());
		family.AddMoney(-9000000, false, false);
		Assert::AreEqual((long long)0, (long long)family.GetMoney());
		Assert::AreEqual(700, family.AddMoneyLimit(700, false, false));
		Assert::AreEqual((long long)700, (long long)family.GetMoney());
		family.m_pData->Release();
		family.m_pData = NULL;
	}
};

TEST_CLASS(FamilyLeaveTimesTests)
{
public:
	TEST_METHOD(CountsPerUser)
	{
		CFamilyMgr* pMgr = CFamilyMgr::CreateNew(4);
		Assert::AreEqual(0, pMgr->GetLeaveTimes(101));
		pMgr->AddLeaveTimes(101);
		Assert::AreEqual(1, pMgr->GetLeaveTimes(101));
		pMgr->AddLeaveTimes(101);
		Assert::AreEqual(2, pMgr->GetLeaveTimes(101));
		Assert::AreEqual(0, pMgr->GetLeaveTimes(202));
		pMgr->Release();
	}
};
