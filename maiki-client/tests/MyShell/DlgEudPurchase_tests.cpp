#include "stdafx.h"
#include "MyShell.h"
#include "DlgEudPurchase.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgEudPurchase>::value, "");
static_assert(std::is_polymorphic<CDlgEudPurchase>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEudPurchaseProbe
{
    static_assert(CDlgEudPurchase::IDD == 468, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgEudPurchase, m_btState), BYTE)
        MK_NEXT(offsetof(CDlgEudPurchase, m_idEudemon), OBJID)
        MK_NEXT(offsetof(CDlgEudPurchase, m_nPetX), int)
        MK_NEXT(offsetof(CDlgEudPurchase, m_nPetY), int)
        MK_NEXT(offsetof(CDlgEudPurchase, m_SimpleRole), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgEudPurchase, m_idIcon), OBJID)
        MK_NEXT(offsetof(CDlgEudPurchase, m_BtnClose2), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchase, m_BtnReturn), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchase, m_BtnAutoPost), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchase, m_BtnManualPost), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchase, m_BtnBuyInfo), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchase, m_BtnSaleEud), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchase, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchase, m_StaInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchase, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchase, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchase, m_BtnLookInfo), CMyButton)
    }
};

TEST_CLASS(ClientDlgEudPurchaseHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgEudPurchaseProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgEudPurchase) == RoundUp(o, __alignof(CDlgEudPurchase)));
    }
};
