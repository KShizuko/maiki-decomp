#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <time.h>
#include <string.h>
#include <vector>
#include "CppUnitTest.h"

#include "HungGame.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace
{
	int ExpectedMinutes(int nYear, int nMonth, int nDay, int nHour)
	{
		tm	t;
		memset(&t, 0, sizeof(t));
		t.tm_year	= nYear - 1900;
		t.tm_mon	= nMonth - 1;
		t.tm_mday	= nDay;
		t.tm_hour	= nHour;
		return (int)(mktime(&t) / 60);
	}
}

TEST_CLASS(HungGameTests)
{
public:
	TEST_METHOD(GodStatusBelowTheFormatIsZero)
	{
		CHungGame	game;
		Assert::AreEqual(0, game.GodStatusToMinutes(0));
		Assert::AreEqual(0, game.GodStatusToMinutes(99999999));
	}
	TEST_METHOD(GodStatusIsTheHourInMinutes)
	{
		CHungGame	game;
		Assert::AreEqual(ExpectedMinutes(2008, 12, 31, 12), game.GodStatusToMinutes(108123112));
		Assert::AreEqual(ExpectedMinutes(2007, 1, 1, 0), game.GodStatusToMinutes(107010100));
		Assert::AreEqual(ExpectedMinutes(2008, 11, 24, 23), game.GodStatusToMinutes(108112423));
	}
};
