#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <vector>
#include "CppUnitTest.h"

#include "common.h"
#include "PKGameMgr.h"
#include "T_StlSort.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(PKGAME_SCORE) == 0x18, "");
static_assert(offsetof(PKGAME_SCORE, id) == 0x00 && offsetof(PKGAME_SCORE, nValue) == 0x04 && offsetof(PKGAME_SCORE, szName) == 0x08, "");

TEST_CLASS(PKGameScoreTests)
{
public:
	TEST_METHOD(ConstructorZeroesThenCopiesTheName)
	{
		PKGAME_SCORE a(7, 3, "Abc");
		Assert::AreEqual((unsigned long)7, (unsigned long)a.id);
		Assert::AreEqual(3, a.nValue);
		Assert::AreEqual(0, strcmp(a.szName, "Abc"));
		Assert::AreEqual('\0', a.szName[15]);
		PKGAME_SCORE b(8, 1, NULL);
		for(int i = 0; i < _MAX_NAMESIZE; i++)
			Assert::AreEqual('\0', b.szName[i]);
	}

	TEST_METHOD(SortPutsTheLargerCountFirst)
	{
		std::vector<PKGAME_SCORE> set;
		int setValue[12] = { 5, 1, 9, 3, 7, 2, 11, 4, 8, 6, 10, 12 };
		for(int i = 0; i < 12; i++)
			set.push_back(PKGAME_SCORE(100 + i, setValue[i], "x"));
		StlSort(set.begin(), set.end());
		for(int i = 0; i < 12; i++)
			Assert::AreEqual(12 - i, set[i].nValue);
		Assert::AreEqual((unsigned long)111, (unsigned long)set[0].id);
	}

	TEST_METHOD(OperatorLessIsSignedAndStrict)
	{
		PKGAME_SCORE a(1, -1, NULL), b(2, 1, NULL), c(3, 1, NULL);
		Assert::IsTrue(b < a);
		Assert::IsFalse(a < b);
		Assert::IsFalse(b < c);
		Assert::IsFalse(c < b);
	}
};
