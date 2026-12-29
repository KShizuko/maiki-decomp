#include "stdafx.h"
#include "MyShell.h"
#include "DlgPlayerTaskList.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgPlayerTaskList>::value, "");
static_assert(std::is_polymorphic<CDlgPlayerTaskList>::value, "");
static_assert(std::is_same<decltype(&CDlgPlayerTaskList::Show), BOOL (CDlgPlayerTaskList::*)()>::value, "");
static_assert(CDlgPlayerTaskList::IDD == 328, "");
static_assert(IDC_BTN_LISTUP == 1617 && IDC_BTN_LISDOWN == 1618 && IDC_LIST_PLAYERTASK == 1598 && IDC_BTN_LISTCLOSE == 1609, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgPlayerTaskListProbe
{
    static void Order()
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgPlayerTaskList, m_nListKind), int)
        MK_NEXT(offsetof(CDlgPlayerTaskList, m_BtnListUp), CMyButton)
        MK_NEXT(offsetof(CDlgPlayerTaskList, m_BtnListDown), CMyButton)
        MK_NEXT(offsetof(CDlgPlayerTaskList, m_ListPlayerTask), CMyList)
        MK_NEXT(offsetof(CDlgPlayerTaskList, m_BtnListClose), CMyButton)
        MK_NEXT(offsetof(CDlgPlayerTaskList, m_bListUp), bool)
        MK_NEXT(offsetof(CDlgPlayerTaskList, m_bListDown), bool)
        MK_NEXT(offsetof(CDlgPlayerTaskList, m_nListUnPage), int)
        MK_NEXT(offsetof(CDlgPlayerTaskList, m_nListAcPage), int)
        MK_NEXT(offsetof(CDlgPlayerTaskList, m_nListMyPage), int)
        MK_NEXT(offsetof(CDlgPlayerTaskList, m_LastPageidUnTask), OBJID[64])
        MK_NEXT(offsetof(CDlgPlayerTaskList, m_LastPageidAcTask), OBJID[64])
        MK_NEXT(offsetof(CDlgPlayerTaskList, m_LastPageidMyTask), OBJID[64])
        Assert::IsTrue(sizeof(CDlgPlayerTaskList) == RoundUp(o, __alignof(CDlgPlayerTaskList)));
    }
};

TEST_CLASS(ClientDlgPlayerTaskListHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        DlgPlayerTaskListProbe::Order();
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgPlayerTaskList, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgPlayerTaskList, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
