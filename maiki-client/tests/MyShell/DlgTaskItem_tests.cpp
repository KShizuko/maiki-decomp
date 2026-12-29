#include "stdafx.h"
#include "MyShell.h"
#include "DlgTaskItem.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTaskItem>::value, "");
static_assert(std::is_polymorphic<CDlgTaskItem>::value, "");
static_assert(std::is_same<decltype(&CDlgTaskItem::Show), BOOL (CDlgTaskItem::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTaskItem::IsCaptureKey), BOOL (CDlgTaskItem::*)()>::value, "");
static_assert(IDC_EDIT_ITEMSOUL == 1096 && IDC_EDIT_ITEMNAME == 1094 && IDC_EDIT_ITEMMARK == 1095 && IDC_EDIT_ITEMAMOUNT == 1093, "");
static_assert(IDC_BTN_SETOK == 1615 && IDC_BTN_SETCANCEL == 1616 && IDC_BTN_CLOSE == 1180, "");
static_assert(_MAX_NAMESIZE == 16, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTaskItemProbe
{
    static_assert(CDlgTaskItem::IDD == 331, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTaskItem, m_EditItemSoul), CMyEdit)
        MK_NEXT(offsetof(CDlgTaskItem, m_EditItemName), CMyEdit)
        MK_NEXT(offsetof(CDlgTaskItem, m_EditItemMark), CMyEdit)
        MK_NEXT(offsetof(CDlgTaskItem, m_EditItemAmount), CMyEdit)
        MK_NEXT(offsetof(CDlgTaskItem, m_BtnSetOk), CMyButton)
        MK_NEXT(offsetof(CDlgTaskItem, m_BtnSetCancel), CMyButton)
        MK_NEXT(offsetof(CDlgTaskItem, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgTaskItem, m_nItemAmount), int)
        MK_NEXT(offsetof(CDlgTaskItem, m_nItemMark), int)
        MK_NEXT(offsetof(CDlgTaskItem, m_nItemSoul), int)
        MK_NEXT(offsetof(CDlgTaskItem, m_bSetOk), BOOL)
    }
};

TEST_CLASS(ClientDlgTaskItemHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgTaskItemProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgTaskItem) == RoundUp(o, __alignof(CDlgTaskItem)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgTaskItem, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgTaskItem, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
