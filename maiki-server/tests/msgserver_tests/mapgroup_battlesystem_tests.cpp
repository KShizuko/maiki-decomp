#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "BattleSystem.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

TEST_CLASS(CoreBattleSystemTests)
{
public:
	TEST_METHOD(AdjustDropKeepsTheDropBelowEachBandsFirstDelta)
	{
		Assert::AreEqual(100, CBattleSystem::AdjustDrop(100, 19, 17));
		Assert::AreEqual(20, CBattleSystem::AdjustDrop(100, 19, 16));
		Assert::AreEqual(10, CBattleSystem::AdjustDrop(100, 19, 13));
		Assert::AreEqual(100, CBattleSystem::AdjustDrop(100, 49, 45));
		Assert::AreEqual(20, CBattleSystem::AdjustDrop(100, 49, 44));
		Assert::AreEqual(10, CBattleSystem::AdjustDrop(100, 49, 39));
		Assert::AreEqual(100, CBattleSystem::AdjustDrop(100, 85, 82));
		Assert::AreEqual(20, CBattleSystem::AdjustDrop(100, 85, 81));
		Assert::AreEqual(10, CBattleSystem::AdjustDrop(100, 85, 77));
		Assert::AreEqual(100, CBattleSystem::AdjustDrop(100, 112, 110));
		Assert::AreEqual(20, CBattleSystem::AdjustDrop(100, 112, 109));
		Assert::AreEqual(10, CBattleSystem::AdjustDrop(100, 112, 106));
		Assert::AreEqual(100, CBattleSystem::AdjustDrop(100, 120, 119));
		Assert::AreEqual(20, CBattleSystem::AdjustDrop(100, 120, 118));
		Assert::AreEqual(10, CBattleSystem::AdjustDrop(100, 120, 116));
	}
	TEST_METHOD(AdjustDropCutsTheAttackerAt120AndIgnoresLevelOne)
	{
		Assert::AreEqual(20, CBattleSystem::AdjustDrop(100, 200, 118));
		Assert::AreEqual(100, CBattleSystem::AdjustDrop(100, 1, -50));
		Assert::AreEqual(100, CBattleSystem::AdjustDrop(100, 30, 30));
		Assert::AreEqual(100, CBattleSystem::AdjustDrop(100, 30, 40));
	}
	TEST_METHOD(AdjustDropDividesSignedAndCutsAtZero)
	{
		Assert::AreEqual(1, CBattleSystem::AdjustDrop(9, 19, 16));
		Assert::AreEqual(0, CBattleSystem::AdjustDrop(9, 19, 13));
		Assert::AreEqual(0, CBattleSystem::AdjustDrop(-50, 19, 16));
		Assert::AreEqual(0, CBattleSystem::AdjustDrop(-50, 30, 30));
	}
	TEST_METHOD(BiteDataBandsByLevelSigned)
	{
		static const int	setLev[]	= { -5, 100, 101, 200, 201, 300, 301, 400, 401, 450, 451, 500, 501, 100000 };
		static const int	setMax[]	= { 350, 350, 325, 325, 300, 300, 250, 250, 225, 225, 200, 200, 175, 175 };
		static const int	setMin[]	= { 250, 250, 225, 225, 175, 175, 150, 150, 125, 125, 100, 100, 100, 100 };
		static const int	setOne[]	= { 25, 25, 25, 25, 35, 35, 35, 35, 45, 45, 45, 45, 45, 45 };
		for (int i = 0; i < sizeof(setLev)/sizeof(setLev[0]); i++)
		{
			int setData[3] = { -1, -1, -1 };
			CBattleSystem::GetBiteData(setData, setLev[i], false);
			Assert::AreEqual(setMax[i], setData[0]);
			Assert::AreEqual(setOne[i], setData[1]);
			Assert::AreEqual(70, setData[2]);
			CBattleSystem::GetBiteData(setData, setLev[i], true);
			Assert::AreEqual(setMin[i], setData[0]);
			Assert::AreEqual(setOne[i], setData[1]);
			Assert::AreEqual(70, setData[2]);
		}
	}
	TEST_METHOD(StarFactorsBySignedBands)
	{
		static const int	setStar[]	= { -1000, 99, 100, 199, 200, 299, 300, 499, 500, 699, 700, 999, 1000, 50000 };
		static const int	setEud[]	= { 100, 100, 150, 150, 180, 180, 200, 200, 220, 220, 240, 240, 250, 250 };
		static const int	setMst[]	= { 100, 100, 80, 80, 70, 70, 60, 60, 50, 50, 40, 40, 30, 30 };
		for (int i = 0; i < sizeof(setStar)/sizeof(setStar[0]); i++)
		{
			Assert::AreEqual(setEud[i], CBattleCalcSystem::GetEudemonStarFactor(setStar[i]));
			Assert::AreEqual(setMst[i], CBattleCalcSystem::GetMonsterStarFactor(setStar[i]));
		}
	}
};
