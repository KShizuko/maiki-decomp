#include "stdafx.h"
#include "MyShell.h"
#include "DlgCardList.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCardList>::value, "");
static_assert(std::is_polymorphic<CDlgCardList>::value, "");
static_assert(std::is_same<decltype(&CDlgCardList::Show), BOOL (CDlgCardList::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCardList::ShowPage), void (CDlgCardList::*)()>::value, "");
static_assert(CARDLIST_ROWS == 8, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCardListProbe
{
    static_assert(CDlgCardList::IDD == 682, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCardList, m_StaNumberNew), CMyStatic)
        MK_NEXT(offsetof(CDlgCardList, m_StaNumber), CMyStatic)
        MK_NEXT(offsetof(CDlgCardList, m_StaText), CMyStatic)
        MK_NEXT(offsetof(CDlgCardList, m_StaPage), CMyStatic)
        MK_NEXT(offsetof(CDlgCardList, m_StaCard1), CMyStatic)
        MK_NEXT(offsetof(CDlgCardList, m_StaCard2), CMyStatic)
        MK_NEXT(offsetof(CDlgCardList, m_StaCard3), CMyStatic)
        MK_NEXT(offsetof(CDlgCardList, m_StaCard4), CMyStatic)
        MK_NEXT(offsetof(CDlgCardList, m_StaCard5), CMyStatic)
        MK_NEXT(offsetof(CDlgCardList, m_StaCard6), CMyStatic)
        MK_NEXT(offsetof(CDlgCardList, m_StaCard7), CMyStatic)
        MK_NEXT(offsetof(CDlgCardList, m_StaCard8), CMyStatic)
        MK_NEXT(offsetof(CDlgCardList, m_ImgCard), CMyImage)
        MK_NEXT(offsetof(CDlgCardList, m_BtnPageL), CMyButton)
        MK_NEXT(offsetof(CDlgCardList, m_BtnPageR), CMyButton)
        MK_NEXT(offsetof(CDlgCardList, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgCardList, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgCardList, m_pStaCard), CMyStatic*[8])
        MK_NEXT(offsetof(CDlgCardList, m_bCardSel), BOOL[8])
        MK_NEXT(offsetof(CDlgCardList, m_n1BBC), int)
        MK_NEXT(offsetof(CDlgCardList, m_nPage), int)
    }
};

TEST_CLASS(ClientDlgCardListHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCardListProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCardList) == RoundUp(o, __alignof(CDlgCardList)));
    }
    TEST_METHOD(TheDrawnPointShownFlagCreatedFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCardList, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCardList, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCardList, m_bCreated) == offsetof(CMyDialog, m_bCreated));
        Assert::IsTrue(offsetof(CDlgCardList, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
