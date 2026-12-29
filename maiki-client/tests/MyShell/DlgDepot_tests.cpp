#include "stdafx.h"
#include "MyShell.h"
#include "DlgDepot.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgDepot>::value, "");
static_assert(std::is_polymorphic<CDlgDepot>::value, "");
static_assert(CDlgDepot::IDD == 161, "");
static_assert(DEPOT_PAGE_AMOUNT == 20, "");
static_assert(DEPOT_PAGE_MAX == 5, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgDepotProbe
{
    static size_t MoneyPage() { return offsetof(CDlgDepot, m_bMoneyPage); }
    static size_t Change() { return offsetof(CDlgDepot, m_nChange); }
    static size_t BankBg() { return offsetof(CDlgDepot, m_strBankBg); }
};

TEST_CLASS(ClientDlgDepotHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgDepot, m_nCurPage), int)
        MK_NEXT(DlgDepotProbe::MoneyPage(), BYTE)
        MK_NEXT(DlgDepotProbe::Change(), int)
        MK_NEXT(DlgDepotProbe::BankBg(), CString)
        MK_NEXT(offsetof(CDlgDepot, m_StaPwdTip), CMyStatic)
        MK_NEXT(offsetof(CDlgDepot, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgDepot, m_DepotBtnU), CMyButton)
        MK_NEXT(offsetof(CDlgDepot, m_DepotBtnD), CMyButton)
        MK_NEXT(offsetof(CDlgDepot, m_StaMoney), CMyStatic)
        MK_NEXT(offsetof(CDlgDepot, m_StaSaved), CMyStatic)
        MK_NEXT(offsetof(CDlgDepot, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgDepot, m_ChkMoney), CMyCheck)
        MK_NEXT(offsetof(CDlgDepot, m_ChkItem), CMyCheck)
        MK_NEXT(offsetof(CDlgDepot, m_StaFaction), CMyStatic)
        MK_NEXT(offsetof(CDlgDepot, m_DepotCloseB), CMyButton)
        MK_NEXT(offsetof(CDlgDepot, m_DepotBtnAdd), CMyButton)
        MK_NEXT(offsetof(CDlgDepot, m_DepotBtnGet), CMyButton)
        MK_NEXT(offsetof(CDlgDepot, m_DepotEdtMoney), CMyEdit)
        MK_NEXT(offsetof(CDlgDepot, m_DepotStaLay), CMyStatic)
        MK_NEXT(offsetof(CDlgDepot, m_DepotGriLay), CMyGrid)
        Assert::IsTrue(sizeof(CDlgDepot) == RoundUp(o, __alignof(CDlgDepot)));
    }
};
