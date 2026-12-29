#include "stdafx.h"
#include "MyShell.h"
#include "DlgCorpsAdBid.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(CDlgCorpsAdBid::IDD == 689, "");
static_assert(std::is_base_of<CMyDialog, CDlgCorpsAdBid>::value, "");
static_assert(0xE0 + 4 * 0x150 + 2 * 0x140 + 2 * 0x2A4 == 0xDE8, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

TEST_CLASS(ClientDlgCorpsAdBidHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgCorpsAdBid, m_StaTip), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsAdBid, m_StaMinPrice), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsAdBid, m_StaPrice), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsAdBid, m_StaInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsAdBid, m_EdtPrice), CMyEdit)
        MK_NEXT(offsetof(CDlgCorpsAdBid, m_EdtText), CMyEdit)
        MK_NEXT(offsetof(CDlgCorpsAdBid, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsAdBid, m_BtnBid), CMyButton)
        Assert::IsTrue(sizeof(CDlgCorpsAdBid) == RoundUp(o, __alignof(CDlgCorpsAdBid)));
    }

    TEST_METHOD(ABidStandsBetweenTheLowestAndTheStones)
    {
        Assert::AreEqual(0, CorpsAdBidCheck(500, 500, 500));
        Assert::AreEqual(1, CorpsAdBidCheck(499, 500, 1000));
        Assert::AreEqual(2, CorpsAdBidCheck(501, 500, 500));
        Assert::AreEqual(1, CorpsAdBidCheck(499, 500, 0));
        Assert::AreEqual(1, CorpsAdBidCheck(-1, 0, 0xFFFFFFFF));
        Assert::AreEqual(0, CorpsAdBidCheck(500, 500, 0x80000000));
    }

    TEST_METHOD(ThePriceIsReadAsVC6sAtoi)
    {
        Assert::AreEqual(0, CorpsAdBidPrice(""));
        Assert::AreEqual(12345, CorpsAdBidPrice("12345"));
        Assert::AreEqual(2147483647, CorpsAdBidPrice("2147483647"));
        Assert::AreEqual(100, CorpsAdBidPrice("4294967396"));
        Assert::AreEqual((int)0xD4A50FFF, CorpsAdBidPrice("999999999999"));
    }
};
