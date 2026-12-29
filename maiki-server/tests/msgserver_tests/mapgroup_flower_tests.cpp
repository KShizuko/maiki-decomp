#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <time.h>
#include <deque>
#include <string>
#include "CppUnitTest.h"

#define	private		public
#define	protected	public
#include "FlowerMgr.h"
#include "PoliceWanted.h"
#undef	private
#undef	protected

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(_FLOWER_GM_COLOR == 0xFC00D5, "");

namespace
{
	int	TodayOf(time_t t)	{ tm* p = localtime(&t); return p->tm_mday + 100 * (p->tm_mon + 1 + 100 * p->tm_year); }
	PoliceWantedStruct	Wanted(OBJID id, int nLev)	{ PoliceWantedStruct info; info.idUser = id; info.strName = "synthetic"; info.strSynName = "NULL"; info.nPk = 1000; info.nLev = nLev; return info; }
}

TEST_CLASS(FlowerMgrTests)
{
public:
	TEST_METHOD(GetTodayIsTheLocalDateAsOneNumber)
	{
		CFlowerMgr	obj;
		time_t	t0	= time(NULL);
		int		n	= obj.GetToday();
		time_t	t1	= time(NULL);
		Assert::IsTrue(n == TodayOf(t0) || n == TodayOf(t1));
		struct tm	tmDay	= { 0 };
		tmDay.tm_year	= 108;	tmDay.tm_mon	= 10;	tmDay.tm_mday	= 23;	tmDay.tm_hour	= 12;
		Assert::AreEqual(1081123, TodayOf(mktime(&tmDay)));
	}
};

TEST_CLASS(PoliceWantedTests)
{
public:
	TEST_METHOD(GetWantedByIndexIsBoundedBothWays)
	{
		CPoliceWanted	obj;
		obj.m_setWanted.push_back(Wanted(11, 50));
		obj.m_setWanted.push_back(Wanted(12, 40));
		Assert::IsNull(obj.GetWantedByIndex(-1));
		Assert::IsNull(obj.GetWantedByIndex(2));
		Assert::AreEqual((OBJID)12, obj.GetWantedByIndex(1)->idUser);
	}
	TEST_METHOD(GetWantedFindsByIdAndRefusesNone)
	{
		CPoliceWanted	obj;
		obj.m_setWanted.push_back(Wanted(11, 50));
		obj.m_setWanted.push_back(Wanted(12, 40));
		Assert::IsNull(obj.GetWanted(ID_NONE));
		Assert::IsNull(obj.GetWanted(13));
		Assert::AreEqual(40, obj.GetWanted(12)->nLev);
	}
	TEST_METHOD(DelWantedErasesOneAndKeepsTheOrder)
	{
		CPoliceWanted	obj;
		obj.m_setWanted.push_back(Wanted(11, 50));
		obj.m_setWanted.push_back(Wanted(12, 40));
		obj.m_setWanted.push_back(Wanted(13, 30));
		Assert::IsFalse(obj.DelWanted(14));
		Assert::IsTrue(obj.DelWanted(12));
		Assert::AreEqual((size_t)2, obj.m_setWanted.size());
		Assert::AreEqual((OBJID)11, obj.m_setWanted[0].idUser);
		Assert::AreEqual((OBJID)13, obj.m_setWanted[1].idUser);
	}
};
