#include "stdafx.h"
#include "MyShell.h"
#include "DlgFriendShare.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgFriendShare>::value, "");
static_assert(std::is_polymorphic<CDlgFriendShare>::value, "");
static_assert(std::is_same<decltype(&CDlgFriendShare::Show), BOOL (CDlgFriendShare::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgFriendShare::PreTranslateMessage), BOOL (CDlgFriendShare::*)(MSG*)>::value, "");
static_assert(std::is_same<decltype(&CDlgFriendShare::UpdateList), void (CDlgFriendShare::*)()>::value, "");
static_assert(CDlgFriendShare::ROW_AMOUNT == 15, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);
#define MK_STA(m) MK_NEXT(offsetof(CDlgFriendShare, m), CMyStatic)
#define MK_BTN(m) MK_NEXT(offsetof(CDlgFriendShare, m), CMyButton)

struct DlgFriendShareProbe
{
    static_assert(CDlgFriendShare::IDD == 644, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgFriendShare, m_pStaRank), CMyStatic*[15])
        MK_NEXT(offsetof(CDlgFriendShare, m_pStaName), CMyStatic*[15])
        MK_NEXT(offsetof(CDlgFriendShare, m_pStaExp), CMyStatic*[15])
        MK_NEXT(offsetof(CDlgFriendShare, m_pBtnChat), CMyButton*[15])
        MK_NEXT(offsetof(CDlgFriendShare, m_nPage), int)
        MK_NEXT(offsetof(CDlgFriendShare, m_nPageMax), int)
        MK_NEXT(offsetof(CDlgFriendShare, m_nSelect), int)
        MK_NEXT(offsetof(CDlgFriendShare, m_nIconSize), int)
        MK_NEXT(offsetof(CDlgFriendShare, m_ImgTitle), CMyImage)
        MK_STA(m_StaRank15) MK_STA(m_StaRank14) MK_STA(m_StaRank13) MK_STA(m_StaRank12) MK_STA(m_StaRank11)
        MK_STA(m_StaName15) MK_STA(m_StaName14) MK_STA(m_StaName13) MK_STA(m_StaName12) MK_STA(m_StaName11)
        MK_STA(m_StaExp15) MK_STA(m_StaExp14) MK_STA(m_StaExp13) MK_STA(m_StaExp12) MK_STA(m_StaExp11)
        MK_BTN(m_BtnChat15) MK_BTN(m_BtnChat14) MK_BTN(m_BtnChat13) MK_BTN(m_BtnChat12) MK_BTN(m_BtnChat11)
        MK_BTN(m_BtnChat1) MK_BTN(m_BtnChat2) MK_BTN(m_BtnChat3) MK_BTN(m_BtnChat4) MK_BTN(m_BtnChat5)
        MK_BTN(m_BtnChat6) MK_BTN(m_BtnChat7) MK_BTN(m_BtnChat8) MK_BTN(m_BtnChat9) MK_BTN(m_BtnChat10)
        MK_STA(m_StaInfo) MK_STA(m_StaPage)
        MK_BTN(m_BtnPageDown) MK_BTN(m_BtnPageUp)
        MK_STA(m_StaTitle) MK_STA(m_StaText3) MK_STA(m_StaText2) MK_STA(m_StaText1) MK_STA(m_StaRankTitle)
        MK_STA(m_StaRank9) MK_STA(m_StaRank8) MK_STA(m_StaRank7) MK_STA(m_StaRank6) MK_STA(m_StaRank5)
        MK_STA(m_StaRank4) MK_STA(m_StaRank3) MK_STA(m_StaRank2) MK_STA(m_StaRank10) MK_STA(m_StaRank1)
        MK_STA(m_StaNameTitle)
        MK_STA(m_StaName9) MK_STA(m_StaName8) MK_STA(m_StaName7) MK_STA(m_StaName6) MK_STA(m_StaName5)
        MK_STA(m_StaName4) MK_STA(m_StaName3) MK_STA(m_StaName2) MK_STA(m_StaName10) MK_STA(m_StaName1)
        MK_STA(m_StaExp9) MK_STA(m_StaExp8) MK_STA(m_StaExp7) MK_STA(m_StaExp6) MK_STA(m_StaExp5)
        MK_STA(m_StaExp4) MK_STA(m_StaExp3) MK_STA(m_StaExp2) MK_STA(m_StaExp10) MK_STA(m_StaExp1)
        MK_STA(m_StaExpTitle)
        MK_BTN(m_BtnClose) MK_BTN(m_BtnClaim) MK_BTN(m_BtnHelp) MK_BTN(m_BtnCloseX)
    }
};

TEST_CLASS(ClientDlgFriendShareHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgFriendShareProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgFriendShare) == RoundUp(o, __alignof(CDlgFriendShare)));
    }
};
