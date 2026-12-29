#include "stdafx.h"
#include "MyShell.h"
#include "DlgInvestMoney.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgInvestMoney>::value, "");
static_assert(std::is_same<decltype(&CDlgInvestMoney::Show), BOOL (CDlgInvestMoney::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgInvestMoney::IsCaptureKey), BOOL (CDlgInvestMoney::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgInvestMoneyProbe
{
    static_assert(CDlgInvestMoney::IDD == 454, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgInvestMoney, m_nType), int)
        MK_NEXT(offsetof(CDlgInvestMoney, m_rcBtnDepot), CRect)
        MK_NEXT(offsetof(CDlgInvestMoney, m_rcBtnOk), CRect)
        MK_NEXT(offsetof(CDlgInvestMoney, m_rcBtnCancel), CRect)
        MK_NEXT(offsetof(CDlgInvestMoney, m_nChangeCount), int)
        MK_NEXT(offsetof(CDlgInvestMoney, m_StaText3), CMyStatic)
        MK_NEXT(offsetof(CDlgInvestMoney, m_StaText2), CMyStatic)
        MK_NEXT(offsetof(CDlgInvestMoney, m_StaText1), CMyStatic)
        MK_NEXT(offsetof(CDlgInvestMoney, m_ImgMoney), CMyImage)
        MK_NEXT(offsetof(CDlgInvestMoney, m_EdtMoney), CMyEdit)
        MK_NEXT(offsetof(CDlgInvestMoney, m_BtnDepot), CMyButton)
        MK_NEXT(offsetof(CDlgInvestMoney, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgInvestMoney, m_BtnCancel), CMyButton)
    }
};

TEST_CLASS(ClientDlgInvestMoneyHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgInvestMoneyProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgInvestMoney) == RoundUp(o, __alignof(CDlgInvestMoney)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgInvestMoney, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgInvestMoney, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
