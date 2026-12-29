#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "CppUnitTest.h"

#include "Eudemon.h"
#include "EudemonFunc.h"
#include "User.h"
#include "BaseFunc.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(EUDGROW_INFO) == 0x14, "");
static_assert(offsetof(EUDGROW_INFO, idEudemon) == 0x00 && offsetof(EUDGROW_INFO, dwType) == 0x04 && offsetof(EUDGROW_INFO, nOldValue) == 0x08
			&& offsetof(EUDGROW_INFO, nNewValue) == 0x0C && offsetof(EUDGROW_INFO, pEudemon) == 0x10, "");
static_assert(sizeof(EUDEMON_ATTR_INFO) == 0x3C, "");
static_assert(offsetof(EUDEMON_ATTR_INFO, nMgcDefGrowRate) == 0x18 && offsetof(EUDEMON_ATTR_INFO, nInitPhyAtkMin) == 0x1C
			&& offsetof(EUDEMON_ATTR_INFO, nLuck) == 0x38, "");
static_assert(sizeof(MK_UPLEV_INFO) == 0x20, "");
static_assert(offsetof(MK_UPLEV_INFO, sUpLev) == 0x00 && offsetof(MK_UPLEV_INFO, sMeteUpLev) == 0x02 && offsetof(MK_UPLEV_INFO, dExpRate) == 0x08
			&& offsetof(MK_UPLEV_INFO, bMete) == 0x14, "");
static_assert(sizeof(SCORE_INFO) == 0x54 && offsetof(SCORE_INFO, nRarityScore) == 0x40, "");

TEST_CLASS(EudemonFirstHalfTests)
{
public:
	TEST_METHOD(IndexSplitsAtTheDataOffset)
	{
		Assert::AreEqual(100, (int)EUDDATA_OFFSET);
		Assert::AreEqual(0, (int)EUD_BASE_ATK_MIN);
		Assert::AreEqual(5, (int)EUD_BASE_NAME);
		Assert::AreEqual(0x15, (int)EUD_BASE_OFFICIAL11);
		Assert::AreEqual(0x16, (int)EUD_BASE_EXP_TYPE);
	}

	TEST_METHOD(IndexHoldsTheRecordColumns)
	{
		Assert::AreEqual(0x67, (int)EUD_NAME);
		Assert::AreEqual(0x69, (int)EUD_PHYATK_GROW_RATE);
		Assert::AreEqual(0x6B, (int)EUD_LIFE_GROW_RATE);
		Assert::AreEqual(0x6F, (int)EUD_LIFE);
		Assert::AreEqual(0x70, (int)EUD_STAR_LEV);
		Assert::AreEqual(0x75, (int)EUD_CONTRACT_TIME);
		Assert::AreEqual(0x77, (int)EUD_LUCK);
		Assert::AreEqual(0x78, (int)EUD_DAMAGE_TYPE);
		Assert::AreEqual(0x79, (int)EUD_LEVEL);
		Assert::AreEqual(0x7A, (int)EUD_EXP);
		Assert::AreEqual(0x7B, (int)EUD_FIDELITY);
		Assert::AreEqual(0x7C, (int)EUD_TALENT1);
		Assert::AreEqual(0x80, (int)EUD_REBORN_TIMES);
		Assert::AreEqual(0x81, (int)EUD_CARD_ID);
		Assert::AreEqual(0x82, (int)EUD_TALENT4);
		Assert::AreEqual(0x83, (int)EUD_TALENT5);
		Assert::AreEqual(0x88, (int)EUD_PHYDEF_GROW_RATE);
		Assert::AreEqual(0x89, (int)EUD_MAGICDEF_GROW_RATE);
		Assert::AreEqual(0x8B, (int)EUD_CHKSUM);
		Assert::AreEqual(0x90, (int)EUD_SYNDICATE_ID);
		Assert::AreEqual(0x94, (int)EUD_CINNABAR);
	}

	TEST_METHOD(GrowGradeBands)
	{
		Assert::AreEqual(0, CalcGrowGrade(0, 0, 0));
		Assert::AreEqual(0, CalcGrowGrade(99, 100, 100));
		Assert::AreEqual(1, CalcGrowGrade(100, 100, 100));
		Assert::AreEqual(1, CalcGrowGrade(119, 120, 120));
		Assert::AreEqual(2, CalcGrowGrade(120, 120, 120));
		Assert::AreEqual(2, CalcGrowGrade(139, 140, 140));
		Assert::AreEqual(3, CalcGrowGrade(140, 140, 140));
		Assert::AreEqual(3, CalcGrowGrade(159, 160, 160));
		Assert::AreEqual(4, CalcGrowGrade(160, 160, 160));
		Assert::AreEqual(4, CalcGrowGrade(1000, 0, 0));
		Assert::AreEqual(0, CalcGrowGrade(-1, -1, -1));
	}

	TEST_METHOD(GrowInfoStartsZeroed)
	{
		EUDGROW_INFO info;
		Assert::AreEqual(0u, (unsigned)info.idEudemon);
		Assert::AreEqual(0u, (unsigned)info.dwType);
		Assert::AreEqual(0, info.nOldValue);
		Assert::AreEqual(0, info.nNewValue);
		Assert::IsNull((void*)info.pEudemon);
	}

	TEST_METHOD(ExpAdjustStartsZeroed)
	{
		MK_UPLEV_INFO info;
		Assert::AreEqual(0, (int)info.sUpLev);
		Assert::AreEqual(0, (int)info.sMeteUpLev);
		Assert::AreEqual(0.0, info.dExpRate);
		Assert::IsFalse(info.bMete);
	}

	TEST_METHOD(EvolveLevels)
	{
		Assert::AreEqual(1, (int)EVO_FIRST_LEVEL);
		Assert::AreEqual(2, (int)EVO_SECOND_LEVEL);
	}
};

static_assert(sizeof(TALENTGAIN_INFO) == 0x0C, "");
static_assert(offsetof(TALENTGAIN_INFO, idTalent) == 4 && offsetof(TALENTGAIN_INFO, nPart32) == 8, "");
static_assert(sizeof(EUD_CHART_INFO) == 0x14, "");
static_assert(offsetof(EUD_CHART_INFO, ucBestType) == 0x11 && offsetof(EUD_CHART_INFO, ucBestRank) == 0x12 && offsetof(EUD_CHART_INFO, ucOfficialRank) == 0x13, "");
static_assert(sizeof(EUDEMON_ATTR_INFO) == 0x3C, "");
static_assert(offsetof(EUDEMON_ATTR_INFO, nInitLife) == 0x34 && offsetof(EUDEMON_ATTR_INFO, nLuck) == 0x38, "");
static_assert(sizeof(EUDGROW_INFO) == 0x14 && offsetof(EUDGROW_INFO, pEudemon) == 0x10, "");

static int ExpectRandGet(int nMax)
{
	if(nMax < 1)
		nMax = 1;
	int nHigh = rand();
	int nLow = rand();
	return (int)((unsigned int)((nHigh << 15) + nLow) % (unsigned int)nMax);
}

TEST_CLASS(Eudemon2Tests)
{
public:
	TEST_METHOD(GetTalentPosByIndexTable)
	{
		Assert::AreEqual(24, CEudemon::GetTalentPosByIndex(0));
		Assert::AreEqual(25, CEudemon::GetTalentPosByIndex(1));
		Assert::AreEqual(26, CEudemon::GetTalentPosByIndex(2));
		Assert::AreEqual(30, CEudemon::GetTalentPosByIndex(3));
		Assert::AreEqual(31, CEudemon::GetTalentPosByIndex(4));
		Assert::AreEqual(-1, CEudemon::GetTalentPosByIndex(5));
		Assert::AreEqual(-1, CEudemon::GetTalentPosByIndex(-1));
	}

	TEST_METHOD(FormatStarTextIndex)
	{
		static const char* setText[6] = {
			"%s's eudemon %s has reached %d-star Super quality through composing. How glorious!",
			"The quality of %s's eudemon %s jumped to %d-star Super through composing. Congratulations!",
			"The quality of %s's eudemon %s rose to %d-star Super in one go. How enviable!",
			"The ancient oath is fulfilled and a great light is coming! After tireless efforts, %s's eudemon %s has reached %d-star Super quality!",
			"An ancient will lives on in overwhelming power: %s's eudemon %s has been composed to %d-star Super quality. Our warmest congratulations!",
			"Victory and hope are calling, and the power of the gods gathers: %s's eudemon %s shows the air of a king and has become %d-star Super!",
		};
		const int setStar[8]	= { 20, 29, 30, 49, 50, 69, 70, 120 };
		const int setIndex[8]	= { 0, 0, 1, 2, 3, 4, 5, 5 };
		for(int i = 0; i < 8; i++)
		{
			char szGot[1024] = "", szWant[1024] = "";
			CEudemon::FormatStarText(szGot, "A", "B", setStar[i]);
			sprintf(szWant, setText[setIndex[i]], "A", "B", setStar[i]);
			Assert::AreEqual(szWant, szGot);
		}
		char szBuf[16] = "x";
		CEudemon::FormatStarText(szBuf, "A", "B", 19);
		Assert::AreEqual("x", szBuf);
	}

	TEST_METHOD(WeightedPickFirstSumAbove)
	{
		vector<int> setEmpty;
		Assert::AreEqual(-1, CEudemon::WeightedPick(&setEmpty, 10000));
		vector<int> setZero(3, 0);
		srand(11);
		Assert::AreEqual(3, CEudemon::WeightedPick(&setZero, 10000));
		vector<int> setFirst(3, 0);
		setFirst[0] = 10000;
		srand(12);
		Assert::AreEqual(0, CEudemon::WeightedPick(&setFirst, 10000));
		vector<int> setW(3, 0);
		setW[0] = 3000;	setW[1] = 3000;	setW[2] = 4000;
		for(unsigned int nSeed = 1; nSeed < 40; nSeed++)
		{
			srand(nSeed);
			int nRand = ExpectRandGet(10000);
			int nWant = nRand < 3000 ? 0 : (nRand < 6000 ? 1 : 2);
			srand(nSeed);
			Assert::AreEqual(nWant, CEudemon::WeightedPick(&setW, 10000));
		}
	}

	TEST_METHOD(RandStarThreeToFive)
	{
		for(unsigned int nSeed = 1; nSeed < 40; nSeed++)
		{
			srand(nSeed);
			int nWant = ExpectRandGet(3) + 3;
			srand(nSeed);
			Assert::AreEqual(nWant, CEudemon::RandStar());
		}
	}
};
