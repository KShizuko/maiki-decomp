#include "stdafx.h"
#include "MyShell.h"
#include "DlgInsHelp.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgInsHelp>::value, "");
static_assert(std::is_same<decltype(&CDlgInsHelp::Show), BOOL (CDlgInsHelp::*)()>::value, "");
static_assert(CDlgInsHelp::IDD == 272, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgInsHelpProbe
{
    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgInsHelp, m_bFlash), BOOL)
        MK_NEXT(offsetof(CDlgInsHelp, m_bTipShow), BOOL)
        MK_NEXT(offsetof(CDlgInsHelp, m_nCurTipIndex), int)
        MK_NEXT(offsetof(CDlgInsHelp, m_nActivedHelpAmount), int)
        MK_NEXT(offsetof(CDlgInsHelp, m_InsHelpBtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgInsHelp, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgInsHelp, m_InsHelpBtnTip), CMyButton)
        MK_NEXT(offsetof(CDlgInsHelp, m_InsHelpBtnPageUp), CMyButton)
        MK_NEXT(offsetof(CDlgInsHelp, m_InsHelpBtnPageDown), CMyButton)
        MK_NEXT(offsetof(CDlgInsHelp, m_InsHelpBtnMore), CMyButton)
        MK_NEXT(offsetof(CDlgInsHelp, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgInsHelp, m_nCurTipLine), int)
        MK_NEXT(offsetof(CDlgInsHelp, m_nCurTipsIndex), int)
    }
};

TEST_CLASS(ClientDlgInsHelpHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgInsHelpProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgInsHelp) == RoundUp(o, __alignof(CDlgInsHelp)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgInsHelp, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgInsHelp, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
