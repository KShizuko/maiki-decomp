#include "stdafx.h"
#include "MyShell.h"
#include "DlgSchoolList.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgSchoolList>::value, "");
static_assert(std::is_polymorphic<CDlgSchoolList>::value, "");
static_assert(std::is_same<decltype(&CDlgSchoolList::Show), BOOL (CDlgSchoolList::*)()>::value, "");
static_assert(IDC_LIST_SECSCHOOL == 0x63E && IDC_BTN_CLOSE == 0x49C, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgSchoolListProbe
{
    static int Idd() { return CDlgSchoolList::IDD; }
};

TEST_CLASS(ClientDlgSchoolListHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        Assert::IsTrue(DlgSchoolListProbe::Idd() == 339);
        MK_NEXT(offsetof(CDlgSchoolList, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgSchoolList, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgSchoolList, m_ListSecSchool), CMyList)
        MK_NEXT(offsetof(CDlgSchoolList, m_BtnClose), CMyButton)
        Assert::IsTrue(sizeof(CDlgSchoolList) == RoundUp(o, __alignof(CDlgSchoolList)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgSchoolList, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgSchoolList, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
