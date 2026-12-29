#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "User.h"
#include "NetMsg.h"
#include "MsgTrade.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(_MSG_TRADE == 1056, "");

static_assert(_TRADE_APPLY == 1 && _TRADE_QUIT == 2 && _TRADE_OPEN == 3 && _TRADE_SUCCESS == 4 && _TRADE_FALSE == 5, "");
static_assert(_TRADE_ADDITEM == 6 && _TRADE_ADDMONEY == 7 && _TRADE_MONEYALL == 8 && _TRADE_SELFMONEYALL == 9 && _TRADE_OK == 10, "");
static_assert(_TRADE_ADDITEMFAIL == 11 && _TRADE_EMONEYALL == 12 && _TRADE_ADDEMONEY == 13 && _TRADE_SELF_EMONEYALL == 14, "");
static_assert(_TRADE_MONEYFULL_TARGET == 15 && _TRADE_MONEYFULL_SELF == 16 && _TRADE_PLUNDER_FAIL == 17, "");

static_assert(CUser::APPLY_TRADE == 3, "");
static_assert(_TXTATR_MESSAGEBOX == 2112, "");

TEST_CLASS(MapGroupMsgTradeTests)
{
public:
	TEST_METHOD(TradeProtectedAccountTextsAreTheImageBytes)
	{
		Assert::AreEqual(0, strcmp("Unable to trade with this player.", STR_PROTECTED_ACCOUNT_DEAL_DISABLE));
		Assert::AreEqual(0, strncmp("This account is protected against loss.", STR_PROTECTED_ACCOUNT_PROPERTY_DISABLE, 39));
	}

};
