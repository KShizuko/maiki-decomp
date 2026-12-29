#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <map>
#include "CppUnitTest.h"

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif
#include "common.h"
#include "LostItemMgr.h"
#include "ItemData.h"
#include "AllMsg.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

#ifdef	NDEBUG
static_assert(offsetof(CLostItemMgr, m_mapGmPw) == 0x00, "");
static_assert(offsetof(GIVEBACK_INFO, usType) == 0x04 && offsetof(GIVEBACK_INFO, nData) == 0x08 && offsetof(GIVEBACK_INFO, idFrom) == 0x0C
	&& offsetof(GIVEBACK_INFO, idTarget) == 0x10 && offsetof(GIVEBACK_INFO, szTargetName) == 0x14 && sizeof(GIVEBACK_INFO) == 0x24, "");
#endif

TEST_CLASS(LostItemConstantTests)
{
public:
	TEST_METHOD(GiveBackKindsAreTheImages)
	{
		Assert::AreEqual(1, GIVEBACK_TYPE_ITEM);
		Assert::AreEqual(2, GIVEBACK_TYPE_EUDEMON);
		Assert::AreEqual(3, GIVEBACK_TYPE_EMONEY);
		Assert::AreEqual(4, GIVEBACK_TYPE_MONEY);
	}
	TEST_METHOD(GiveBackItemTypesAndStore)
	{
		Assert::AreEqual(729998, ITEMTYPE_GIVEBACK_MONEY);
		Assert::AreEqual(729999, ITEMTYPE_GIVEBACK_EMONEY);
		Assert::AreEqual(216, ITEMPOSITION_USERLOSTITEM_STORAGE);
	}
	TEST_METHOD(TimeOverIsMsgName223)
	{
		Assert::AreEqual(223, (int)NAMEACT_GIVE_BACK_OPERATE_TIMEOVER);
	}
	TEST_METHOD(GmPwColumnsInTheSelectsOrder)
	{
		Assert::AreEqual(0, (int)GMPWDATA_ID);
		Assert::AreEqual(2, (int)GMPWDATA_PASSWORD);
		Assert::AreEqual(3, (int)GMPWDATA_TIMESTAMP);
		Assert::AreEqual(4, (int)GMPWDATA_CASENUM);
	}
};
