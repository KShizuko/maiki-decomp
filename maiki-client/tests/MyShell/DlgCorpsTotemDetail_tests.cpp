#include "stdafx.h"
#include "MyShell.h"
#include "DlgCorpsTotemDetail.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCorpsTotemDetail>::value, "");
static_assert(std::is_polymorphic<CDlgCorpsTotemDetail>::value, "");
static_assert(std::is_same<decltype(&CDlgCorpsTotemDetail::Show), BOOL (CDlgCorpsTotemDetail::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCorpsTotemDetail::Refresh), void (CDlgCorpsTotemDetail::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCorpsTotemDetailProbe
{
    static_assert(CDlgCorpsTotemDetail::IDD == 611, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_BtnSecretInfo), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaSecretInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaBlessTerm), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaPower), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaPowerTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaStarRank5), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaStarRank4), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaStarRank3), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaStarRank2), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaStarRank1), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaStarRankTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaStar5), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaStar4), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaStar3), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaStar2), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaStar1), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaStarTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaPlace5), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaPlace4), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaPlace3), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaPlace2), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaPlace1), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaPlaceTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaOwner5), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaOwner4), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaOwner3), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaOwner2), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaOwner1), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaOwnerTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaLine), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaName5), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaName4), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaName3), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaName2), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaName1), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaNameTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaReward5), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaReward4), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaReward3), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaReward2), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaReward1), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaRewardTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_StaBless), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_BtnNext), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_BtnPrev), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_BtnSecret), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_BtnBless), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_nPage), int)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_idEudemon), OBJID)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_nMode), int)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_nType), int)
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_pStaPlace), CMyStatic*[5])
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_pStaStarRank), CMyStatic*[5])
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_pStaReward), CMyStatic*[5])
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_pStaName), CMyStatic*[5])
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_pStaStar), CMyStatic*[5])
        MK_NEXT(offsetof(CDlgCorpsTotemDetail, m_pStaOwner), CMyStatic*[5])
    }
};

TEST_CLASS(ClientDlgCorpsTotemDetailHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCorpsTotemDetailProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCorpsTotemDetail) == RoundUp(o, __alignof(CDlgCorpsTotemDetail)));
    }
    TEST_METHOD(TheRowColumnsStrideFiveSlots)
    {
        Assert::IsTrue(offsetof(CDlgCorpsTotemDetail, m_pStaStarRank) - offsetof(CDlgCorpsTotemDetail, m_pStaPlace) == 5 * sizeof(void*));
        Assert::IsTrue(offsetof(CDlgCorpsTotemDetail, m_pStaOwner) - offsetof(CDlgCorpsTotemDetail, m_pStaStarRank) == 4 * 5 * sizeof(void*));
    }
    TEST_METHOD(TheDrawnPointShownFlagCreatedAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCorpsTotemDetail, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCorpsTotemDetail, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCorpsTotemDetail, m_bCreated) == offsetof(CMyDialog, m_bCreated));
        Assert::IsTrue(offsetof(CDlgCorpsTotemDetail, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
