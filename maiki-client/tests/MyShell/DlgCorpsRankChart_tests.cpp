#include "stdafx.h"
#include "MyShell.h"
#include "DlgCorpsRankChart.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCorpsRankChart>::value, "");
static_assert(std::is_polymorphic<CDlgCorpsRankChart>::value, "");
static_assert(std::is_same<decltype(&CDlgCorpsRankChart::Show), BOOL (CDlgCorpsRankChart::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCorpsRankChart::SetMode), void (CDlgCorpsRankChart::*)(int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCorpsRankChartProbe
{
    static_assert(CDlgCorpsRankChart::IDD == 609, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCorpsRankChart, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsRankChart, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsRankChart, m_StaTeamLeader), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsRankChart, m_StaSmallLeader), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsRankChart, m_StaSecondLeader), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsRankChart, m_StaNewbie), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsRankChart, m_StaLeader), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsRankChart, m_StaGuard), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsRankChart, m_StaGroupLeader), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsRankChart, m_StaElder), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsRankChart, m_BtnTeamLeader), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsRankChart, m_BtnSmallLeader), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsRankChart, m_BtnSecondLeader), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsRankChart, m_BtnNewbie), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsRankChart, m_BtnLeader), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsRankChart, m_BtnGuard), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsRankChart, m_BtnGroupLeader), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsRankChart, m_BtnElder), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsRankChart, m_BtnAllMember), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsRankChart, m_nMode), int)
        MK_NEXT(offsetof(CDlgCorpsRankChart, m_gap271C), char[0x40])
    }
};

TEST_CLASS(ClientDlgCorpsRankChartHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCorpsRankChartProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCorpsRankChart) == RoundUp(o, __alignof(CDlgCorpsRankChart)));
    }
    TEST_METHOD(TheDrawnPointShownFlagCreatedAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCorpsRankChart, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCorpsRankChart, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCorpsRankChart, m_bCreated) == offsetof(CMyDialog, m_bCreated));
        Assert::IsTrue(offsetof(CDlgCorpsRankChart, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
