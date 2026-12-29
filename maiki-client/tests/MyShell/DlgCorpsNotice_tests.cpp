#include "stdafx.h"
#include "MyShell.h"
#include "DlgCorpsNotice.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCorpsNotice>::value, "");
static_assert(std::is_polymorphic<CDlgCorpsNotice>::value, "");
static_assert(std::is_same<decltype(&CDlgCorpsNotice::Show), BOOL (CDlgCorpsNotice::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCorpsNotice::SetNotice), void (CDlgCorpsNotice::*)(int, std::string, DWORD)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCorpsNoticeProbe
{
    static_assert(CDlgCorpsNotice::IDD == 639, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCorpsNotice, m_StaTip), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsNotice, m_BtnConfirm), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsNotice, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsNotice, m_dwData), DWORD)
        MK_NEXT(offsetof(CDlgCorpsNotice, m_strText), std::string)
        MK_NEXT(offsetof(CDlgCorpsNotice, m_nKind), int)
    }
};

TEST_CLASS(ClientDlgCorpsNoticeHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCorpsNoticeProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCorpsNotice) == RoundUp(o, __alignof(CDlgCorpsNotice)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCorpsNotice, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCorpsNotice, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCorpsNotice, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
