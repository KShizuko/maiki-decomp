#include "stdafx.h"
#include "MyShell.h"
#include "DlgInvest.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgInvest>::value, "");
static_assert(std::is_same<decltype(&CDlgInvest::Show), BOOL (CDlgInvest::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgInvestProbe
{
    static_assert(CDlgInvest::IDD == 453, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgInvest, m_i64Income), unsigned __int64)
        MK_NEXT(offsetof(CDlgInvest, m_nType), int)
        MK_NEXT(offsetof(CDlgInvest, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgInvest, m_StaPic2), CMyStatic)
        MK_NEXT(offsetof(CDlgInvest, m_StaPic1), CMyStatic)
        MK_NEXT(offsetof(CDlgInvest, m_StaIncome), CMyStatic)
        MK_NEXT(offsetof(CDlgInvest, m_StaIncomeTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgInvest, m_StaDepositTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgInvest, m_StaDeposit), CMyStatic)
        MK_NEXT(offsetof(CDlgInvest, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgInvest, m_BtnFetchDeposit), CMyButton)
        MK_NEXT(offsetof(CDlgInvest, m_BtnFetchIncome), CMyButton)
        MK_NEXT(offsetof(CDlgInvest, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgInvest, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgInvest, m_BtnAddDeposit), CMyButton)
    }
};

TEST_CLASS(ClientDlgInvestHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgInvestProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgInvest) == RoundUp(o, __alignof(CDlgInvest)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgInvest, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgInvest, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
