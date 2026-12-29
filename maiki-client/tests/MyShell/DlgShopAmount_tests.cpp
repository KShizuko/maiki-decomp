#include "stdafx.h"
#include "MyShell.h"
#include "DlgShopAmount.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgShopAmount>::value, "");
static_assert(std::is_polymorphic<CDlgShopAmount>::value, "");
static_assert(sizeof(((CDlgShopAmount*)0)->m_szText) == 0x100, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgShopAmountProbe
{
    static_assert(CDlgShopAmount::IDD == 471, "");
    static_assert(sizeof(((CDlgShopAmount*)0)->m_szName) == 0x100, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgShopAmount, m_szText), char[256])
        MK_NEXT(offsetof(CDlgShopAmount, m_szName), char[256])
        MK_NEXT(offsetof(CDlgShopAmount, m_uType), UINT)
        MK_NEXT(offsetof(CDlgShopAmount, m_dwData), DWORD)
        MK_NEXT(offsetof(CDlgShopAmount, m_idType), OBJID)
        MK_NEXT(offsetof(CDlgShopAmount, m_dwCount), DWORD)
        MK_NEXT(offsetof(CDlgShopAmount, m_dwState), DWORD)
        MK_NEXT(offsetof(CDlgShopAmount, m_dwPayMode), DWORD)
        MK_NEXT(offsetof(CDlgShopAmount, m_bGift), BOOL)
        MK_NEXT(offsetof(CDlgShopAmount, m_BtnCancel2), CMyButton)
        MK_NEXT(offsetof(CDlgShopAmount, m_BtnEmoney), CMyButton)
        MK_NEXT(offsetof(CDlgShopAmount, m_BtnGift), CMyButton)
        MK_NEXT(offsetof(CDlgShopAmount, m_StaBuyTip), CMyStatic)
        MK_NEXT(offsetof(CDlgShopAmount, m_StaTip5), CMyStatic)
        MK_NEXT(offsetof(CDlgShopAmount, m_BtnName), CMyButton)
        MK_NEXT(offsetof(CDlgShopAmount, m_BtnIcon), CMyButton)
        MK_NEXT(offsetof(CDlgShopAmount, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgShopAmount, m_BtnOK), CMyButton)
        MK_NEXT(offsetof(CDlgShopAmount, m_StaTip4), CMyStatic)
        MK_NEXT(offsetof(CDlgShopAmount, m_StaTip3), CMyStatic)
        MK_NEXT(offsetof(CDlgShopAmount, m_StaTip2), CMyStatic)
        MK_NEXT(offsetof(CDlgShopAmount, m_StaTip1), CMyStatic)
        MK_NEXT(offsetof(CDlgShopAmount, m_EdtAmount), CMyEdit)
        MK_NEXT(offsetof(CDlgShopAmount, m_BtnMax), CMyButton)
        MK_NEXT(offsetof(CDlgShopAmount, m_Btn10), CMyButton)
        MK_NEXT(offsetof(CDlgShopAmount, m_Btn5), CMyButton)
        MK_NEXT(offsetof(CDlgShopAmount, m_Btn2), CMyButton)
    }
};

TEST_CLASS(ClientDlgShopAmountHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgShopAmountProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgShopAmount) == RoundUp(o, __alignof(CDlgShopAmount)));
    }
};
