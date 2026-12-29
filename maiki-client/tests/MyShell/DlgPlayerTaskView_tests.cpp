#include "stdafx.h"
#include "MyShell.h"
#include "DlgPlayerTaskView.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgPlayerTaskView>::value, "");
static_assert(std::is_polymorphic<CDlgPlayerTaskView>::value, "");
static_assert(std::is_same<decltype(&CDlgPlayerTaskView::Show), BOOL (CDlgPlayerTaskView::*)()>::value, "");
static_assert(CDlgPlayerTaskView::IDD == 327, "");
static_assert(IDC_BTN_CLOSE == 1180 && IDC_TASK_ITEMGRID == 1609 && IDC_STATIC_TASKTITLE == 1681 && IDC_STATIC_TASKREQINFO == 1685
	&& IDC_STATIC_TASKMONEY == 1684 && IDC_STATIC_TASKINFO == 1683 && IDC_STATIC_REQLEV == 1682 && IDC_BTN_TASKOK == 1610
	&& IDC_BTN_TASKEXIT == 1613 && IDC_BTN_TASKCANCEL == 1611 && IDC_BTN_TASKBACK == 1612, "");
static_assert(ICON_TYPE_TASKITEM == 10, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgPlayerTaskViewProbe
{
    static void Order()
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgPlayerTaskView, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgPlayerTaskView, m_GridItem), CMyGrid)
        MK_NEXT(offsetof(CDlgPlayerTaskView, m_StaTaskTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgPlayerTaskView, m_StaTaskReqInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgPlayerTaskView, m_StaTaskMoney), CMyStatic)
        MK_NEXT(offsetof(CDlgPlayerTaskView, m_StaTaskInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgPlayerTaskView, m_StaReqLev), CMyStatic)
        MK_NEXT(offsetof(CDlgPlayerTaskView, m_BtnTaskOk), CMyButton)
        MK_NEXT(offsetof(CDlgPlayerTaskView, m_BtnTaskExit), CMyButton)
        MK_NEXT(offsetof(CDlgPlayerTaskView, m_BtnTaskCancel), CMyButton)
        MK_NEXT(offsetof(CDlgPlayerTaskView, m_BtnTaskBack), CMyButton)
        MK_NEXT(offsetof(CDlgPlayerTaskView, m_nViewMode), int)
        Assert::IsTrue(sizeof(CDlgPlayerTaskView) == RoundUp(o, __alignof(CDlgPlayerTaskView)));
    }
};

TEST_CLASS(ClientDlgPlayerTaskViewHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        DlgPlayerTaskViewProbe::Order();
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgPlayerTaskView, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgPlayerTaskView, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
