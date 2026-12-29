#include "stdafx.h"
#include "MyShell.h"
#include "DlgContributeRank.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgContributeRank>::value, "");
static_assert(std::is_polymorphic<CDlgContributeRank>::value, "");
static_assert(std::is_same<decltype(&CDlgContributeRank::Show), BOOL (CDlgContributeRank::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgContributeRank::SetPage), void (CDlgContributeRank::*)(int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgContributeRankProbe
{
    static_assert(CDlgContributeRank::IDD == 506, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgContributeRank, m_BtnEmoney), CMyButton)
        MK_NEXT(offsetof(CDlgContributeRank, m_BtnAll), CMyButton)
        MK_NEXT(offsetof(CDlgContributeRank, m_BtnFinance), CMyButton)
        MK_NEXT(offsetof(CDlgContributeRank, m_BtnExploit), CMyButton)
        MK_NEXT(offsetof(CDlgContributeRank, m_BtnEud), CMyButton)
        MK_NEXT(offsetof(CDlgContributeRank, m_BtnEducate), CMyButton)
        MK_NEXT(offsetof(CDlgContributeRank, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgContributeRank, m_StaDesc), CMyStatic)
        MK_NEXT(offsetof(CDlgContributeRank, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgContributeRank, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgContributeRank, m_BtnRedRose), CMyButton)
        MK_NEXT(offsetof(CDlgContributeRank, m_BtnWhiteRose), CMyButton)
    }
};

TEST_CLASS(ClientDlgContributeRankHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgContributeRankProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgContributeRank) == RoundUp(o, __alignof(CDlgContributeRank)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgContributeRank, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgContributeRank, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgContributeRank, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
