#include "stdafx.h"
#include "MyShell.h"
#include "DlgTraderApply.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTraderApply>::value, "");
static_assert(std::is_polymorphic<CDlgTraderApply>::value, "");
static_assert(std::is_same<decltype(&CDlgTraderApply::Show), BOOL (CDlgTraderApply::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTraderApply::SetState), void (CDlgTraderApply::*)(int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTraderApplyProbe
{
    static_assert(CDlgTraderApply::IDD == 677, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTraderApply, m_ImgDate), CMyImage)
        MK_NEXT(offsetof(CDlgTraderApply, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgTraderApply, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgTraderApply, m_nState), int)
    }
};

TEST_CLASS(ClientDlgTraderApplyHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgTraderApplyProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgTraderApply) == RoundUp(o, __alignof(CDlgTraderApply)));
    }
    TEST_METHOD(TheDrawnPointShownFlagCreatedFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgTraderApply, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgTraderApply, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgTraderApply, m_bCreated) == offsetof(CMyDialog, m_bCreated));
        Assert::IsTrue(offsetof(CDlgTraderApply, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
