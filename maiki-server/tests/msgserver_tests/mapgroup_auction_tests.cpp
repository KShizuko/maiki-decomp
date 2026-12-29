#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include "CppUnitTest.h"
#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif

#include "MapGroup.h"
#include "Auction.h"
#include "MsgItemInfo.h"
#include "MsgItem.h"

#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(ITEMPOSITION_AUCTION_STORAGE == 0xCF && AUCTION_CHIP == 0xAFC80, "");
static_assert(ITEMDATA_TYPE == 1 && ITEMDATA_PLAYERID == 3 && ITEMDATA_DATA == 13 && ITEMDATA_MONOPOLY == 110, "");
static_assert(USERDATA_SHADINESS_EMONEY == 98 && ITEMTYPE_kind40 == 40, "");
static_assert(ITEMINFO_AUCTION == 5 && ITEMACT_QUERYMONEYSAVED == 9 && _TXTATR_SYSTEM == 0x7D5, "");

#ifdef	NDEBUG
static_assert(sizeof(CAuction) == 0x58, "");
static_assert(offsetof(CAuction, m_nState) == 0x04 && offsetof(CAuction, m_nCountUp) == 0x08 && offsetof(CAuction, m_idAuction) == 0x0C
		&& offsetof(CAuction, m_pAuctionStorage) == 0x10 && offsetof(CAuction, m_pPackage) == 0x14 && offsetof(CAuction, m_pAuctionInfo) == 0x18, "");
static_assert(offsetof(CAuction, m_Current) == 0x1C && offsetof(CAuction, m_tHammer) == 0x44 && offsetof(CAuction, m_tBroadcast) == 0x48
		&& offsetof(CAuction, m_tClock) == 0x4C && offsetof(CAuction, m_idProcess) == 0x54, "");
#endif

namespace
{
	class CAuctionProbe : public IAuction
	{
	public:
		virtual void	ProbeNext()		= 0;
	};
}

TEST_CLASS(AuctionTests)
{
public:
#ifdef	NDEBUG
	template<class F> static int Slot(F f)
	{
		static_assert(sizeof(F) == 4, "");
		unsigned char* p = 0;
		memcpy(&p, &f, sizeof(f));
		while (p[0] == 0xE9)
			p += 5 + *(int*)(p + 1);
		if (p[0] == 0x8B && p[1] == 0x01 && p[2] == 0xFF && p[3] == 0x60)
			return p[4] / 4;
		if (p[0] == 0x8B && p[1] == 0x01 && p[2] == 0xFF && p[3] == 0x20)
			return 0;
		return -1 - 0x100 * p[0] - 0x10000 * p[1];
	}

	TEST_METHOD(AuctionSlots)
	{
		Assert::AreEqual(0, Slot(&IAuction::JoinAuction));
		Assert::AreEqual(1, Slot(&IAuction::ShoutPrice));
		Assert::AreEqual(2, Slot(&IAuction::SendAuctionItemInfo));
		Assert::AreEqual(3, Slot(&IAuction::OnTimer));
		Assert::AreEqual(4, Slot(&IAuction::Create));
		Assert::AreEqual(5, Slot(&IAuction::Release));
		Assert::AreEqual(6, Slot(&IAuction::QueryPackage));
		Assert::AreEqual(7, Slot(&IAuction::SysAuctionStart));
		Assert::AreEqual(8, Slot(&IAuction::CheckAuctionState));
		Assert::AreEqual(9, Slot(&IAuction::EndAuction));
		Assert::AreEqual(10, Slot(&CAuctionProbe::ProbeNext));
	}
#endif
};
