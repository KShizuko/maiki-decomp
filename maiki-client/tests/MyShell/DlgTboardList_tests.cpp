#include "stdafx.h"
#include "MyShell.h"
#include "DlgTboardList.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTboardList>::value, "");
static_assert(std::is_polymorphic<CDlgTboardList>::value, "");
static_assert(std::is_same<decltype(&CDlgTboardList::Show), BOOL (CDlgTboardList::*)()>::value, "");
static_assert(IDC_STA_TITLE == 1457 && IDC_LIST_TBOARD == 1598 && IDC_BTN_UPPAGE == 1691 && IDC_BTN_DOWNPAGE == 1692 && IDC_BTN_CLOSE == 1180, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTboardListProbe
{
    static_assert(CDlgTboardList::IDD == 337, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTboardList, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgTboardList, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgTboardList, m_ListTboard), CMyList)
        MK_NEXT(offsetof(CDlgTboardList, m_BtnUppage), CMyButton)
        MK_NEXT(offsetof(CDlgTboardList, m_BtnDownPage), CMyButton)
        MK_NEXT(offsetof(CDlgTboardList, m_BtnClose), CMyButton)
    }
};

TEST_CLASS(ClientDlgTboardListHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgTboardListProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgTboardList) == RoundUp(o, __alignof(CDlgTboardList)));
    }
    TEST_METHOD(TheBaseHoldsThePointAndTheShownFlag)
    {
        Assert::IsTrue(offsetof(CDlgTboardList, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgTboardList, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
