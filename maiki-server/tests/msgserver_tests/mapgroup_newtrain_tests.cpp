#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <vector>
#include "CppUnitTest.h"

#include "common.h"
#include "NewTrainMgr.h"
#include "T_StlSort.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(MK_NEWTRAIN_INFO) == 0x1C, "");
static_assert(offsetof(MK_NEWTRAIN_INFO, idUser) == 0x00 && offsetof(MK_NEWTRAIN_INFO, nLevTotal) == 0x04 && offsetof(MK_NEWTRAIN_INFO, szName) == 0x08 && offsetof(MK_NEWTRAIN_INFO, dwLookFace) == 0x18, "");
static_assert(CNewTrainMgr::NEWTRAIN_PAGE_SIZE == 12, "");

static MK_NEWTRAIN_INFO	MakeInfo(OBJID idUser, int nLevTotal)
{
	MK_NEWTRAIN_INFO info;
	memset(&info, 0, sizeof(info));
	info.idUser		= idUser;
	info.nLevTotal	= nLevTotal;
	return info;
}

TEST_CLASS(NewTrainRankTests)
{
public:
	TEST_METHOD(SortPutsTheHigherTotalFirst)
	{
		std::vector<MK_NEWTRAIN_INFO> set;
		int setValue[20] = { 5, 1, 9, 3, 7, 2, 11, 4, 8, 6, 10, 12, 20, 14, 13, 19, 15, 18, 16, 17 };
		for(int i = 0; i < 20; i++)
			set.push_back(MakeInfo(100 + i, setValue[i]));
		StlSort(set.begin(), set.end(), CNewTrainMgr::SortGreater);
		for(int i = 0; i < 20; i++)
			Assert::AreEqual(20 - i, set[i].nLevTotal);
		Assert::AreEqual((unsigned long)112, (unsigned long)set[0].idUser);
	}

	TEST_METHOD(SortIsSignedAndKeepsFewEqualsInOrder)
	{
		Assert::IsTrue(CNewTrainMgr::SortGreater(MakeInfo(1, 1), MakeInfo(2, -1)));
		Assert::IsFalse(CNewTrainMgr::SortGreater(MakeInfo(1, 3), MakeInfo(2, 3)));
		std::vector<MK_NEWTRAIN_INFO> set;
		set.push_back(MakeInfo(1, 5));	set.push_back(MakeInfo(2, 7));	set.push_back(MakeInfo(3, 5));	set.push_back(MakeInfo(4, 7));
		StlSort(set.begin(), set.end(), CNewTrainMgr::SortGreater);
		OBJID setExpect[4] = { 2, 4, 1, 3 };
		for(int i = 0; i < 4; i++)
			Assert::AreEqual((unsigned long)setExpect[i], (unsigned long)set[i].idUser);
	}
};

TEST_CLASS(NewTrainPageTests)
{
public:
	TEST_METHOD(PagesOfAThirteenList)
	{
		int nFirst = -99, nLast = -99;
		Assert::IsTrue(CNewTrainMgr::GetPageRange(1, 13, &nFirst, &nLast));
		Assert::AreEqual(0, nFirst);	Assert::AreEqual(11, nLast);
		Assert::IsTrue(CNewTrainMgr::GetPageRange(2, 13, &nFirst, &nLast));
		Assert::AreEqual(12, nFirst);	Assert::AreEqual(12, nLast);
		Assert::IsFalse(CNewTrainMgr::GetPageRange(3, 13, &nFirst, &nLast));
		Assert::IsTrue(CNewTrainMgr::GetPageRange(1, 12, &nFirst, &nLast));
		Assert::AreEqual(0, nFirst);	Assert::AreEqual(11, nLast);
	}

	TEST_METHOD(AnEmptyListSendsNoPage)
	{
		int nFirst = -99, nLast = -99;
		Assert::IsFalse(CNewTrainMgr::GetPageRange(1, 0, &nFirst, &nLast));
		Assert::AreEqual(-99, nFirst);
	}

	TEST_METHOD(PagesBelowOneAreRefused)
	{
		int nFirst = -99, nLast = -99;
		Assert::IsFalse(CNewTrainMgr::GetPageRange(0, 13, &nFirst, &nLast));
		Assert::IsFalse(CNewTrainMgr::GetPageRange(-1, 13, &nFirst, &nLast));
		Assert::IsFalse(CNewTrainMgr::GetPageRange(0, 0, &nFirst, &nLast));
		Assert::IsFalse(CNewTrainMgr::GetPageRange(-1, 0, &nFirst, &nLast));
		Assert::IsFalse(CNewTrainMgr::GetPageRange(0x15555556, 13, &nFirst, &nLast));
		Assert::AreEqual(-99, nFirst);
	}
};
