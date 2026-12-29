#include "stdafx.h"
#include "MyShell.h"
#include "DlgHawk.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgHawk>::value, "");
static_assert(std::is_same<decltype(&CDlgHawk::Show), BOOL (CDlgHawk::*)()>::value, "");
static_assert(CDlgHawk::IDD == 235, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgHawkProbe
{
    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgHawk, m_strText), CString)
        MK_NEXT(offsetof(CDlgHawk, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgHawk, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgHawk, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgHawk, m_EdtData), CMyEdit)
        MK_NEXT(offsetof(CDlgHawk, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgHawk, m_BtnAgree), CMyButton)
    }
};

TEST_CLASS(ClientDlgHawkHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgHawkProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgHawk) == RoundUp(o, __alignof(CDlgHawk)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgHawk, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgHawk, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
