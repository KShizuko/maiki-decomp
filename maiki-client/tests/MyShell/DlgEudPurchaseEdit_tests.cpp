#include "stdafx.h"
#include "MyShell.h"
#include "DlgEudPurchaseEdit.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgEudPurchaseEdit>::value, "");
static_assert(std::is_polymorphic<CDlgEudPurchaseEdit>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEudPurchaseEditProbe
{
    static_assert(CDlgEudPurchaseEdit::IDD == 472, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_bEdited), bool)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_bDecimal), bool)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_nIndex), int)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_nListPage), int)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_dwValue), DWORD)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_dwPayType), DWORD)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_dwFee), DWORD)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_fMinValue), float)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_nAttr), int)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_StaPriceLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_StaValueLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_StaAttr), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_StaAttrLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_StaKind), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_StaKindLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_ImgMoney), CMyImage)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_EdtValue), CMyEdit)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_EdtPrice), CMyEdit)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_StaFee), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_StaNote), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_BtnList), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_BtnQuash), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgEudPurchaseEdit, m_BtnModify), CMyButton)
    }
};

TEST_CLASS(ClientDlgEudPurchaseEditHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgEudPurchaseEditProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgEudPurchaseEdit) == RoundUp(o, __alignof(CDlgEudPurchaseEdit)));
    }
};
