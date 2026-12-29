#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <vector>
#include "CppUnitTest.h"

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif
#include "CharmSort.h"
#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(CHARM_INFO) == 0x1C, "");
static_assert(offsetof(CHARM_INFO, id) == 0x00 && offsetof(CHARM_INFO, nValue) == 0x04 && offsetof(CHARM_INFO, nLevel) == 0x08 && offsetof(CHARM_INFO, szName) == 0x0C, "");
#ifdef	NDEBUG
static_assert(offsetof(CCharmSortMgr, m_setRed) == 0x04 && offsetof(CCharmSortMgr, m_setRed2) == 0x10, "");
static_assert(offsetof(CCharmSortMgr, m_setWhite) == 0x1C && offsetof(CCharmSortMgr, m_setWhite2) == 0x28 && sizeof(CCharmSortMgr) == 0x34, "");
#endif

namespace
{
	struct CCharmSortProbe : public CCharmSortMgr
	{
		const CHARM_SET&	Set(int n)	{ return n == 0 ? m_setRed : n == 1 ? m_setWhite : n == 2 ? m_setRed2 : m_setWhite2; }
	};
}

TEST_CLASS(CoreCharmSortTests)
{
public:
	TEST_METHOD(RefusesBadTypeIdValueName)
	{
		CCharmSortProbe obj;
		Assert::IsFalse(obj.UpdateCharm(1, 10, "a", 2, 5));
		Assert::IsFalse(obj.UpdateCharm(1, 10, "a", -1, 5));
		Assert::IsFalse(obj.UpdateCharm(0, 10, "a", 0, 5));
		Assert::IsFalse(obj.UpdateCharm(1, 10, "a", 0, 0));
		Assert::IsFalse(obj.UpdateCharm(1, 10, "a", 0, -3));
		Assert::IsFalse(obj.UpdateCharm(1, 10, NULL, 0, 5));
		Assert::AreEqual(0u, (unsigned)obj.Set(0).size());
		Assert::AreEqual(0u, (unsigned)obj.Set(1).size());
	}

	TEST_METHOD(InsertsDescendingWithRecord)
	{
		CCharmSortProbe obj;
		Assert::IsTrue(obj.UpdateCharm(11, 5, "low", 0, 3));
		Assert::IsTrue(obj.UpdateCharm(12, 7, "high", 0, 9));
		Assert::IsTrue(obj.UpdateCharm(13, 6, "mid", 0, 5));
		const std::vector<CHARM_INFO>& v = obj.Set(0);
		Assert::AreEqual(3u, (unsigned)v.size());
		Assert::AreEqual(12u, (unsigned)v[0].id);
		Assert::AreEqual(9, v[0].nValue);
		Assert::AreEqual(7, v[0].nLevel);
		Assert::AreEqual("high", v[0].szName);
		Assert::AreEqual(13u, (unsigned)v[1].id);
		Assert::AreEqual(11u, (unsigned)v[2].id);
		Assert::AreEqual(0u, (unsigned)obj.Set(1).size());
		Assert::AreEqual(0u, (unsigned)obj.Set(2).size());
	}

	TEST_METHOD(NameCutTo15)
	{
		CCharmSortProbe obj;
		Assert::IsTrue(obj.UpdateCharm(1, 1, "abcdefghijklmnopqrst", 1, 1));
		Assert::AreEqual("abcdefghijklmno", obj.Set(1)[0].szName);
	}

	TEST_METHOD(CapsAt120)
	{
		CCharmSortProbe obj;
		for(int i = 1; i <= 120; i++)
			Assert::IsTrue(obj.UpdateCharm(1000 + i, 1, "x", 1, 1000 + i));
		Assert::AreEqual(120u, (unsigned)obj.Set(1).size());
		Assert::IsTrue(obj.UpdateCharm(5000, 1, "y", 1, 1));
		Assert::AreEqual(120u, (unsigned)obj.Set(1).size());
		Assert::AreEqual(0, obj.GetRank(5000, 1));
		Assert::IsTrue(obj.UpdateCharm(5001, 1, "z", 1, 99999));
		Assert::AreEqual(120u, (unsigned)obj.Set(1).size());
		Assert::AreEqual(1, obj.GetRank(5001, 1));
		Assert::AreEqual(0, obj.GetRank(1001, 1));
		Assert::AreEqual(120, obj.GetRank(1002, 1));
	}

	TEST_METHOD(RanksOneBasedPerList)
	{
		CCharmSortProbe obj;
		obj.UpdateCharm(21, 1, "a", 0, 50);
		obj.UpdateCharm(22, 1, "b", 0, 40);
		obj.UpdateCharm2(31, 1, "c", 1, 10);
		obj.UpdateCharm2(32, 1, "d", 1, 20);
		Assert::AreEqual(1, obj.GetRank(21, 0));
		Assert::AreEqual(2, obj.GetRank(22, 0));
		Assert::AreEqual(0, obj.GetRank(21, 1));
		Assert::AreEqual(0, obj.GetRank(0, 0));
		Assert::AreEqual(0, obj.GetRank(21, 2));
		Assert::AreEqual(2, obj.GetRank2(31, 1));
		Assert::AreEqual(1, obj.GetRank2(32, 1));
		Assert::AreEqual(0, obj.GetRank2(21, 0));
		Assert::AreEqual(0, obj.GetRank(31, 1));
		Assert::AreEqual(2u, (unsigned)obj.Set(3).size());
	}
};

TEST_CLASS(CharmSortSendListTests)
{
public:
	TEST_METHOD(SendListRefusesWithoutSending)
	{
		CCharmSortMgr obj;
		CUser* pFake = reinterpret_cast<CUser*>(4);
		Assert::IsFalse(obj.SendList(NULL, 1, 0));
		Assert::IsFalse(obj.SendList(pFake, 0, 0));
		Assert::IsFalse(obj.SendList(pFake, -1, 1));
		Assert::IsFalse(obj.SendList(pFake, 1, 2));
	}
};
