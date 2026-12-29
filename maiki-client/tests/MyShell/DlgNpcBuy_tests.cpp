#include "stdafx.h"
#include "MyShell.h"
#include "DlgNpcBuy.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgNpcBuy>::value, "");
static_assert(std::is_polymorphic<CDlgNpcBuy>::value, "");
static_assert(std::is_same<decltype(&CDlgNpcBuy::Show), BOOL (CDlgNpcBuy::*)()>::value, "");
static_assert(CDlgNpcBuy::IDD == 152, "");
static_assert(SHOP_AMOUNT == 24, "");
static_assert(ICON_TYPE_SHOP == 5, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgNpcBuyProbe
{
    static void Order()
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgNpcBuy, m_nCurrentAmount), int)
        MK_NEXT(offsetof(CDlgNpcBuy, m_nCurPage), int)
        MK_NEXT(offsetof(CDlgNpcBuy, m_pBuyItem), CItem*)
        MK_NEXT(offsetof(CDlgNpcBuy, m_nBuyAmount), int)
        MK_NEXT(offsetof(CDlgNpcBuy, m_StaRightLine), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcBuy, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcBuy, m_StaPage), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcBuy, m_StaFix), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcBuy, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgNpcBuy, m_NpcBuySaleGri), CMyGrid)
        MK_NEXT(offsetof(CDlgNpcBuy, m_NpcBuyCloseBtn), CMyButton)
        MK_NEXT(offsetof(CDlgNpcBuy, m_NpcBuyFixBtn), CMyButton)
        MK_NEXT(offsetof(CDlgNpcBuy, m_NpcButUpBtn), CMyButton)
        MK_NEXT(offsetof(CDlgNpcBuy, m_NpcButDownBtn), CMyButton)
        MK_NEXT(offsetof(CDlgNpcBuy, m_IdShopNpc), OBJID)
        Assert::IsTrue(sizeof(CDlgNpcBuy) == RoundUp(o, __alignof(CDlgNpcBuy)));
    }
};

TEST_CLASS(ClientDlgNpcBuyHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        DlgNpcBuyProbe::Order();
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgNpcBuy, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgNpcBuy, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
