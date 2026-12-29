#include "stdafx.h"
#include "MyShell.h"
#include "DlgMarketRepair.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgMarketRepair>::value, "");
static_assert(std::is_same<decltype(&CDlgMarketRepair::Show), BOOL (CDlgMarketRepair::*)()>::value, "");
static_assert(std::is_polymorphic<CDlgMarketRepair>::value, "");
static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgMarketRepairProbe
{
    static_assert(CDlgMarketRepair::IDD == 407, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMarketRepair, m_bPriced), BOOL)
        MK_NEXT(offsetof(CDlgMarketRepair, m_EdtMoney), CMyEdit)
        MK_NEXT(offsetof(CDlgMarketRepair, m_ImgMoney), CMyImage)
        MK_NEXT(offsetof(CDlgMarketRepair, m_ImgItemBk), CMyImage)
        MK_NEXT(offsetof(CDlgMarketRepair, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgMarketRepair, m_ImgItem), CMyImage)
        MK_NEXT(offsetof(CDlgMarketRepair, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgMarketRepair, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgMarketRepair, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgMarketRepair, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgMarketRepair, m_dwRepairData), DWORD)
        MK_NEXT(offsetof(CDlgMarketRepair, m_idItem), OBJID)
    }
};

TEST_CLASS(ClientDlgMarketRepairHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgMarketRepairProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgMarketRepair) == RoundUp(o, __alignof(CDlgMarketRepair)));
        Assert::IsTrue(offsetof(CDlgMarketRepair, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMarketRepair, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
