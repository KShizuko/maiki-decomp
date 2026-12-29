#include "stdafx.h"
#include "MyShell.h"
#include "DlgCodeEnter.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCodeEnter>::value, "");
static_assert(std::is_polymorphic<CDlgCodeEnter>::value, "");
static_assert(std::is_same<decltype(&CDlgCodeEnter::Show), BOOL (CDlgCodeEnter::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCodeEnter::AfterCreate), void (CDlgCodeEnter::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCodeEnter::IsCaptureKey), BOOL (CDlgCodeEnter::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCodeEnter::Open), void (CDlgCodeEnter::*)(DWORD)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCodeEnterProbe
{
    static_assert(CDlgCodeEnter::IDD == 492, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCodeEnter, m_dwType), DWORD)
        MK_NEXT(offsetof(CDlgCodeEnter, m_StaLetter3), CMyStatic)
        MK_NEXT(offsetof(CDlgCodeEnter, m_StaLetter2), CMyStatic)
        MK_NEXT(offsetof(CDlgCodeEnter, m_StaLetter1), CMyStatic)
        MK_NEXT(offsetof(CDlgCodeEnter, m_StaText), CMyStatic)
        MK_NEXT(offsetof(CDlgCodeEnter, m_EdtCode3), CMyEdit)
        MK_NEXT(offsetof(CDlgCodeEnter, m_EdtCode2), CMyEdit)
        MK_NEXT(offsetof(CDlgCodeEnter, m_EdtCode1), CMyEdit)
        MK_NEXT(offsetof(CDlgCodeEnter, m_BtnAfresh), CMyButton)
        MK_NEXT(offsetof(CDlgCodeEnter, m_BtnRefer), CMyButton)
        MK_NEXT(offsetof(CDlgCodeEnter, m_BtnLater), CMyButton)
    }
};

TEST_CLASS(ClientDlgCodeEnterHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCodeEnterProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCodeEnter) == RoundUp(o, __alignof(CDlgCodeEnter)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCodeEnter, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCodeEnter, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCodeEnter, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
