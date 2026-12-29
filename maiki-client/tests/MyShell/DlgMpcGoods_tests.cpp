#include "stdafx.h"
#include "MyShell.h"
#include "DlgMpcGoods.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgMpcGoods>::value, "");
static_assert(std::is_polymorphic<CDlgMpcGoods>::value, "");
static_assert(std::is_same<decltype(&CDlgMpcGoods::Show), BOOL (CDlgMpcGoods::*)()>::value, "");
static_assert(CDlgMpcGoods::IDD == 153, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgMpcGoodsProbe
{
    static void Order()
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgMpcGoods, m_btCurPage), BYTE)
        MK_NEXT(offsetof(CDlgMpcGoods, m_PickUpMousePnt), CPoint)
        MK_NEXT(offsetof(CDlgMpcGoods, m_nPickUpItemPosition), int)
        MK_NEXT(offsetof(CDlgMpcGoods, m_nPickUpItemID), int)
        MK_NEXT(offsetof(CDlgMpcGoods, m_nMouseMovePosition), int)
        MK_NEXT(offsetof(CDlgMpcGoods, m_StaToken), CMyStatic)
        MK_NEXT(offsetof(CDlgMpcGoods, m_BtnToken), CMyButton)
        MK_NEXT(offsetof(CDlgMpcGoods, m_StaWood), CMyStatic)
        MK_NEXT(offsetof(CDlgMpcGoods, m_BtnWood), CMyButton)
        MK_NEXT(offsetof(CDlgMpcGoods, m_BtnTidy), CMyButton)
        MK_NEXT(offsetof(CDlgMpcGoods, m_BtnHowToGet), CMyButton)
        MK_NEXT(offsetof(CDlgMpcGoods, m_BtnEmoneyHelp), CMyButton)
        MK_NEXT(offsetof(CDlgMpcGoods, m_BtnPointHelp), CMyButton)
        MK_NEXT(offsetof(CDlgMpcGoods, m_StaEmoney), CMyStatic)
        MK_NEXT(offsetof(CDlgMpcGoods, m_BtnEmoney), CMyButton)
        MK_NEXT(offsetof(CDlgMpcGoods, m_BtnPoint), CMyButton)
        MK_NEXT(offsetof(CDlgMpcGoods, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgMpcGoods, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgMpcGoods, m_MpcGoodsGri), CMyGrid)
        MK_NEXT(offsetof(CDlgMpcGoods, m_MpcGoodsMoneySta), CMyStatic)
        MK_NEXT(offsetof(CDlgMpcGoods, m_StaPoint), CMyStatic)
        MK_NEXT(offsetof(CDlgMpcGoods, m_MpcGoodsCloseBtn), CMyButton)
        MK_NEXT(offsetof(CDlgMpcGoods, m_MpcGoodsMoneyBtn), CMyButton)
        Assert::IsTrue(sizeof(CDlgMpcGoods) == RoundUp(o, __alignof(CDlgMpcGoods)));
    }
};

TEST_CLASS(ClientDlgMpcGoodsHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        DlgMpcGoodsProbe::Order();
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgMpcGoods, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMpcGoods, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
