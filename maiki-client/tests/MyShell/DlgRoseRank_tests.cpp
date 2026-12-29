#include "stdafx.h"
#include "MyShell.h"
#include "DlgRoseRank.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgRoseRank>::value, "");
static_assert(std::is_polymorphic<CDlgRoseRank>::value, "");
static_assert(std::is_same<decltype(&CDlgRoseRank::Show), BOOL (CDlgRoseRank::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgRoseRank::SetMode), void (CDlgRoseRank::*)(int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgRoseRankProbe
{
    static_assert(CDlgRoseRank::IDD == 614, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgRoseRank, m_StaNotInRank), CMyStatic)
        MK_NEXT(offsetof(CDlgRoseRank, m_StaRoseAmount), CMyStatic)
        MK_NEXT(offsetof(CDlgRoseRank, m_BtnRedRank), CMyButton)
        MK_NEXT(offsetof(CDlgRoseRank, m_StaWhiteAllNum), CMyStatic)
        MK_NEXT(offsetof(CDlgRoseRank, m_StaWhiteGiven), CMyStatic)
        MK_NEXT(offsetof(CDlgRoseRank, m_StaWhiteAll), CMyStatic)
        MK_NEXT(offsetof(CDlgRoseRank, m_StaWhiteTodayNum), CMyStatic)
        MK_NEXT(offsetof(CDlgRoseRank, m_StaWhiteToday), CMyStatic)
        MK_NEXT(offsetof(CDlgRoseRank, m_StaRedTodayNum), CMyStatic)
        MK_NEXT(offsetof(CDlgRoseRank, m_StaRedToday), CMyStatic)
        MK_NEXT(offsetof(CDlgRoseRank, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgRoseRank, m_StaGiverName), CMyStatic)
        MK_NEXT(offsetof(CDlgRoseRank, m_StaRedGiven), CMyStatic)
        MK_NEXT(offsetof(CDlgRoseRank, m_StaRedAllNum), CMyStatic)
        MK_NEXT(offsetof(CDlgRoseRank, m_StaRedAll), CMyStatic)
        MK_NEXT(offsetof(CDlgRoseRank, m_StaRankNo), CMyStatic)
        MK_NEXT(offsetof(CDlgRoseRank, m_StaPlayerName), CMyStatic)
        MK_NEXT(offsetof(CDlgRoseRank, m_StaLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgRoseRank, m_LstGiver), CMyList)
        MK_NEXT(offsetof(CDlgRoseRank, m_LstRank), CMyList)
        MK_NEXT(offsetof(CDlgRoseRank, m_BtnWhiteRank), CMyButton)
        MK_NEXT(offsetof(CDlgRoseRank, m_BtnPageUp), CMyButton)
        MK_NEXT(offsetof(CDlgRoseRank, m_BtnPageDown), CMyButton)
        MK_NEXT(offsetof(CDlgRoseRank, m_BtnTodayGiver), CMyButton)
        MK_NEXT(offsetof(CDlgRoseRank, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgRoseRank, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgRoseRank, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgRoseRank, m_nPage), int)
        MK_NEXT(offsetof(CDlgRoseRank, m_dwQueryTime), DWORD)
        MK_NEXT(offsetof(CDlgRoseRank, m_dwQueryInterval), DWORD)
        MK_NEXT(offsetof(CDlgRoseRank, m_nMode), int)
    }
};

TEST_CLASS(ClientDlgRoseRankHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgRoseRankProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgRoseRank) == RoundUp(o, __alignof(CDlgRoseRank)));
    }
    TEST_METHOD(TheDrawnPointShownFlagCreatedByteAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgRoseRank, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgRoseRank, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgRoseRank, m_bCreated) == offsetof(CMyDialog, m_bCreated));
        Assert::IsTrue(offsetof(CDlgRoseRank, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
