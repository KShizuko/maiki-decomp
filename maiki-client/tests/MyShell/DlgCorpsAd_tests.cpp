#include "stdafx.h"
#include "MyShell.h"
#include "DlgCorpsAd.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(CDlgCorpsAd::IDD == 688, "");
static_assert(std::is_base_of<CMyDialog, CDlgCorpsAd>::value, "");
static_assert(0xE0 + 0x150 + 0x140 + 4 * 0x2A4 + 4 * 4 == 0xE10, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

typedef CMyButton* PBUTTONS[4];
#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

TEST_CLASS(ClientDlgCorpsAdHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgCorpsAd, m_StaInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsAd, m_EdtText), CMyEdit)
        MK_NEXT(offsetof(CDlgCorpsAd, m_BtnAmend), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsAd, m_BtnIncome), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsAd, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsAd, m_BtnBid), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsAd, m_pBtnShow), PBUTTONS)
        Assert::IsTrue(sizeof(CDlgCorpsAd) == RoundUp(o, __alignof(CDlgCorpsAd)));
    }

    TEST_METHOD(ThreeRanksManageTheAdvertisement)
    {
        Assert::IsTrue(CorpsAdCanManage(1000));
        Assert::IsTrue(CorpsAdCanManage(990));
        Assert::IsTrue(CorpsAdCanManage(920));
        Assert::IsFalse(CorpsAdCanManage(980));
        Assert::IsFalse(CorpsAdCanManage(0));
        Assert::IsFalse(CorpsAdCanManage(1001));
    }

    TEST_METHOD(TheButtonsStandInACentredRow)
    {
        RECT rect = { 100, 50, 500, 300 };
        Assert::AreEqual(165, CorpsAdButtonLeft(rect, 1));
        Assert::AreEqual(115, CorpsAdButtonLeft(rect, 2));
        Assert::AreEqual(65, CorpsAdButtonLeft(rect, 3));
        RECT rcSmall = { 0, 0, 65, 10 };
        Assert::AreEqual(-2, CorpsAdButtonLeft(rcSmall, 1));
    }
};
