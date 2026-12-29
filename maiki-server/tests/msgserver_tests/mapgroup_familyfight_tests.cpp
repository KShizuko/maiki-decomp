#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include "CppUnitTest.h"

#define	private		public
#define	protected	public
#include "FamilyFightMgr.h"
#undef	private
#undef	protected

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

#ifdef	NDEBUG
static_assert(sizeof(CFightMap) == 0x28 && offsetof(CFightMap, m_setChallenger) == 0x04 && offsetof(CFightMap, m_idOwnerFamily) == 0x10 && offsetof(CFightMap, m_idVictor) == 0x14, "");
static_assert(offsetof(CFightMap, m_idNpc) == 0x18 && offsetof(CFightMap, m_idMap) == 0x1C && offsetof(CFightMap, m_nMapLev) == 0x20 && offsetof(CFightMap, m_idProcess) == 0x24, "");
static_assert(sizeof(CFamilyFightMgr) == 0x20 && offsetof(CFamilyFightMgr, m_setFightMap) == 0x04 && offsetof(CFamilyFightMgr, m_nPhase) == 0x10
		&& offsetof(CFamilyFightMgr, m_tPhase) == 0x14 && offsetof(CFamilyFightMgr, m_idProcess) == 0x1C, "");
#endif

TEST_CLASS(CoreFamilyFightTests)
{
public:
	TEST_METHOD(GetPhaseBands)
	{
		Assert::AreEqual(0, CFamilyFightMgr::GetPhase(0));
		Assert::AreEqual(0, CFamilyFightMgr::GetPhase(1959));
		Assert::AreEqual(1, CFamilyFightMgr::GetPhase(2000));
		Assert::AreEqual(1, CFamilyFightMgr::GetPhase(2029));
		Assert::AreEqual(2, CFamilyFightMgr::GetPhase(2030));
		Assert::AreEqual(2, CFamilyFightMgr::GetPhase(2034));
		Assert::AreEqual(3, CFamilyFightMgr::GetPhase(2035));
		Assert::AreEqual(3, CFamilyFightMgr::GetPhase(2044));
		Assert::AreEqual(4, CFamilyFightMgr::GetPhase(2045));
		Assert::AreEqual(4, CFamilyFightMgr::GetPhase(2055));
		Assert::AreEqual(5, CFamilyFightMgr::GetPhase(2056));
		Assert::AreEqual(5, CFamilyFightMgr::GetPhase(2099));
		Assert::AreEqual(0, CFamilyFightMgr::GetPhase(2100));
		Assert::AreEqual(0, CFamilyFightMgr::GetPhase(2359));
		Assert::AreEqual(0, CFamilyFightMgr::GetPhase((DWORD)-2050));
	}

	TEST_METHOD(AddFightMapKeepsOrderAndRefuses)
	{
		CFamilyFightMgr mgr;
		mgr.m_idProcess = 7;
		Assert::IsTrue(mgr.AddFightMap(8910, 3, 2603, 0));
		Assert::IsTrue(mgr.AddFightMap(8907, 1, 2600, 0));
		Assert::IsTrue(mgr.AddFightMap(8909, 3, 2602, 0));
		Assert::IsTrue(mgr.AddFightMap(8908, 2, 2601, 5));
		Assert::IsFalse(mgr.AddFightMap(8909, 4, 2609, 0));
		Assert::AreEqual(4u, (unsigned)mgr.m_setFightMap.size());
		Assert::AreEqual(8907u, (unsigned)mgr.m_setFightMap[0]->GetMapID());
		Assert::AreEqual(8908u, (unsigned)mgr.m_setFightMap[1]->GetMapID());
		Assert::AreEqual(8909u, (unsigned)mgr.m_setFightMap[2]->GetMapID());
		Assert::AreEqual(8910u, (unsigned)mgr.m_setFightMap[3]->GetMapID());
		Assert::AreEqual(5u, (unsigned)mgr.m_setFightMap[1]->GetOwnerFamily());
		Assert::AreEqual(2601u, (unsigned)mgr.m_setFightMap[1]->GetNpcID());
		Assert::AreEqual(7u, (unsigned)mgr.m_setFightMap[1]->m_idProcess);
		Assert::IsTrue(mgr.QueryFightMap(8909) == mgr.m_setFightMap[2]);
		Assert::IsTrue(mgr.QueryFightMap(8999) == NULL);
		Assert::AreEqual(0, mgr.GetChallengerAmount(8909));
	}

	TEST_METHOD(ChallengersByMap)
	{
		CFamilyFightMgr mgr;
		Assert::IsTrue(mgr.AddFightMap(8907, 1, 2600, 0));
		Assert::IsTrue(mgr.AddChallenger(8907, 11));
		Assert::IsTrue(mgr.AddChallenger(8907, 11));
		Assert::IsTrue(mgr.AddChallenger(8907, 12));
		Assert::IsFalse(mgr.AddChallenger(8999, 12));
		Assert::AreEqual(2, mgr.GetChallengerAmount(8907));
		Assert::IsTrue(mgr.DelChallenger(8907, 11));
		Assert::IsTrue(mgr.DelChallenger(8907, 11));
		Assert::AreEqual(1, mgr.GetChallengerAmount(8907));
		Assert::IsTrue(mgr.QueryFightMap(8907)->IsChallenger(12));
		Assert::IsFalse(mgr.QueryFightMap(8907)->IsChallenger(11));
	}

	TEST_METHOD(OccupyPrizeTable)
	{
		Assert::AreEqual(729256u, (unsigned)CFightMap::GetOccupyPrize(1, 0));
		Assert::AreEqual(729260u, (unsigned)CFightMap::GetOccupyPrize(5, 0));
		Assert::AreEqual(729251u, (unsigned)CFightMap::GetOccupyPrize(1, 1));
		Assert::AreEqual(729069u, (unsigned)CFightMap::GetOccupyPrize(5, 4));
		Assert::AreEqual(0u, (unsigned)CFightMap::GetOccupyPrize(0, 0));
		Assert::AreEqual(0u, (unsigned)CFightMap::GetOccupyPrize(6, 0));
		Assert::AreEqual(0u, (unsigned)CFightMap::GetOccupyPrize(1, -1));
		Assert::AreEqual(0u, (unsigned)CFightMap::GetOccupyPrize(1, 5));
	}

	TEST_METHOD(DayPrizeByTheDayRoll)
	{
		Assert::AreEqual(729261u, (unsigned)CFightMap::GetDayPrize(7, 1, 0, false));
		Assert::AreEqual(729262u, (unsigned)CFightMap::GetDayPrize(14, 1, 0, false));
		Assert::AreEqual(729263u, (unsigned)CFightMap::GetDayPrize(21, 1, 0, false));
		Assert::AreEqual(729093u, (unsigned)CFightMap::GetDayPrize(28, 1, 0, false));
		Assert::AreEqual(729097u, (unsigned)CFightMap::GetDayPrize(56, 5, 4, false));
		Assert::AreEqual(729264u, (unsigned)CFightMap::GetDayPrize(35, 3, 0, false));
		Assert::AreEqual(0u, (unsigned)CFightMap::GetDayPrize(3, 1, 0, false));
		Assert::AreEqual(729261u, (unsigned)CFightMap::GetDayPrize(3, 1, 0, true));
		Assert::AreEqual(729093u, (unsigned)CFightMap::GetDayPrize(25, 2, 0, true));
		Assert::AreEqual(0u, (unsigned)CFightMap::GetDayPrize(0, 1, 0, false));
		Assert::AreEqual(729261u, (unsigned)CFightMap::GetDayPrize(0, 1, 0, true));
		Assert::AreEqual(729261u, (unsigned)CFightMap::GetDayPrize(-5, 1, 0, true));
		Assert::AreEqual(0u, (unsigned)CFightMap::GetDayPrize(7, 0, 0, false));
		Assert::AreEqual(0u, (unsigned)CFightMap::GetDayPrize(7, 1, 5, false));
	}

	TEST_METHOD(PrizeNamesAndExpRate)
	{
		Assert::AreEqual("a Super +9 equipment with 1 socket", CFightMap::GetPrizeName(729092));
		Assert::AreEqual("an Elite +9 equipment with 1 socket", CFightMap::GetPrizeName(729093));
		Assert::AreEqual("a ThunderJuice", CFightMap::GetPrizeName(729097));
		Assert::AreEqual("", CFightMap::GetPrizeName(729091));
		Assert::AreEqual("", CFightMap::GetPrizeName(729098));
		Assert::AreEqual(0, CFightMap::GetExpPrizeRate(0));
		Assert::AreEqual(0, CFightMap::GetExpPrizeRate(-7));
		Assert::AreEqual(50, CFightMap::GetExpPrizeRate(7));
		Assert::AreEqual(100, CFightMap::GetExpPrizeRate(14));
		Assert::AreEqual(200, CFightMap::GetExpPrizeRate(21));
		Assert::AreEqual(300, CFightMap::GetExpPrizeRate(28));
		Assert::AreEqual(50, CFightMap::GetExpPrizeRate(35));
		Assert::AreEqual(0, CFightMap::GetExpPrizeRate(8));
	}

	TEST_METHOD(ChallengePhases)
	{
		CFamilyFightMgr mgr;
		int nPhases[] = { 0, 1, 2, 3, 4, 5 };
		for(int i = 0; i < 6; i++)
		{
			mgr.m_nPhase = nPhases[i];
			Assert::AreEqual(i <= 1, mgr.IsChallengeTime());
			Assert::AreEqual(i <= 1, mgr.IsBeforeFight());
			Assert::AreEqual(i == 2, mgr.IsAllowEnterMap());
		}
		Assert::IsFalse(mgr.IsSameFightDay(0));
		Assert::IsTrue(mgr.QueryFightMapByNpc(2600) == NULL);
		Assert::IsTrue(mgr.AddFightMap(8907, 1, 2600, 0));
		Assert::IsTrue(mgr.QueryFightMapByNpc(2600) == mgr.m_setFightMap[0]);
		Assert::IsTrue(mgr.QueryFightMapByNpc(8907) == NULL);
	}
};
