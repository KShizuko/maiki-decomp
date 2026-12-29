#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "NetMsg.h"
#include "MsgBegTradeList.h"
#include "MsgEudAttrDynaSortList.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgBegTradeListLayout : CMsgBegTradeList { typedef CMsgBegTradeList::MSG_Info INFO; using CMsgBegTradeList::m_pInfo; };
struct CMsgEudAttrDynaSortListLayout : CMsgEudAttrDynaSortList { typedef CMsgEudAttrDynaSortList::MSG_Info INFO; using CMsgEudAttrDynaSortList::m_pInfo; };

typedef CMsgBegTradeListLayout::INFO	L1;
static_assert(offsetof(L1, usMode) == 0 && offsetof(L1, nPageNo) == 4 && offsetof(L1, nType) == 8 && offsetof(L1, sAmount) == 0x0C
		&& offsetof(L1, setInfo) == 0x10 && sizeof(L1) == 0x10 + 0x1C, "");
static_assert(offsetof(BEGTRADE_LIST_INFO, idTrade) == 4 && offsetof(BEGTRADE_LIST_INFO, idSort) == 0x0C
		&& offsetof(BEGTRADE_LIST_INFO, nNeedData) == 0x10 && offsetof(BEGTRADE_LIST_INFO, nPriceType) == 0x14
		&& offsetof(BEGTRADE_LIST_INFO, dwPrice) == 0x18 && sizeof(BEGTRADE_LIST_INFO) == 0x1C, "");
static_assert(sizeof(CMsgBegTradeList) == 0x420 && offsetof(CMsgBegTradeListLayout, m_pInfo) == 0x41C, "");
static_assert(_MSG_BEGTRADELIST == 1133 && BEGTRADELIST_SORT == 2 && BEGTRADELIST_ALL == 1, "");
typedef CMsgEudAttrDynaSortListLayout::INFO	L2;
static_assert(offsetof(L2, usSubType) == 0 && offsetof(L2, nPageNo) == 4 && offsetof(L2, nPgAmount) == 8 && offsetof(L2, usPart21) == 0x0C
		&& offsetof(L2, sAmount) == 0x0E && offsetof(L2, setInfo) == 0x10 && sizeof(L2) == 0x10 + 0x2C, "");
static_assert(offsetof(EUDATTR_SORT_INFO, szName) == 4 && offsetof(EUDATTR_SORT_INFO, szUserName) == 0x14
		&& offsetof(EUDATTR_SORT_INFO, nStarLev) == 0x24 && offsetof(EUDATTR_SORT_INFO, nValue) == 0x28
		&& sizeof(EUDATTR_SORT_INFO) == 0x2C, "");
static_assert(sizeof(CMsgEudAttrDynaSortList) == 0x420 && offsetof(CMsgEudAttrDynaSortListLayout, m_pInfo) == 0x41C, "");
static_assert(_MSG_EUDATTRDYNASORTLIST == 1134, "");

static DWORD	WireDword(CNetMsg& msg, int nWire)	{ DWORD d; memcpy(&d, msg.GetBuf() + nWire - 4, 4); return d; }
static WORD		WireWord(CNetMsg& msg, int nWire)	{ WORD w; memcpy(&w, msg.GetBuf() + nWire - 4, 2); return w; }

TEST_CLASS(MapGroupMsgListsTests)
{
public:
	TEST_METHOD(BegTradeListBuildsTheFrameClientReads)
	{
		CMsgBegTradeList msg;
		Assert::IsTrue(msg.Create(3, 1, BEGTRADELIST_SORT));
		Assert::AreEqual((OBJID)1133, msg.GetType());
		Assert::AreEqual(0x14, msg.GetSize() + 4);
		Assert::AreEqual((WORD)2, WireWord(msg, 0x04));
		Assert::AreEqual((DWORD)3, WireDword(msg, 0x08));
		Assert::AreEqual((DWORD)1, WireDword(msg, 0x0C));
		Assert::AreEqual((WORD)0, WireWord(msg, 0x10));

		BEGTRADE_LIST_INFO info = { 12, 0x11223344, 1, 3405, 80, 1, 50000 };
		Assert::IsTrue(msg.Append(&info));
		info.nIndex = 13;
		Assert::IsTrue(msg.Append(&info));
		Assert::AreEqual(0x14 + 2 * 0x1C, msg.GetSize() + 4);
		Assert::AreEqual((WORD)2, WireWord(msg, 0x10));
		Assert::AreEqual((DWORD)12, WireDword(msg, 0x14));
		Assert::AreEqual((DWORD)0x11223344, WireDword(msg, 0x18));
		Assert::AreEqual((DWORD)3405, WireDword(msg, 0x20));
		Assert::AreEqual((DWORD)80, WireDword(msg, 0x24));
		Assert::AreEqual((DWORD)1, WireDword(msg, 0x28));
		Assert::AreEqual((DWORD)50000, WireDword(msg, 0x2C));
		Assert::AreEqual((DWORD)13, WireDword(msg, 0x14 + 0x1C));
	}

	TEST_METHOD(EudAttrDynaSortListBuildsTheFrameClientReads)
	{
		CMsgEudAttrDynaSortList msg;
		Assert::IsTrue(msg.Create(7, 2, 0, 14));
		Assert::AreEqual((OBJID)1134, msg.GetType());
		Assert::AreEqual(0x14, msg.GetSize() + 4);
		Assert::AreEqual((WORD)14, WireWord(msg, 0x04));
		Assert::AreEqual((DWORD)2, WireDword(msg, 0x08));
		Assert::AreEqual((DWORD)7, WireDword(msg, 0x0C));
		Assert::AreEqual((WORD)0, WireWord(msg, 0x10));
		Assert::AreEqual((WORD)0, WireWord(msg, 0x12));

		EUDATTR_SORT_INFO info;
		memset(&info, 0, sizeof(info));
		info.nRank = -11;
		strcpy(info.szName, "eud");
		strcpy(info.szUserName, "owner");
		info.nStarLev = -1;
		info.nValue = 1234;
		Assert::IsTrue(msg.Append(&info));
		Assert::AreEqual(0x14 + 0x2C, msg.GetSize() + 4);
		Assert::AreEqual((WORD)1, WireWord(msg, 0x12));
		Assert::AreEqual((DWORD)-11, WireDword(msg, 0x14));
		Assert::AreEqual(0, strcmp(msg.GetBuf() + 0x18 - 4, "eud"));
		Assert::AreEqual(0, strcmp(msg.GetBuf() + 0x28 - 4, "owner"));
		Assert::AreEqual((DWORD)-1, WireDword(msg, 0x38));
		Assert::AreEqual((DWORD)1234, WireDword(msg, 0x3C));
	}
};
