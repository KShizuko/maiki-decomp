#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <string.h>
#include <string>
#include <type_traits>
#include "CppUnitTest.h"

#include "G_Common.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(std::is_same<decltype(&IsInCircleRange), bool (*)(int, int, int, int, int)>::value, "");
static_assert(std::is_same<decltype(&IsInCircle), bool (*)(const POINT&, const POINT&, int)>::value, "");
static_assert(std::is_same<decltype(&CalcEudemonChkSum), DWORD (*)(OBJID, DWORD, DWORD, DWORD, DWORD)>::value, "");
static_assert(std::is_same<decltype(&EmoneyChkSum), DWORD (*)(OBJID, DWORD, DWORD)>::value, "");
static_assert(sizeof(time_t) == 4, "");

TEST_CLASS(MapGroupGCommonTests)
{
public:
	TEST_METHOD(ItemChecksum)
	{
		Assert::AreEqual((DWORD)0x006102DC, CalcItemChkSum(1, 0, 0, 0, 0));
		Assert::AreEqual((DWORD)0x005FADBF, CalcItemChkSum(1000, 410000, 0, 0, 0));
		Assert::AreEqual((DWORD)0x035A8EE3, CalcItemChkSum(1410685, 130005, 3, 13, 7));
	}

	TEST_METHOD(EudemonChecksum)
	{
		Assert::AreEqual((DWORD)0x88CC7EB3, CalcEudemonChkSum(1, 0, 0, 0, 0));
		Assert::AreEqual((DWORD)0x8900D263, CalcEudemonChkSum(3000001, 100, 200, 300, 2));
	}

	TEST_METHOD(EmoneyChecksum)
	{
		Assert::AreEqual((DWORD)0x01C32094, EmoneyChkSum(0, 0, 0));
		Assert::AreEqual((DWORD)0x01C321F6, EmoneyChkSum(70, 300, 0));
		Assert::AreEqual((DWORD)0x21C321AE, EmoneyChkSum(70, 450, 25));
		Assert::AreEqual((DWORD)0x003ED2D1, EmoneyChkSum(1000001, 1234, 0));
	}

	TEST_METHOD(EudemonAttributeRater)
	{
		Assert::AreEqual(360, CalcEudAttrScore(8000, 5000, 400, 9000, 1, false));
		Assert::AreEqual(-20, CalcEudAttrScore(3000, 5000, 400, 9000, 1, false));
		Assert::AreEqual(0, CalcEudAttrScore(5000, 5000, 400, 9000, 1, false));
		Assert::AreEqual(3466, CalcEudAttrScore(12000, 5000, 400, 9000, 1, true));
		Assert::AreEqual(2698, CalcEudAttrScore(12000, 5000, 400, 9000, 42, true));
		Assert::AreEqual(906, CalcEudAttrScore(9760, 5000, 400, 9000, 1, true));
		Assert::AreEqual(906, CalcEudAttrScore(9760, 5000, 400, 9000, 1, false));
		Assert::AreEqual(929, CalcEudAttrScore(9780, 5000, 400, 9000, 1, true));
		Assert::AreEqual(914, CalcEudAttrScore(9780, 5000, 400, 9000, 1, false));
	}

	TEST_METHOD(EudemonGrowRater)
	{
		Assert::AreEqual(11, CalcEudGrowScore(8000, 5000, 400, 9000, 1, false));
		Assert::AreEqual(0, CalcEudGrowScore(3000, 5000, 400, 9000, 1, false));
		Assert::AreEqual(129, CalcEudGrowScore(12000, 5000, 400, 9000, 8, true));
		Assert::AreEqual(42, CalcEudGrowScore(9700, 5000, 400, 9000, 1, true));
		Assert::AreEqual(45, CalcEudGrowScore(9800, 5000, 400, 9000, 1, true));
	}

	TEST_METHOD(CircleRange)
	{
		Assert::IsFalse(IsInCircleRange(0, 0, 3, 4, 5));
		Assert::IsTrue(IsInCircleRange(0, 0, 3, 4, 6));
		Assert::IsFalse(IsInCircleRange(7, 7, 7, 7, 0));
		Assert::IsTrue(IsInCircleRange(7, 7, 7, 7, 1));
		Assert::IsTrue(IsInCircleRange(0, 0, 1, 1, 2));
		Assert::IsFalse(IsInCircleRange(0, 0, 2, 2, 3));
		POINT pos = { 0, 0 }, posCenter = { 3, 4 };
		Assert::IsFalse(IsInCircle(pos, posCenter, 5));
		Assert::IsTrue(IsInCircle(pos, posCenter, 6));
	}

	TEST_METHOD(CheatCode)
	{
		char szCode[300];
		memset(szCode, 'a', sizeof(szCode) - 1);
		szCode[sizeof(szCode) - 1] = 0;
		Cheat_SetCode(szCode, 255);
		Assert::IsTrue(Cheat_CodeIsValid());
		Assert::AreEqual(254, (int)strlen(Cheat_GetCode()));
		Cheat_SetCode("SYNTHETIC", 255);
		Assert::AreEqual(std::string("SYNTHETIC"), std::string(Cheat_GetCode()));
	}

	TEST_METHOD(TimeWrapper)
	{
		time_t tBefore = time(NULL);
		time_t tNow = GetServerTime();
		Assert::IsTrue(tNow >= tBefore && tNow <= time(NULL));
	}
};
