#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include "CppUnitTest.h"
#include "AllMsg.h"
#include "GameLogicFunc.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(GameLogicFuncLevGapTests)
{
public:
	TEST_METHOD(BandsAndBounds)
	{
		Assert::IsFalse(IsLevGapEnough(49, 0));
		Assert::IsTrue(IsLevGapEnough(50, 20));
		Assert::IsFalse(IsLevGapEnough(50, 21));
		Assert::IsTrue(IsLevGapEnough(89, 59));
		Assert::IsTrue(IsLevGapEnough(90, 70));
		Assert::IsFalse(IsLevGapEnough(90, 71));
		Assert::IsTrue(IsLevGapEnough(100, 90));
		Assert::IsFalse(IsLevGapEnough(100, 91));
		Assert::IsTrue(IsLevGapEnough(120, -5));
	}
};

TEST_CLASS(GameLogicFuncEffectTests)
{
public:
	TEST_METHOD(EveryStatusId)
	{
		static const int s_table[][2] = {
			{4,1},{1,2},{60,3},{9,4},{2,5},{18,8},{3,9},{14,10},{27,11},{153,12},{17,13},{24,14},{25,14},{26,14},{133,15},{134,16},
			{12,17},{16,18},{15,19},{10,20},{13,21},{19,21},{109,21},{136,22},{38,23},{39,23},{150,24},{167,25},{168,26},{169,27},
			{170,28},{171,29},{172,30},{173,31},{129,32},{154,33},{30,34},{40,35},{41,36},{43,37},{45,38},{46,39},{47,40},{48,41},
			{49,42},{50,43},{51,44},{52,45},{100,46},{101,47},{102,48},{103,49},{104,50},{105,51},{106,52},{110,52},{107,53},
			{108,54},{159,55},{163,56},{174,57},{120,58},{155,59},{156,60},{158,61},{161,62},{164,63},{165,64},{175,65},{180,66},
			{181,67},{182,68},{183,69},{184,70},
		};
		int nMapped = 0;
		for (int nStatus = -2; nStatus <= 260; nStatus++)
		{
			int nExpect = 0;
			for (int i = 0; i < sizeof(s_table)/sizeof(s_table[0]); i++)
				if (s_table[i][0] == nStatus)
					nExpect = s_table[i][1];
			if (nStatus >= 240 && nStatus <= 249)
				nExpect = nStatus - 122;
			if (nExpect)
				nMapped++;
			Assert::AreEqual(nExpect, GetEffectByStatus(nStatus));
		}
		Assert::AreEqual(74 + 10, nMapped);
	}

	TEST_METHOD(EffectBitSet)
	{
		DWORD set[4] = { 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF };
		Assert::IsTrue(GetStatusEffect(4, set) == set);
		Assert::AreEqual((DWORD)1, set[0]);
		Assert::AreEqual((DWORD)0, set[1] | set[2] | set[3]);
		Assert::IsTrue(GetStatusEffect(171, set) == set);
		Assert::AreEqual((DWORD)1 << 28, set[0]);
		Assert::IsTrue(GetStatusEffect(129, set) == set);
		Assert::AreEqual((DWORD)0x80000000, set[0]);
		Assert::IsTrue(GetStatusEffect(154, set) == set);
		Assert::AreEqual((DWORD)0, set[0]);
		Assert::AreEqual((DWORD)1, set[1]);
		Assert::IsTrue(GetStatusEffect(249, set) == set);
		Assert::AreEqual((DWORD)1 << 30, set[3]);
		set[0] = 7;
		Assert::IsTrue(GetStatusEffect(5, set) == NULL);
		Assert::AreEqual((DWORD)0, set[0] | set[1] | set[2] | set[3]);
	}
};

TEST_CLASS(GameLogicFuncGradeTests)
{
public:
	TEST_METHOD(RankThenStarLevel)
	{
		Assert::AreEqual(10, GetSortGrade(0, 1));
		Assert::AreEqual(10, GetSortGrade(0, 3));
		Assert::AreEqual(9, GetSortGrade(0, 4));
		Assert::AreEqual(9, GetSortGrade(0, 20));
		Assert::AreEqual(8, GetSortGrade(0, 21));
		Assert::AreEqual(8, GetSortGrade(99, 50));
		Assert::AreEqual(7, GetSortGrade(50, 51));
		Assert::AreEqual(6, GetSortGrade(49, 0));
		Assert::AreEqual(5, GetSortGrade(30, -1));
		Assert::AreEqual(4, GetSortGrade(20, 0));
		Assert::AreEqual(3, GetSortGrade(15, 0));
		Assert::AreEqual(2, GetSortGrade(10, 0));
		Assert::AreEqual(1, GetSortGrade(5, 0));
		Assert::AreEqual(0, GetSortGrade(4, 0));
	}

	TEST_METHOD(CardValues)
	{
		Assert::AreEqual(270, GetCard2Emoney());
		Assert::AreEqual(1380, GetCardEmoney());
	}
};
