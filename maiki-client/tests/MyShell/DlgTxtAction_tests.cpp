#include "stdafx.h"
#include "MyShell.h"
#include "DlgTxtAction.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTxtAction>::value, "");
static_assert(std::is_polymorphic<CDlgTxtAction>::value, "");
static_assert(IDC_LIST_TXTACTION == 1598, "");
static_assert(std::is_same<decltype(&CDlgTxtAction::Show), BOOL (CDlgTxtAction::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTxtActionProbe
{
    static_assert(CDlgTxtAction::IDD == 344, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTxtAction, m_ListTxtAction), CMyList)
        MK_NEXT(offsetof(CDlgTxtAction, m_bLoad), BOOL)
    }
};

TEST_CLASS(ClientDlgTxtActionHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgTxtActionProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgTxtAction) == RoundUp(o, __alignof(CDlgTxtAction)));
    }
    TEST_METHOD(TheDrawnPointAndShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgTxtAction, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgTxtAction, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
