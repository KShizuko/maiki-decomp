#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "SynWarMgr.h"
#include "MapGroup.h"
#include "RoleManager.h"

struct CSynWarFakeRoleMgr : public IRoleManager
{
	CSynWarFakeRoleMgr() : m_pSet(CRoleSet::CreateNew(false))	{}
	~CSynWarFakeRoleMgr()								{ m_pSet->Release(); }
	virtual void		Release()						{}
	virtual void		OnTimer(time_t, int*)			{}
	virtual IRole*		QueryRole(OBJID)				{ return NULL; }
	virtual IRole*		QueryRole(CNetMsg*, OBJID)		{ return NULL; }
	virtual CRoleSet*	QuerySet()						{ return m_pSet; }
	virtual CNpc*		QueryDynNpcByRecordID(OBJID)	{ return NULL; }
	virtual void		BroadcastMsg(CNetMsg*, CUser*)	{}
	virtual void		BroadcastMsg(LPCTSTR, CUser*)	{}
	virtual void		BroadcastMapGroupMsg(CNetMsg*, CUser*)	{}
	virtual void		BroadcastMapGroupMsg(LPCTSTR, CUser*)	{}
	virtual void		SaveAll()						{}
	virtual bool		LoadAllPet()					{ return false; }
	virtual int			CountAllNpc(OBJID)				{ return 0; }
	virtual int			CountFurnitureNpc(OBJID)		{ return 0; }
	virtual int			CountNpcByName(OBJID, LPCTSTR)	{ return 0; }
	virtual int			CountNpcByType(OBJID, int)		{ return 0; }
	virtual int			CountMonsterByName(OBJID, LPCTSTR)	{ return 0; }
	virtual int			CountMonsterByGenID(OBJID, OBJID)	{ return 0; }
	CRoleSet*	m_pSet;
};
extern IRoleManager*	g_pRoleManager;

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct CSynWarMgrTest : CSynWarMgr
{
	using CSynWarMgr::m_nStatus;
	using CSynWarMgr::m_vecBattleLev;
	using CSynWarMgr::m_vecSort;
	using CSynWarMgr::m_setSortSent;
	using CSynWarMgr::m_setWarSyn;
	using CSynWarMgr::AddBattleLev;
	using CSynWarMgr::SendKillSort;
	using CSynWarMgr::IsKillSortChanged;
	using CSynWarMgr::AddWarSyn;
	using CSynWarMgr::GetWarSynByIndex;
	using CSynWarMgr::IsUserAwarded;
	using CSynWarMgr::SetUserAwarded;
};

TEST_CLASS(CoreSynWarMgrTests)
{
public:
	TEST_METHOD(WarTimeIsStatusOneOrTwo)
	{
		CSynWarMgrTest mgr;
		Assert::IsFalse(mgr.IsWarTime());
		mgr.m_nStatus = 1;		Assert::IsTrue(mgr.IsWarTime());
		mgr.m_nStatus = 2;		Assert::IsTrue(mgr.IsWarTime());
		mgr.m_nStatus = 3;		Assert::IsFalse(mgr.IsWarTime());
	}

	TEST_METHOD(BattleLevSortedAndCappedAtTen)
	{
		CSynWarMgrTest mgr;
		mgr.AddBattleLev(1, 100, 50);
		mgr.AddBattleLev(2, 100, 70);
		mgr.AddBattleLev(3, 200, 50);
		mgr.AddBattleLev(4, 200, 10);
		Assert::AreEqual(4, (int)mgr.m_vecBattleLev.size());
		Assert::AreEqual((OBJID)2, mgr.m_vecBattleLev[0].idUser);
		Assert::AreEqual((OBJID)1, mgr.m_vecBattleLev[1].idUser);
		Assert::AreEqual((OBJID)3, mgr.m_vecBattleLev[2].idUser);
		Assert::AreEqual((OBJID)4, mgr.m_vecBattleLev[3].idUser);

		for(int i = 0; i < 6; i++)
			mgr.AddBattleLev(10 + i, 300, 5);
		Assert::AreEqual(10, (int)mgr.m_vecBattleLev.size());
		mgr.AddBattleLev(20, 300, 5);
		Assert::AreEqual(10, (int)mgr.m_vecBattleLev.size());
		Assert::AreEqual((OBJID)15, mgr.m_vecBattleLev[9].idUser);
		mgr.AddBattleLev(21, 300, 60);
		Assert::AreEqual(10, (int)mgr.m_vecBattleLev.size());
		Assert::AreEqual((OBJID)21, mgr.m_vecBattleLev[1].idUser);
		Assert::AreEqual((OBJID)14, mgr.m_vecBattleLev[9].idUser);
		Assert::AreEqual(60, mgr.m_vecBattleLev[1].nBattleLev);
	}

	TEST_METHOD(KillSortSentIdsAndChangeTest)
	{
		CSynWarMgrTest mgr;
		Assert::IsFalse(mgr.IsKillSortChanged());
		MK_SYNWAR_SORT a = { 7, 3, "" }, b = { 8, 1, "" };
		mgr.m_vecSort.push_back(a);
		mgr.m_vecSort.push_back(b);
		Assert::IsTrue(mgr.IsKillSortChanged());
		CSynWarFakeRoleMgr fakeRoles;
		IRoleManager* pOldRoles = g_pRoleManager;
		g_pRoleManager = &fakeRoles;
		mgr.SendKillSort();
		g_pRoleManager = pOldRoles;
		Assert::AreEqual(2, (int)mgr.m_setSortSent.size());
		Assert::AreEqual((OBJID)7, mgr.m_setSortSent[0]);
		Assert::IsFalse(mgr.IsKillSortChanged());
		std::swap(mgr.m_vecSort[0], mgr.m_vecSort[1]);
		Assert::IsTrue(mgr.IsKillSortChanged());
	}

	TEST_METHOD(WarSynAddedOnce)
	{
		CSynWarMgrTest mgr;
		mgr.AddWarSyn(5, "AAA");
		mgr.AddWarSyn(5, "BBB");
		mgr.AddWarSyn(0, "CCC");
		mgr.AddWarSyn(6, NULL);
		mgr.AddWarSyn(6, "DDD");
		Assert::AreEqual(2, (int)mgr.m_setWarSyn.size());
		Assert::AreEqual("AAA", mgr.GetWarSynByIndex(0)->szName);
		Assert::AreEqual((OBJID)6, mgr.GetWarSynByIndex(1)->idSyn);
		Assert::IsNull(mgr.GetWarSynByIndex(2));
		Assert::IsNull(mgr.GetWarSynByIndex(-1));
	}

	TEST_METHOD(AwardFlags)
	{
		CSynWarMgrTest mgr;
		Assert::IsFalse(mgr.IsUserAwarded(1000001));
		mgr.SetUserAwarded(1000001, true);
		Assert::IsTrue(mgr.IsUserAwarded(1000001));
		mgr.SetUserAwarded(1000001, 0);
		Assert::IsFalse(mgr.IsUserAwarded(1000001));
	}

	TEST_METHOD(RestoredRefuseNoUser)
	{
		CSynWarMgrTest mgr;
		Assert::IsFalse(mgr.ReviveOther(NULL, NULL, false));
		Assert::IsFalse(mgr.ReviveOther(NULL, NULL, true));
		Assert::IsFalse(mgr.ReviveSelf(NULL, false));
		Assert::IsFalse(mgr.LeaveWar(NULL));
	}
};
