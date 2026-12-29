#include "stdafx.h"
#include "MyShell.h"
#include "DlgCastleUpgrade.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCastleUpgrade>::value, "");
static_assert(std::is_polymorphic<CDlgCastleUpgrade>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleUpgrade::Show), BOOL (CDlgCastleUpgrade::*)()>::value, "");
static_assert(sizeof(bool) == 1, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCastleUpgradeProbe
{
    static_assert(CDlgCastleUpgrade::IDD == 634, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCastleUpgrade, m_StaEmoney), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleUpgrade, m_StaEmoneyTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleUpgrade, m_StaLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleUpgrade, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleUpgrade, m_StaBuildNeed), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleUpgrade, m_StaPopulation), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleUpgrade, m_StaPopulationTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleUpgrade, m_StaWoods), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleUpgrade, m_StaWoodsTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleUpgrade, m_StaMoney), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleUpgrade, m_StaMoneyTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleUpgrade, m_StaNextLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleUpgrade, m_StaNextLevelTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleUpgrade, m_StaLevelTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleUpgrade, m_BtnUpgrade), CMyButton)
        MK_NEXT(offsetof(CDlgCastleUpgrade, m_BtnDetail), CMyButton)
        MK_NEXT(offsetof(CDlgCastleUpgrade, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgCastleUpgrade, m_bShort), bool)
        MK_NEXT(offsetof(CDlgCastleUpgrade, m_bBuildingLow), bool)
    }
};

TEST_CLASS(ClientDlgCastleUpgradeHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCastleUpgradeProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCastleUpgrade) == RoundUp(o, __alignof(CDlgCastleUpgrade)));
    }
    TEST_METHOD(TheDrawnPointShownFlagCreatedFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCastleUpgrade, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCastleUpgrade, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCastleUpgrade, m_strBg) == offsetof(CMyDialog, m_strBg));
        Assert::IsTrue(offsetof(CDlgCastleUpgrade, m_bCreated) == offsetof(CMyDialog, m_bCreated));
    }
};
