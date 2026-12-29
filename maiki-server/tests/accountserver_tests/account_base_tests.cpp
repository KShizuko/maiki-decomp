#include "StdAfx.h"
#include "CppUnitTest.h"
#include "logfile.h"
#include "IniFile.h"
#include "T_Index.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	void FixturePath(char* szPath)
	{
		strcpy(szPath, __FILE__);
		char* p = strrchr(szPath, '\\');
		strcpy(p ? p+1 : szPath, "fixtures\\sample.ini");
	}
}

TEST_CLASS(Vc6ClockTests)
{
public:
	TEST_METHOD(TheCountWrapsAsVc6s)
	{
		Assert::AreEqual((long)0, (long)MkVc6ClockFromMs(0));
		Assert::AreEqual((long)0x7FFFFFFF, (long)MkVc6ClockFromMs(0x7FFFFFFFull));
		Assert::AreEqual((long)0x80000000, (long)MkVc6ClockFromMs(0x80000000ull));
		Assert::AreEqual((long)0, (long)MkVc6ClockFromMs(0x100000000ull));
		Assert::AreEqual((long)5, (long)MkVc6ClockFromMs(0x100000005ull));
	}
	TEST_METHOD(ClockIsTheShimAndCountsForward)
	{
		clock_t t1 = clock();
		Assert::IsTrue(t1 >= 0);
		::Sleep(30);
		clock_t t2 = MkVc6Clock();
		Assert::IsTrue(t2 >= t1 + 20);
		Assert::IsTrue(t2 - t1 < 5000);
	}
	TEST_METHOD(ElapsedAndReachedAcrossTheWrap)
	{
		const clock_t t = clock();
		Assert::AreEqual(0ul, ClockElapsed(t + 5000));
		Assert::IsTrue(ClockElapsed(t - 5000) >= 5000 && ClockElapsed(t - 5000) < 10000);
		Assert::IsTrue(ClockElapsed((time_t)((unsigned long)t - 0x80000005ul)) >= 0x80000005ul);
		Assert::IsFalse(ClockReached((time_t)((unsigned long)t + 60000ul)));
		Assert::IsTrue(ClockReached((time_t)((unsigned long)t - 1ul)));
		Assert::IsFalse(ClockReached((time_t)((unsigned long)t + 0x7FFF0000ul)));
	}
};

TEST_CLASS(AccountIniFileTests)
{
public:
	TEST_METHOD(GetStringFindsTheKeyInItsSection)
	{
		char szPath[MAX_PATH];
		FixturePath(szPath);
		CIniFile ini(szPath, "server");
		char buf[INIWORDSIZE];
		Assert::IsTrue(ini.GetString("NAME", buf));
		Assert::AreEqual("maiki_it", buf);
		ini.SetSection("Last");
		Assert::IsTrue(ini.GetString("name", buf));
		Assert::AreEqual("last", buf);
		Assert::IsFalse(ini.GetString("MISSING", buf));
		Assert::AreEqual("", buf);
	}
	TEST_METHOD(GetIntIsVc6sAtoi)
	{
		char szPath[MAX_PATH];
		FixturePath(szPath);
		CIniFile ini(szPath, "Server");
		Assert::AreEqual(9958, ini.GetInt("PORT"));
		Assert::AreEqual(-1, ini.GetInt("WIDE"));
		Assert::AreEqual(0, ini.GetInt("NONE"));
	}
	TEST_METHOD(AMissingFileGivesNothing)
	{
		CIniFile ini("no_such_file.ini", "Server");
		char buf[INIWORDSIZE] = "x";
		Assert::IsFalse(ini.GetString("NAME", buf));
		Assert::AreEqual("", buf);
	}
};

TEST_CLASS(AccountIndexTests)
{
public:
	TEST_METHOD(AddFindDelete)
	{
		CIndex<int, int, -1> idx;
		Assert::IsTrue(idx.Add(5, 50));
		Assert::IsTrue(idx.Add(7, 70));
		Assert::IsTrue(idx.IsIn(5));
		Assert::AreEqual(70, idx[7]);
		Assert::AreEqual(-1, idx[9]);
		Assert::AreEqual((DWORD)2, idx.Size());
		Assert::IsTrue(idx.Del(5));
		Assert::IsFalse(idx.IsIn(5));
		idx.ClearAll();
	}
};
