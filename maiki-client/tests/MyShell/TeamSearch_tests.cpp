#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "TeamSearch.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(TeamSearchMemberInfo) == 0x50, "");
static_assert(offsetof(TeamSearchMemberInfo, id) == 0x10 && offsetof(TeamSearchMemberInfo, ucNobility) == 0x34 && offsetof(TeamSearchMemberInfo, szNobility) == 0x40, "");
static_assert(offsetof(TeamSearchTeamInfo, idLeader) == 0 && offsetof(TeamSearchPlayerInfo, idPlayer) == 0, "");
static_assert(std::is_same<decltype(&CTeamSearch::DelTeam), bool (CTeamSearch::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CTeamSearch::GetTeamAmount), int (CTeamSearch::*)()>::value, "");
static_assert(std::is_same<decltype(&CompareTeamSearchTeam), bool (*)(const TeamSearchTeamInfo*, const TeamSearchTeamInfo*)>::value, "");
static_assert(std::is_base_of<ITeamSearch, CTeamSearch>::value, "");

namespace
{
	TeamSearchTeamInfo* NewTeam(OBJID id, const char* pszName, int nLevel, int n18, int n20, bool bMark)
	{
		TeamSearchTeamInfo* pInfo = new TeamSearchTeamInfo;
		pInfo->idLeader = id;
		pInfo->strName = pszName;
		pInfo->nLevel = nLevel;
		pInfo->nData18 = n18;
		pInfo->nData1C = 0;
		pInfo->nData20 = n20;
		pInfo->bData24 = bMark;
		return pInfo;
	}

	TeamSearchPlayerInfo* NewPlayer(OBJID id, const char* pszName)
	{
		TeamSearchPlayerInfo* pInfo = new TeamSearchPlayerInfo;
		pInfo->idPlayer = id;
		pInfo->strName = pszName;
		pInfo->nLevel = 1;
		pInfo->bExpDouble = false;
		return pInfo;
	}
}

TEST_CLASS(TeamSearchTests)
{
public:
	TEST_METHOD(NewObjectIsEmpty)
	{
		CTeamSearch obj;
		Assert::AreEqual(0, obj.GetTeamAmount());
		Assert::AreEqual(0, obj.GetPlayerAmount());
		Assert::AreEqual(0, obj.GetMemberAmount());
		Assert::AreEqual("", obj.GetApplicantName());
		Assert::AreEqual("", obj.GetInviterName());
		Assert::IsNull(obj.GetTeamByIndex(0));
		Assert::IsNull(obj.FindTeam(1));
		Assert::IsFalse(obj.DelTeam(1));
		Assert::AreEqual((DWORD)0, obj.Reserved2(5));
		Assert::AreEqual((DWORD)0, obj.Reserved11(5));
	}

	TEST_METHOD(AddIgnoresNullAndFindsById)
	{
		CTeamSearch obj;
		obj.AddTeam(NULL);
		obj.AddPlayer(NULL);
		obj.AddMember(NULL);
		Assert::AreEqual(0, obj.GetTeamAmount());
		TeamSearchPlayerInfo* p1 = NewPlayer(10, "a");
		TeamSearchPlayerInfo* p2 = NewPlayer(20, "b");
		obj.AddPlayer(p1);
		obj.AddPlayer(p2);
		Assert::AreEqual(2, obj.GetPlayerAmount());
		Assert::IsTrue(obj.FindPlayer(20) == p2);
		Assert::IsTrue(obj.GetPlayerByIndex(0) == p1);
		Assert::IsNull(obj.GetPlayerByIndex(-1));
		Assert::IsNull(obj.GetPlayerByIndex(2));
		Assert::IsTrue(obj.DelPlayer(10));
		Assert::AreEqual(1, obj.GetPlayerAmount());
		Assert::IsTrue(obj.GetPlayerByIndex(0) == p2);
		obj.ClearPlayer();
		Assert::AreEqual(0, obj.GetPlayerAmount());
	}

	TEST_METHOD(ComparatorOrdersMarkThenLargerKeys)
	{
		TeamSearchTeamInfo* a = NewTeam(1, "a", 10, 1, 1, true);
		TeamSearchTeamInfo* b = NewTeam(2, "b", 99, 9, 9, false);
		Assert::IsTrue(CompareTeamSearchTeam(a, b));
		Assert::IsFalse(CompareTeamSearchTeam(b, a));
		b->bData24 = true;
		Assert::IsTrue(CompareTeamSearchTeam(b, a));
		b->nLevel = 10;
		Assert::IsTrue(CompareTeamSearchTeam(b, a));
		b->nData18 = 1;
		Assert::IsTrue(CompareTeamSearchTeam(b, a));
		b->nData20 = 1;
		Assert::IsFalse(CompareTeamSearchTeam(b, a));
		Assert::IsFalse(CompareTeamSearchTeam(a, b));
		a->nLevel = -1;
		Assert::IsTrue(CompareTeamSearchTeam(b, a));
		delete a;
		delete b;
	}

	TEST_METHOD(UpdateAddsAndSortsOrCopies)
	{
		CTeamSearch obj;
		obj.UpdateTeam(NULL);
		obj.UpdateTeam(NewTeam(1, "low", 5, 0, 0, false));
		obj.UpdateTeam(NewTeam(2, "high", 50, 0, 0, false));
		obj.UpdateTeam(NewTeam(3, "marked", 1, 0, 0, true));
		Assert::AreEqual(3, obj.GetTeamAmount());
		Assert::AreEqual((DWORD)3, (DWORD)obj.GetTeamByIndex(0)->idLeader);
		Assert::AreEqual((DWORD)2, (DWORD)obj.GetTeamByIndex(1)->idLeader);
		Assert::AreEqual((DWORD)1, (DWORD)obj.GetTeamByIndex(2)->idLeader);

		TeamSearchTeamInfo* pNew = NewTeam(1, "renamed", 70, 4, 6, true);
		obj.UpdateTeam(pNew);
		Assert::AreEqual(3, obj.GetTeamAmount());
		TeamSearchTeamInfo* pTeam = obj.FindTeam(1);
		Assert::IsTrue(pTeam != pNew);
		Assert::AreEqual(std::string("renamed"), pTeam->strName);
		Assert::AreEqual(70, pTeam->nLevel);
		Assert::AreEqual(4, pTeam->nData18);
		Assert::AreEqual(6, pTeam->nData20);
		Assert::IsTrue(pTeam->bData24);
		Assert::IsTrue(obj.GetTeamByIndex(2) == pTeam);
		delete pNew;

		Assert::IsTrue(obj.DelTeam(2));
		Assert::AreEqual(2, obj.GetTeamAmount());
		obj.SortTeam();
		Assert::IsTrue(obj.GetTeamByIndex(0) == pTeam);
		obj.ClearTeam();
		Assert::AreEqual(0, obj.GetTeamAmount());
	}

	TEST_METHOD(MembersAndNames)
	{
		CTeamSearch obj;
		TeamSearchMemberInfo* pMember = new TeamSearchMemberInfo;
		pMember->id = 7;
		obj.AddMember(pMember);
		Assert::AreEqual(1, obj.GetMemberAmount());
		Assert::IsTrue(obj.GetMemberByIndex(0) == pMember);
		Assert::IsNull(obj.GetMemberByIndex(1));
		obj.ClearMember();
		Assert::AreEqual(0, obj.GetMemberAmount());

		obj.SetApplicantName("Applicant");
		obj.SetInviterName("Inviter");
		Assert::AreEqual("Applicant", obj.GetApplicantName());
		Assert::AreEqual("Inviter", obj.GetInviterName());
	}

	TEST_METHOD(QueryAnswersTheOneInstance)
	{
		ITeamSearch* p1 = TeamSearchQuery();
		Assert::IsNotNull(p1);
		Assert::IsTrue(p1 == TeamSearchQuery());
		Assert::IsTrue(p1 == CTeamSearch::GetInstance());
	}
};
