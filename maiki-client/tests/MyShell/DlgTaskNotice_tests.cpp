#include "stdafx.h"
#include "MyShell.h"
#include "DlgTaskNotice.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTaskNotice>::value, "");
static_assert(std::is_polymorphic<CDlgTaskNotice>::value, "");
static_assert(std::is_same<decltype(&CDlgTaskNotice::Show), BOOL (CDlgTaskNotice::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTaskNoticeProbe
{
    static_assert(CDlgTaskNotice::IDD == 641, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTaskNotice, m_StaText), CMyStatic)
        MK_NEXT(offsetof(CDlgTaskNotice, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgTaskNotice, m_nShowLength), int)
        MK_NEXT(offsetof(CDlgTaskNotice, m_strText), CString)
    }
};

TEST_CLASS(ClientDlgTaskNoticeHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgTaskNoticeProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgTaskNotice) == RoundUp(o, __alignof(CDlgTaskNotice)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgTaskNotice, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgTaskNotice, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgTaskNotice, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
