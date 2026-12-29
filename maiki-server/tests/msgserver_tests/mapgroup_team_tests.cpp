#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include "CppUnitTest.h"

#define	private		public
#define	protected	public
#include "MapGroup.h"
#include "User.h"
#include "Team.h"
#include "TeamShape.h"
#undef	private
#undef	protected

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

extern const POINT	g_ptTeamShape0[MAX_DIR];
extern const POINT	g_ptTeamShape1[MAX_DIR];
extern const POINT	g_ptTeamShape2[MAX_DIR];
extern const POINT	g_ptTeamShape3[MAX_DIR];
extern const POINT	g_ptTeamShape4[MAX_DIR];
extern const POINT	g_ptTeamShape5[MAX_DIR];
extern const POINT	g_ptTeamShape6[MAX_DIR];

namespace
{
	void AssertTable(const POINT* pTable, const int* pExpect)
	{
		for(int i = 0; i < MAX_DIR; i++)
		{
			Assert::AreEqual(pExpect[i*2], (int)pTable[i].x);
			Assert::AreEqual(pExpect[i*2+1], (int)pTable[i].y);
		}
	}
}

TEST_CLASS(CoreTeamTests)
{
public:
	TEST_METHOD(FormationPointTablesHoldTheImagesDwords)
	{
		static const int t0[] = { 0,0, 0,0, 0,0, 0,0, 0,0, 0,0, 0,0, 0,0 };
		static const int t1[] = { -1,-2, 0,-2, 2,-1, 2,0, 1,2, 0,2, -2,1, -2,0 };
		static const int t2[] = { 1,-2, 2,0, 2,1, 0,2, -1,2, -2,0, -2,-1, 0,-2 };
		static const int t3[] = { -1,-4, 2,-3, 4,-1, 3,2, 1,4, -2,3, -4,1, -3,-2 };
		static const int t4[] = { 1,-4, 3,-2, 4,1, 2,0, -1,4, -3,2, -4,-1, -2,-3 };
		static const int t5[] = { 0,-2, 2,-2, 2,0, 2,2, -2,0, -2,2, 0,-2, -2,-2 };
		static const int t6[] = { 0,-3, 2,-2, 3,0, 2,2, 0,3, -2,2, -3,0, -2,-2 };
		AssertTable(g_ptTeamShape0, t0);
		AssertTable(g_ptTeamShape1, t1);
		AssertTable(g_ptTeamShape2, t2);
		AssertTable(g_ptTeamShape3, t3);
		AssertTable(g_ptTeamShape4, t4);
		AssertTable(g_ptTeamShape5, t5);
		AssertTable(g_ptTeamShape6, t6);
	}
	TEST_METHOD(ConstructorSetsTheTeamXPDefaults)
	{
		CTeam team(4);
		Assert::AreEqual((int)4, (int)team.m_idProcess);
		Assert::AreEqual(1, team.m_nTeamXPUseLevel);
		Assert::AreEqual(0, team.m_nTeamXPLevel);
		Assert::AreEqual(0, team.m_nTeamXPNewLevel);
		Assert::AreEqual(0, team.m_nTeamXPUseCount);
		Assert::AreEqual(0, team.m_nChangMapCounts);
		Assert::AreEqual(0, team.m_nTeamXPKillMonsterAmount);
		Assert::AreEqual((DWORD)0, team.m_nMsgTeamXpStampTimes);
		Assert::IsTrue(team.m_i64XpShareExpTotal == 0);
		Assert::AreEqual(3600, team.m_tGuidingTime.GetInterval());
	}
	TEST_METHOD(InitClosesEveryAccessButTheTeam)
	{
		CTeam team(4);
		team.m_fClosed = true;
		team.m_setIdUser.push_back(7);
		team.m_TeamShapeSetIdUser.push_back(7);
		team.Destroy();
		Assert::IsFalse(team.m_fClosed);
		Assert::IsTrue(team.m_bCloseMoney && team.m_bCloseItem && team.m_bCloseGemAccess);
		Assert::IsTrue(team.m_bCloseEudemonAccess && team.m_bCloseEquipAccess && team.m_bCloseAutoInvite);
		Assert::AreEqual((OBJID)0, team.m_idLeader);
		Assert::AreEqual(1, team.m_nTeamXPPercent);
		Assert::AreEqual(6, team.m_tTeamXPStep.GetInterval());
		Assert::AreEqual(0, team.m_tTeamXPHold.GetInterval());
		Assert::IsTrue(team.m_bNearLeader);
		Assert::AreEqual((size_t)0, team.m_setIdUser.size());
		Assert::AreEqual((size_t)0, team.m_TeamShapeSetIdUser.size());
	}
	TEST_METHOD(GetMemberByIndexReturnsNoneOutsideTheIds)
	{
		CTeam team(4);
		team.m_setIdUser.push_back(1001);
		team.m_setIdUser.push_back(1002);
		Assert::AreEqual((OBJID)1001, team.GetMemberByIndex(0));
		Assert::AreEqual((OBJID)1002, team.GetMemberByIndex(1));
		Assert::AreEqual((OBJID)0, team.GetMemberByIndex(2));
		Assert::AreEqual((OBJID)0, team.GetMemberByIndex(-1));
	}
	TEST_METHOD(TheMemberAmountIsTheLiveLinksCount)
	{
		CTeam team(4);
		team.m_setIdUser.push_back(1001);
		Assert::AreEqual(0, team.GetMemberAmount());
		Assert::IsFalse(team.IsTeamMember(1001));
	}
	TEST_METHOD(GetInfoCarriesFiveByteFlags)
	{
		Assert::AreEqual((size_t)0x24, sizeof(TeamInfoStruct));
		Assert::AreEqual((size_t)0x1C, offsetof(TeamInfoStruct, bCloseMoney));
		Assert::AreEqual((size_t)0x20, offsetof(TeamInfoStruct, bCloseAutoInvite));
		CTeam team(4);
		team.m_id = 77;
		team.m_idLeader = 1001;
		team.m_setIdUser.push_back(1001);
		team.m_setIdUser.push_back(1002);
		team.m_bCloseMoney = true;	team.m_bCloseItem = false;	team.m_bCloseEudemonAccess = true;
		team.m_bCloseEquipAccess = false;	team.m_bCloseAutoInvite = true;
		TeamInfoStruct info;
		memset(&info, 0xCC, sizeof(info));
		team.GetInfo(&info);
		Assert::AreEqual((OBJID)77, info.id);
		Assert::AreEqual((OBJID)1001, info.idLeader);
		Assert::AreEqual((OBJID)1001, info.setMember[0]);
		Assert::AreEqual((OBJID)1002, info.setMember[1]);
		Assert::AreEqual((OBJID)0, info.setMember[2]);
		Assert::IsTrue(info.bCloseMoney);
		Assert::IsFalse(info.bCloseItem);
		Assert::IsTrue(info.bCloseEudemonAccess);
		Assert::IsFalse(info.bCloseEquipAccess);
		Assert::IsTrue(info.bCloseAutoInvite);
		const BYTE* p = (const BYTE*)&info;
		for(int i = 0x21; i < 0x24; i++)
			Assert::AreEqual((BYTE)0, p[i]);
	}
	TEST_METHOD(TeamXPSetLookupsInRange)
	{
		CTeam team(4);
		team.m_TeamShapeSetIdUser.push_back(1001);
		team.m_TeamShapeSetIdUser.push_back(1002);
		team.m_TeamShapeSetIdUser.push_back(1003);
		Assert::AreEqual(3, team.GetTeamXPMemberAmount());
		Assert::AreEqual(0, team.GetTeamXPMemberIndex(1001));
		Assert::AreEqual(2, team.GetTeamXPMemberIndex(1003));
		Assert::AreEqual(-1, team.GetTeamXPMemberIndex(1004));
		Assert::AreEqual((OBJID)1002, team.GetTeamXPMemberByIndex(1));
	}
	TEST_METHOD(SetTeamXPPercentClampsForTheLeaderOnly)
	{
		CTeam team(4);
		team.m_idLeader = 1001;
		team.m_nTeamXPPercent = 40;
		team.SetTeamXPPercent(1002, 90);
		Assert::AreEqual(40, team.m_nTeamXPPercent);
		team.SetTeamXPPercent(1001, 150);
		Assert::AreEqual(100, team.m_nTeamXPPercent);
		team.SetTeamXPPercent(1001, -5);
		Assert::AreEqual(0, team.m_nTeamXPPercent);
		team.SetTeamXPPercent(1001, 55);
		Assert::AreEqual(55, team.m_nTeamXPPercent);
	}
};
