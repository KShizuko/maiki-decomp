#include "stdafx.h"
#include "MyShell.h"
#include "DlgCastleBuildingList.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCastleBuildingList>::value, "");
static_assert(std::is_polymorphic<CDlgCastleBuildingList>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleBuildingList::Show), BOOL (CDlgCastleBuildingList::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleBuildingList::ShowPage), void (CDlgCastleBuildingList::*)()>::value, "");
static_assert(CASTLEBUILDINGLIST_ROWS == 5, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCastleBuildingListProbe
{
    static_assert(CDlgCastleBuildingList::IDD == 635, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_StaLevelTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_StaLevel5), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_StaLevel4), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_StaLevel3), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_StaLevel2), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_StaLevel1), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_StaPage), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_StaNameTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_StaName5), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_StaName4), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_StaName3), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_StaName2), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_StaName1), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_BtnExamine5), CMyButton)
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_BtnExamine4), CMyButton)
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_BtnExamine3), CMyButton)
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_BtnExamine2), CMyButton)
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_BtnExamine1), CMyButton)
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_BtnPrev), CMyButton)
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_BtnNext), CMyButton)
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_nPage), int)
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_setObj), VECTOR_CASTLEOBJ)
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_pStaName), CMyStatic*[5])
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_pStaLevel), CMyStatic*[5])
        MK_NEXT(offsetof(CDlgCastleBuildingList, m_pBtnExamine), CMyButton*[5])
    }
};

TEST_CLASS(ClientDlgCastleBuildingListHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCastleBuildingListProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCastleBuildingList) == RoundUp(o, __alignof(CDlgCastleBuildingList)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCastleBuildingList, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCastleBuildingList, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCastleBuildingList, m_strBg) == offsetof(CMyDialog, m_strBg));
        Assert::IsTrue(offsetof(CDlgCastleBuildingList, m_bCreated) == offsetof(CMyDialog, m_bCreated));
    }
};
