#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <map>
#include "CppUnitTest.h"

#define	protected	public
#include "OnlineEudemonMgr.h"
#undef	protected

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

TEST_CLASS(OnlineEudemonMgrTests)
{
public:
	TEST_METHOD(AddRefusesAZeroId)
	{
		COnlineEudemonMgr mgr;
		mgr.Add(0, 2000000001, 30001);
		mgr.Add(1001, 0, 30001);
		mgr.Add(1001, 2000000001, 0);
		Assert::AreEqual((size_t)0, mgr.m_mapEudByCard.size());
		Assert::AreEqual((size_t)0, mgr.m_mapEudByItem.size());
		Assert::AreEqual((size_t)0, mgr.m_mapItemByCard.size());
	}

	TEST_METHOD(AddKeepsThreeMaps)
	{
		COnlineEudemonMgr mgr;
		mgr.Add(1001, 2000000001, 30001);
		Assert::AreEqual((OBJID)2000000001, mgr.GetEudemonByCard(1001));
		Assert::AreEqual((OBJID)2000000001, mgr.m_mapEudByItem[30001]);
		Assert::AreEqual((OBJID)30001, mgr.m_mapItemByCard[1001]);
		Assert::AreEqual((OBJID)0, mgr.GetEudemonByCard(1002));
		mgr.Add(1001, 2000000002, 30002);
		Assert::AreEqual((OBJID)2000000002, mgr.GetEudemonByCard(1001));
		Assert::AreEqual((size_t)2, mgr.m_mapEudByItem.size());
	}

	TEST_METHOD(DelErasesTheCardAndItsItem)
	{
		COnlineEudemonMgr mgr;
		mgr.Add(1001, 2000000001, 30001);
		mgr.Add(1002, 2000000002, 30002);
		mgr.Del(1001);
		Assert::AreEqual((OBJID)0, mgr.GetEudemonByCard(1001));
		Assert::IsTrue(mgr.m_mapEudByItem.find(30001) == mgr.m_mapEudByItem.end());
		Assert::IsTrue(mgr.m_mapItemByCard.find(1001) == mgr.m_mapItemByCard.end());
		Assert::AreEqual((OBJID)2000000002, mgr.GetEudemonByCard(1002));
		mgr.Del(9999);
		Assert::AreEqual((size_t)1, mgr.m_mapEudByCard.size());
		Assert::IsTrue(mgr.Create(7));
		Assert::AreEqual((PROCESS_ID)7, mgr.m_idProcess);
	}
};
