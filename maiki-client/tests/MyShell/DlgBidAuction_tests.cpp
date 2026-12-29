#include "stdafx.h"
#include "MyShell.h"
#include "DlgBidAuction.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgBidAuction>::value, "");
static_assert(std::is_polymorphic<CDlgBidAuction>::value, "");
static_assert(std::is_same<decltype(&CDlgBidAuction::Show), BOOL (CDlgBidAuction::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgBidAuctionProbe
{
    static size_t PriceAsked() { return offsetof(CDlgBidAuction, m_bPriceAsked); }
    static size_t StolenAsked() { return offsetof(CDlgBidAuction, m_bStolenAsked); }
    static size_t Change() { return offsetof(CDlgBidAuction, m_nChange); }
    static size_t Money() { return offsetof(CDlgBidAuction, m_i64Money); }
    static size_t InfoAsked() { return offsetof(CDlgBidAuction, m_bInfoAsked); }
};

TEST_CLASS(ClientDlgBidAuctionHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        Assert::IsTrue(CDlgBidAuction::IDD == 346);
        MK_NEXT(offsetof(CDlgBidAuction, m_AuctionNpcId), OBJID)
        MK_NEXT(DlgBidAuctionProbe::PriceAsked(), BOOL)
        MK_NEXT(DlgBidAuctionProbe::StolenAsked(), BOOL)
        MK_NEXT(DlgBidAuctionProbe::Change(), int)
        MK_NEXT(DlgBidAuctionProbe::Money(), __int64)
        MK_NEXT(offsetof(CDlgBidAuction, m_StaMoney), CMyStatic)
        MK_NEXT(offsetof(CDlgBidAuction, m_StaMoneyText), CMyStatic)
        MK_NEXT(offsetof(CDlgBidAuction, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgBidAuction, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgBidAuction, m_StaValueText), CMyStatic)
        MK_NEXT(offsetof(CDlgBidAuction, m_StaNameText), CMyStatic)
        MK_NEXT(offsetof(CDlgBidAuction, m_StaNowValue), CMyStatic)
        MK_NEXT(offsetof(CDlgBidAuction, m_StaBidName), CMyStatic)
        MK_NEXT(offsetof(CDlgBidAuction, m_ImgAuctionItem), CMyImage)
        MK_NEXT(offsetof(CDlgBidAuction, m_EditBidValue), CMyEdit)
        MK_NEXT(offsetof(CDlgBidAuction, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgBidAuction, m_BtnBid), CMyButton)
        MK_NEXT(DlgBidAuctionProbe::InfoAsked(), BOOL)
        Assert::IsTrue(sizeof(CDlgBidAuction) == RoundUp(o, __alignof(CDlgBidAuction)));
    }
};
