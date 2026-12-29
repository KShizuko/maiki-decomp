#include "stdafx.h"
#include "MyShell.h"
#include "DlgCastleManage.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCastleManage>::value, "");
static_assert(std::is_polymorphic<CDlgCastleManage>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleManage::Show), BOOL (CDlgCastleManage::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleManage::Refresh), void (CDlgCastleManage::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleManage::SelectTab), void (CDlgCastleManage::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleManage::IsDecorationBuy), bool (CDlgCastleManage::*)()>::value, "");
static_assert(CASTLEMANAGE_TABS == 3, "");
static_assert(CASTLEMANAGE_TAB_CASTLE == 0 && CASTLEMANAGE_TAB_BUILDING == 1 && CASTLEMANAGE_TAB_DECORATION == 2, "");
static_assert(CASTLEMANAGE_KIND_BASE == 999, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCastleManageProbe
{
    static_assert(CDlgCastleManage::IDD == 627, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCastleManage, m_DlgCastleBuildingInfo), CDlgCastleBuildingInfo)
        MK_NEXT(offsetof(CDlgCastleManage, m_DlgCastleDecoration), CDlgCastleDecoration)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaBuildTodayTx), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaBuildToday), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaOwnerPotency), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaLineBg), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_BtnNext), CMyButton)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaDecoMaxTx), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaDecoMax), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaDecoTotalTx), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaDecoTotal), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaDecoKindChoiceTx), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaDecoKindChoice), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaDecoKindPlacedTx), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaDecoKindPlaced), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaDecoPlacedTx), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaDecoPlaced), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgCastleManage, m_BtnUpgrade), CMyButton)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaLine3), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaLine2), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaLine1), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaSatisfyAmountTx), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaSatisfyAmount), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaBaseAmountTx), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaBaseAmount), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaHouseAmountTx), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaHouseAmount), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaFoodMaxTx), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaFoodTx), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaFarmAmount), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaFarmAmountTx), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaSatisfyTx), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaPopulationTx), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaPopStateTx), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaLevelTx), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaUpgradableTx), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaUpgradable), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaBuildingTotalTx), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaBuildingTotal), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaFoodMax), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaFood), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaSatisfy), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaPopState), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaPopulation), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaCastleName), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_StaLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleManage, m_ChkDecoration), CMyCheck)
        MK_NEXT(offsetof(CDlgCastleManage, m_ChkOverview), CMyCheck)
        MK_NEXT(offsetof(CDlgCastleManage, m_ChkBuilding), CMyCheck)
        MK_NEXT(offsetof(CDlgCastleManage, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgCastleManage, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgCastleManage, m_BtnRename), CMyButton)
        MK_NEXT(offsetof(CDlgCastleManage, m_pChkTab), CMyCheck*[3])
        MK_NEXT(offsetof(CDlgCastleManage, m_nTab), int)
        MK_NEXT(offsetof(CDlgCastleManage, m_dwColorValue), DWORD)
        MK_NEXT(offsetof(CDlgCastleManage, m_dwColorLabel), DWORD)
        MK_NEXT(offsetof(CDlgCastleManage, m_dwColorUnused), DWORD)
    }
};

TEST_CLASS(ClientDlgCastleManageHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCastleManageProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCastleManage) == RoundUp(o, __alignof(CDlgCastleManage)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCastleManage, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCastleManage, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCastleManage, m_strBg) == offsetof(CMyDialog, m_strBg));
        Assert::IsTrue(offsetof(CDlgCastleManage, m_bCreated) == offsetof(CMyDialog, m_bCreated));
    }
};
