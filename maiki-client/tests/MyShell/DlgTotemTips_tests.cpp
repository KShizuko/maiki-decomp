#include "stdafx.h"
#include "MyShell.h"
#include "DlgTotemTips.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTotemTips>::value, "");
static_assert(std::is_polymorphic<CDlgTotemTips>::value, "");
static_assert(std::is_same<decltype(&CDlgTotemTips::Show), BOOL (CDlgTotemTips::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTotemTips::SetPage), void (CDlgTotemTips::*)(int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTotemTipsProbe
{
    static_assert(CDlgTotemTips::IDD == 605, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTotemTips, m_BtnTutorial), CMyButton)
        MK_NEXT(offsetof(CDlgTotemTips, m_StaDesc2), CMyStatic)
        MK_NEXT(offsetof(CDlgTotemTips, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgTotemTips, m_StaDesc), CMyStatic)
        MK_NEXT(offsetof(CDlgTotemTips, m_BtnClose), CMyButton)
    }
};

TEST_CLASS(ClientDlgTotemTipsHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgTotemTipsProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgTotemTips) == RoundUp(o, __alignof(CDlgTotemTips)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgTotemTips, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgTotemTips, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgTotemTips, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
