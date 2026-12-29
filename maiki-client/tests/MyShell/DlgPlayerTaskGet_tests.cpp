#include "stdafx.h"
#include "MyShell.h"
#include "DlgPlayerTaskGet.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgPlayerTaskGet>::value, "");
static_assert(std::is_polymorphic<CDlgPlayerTaskGet>::value, "");
static_assert(std::is_same<decltype(&CDlgPlayerTaskGet::Show), BOOL (CDlgPlayerTaskGet::*)()>::value, "");
static_assert(IDC_LIST_REQLEV == 1598 && IDC_STA_REQLEV == 1683 && IDC_EDIT_MONEY == 1094 && IDC_BTN_CLOSED == 1615, "");
static_assert(IDC_TASK_ITEMGRID == 1609 && IDC_EDIT_TASKNAME == 1682 && IDC_EDIT_TASKINFO == 1095, "");
static_assert(IDC_BTN_SETMONSTER == 1614 && IDC_BTN_SETKILLER == 1612 && IDC_BTN_SETITEM == 1613 && IDC_BTN_TASKGETOK == 1611, "");
static_assert(IDC_BTN_REQLEV == 1610 && IDC_BTN_CLOSE == 1180, "");
static_assert(IDD_DIALOG_TASKMONSTER == 332 && IDD_DIALOG_TASKITEM == 331 && IDD_DIALOG_TASKKILLER == 330, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgPlayerTaskGetProbe
{
    static_assert(CDlgPlayerTaskGet::IDD == 329, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgPlayerTaskGet, m_nReqLevel), int)
        MK_NEXT(offsetof(CDlgPlayerTaskGet, m_uCurSetDlg), int)
        MK_NEXT(offsetof(CDlgPlayerTaskGet, m_DlgTaskItem), CDlgTaskItem)
        MK_NEXT(offsetof(CDlgPlayerTaskGet, m_DlgTaskMonster), CDlgTaskMonster)
        MK_NEXT(offsetof(CDlgPlayerTaskGet, m_DlgTaskKiller), CDlgTaskKiller)
        MK_NEXT(offsetof(CDlgPlayerTaskGet, m_ListReqLev), CMyList)
        MK_NEXT(offsetof(CDlgPlayerTaskGet, m_StaReqLev), CMyStatic)
        MK_NEXT(offsetof(CDlgPlayerTaskGet, m_EditMoney), CMyEdit)
        MK_NEXT(offsetof(CDlgPlayerTaskGet, m_BtnCloseD), CMyButton)
        MK_NEXT(offsetof(CDlgPlayerTaskGet, m_GridTaskItem), CMyGrid)
        MK_NEXT(offsetof(CDlgPlayerTaskGet, m_EditTaskName), CMyEdit)
        MK_NEXT(offsetof(CDlgPlayerTaskGet, m_EditTaskInfo), CMyEdit)
        MK_NEXT(offsetof(CDlgPlayerTaskGet, m_BtnSetMonster), CMyButton)
        MK_NEXT(offsetof(CDlgPlayerTaskGet, m_BtnSetKiller), CMyButton)
        MK_NEXT(offsetof(CDlgPlayerTaskGet, m_BtnSetItem), CMyButton)
        MK_NEXT(offsetof(CDlgPlayerTaskGet, m_BtnTaskGetOk), CMyButton)
        MK_NEXT(offsetof(CDlgPlayerTaskGet, m_BtnReqLev), CMyButton)
        MK_NEXT(offsetof(CDlgPlayerTaskGet, m_BtnClose), CMyButton)
    }
};

TEST_CLASS(ClientDlgPlayerTaskGetHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgPlayerTaskGetProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgPlayerTaskGet) == RoundUp(o, __alignof(CDlgPlayerTaskGet)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgPlayerTaskGet, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgPlayerTaskGet, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
