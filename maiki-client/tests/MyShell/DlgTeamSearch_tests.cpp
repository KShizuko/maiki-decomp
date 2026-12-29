#include "stdafx.h"
#include "MyShell.h"
#include "DlgTeamSearch.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTeamSearch>::value, "");
static_assert(std::is_polymorphic<CDlgTeamSearch>::value, "");
static_assert(std::is_same<decltype(&CDlgTeamSearch::Show), BOOL (CDlgTeamSearch::*)()>::value, "");
static_assert(TEAMSEARCH_PAGE_AMOUNT == 10, "");
static_assert(BG_IMAGE == 2, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTeamSearchProbe
{
    static_assert(CDlgTeamSearch::IDD == 649, "");

    static void CheckRows(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTeamSearch, m_pBtnDetail), CMyButton*[TEAMSEARCH_PAGE_AMOUNT])
        MK_NEXT(offsetof(CDlgTeamSearch, m_pBtnInvite), CMyButton*[TEAMSEARCH_PAGE_AMOUNT])
        MK_NEXT(offsetof(CDlgTeamSearch, m_pStaName), CMyStatic*[TEAMSEARCH_PAGE_AMOUNT])
        MK_NEXT(offsetof(CDlgTeamSearch, m_pStaLev), CMyStatic*[TEAMSEARCH_PAGE_AMOUNT])
        MK_NEXT(offsetof(CDlgTeamSearch, m_pImgExp), CMyImage*[TEAMSEARCH_PAGE_AMOUNT])
        MK_NEXT(offsetof(CDlgTeamSearch, m_nCurPage), DWORD)
        MK_NEXT(offsetof(CDlgTeamSearch, m_nPageAmount), int)
    }

    static void CheckWidgets(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTeamSearch, m_StaPage), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnTurnL), CMyButton)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnTurnR), CMyButton)
        MK_NEXT(offsetof(CDlgTeamSearch, m_StaNameTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamSearch, m_StaName1), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamSearch, m_StaName2), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamSearch, m_StaName3), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamSearch, m_StaName4), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamSearch, m_StaName5), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamSearch, m_StaName6), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamSearch, m_StaName7), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamSearch, m_StaName8), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamSearch, m_StaName9), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamSearch, m_StaName10), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamSearch, m_StaLevTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamSearch, m_StaLev1), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamSearch, m_StaLev2), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamSearch, m_StaLev3), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamSearch, m_StaLev4), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamSearch, m_StaLev5), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamSearch, m_StaLev6), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamSearch, m_StaLev7), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamSearch, m_StaLev8), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamSearch, m_StaLev9), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamSearch, m_StaLev10), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamSearch, m_ImgExp1), CMyImage)
        MK_NEXT(offsetof(CDlgTeamSearch, m_ImgExp2), CMyImage)
        MK_NEXT(offsetof(CDlgTeamSearch, m_ImgExp3), CMyImage)
        MK_NEXT(offsetof(CDlgTeamSearch, m_ImgExp4), CMyImage)
        MK_NEXT(offsetof(CDlgTeamSearch, m_ImgExp5), CMyImage)
        MK_NEXT(offsetof(CDlgTeamSearch, m_ImgExp6), CMyImage)
        MK_NEXT(offsetof(CDlgTeamSearch, m_ImgExp7), CMyImage)
        MK_NEXT(offsetof(CDlgTeamSearch, m_ImgExp8), CMyImage)
        MK_NEXT(offsetof(CDlgTeamSearch, m_ImgExp9), CMyImage)
        MK_NEXT(offsetof(CDlgTeamSearch, m_ImgExp10), CMyImage)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnInvite1), CMyButton)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnInvite2), CMyButton)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnInvite3), CMyButton)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnInvite4), CMyButton)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnInvite5), CMyButton)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnInvite6), CMyButton)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnInvite7), CMyButton)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnInvite8), CMyButton)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnInvite9), CMyButton)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnInvite10), CMyButton)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnDetail1), CMyButton)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnDetail2), CMyButton)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnDetail3), CMyButton)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnDetail4), CMyButton)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnDetail5), CMyButton)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnDetail6), CMyButton)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnDetail7), CMyButton)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnDetail8), CMyButton)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnDetail9), CMyButton)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnDetail10), CMyButton)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnCloseX), CMyButton)
        MK_NEXT(offsetof(CDlgTeamSearch, m_BtnClose), CMyButton)
    }
};

TEST_CLASS(ClientDlgTeamSearchHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgTeamSearchProbe::CheckRows(o);
        DlgTeamSearchProbe::CheckWidgets(o);
        Assert::IsTrue(sizeof(CDlgTeamSearch) == RoundUp(o, __alignof(CDlgTeamSearch)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgTeamSearch, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgTeamSearch, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgTeamSearch, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
