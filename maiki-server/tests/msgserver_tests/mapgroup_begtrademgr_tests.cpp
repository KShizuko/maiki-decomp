#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <vector>
#include <map>
#include "CppUnitTest.h"

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif
#include "BegTradeMgr.h"
#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

#ifdef	NDEBUG
static_assert(offsetof(CTradeList, m_bOwner) == 0x00 && offsetof(CTradeList, m_nType) == 0x04, "");
static_assert(offsetof(CTradeList, m_idSort) == 0x08 && offsetof(CTradeList, m_setData) == 0x0C, "");
static_assert(offsetof(CTradeSortSet, m_setSort) == 0x00, "");
static_assert(offsetof(CBegTradeMgr, m_idProcess) == 0x04 && offsetof(CBegTradeMgr, m_setTrade) == 0x08, "");
static_assert(offsetof(CAutoTradeMgr, m_setFinishType) == 0x04, "");
#endif

TEST_CLASS(CoreBegTradeCheckTests)
{
public:
	TEST_METHOD(TradeTypeIsZeroOrOne)
	{
		Assert::IsFalse(CBegTradeMgr::CheckTradeType(-1));
		Assert::IsTrue(CBegTradeMgr::CheckTradeType(0));
		Assert::IsTrue(CBegTradeMgr::CheckTradeType(1));
		Assert::IsFalse(CBegTradeMgr::CheckTradeType(2));
		Assert::IsFalse(CBegTradeMgr::CheckTradeType((int)0x80000000));
	}
	TEST_METHOD(PriceTypeIsGoldOrEmoney)
	{
		Assert::IsFalse(CBegTradeMgr::CheckPriceType(-1));
		Assert::IsTrue(CBegTradeMgr::CheckPriceType(0));
		Assert::IsTrue(CBegTradeMgr::CheckPriceType(1));
		Assert::IsFalse(CBegTradeMgr::CheckPriceType(2));
	}
	TEST_METHOD(DataTypeBounds)
	{
		Assert::AreEqual(10, (int)BTTYPE_BEGIN);
		Assert::AreEqual(27, (int)BTTYPE_END);
	}
	TEST_METHOD(TradeColumns)
	{
		Assert::AreEqual(1, (int)TRADE_Type);
		Assert::AreEqual(2, (int)TRADE_Sort);
		Assert::AreEqual(3, (int)TRADE_PlayerID);
		Assert::AreEqual(4, (int)TRADE_NeedData);
		Assert::AreEqual(5, (int)TRADE_Price);
		Assert::AreEqual(6, (int)TRADE_PriceType);
		Assert::AreEqual(7, (int)TRADE_PublishDate);
		Assert::AreEqual(8, (int)TRADE_AutoFinish);
		Assert::AreEqual(4, (int)FINISHTYPE_AttrTypeCoe);
	}
};

TEST_CLASS(CoreTradeListTests)
{
public:
	TEST_METHOD(NewListIsEmptyAndKeepsItsSort)
	{
		CTradeList list(1, 1234517, false);
		Assert::AreEqual(0, list.GetAmount());
		Assert::AreEqual((OBJID)1234517, list.GetSort());
	}
};
