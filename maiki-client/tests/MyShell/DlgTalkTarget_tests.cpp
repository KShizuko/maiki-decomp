#include "stdafx.h"
#include "MyShell.h"
#include "DlgTalkTarget.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTalkTarget>::value, "");
static_assert(std::is_polymorphic<CDlgTalkTarget>::value, "");
static_assert(std::is_same<decltype(&CDlgTalkTarget::Show), BOOL (CDlgTalkTarget::*)()>::value, "");
static_assert(IDC_LIST_TALKTARGET == 1598, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTalkTargetProbe
{
    static_assert(CDlgTalkTarget::IDD == 345, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTalkTarget, m_ListBox), CMyList)
        MK_NEXT(offsetof(CDlgTalkTarget, m_bLoad), BOOL)
    }
};

TEST_CLASS(ClientDlgTalkTargetHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgTalkTargetProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgTalkTarget) == RoundUp(o, __alignof(CDlgTalkTarget)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgTalkTarget, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgTalkTarget, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
