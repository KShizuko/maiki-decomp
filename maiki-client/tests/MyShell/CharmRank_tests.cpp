#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "CharmRank.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(CCharmRank) == 8, "");
static_assert(sizeof(CharmRankInfo) == 0x0C, "");
static_assert(offsetof(CharmRankInfo, ucPlace) == 0 && offsetof(CharmRankInfo, nDynaRank) == 4 && offsetof(CharmRankInfo, ucPriority) == 8, "");
static_assert(std::is_same<decltype(&CCharmRank::IsInRank), bool (CCharmRank::*)()>::value, "");
static_assert(std::is_same<decltype(&CCharmRank::GetDynaRank), int (CCharmRank::*)()>::value, "");
static_assert(std::is_same<decltype(&CompareCharmRank), BOOL (*)(const CharmRankInfo&, const CharmRankInfo&)>::value, "");

namespace
{
	struct CharmRankProbe
	{
		static void Read(CCharmRank& obj, int& a, int& b, int& c, int& d) { obj.GetRank(&a, &b, &c, &d); }
	};

	CharmRankInfo MakeInfo(UCHAR ucPlace, int nDynaRank, UCHAR ucPriority)
	{
		CharmRankInfo info;
		info.ucPlace = ucPlace;
		info.nDynaRank = nDynaRank;
		info.ucPriority = ucPriority;
		return info;
	}
}

TEST_CLASS(CharmRankTests)
{
public:
	TEST_METHOD(NewObjectIsClearAndAnswersZero)
	{
		CCharmRank* pRank = CCharmRank::CreateNew();
		Assert::IsNotNull(pRank);
		Assert::IsFalse(pRank->IsInRank());
		Assert::AreEqual(0, pRank->GetDynaRank());
		int a = -1, b = -1, c = -1, d = -1;
		CharmRankProbe::Read(*pRank, a, b, c, d);
		Assert::IsTrue(a == 0 && b == 0 && c == 0 && d == 0);
		delete pRank;
	}

	TEST_METHOD(SettersFillTheirBytesInOrder)
	{
		CCharmRank rank;
		rank.SetRedRose(1, 2);
		rank.SetWhiteRose(250, 4);
		int a = 0, b = 0, c = 0, d = 0;
		CharmRankProbe::Read(rank, a, b, c, d);
		Assert::IsTrue(a == 1 && b == 2 && c == 250 && d == 4);
		Assert::IsTrue(rank.IsInRank());
		rank.Clear();
		CharmRankProbe::Read(rank, a, b, c, d);
		Assert::IsTrue(a == 0 && b == 0 && c == 0 && d == 0);
		Assert::IsFalse(rank.IsInRank());
	}

	TEST_METHOD(AnyOneByteIsInRank)
	{
		CCharmRank rank;
		rank.SetWhiteRose(0, 1);
		Assert::IsTrue(rank.IsInRank());
	}

	TEST_METHOD(OneListAnswersItsBasePlusThePlace)
	{
		CCharmRank rank;
		rank.SetRedRose(5, 0);
		Assert::AreEqual(101005, rank.GetDynaRank());
		rank.SetRedRose(0, 7);
		Assert::AreEqual(201007, rank.GetDynaRank());
		rank.SetRedRose(0, 0);
		rank.SetWhiteRose(30, 0);
		Assert::AreEqual(102030, rank.GetDynaRank());
		rank.SetWhiteRose(0, 255);
		Assert::AreEqual(202255, rank.GetDynaRank());
	}

	TEST_METHOD(TheLowestPlaceWins)
	{
		CCharmRank rank;
		rank.SetRedRose(9, 3);
		rank.SetWhiteRose(2, 200);
		Assert::AreEqual(102002, rank.GetDynaRank());
	}

	TEST_METHOD(EqualPlacesGoByPriority)
	{
		CCharmRank rank;
		rank.SetRedRose(4, 4);
		rank.SetWhiteRose(4, 4);
		Assert::AreEqual(101004, rank.GetDynaRank());
		rank.SetRedRose(0, 4);
		Assert::AreEqual(102004, rank.GetDynaRank());
		rank.SetWhiteRose(0, 4);
		Assert::AreEqual(201004, rank.GetDynaRank());
	}

	TEST_METHOD(ComparatorIsPlaceThenPriority)
	{
		Assert::IsTrue(CompareCharmRank(MakeInfo(1, 0, 4), MakeInfo(2, 0, 1)) != FALSE);
		Assert::IsTrue(CompareCharmRank(MakeInfo(2, 0, 1), MakeInfo(1, 0, 4)) == FALSE);
		Assert::IsTrue(CompareCharmRank(MakeInfo(3, 0, 1), MakeInfo(3, 0, 2)) != FALSE);
		Assert::IsTrue(CompareCharmRank(MakeInfo(3, 0, 2), MakeInfo(3, 0, 2)) == FALSE);
		Assert::IsTrue(CompareCharmRank(MakeInfo(200, 0, 1), MakeInfo(100, 0, 2)) == FALSE);
	}
};
