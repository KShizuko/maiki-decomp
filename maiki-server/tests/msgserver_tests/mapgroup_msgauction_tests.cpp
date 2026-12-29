#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "NetMsg.h"
#include "MsgAuction.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct CMsgAuctionLayout : CMsgAuction { using CMsgAuction::m_unMsgType; void SetType(OBJID t) { m_unMsgType = t; } };
typedef CMsgAuction::MSG_Info	AU;

static_assert(offsetof(AU, idNpc) == 0x00 && offsetof(AU, idItem) == 0x04 && offsetof(AU, nAuction) == 0x08 && offsetof(AU, dwValue) == 0x0C, "");
static_assert(offsetof(AU, szName) == 0x10 && offsetof(AU, dwData) == 0x10 && sizeof(AU) == 0x14, "");
static_assert(sizeof(CMsgAuction) == 0x42C && offsetof(CMsgAuction, m_StrPacker) == 0x41C && offsetof(CMsgAuction, m_pInfo) == 0x428, "");
static_assert(_MSG_AUCTION == 0x7FB, "");
static_assert(AUCTION_ADD == 0 && AUCTION_BID == 1 && AUCTION_NEW == 2 && AUCTION_HINT_USER == 3 && AUCTION_HAMMER == 4 && AUCTION_ITEM_INFO == 5
		&& AUCTION_ITEM_INFO_EUDEMON == 6 && AUCTION_ITEM_INFO_NPC == 7, "");
static_assert(_MAX_MSGSIZE - sizeof(AU) + sizeof(OBJID) == 0x3F0, "");

TEST_CLASS(MapGroupMsgAuctionTests)
{
public:
	TEST_METHOD(AuctionPointsAtTheBody)
	{
		CMsgAuction msg;
		Assert::IsTrue((const void*)msg.m_pInfo == (const void*)msg.GetBuf());
		Assert::AreEqual((OBJID)0, msg.GetType());
	}

	TEST_METHOD(AuctionNamedBuilderMatchesTheContract)
	{
		CMsgAuction msg;
		char szName[] = "Seller";
		Assert::IsTrue(msg.Create(szName, 0x1234567, 5000, AUCTION_NEW) == TRUE);
		Assert::AreEqual((OBJID)_MSG_AUCTION, msg.GetType());
		const unsigned char want[] = { 0,0,0,0,  0x67,0x45,0x23,0x01,  2,0,0,0,  0x88,0x13,0,0,  1, 6, 'S','e','l','l','e','r' };
		Assert::AreEqual((int)sizeof(want), msg.GetSize());
		Assert::AreEqual(0, memcmp(msg.GetBuf(), want, sizeof(want)));
	}

	TEST_METHOD(AuctionDataBuilderMatchesTheContract)
	{
		CMsgAuction msg;
		Assert::IsTrue(msg.Create((OBJID)0x2711, 300, AUCTION_HAMMER) == TRUE);
		const unsigned char want[] = { 0,0,0,0,  0,0,0,0,  4,0,0,0,  0x2C,0x01,0,0,  0x11,0x27,0,0 };
		Assert::AreEqual((int)sizeof(want), msg.GetSize());
		Assert::AreEqual(0, memcmp(msg.GetBuf(), want, sizeof(want)));
	}

	TEST_METHOD(AuctionParsesOnlyItsType)
	{
		unsigned char buf[0x14] = { 0x6C,0x07,0,0,  0x39,0x30,0,0,  6,0,0,0,  0,0,0,0,  0,0,0,0 };
		CMsgAuctionLayout msg;
		Assert::IsTrue(msg.Create((char*)buf, sizeof(buf)) == FALSE);
		msg.SetType(_MSG_AUCTION);
		Assert::IsTrue(msg.Create((char*)buf, sizeof(buf)) == TRUE);
		Assert::AreEqual((OBJID)1900, msg.m_pInfo->idNpc);
		Assert::AreEqual((OBJID)12345, msg.m_pInfo->idItem);
		Assert::AreEqual((int)AUCTION_ITEM_INFO_EUDEMON, msg.m_pInfo->nAuction);
		msg.SetType(_MSG_AUCTION + 1);
		Assert::IsTrue(msg.Create((char*)buf, sizeof(buf)) == FALSE);
	}
};
