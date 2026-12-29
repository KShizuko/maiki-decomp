#include "stdafx.h"
#include "MyShell.h"
#include "DlgBoothPurchase.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgBoothPurchase>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgBoothPurchaseProbe
{
    static size_t Data6C() { return offsetof(CDlgBoothPurchase, m_nData6C); }
};

TEST_CLASS(ClientDlgBoothPurchaseHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheHandlersReadThem)
    {
        Assert::IsTrue(CDlgBoothPurchase::IDD == 451);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(DlgBoothPurchaseProbe::Data6C(), int)
        MK_NEXT(offsetof(CDlgBoothPurchase, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothPurchase, m_StaText6), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothPurchase, m_StaText5), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothPurchase, m_StaText4), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothPurchase, m_StaText3), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothPurchase, m_StaText2), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothPurchase, m_StaText1), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothPurchase, m_BtnUserBuy), CMyButton)
        MK_NEXT(offsetof(CDlgBoothPurchase, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgBoothPurchase, m_BtnFactionBuy), CMyButton)
        MK_NEXT(offsetof(CDlgBoothPurchase, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgBoothPurchase, m_BtnCancel), CMyButton)
        Assert::IsTrue(sizeof(CDlgBoothPurchase) == RoundUp(o, __alignof(CDlgBoothPurchase)));
    }
};
