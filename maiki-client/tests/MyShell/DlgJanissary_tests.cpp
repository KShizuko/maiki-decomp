#include "stdafx.h"
#include "MyShell.h"
#include "DlgJanissary.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgJanissary>::value, "");
static_assert(std::is_polymorphic<CDlgJanissary>::value, "");
static_assert(std::is_same<decltype(&CDlgJanissary::Show), BOOL (CDlgJanissary::*)()>::value, "");
static_assert(JANISSARY_STR_FIRST == 0x2766B && JANISSARY_STR_LAST == 0x27670, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgJanissaryProbe
{
    static_assert(CDlgJanissary::IDD == 674, "");

    static void CheckWidgets(size_t& o)
    {
        MK_NEXT(offsetof(CDlgJanissary, m_StaText), CMyStatic)
        MK_NEXT(offsetof(CDlgJanissary, m_BtnClose), CMyButton)
    }
};

TEST_CLASS(ClientDlgJanissaryHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgJanissaryProbe::CheckWidgets(o);
        Assert::IsTrue(sizeof(CDlgJanissary) == RoundUp(o, __alignof(CDlgJanissary)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgJanissary, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgJanissary, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgJanissary, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
