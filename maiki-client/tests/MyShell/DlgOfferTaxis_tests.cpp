#include "stdafx.h"
#include "MyShell.h"
#include "DlgOfferTaxis.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgOfferTaxis>::value, "");
static_assert(std::is_polymorphic<CDlgOfferTaxis>::value, "");
static_assert(std::is_same<decltype(&CDlgOfferTaxis::Show), BOOL (CDlgOfferTaxis::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgOfferTaxis::ShowTopList), void (CDlgOfferTaxis::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CDlgOfferTaxis::ShowMemberState), void (CDlgOfferTaxis::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgOfferTaxisProbe
{
    static_assert(CDlgOfferTaxis::IDD == 489, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgOfferTaxis, m_DlgFacState), CDlgFacState)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaRoseRank), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_BtnMyEudemon), CMyButton)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaPage), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_BtnPageUp), CMyButton)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_BtnPageDown), CMyButton)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaPosition4), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaPosition3), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaPosition2), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaPosition1), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaFeedback), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaPersonal), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaMinValue4), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaMinValue3), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaMinValue2), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaMinValue1), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaMinTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaGuardMin), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaContri5), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaContri4), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaContri3), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaContri2), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaContri1), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaContriValue5), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaContriValue4), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaContriValue3), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaContriValue2), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaContriValue1), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaRankTip), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaRankTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaContriText), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaIdentityText), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaIdentity), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaContri), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaNameText), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaColIdentity), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaColContri), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaColPos), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_LstRank), CMyList)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_BtnTotemBookIn), CMyButton)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_BtnCorpsInfo), CMyButton)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_BtnEudTotem), CMyButton)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_Btn6A50), CMyButton)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaColName), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaLevelText), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_StaLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_BtnType), CMyButton)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_BtnHowGain), CMyButton)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_nPage), int)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_nCategory), int)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_nSel), int)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_nMode), int)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_DlgType), CDlgListPopup)
        MK_NEXT(offsetof(CDlgOfferTaxis, m_pStaGrid), decltype(CDlgOfferTaxis::m_pStaGrid))
        static_assert(sizeof(CDlgOfferTaxis::m_pStaGrid) == 0x20, "");
        MK_NEXT(offsetof(CDlgOfferTaxis, m_pStaContri), decltype(CDlgOfferTaxis::m_pStaContri))
        static_assert(sizeof(CDlgOfferTaxis::m_pStaContri) == 0x14, "");
        MK_NEXT(offsetof(CDlgOfferTaxis, m_pStaContriValue), decltype(CDlgOfferTaxis::m_pStaContriValue))
        static_assert(sizeof(CDlgOfferTaxis::m_pStaContriValue) == 0x14, "");
    }
};

TEST_CLASS(ClientDlgOfferTaxisHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgOfferTaxisProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgOfferTaxis) == RoundUp(o, __alignof(CDlgOfferTaxis)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgOfferTaxis, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgOfferTaxis, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgOfferTaxis, m_strBg) == offsetof(CMyDialog, m_strBg));
        Assert::IsTrue(offsetof(CDlgOfferTaxis, m_bCreated) == offsetof(CMyDialog, m_bCreated));
    }
};
