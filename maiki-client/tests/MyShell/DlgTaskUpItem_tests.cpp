#include "stdafx.h"
#include "MyShell.h"
#include "DlgTaskUpItem.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTaskUpItem>::value, "");
static_assert(std::is_polymorphic<CDlgTaskUpItem>::value, "");
static_assert(std::is_same<decltype(&CDlgTaskUpItem::Show), BOOL (CDlgTaskUpItem::*)()>::value, "");
static_assert(IDC_IMG_TASKITEM == 1609 && IDC_BTN_UPOK == 1610 && IDC_BTN_UPCANCEL == 1611, "");
static_assert(ITEM_IMAGE == 1, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTaskUpItemProbe
{
    static_assert(CDlgTaskUpItem::IDD == 334, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTaskUpItem, m_ImgTaskItem), CMyImage)
        MK_NEXT(offsetof(CDlgTaskUpItem, m_BtnUpCancel), CMyButton)
        MK_NEXT(offsetof(CDlgTaskUpItem, m_BtnUpOk), CMyButton)
        MK_NEXT(offsetof(CDlgTaskUpItem, m_ucIdTask), UCHAR)
        MK_NEXT(offsetof(CDlgTaskUpItem, m_TaskItemId), OBJID)
    }
};

TEST_CLASS(ClientDlgTaskUpItemHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgTaskUpItemProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgTaskUpItem) == RoundUp(o, __alignof(CDlgTaskUpItem)));
    }
    TEST_METHOD(TheBaseHoldsThePointAndTheShownFlag)
    {
        Assert::IsTrue(offsetof(CDlgTaskUpItem, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgTaskUpItem, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
