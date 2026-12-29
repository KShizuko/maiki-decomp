#include "stdafx.h"
#include "MyShell.h"
#include "DlgNobilityList.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgNobilityList>::value, "");
static_assert(std::is_polymorphic<CDlgNobilityList>::value, "");
static_assert(std::is_same<decltype(&CDlgNobilityList::Show), BOOL (CDlgNobilityList::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgNobilityList::ShowRank), void (CDlgNobilityList::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CDlgNobilityList::GetDonation), void (CDlgNobilityList::*)(__int64*, DWORD*)>::value, "");
static_assert(NOBILITYLIST_RANK_LINES == 10 && NOBILITYLIST_TITLE_TABS == 6, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgNobilityListProbe
{
    static_assert(CDlgNobilityList::IDD == 512, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgNobilityList, m_nPage), int)
        MK_NEXT(offsetof(CDlgNobilityList, m_rcDlg), CRect)
        MK_NEXT(offsetof(CDlgNobilityList, m_pStaRank), CMyStatic*[10])
        MK_NEXT(offsetof(CDlgNobilityList, m_StaTip), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityList, m_BtnCloseShort), CMyButton)
        MK_NEXT(offsetof(CDlgNobilityList, m_BtnCloseX), CMyButton)
        MK_NEXT(offsetof(CDlgNobilityList, m_StaSelf), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityList, m_StaInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityList, m_ImgSelf), CMyImage)
        MK_NEXT(offsetof(CDlgNobilityList, m_ImgRank9), CMyImage)
        MK_NEXT(offsetof(CDlgNobilityList, m_ImgRank8), CMyImage)
        MK_NEXT(offsetof(CDlgNobilityList, m_ImgRank7), CMyImage)
        MK_NEXT(offsetof(CDlgNobilityList, m_ImgRank6), CMyImage)
        MK_NEXT(offsetof(CDlgNobilityList, m_ImgRank5), CMyImage)
        MK_NEXT(offsetof(CDlgNobilityList, m_ImgRank4), CMyImage)
        MK_NEXT(offsetof(CDlgNobilityList, m_ImgRank3), CMyImage)
        MK_NEXT(offsetof(CDlgNobilityList, m_ImgRank2), CMyImage)
        MK_NEXT(offsetof(CDlgNobilityList, m_ImgRank10), CMyImage)
        MK_NEXT(offsetof(CDlgNobilityList, m_ImgRank1), CMyImage)
        MK_NEXT(offsetof(CDlgNobilityList, m_EditDonation), CMyEdit)
        MK_NEXT(offsetof(CDlgNobilityList, m_ChkViscount), CMyCheck)
        MK_NEXT(offsetof(CDlgNobilityList, m_ChkBaron), CMyCheck)
        MK_NEXT(offsetof(CDlgNobilityList, m_ChkKing), CMyCheck)
        MK_NEXT(offsetof(CDlgNobilityList, m_ChkMarquis), CMyCheck)
        MK_NEXT(offsetof(CDlgNobilityList, m_ChkDuke), CMyCheck)
        MK_NEXT(offsetof(CDlgNobilityList, m_BtnDonate), CMyButton)
        MK_NEXT(offsetof(CDlgNobilityList, m_BtnChatEffect), CMyButton)
        MK_NEXT(offsetof(CDlgNobilityList, m_ChkEarl), CMyCheck)
        MK_NEXT(offsetof(CDlgNobilityList, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgNobilityList, m_StaPage), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityList, m_StaRank1), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityList, m_StaRank2), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityList, m_StaRank3), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityList, m_StaRank4), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityList, m_StaRank5), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityList, m_StaRank6), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityList, m_StaRank7), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityList, m_StaRank8), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityList, m_StaRank9), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityList, m_StaRank10), CMyStatic)
        MK_NEXT(offsetof(CDlgNobilityList, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgNobilityList, m_BtnNext), CMyButton)
        MK_NEXT(offsetof(CDlgNobilityList, m_BtnPrev), CMyButton)
        MK_NEXT(offsetof(CDlgNobilityList, m_pChkTitle), CMyCheck*[6])
        MK_NEXT(offsetof(CDlgNobilityList, m_pImgRank), CMyImage*[10])
        MK_NEXT(offsetof(CDlgNobilityList, m_nTitle), int)
        MK_NEXT(offsetof(CDlgNobilityList, m_nChange), int)
        MK_NEXT(offsetof(CDlgNobilityList, m_i64Donation), __int64)
        MK_NEXT(offsetof(CDlgNobilityList, m_nEmoney), int)
    }
};

TEST_CLASS(ClientDlgNobilityListHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgNobilityListProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgNobilityList) == RoundUp(o, __alignof(CDlgNobilityList)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgNobilityList, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgNobilityList, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgNobilityList, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
