#include "stdafx.h"
#include "MyShell.h"
#include "DlgCastleEnter.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCastleEnter>::value, "");
static_assert(std::is_polymorphic<CDlgCastleEnter>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleEnter::Show), BOOL (CDlgCastleEnter::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleEnter::SetKind), void (CDlgCastleEnter::*)(int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCastleEnterProbe
{
    static_assert(CDlgCastleEnter::IDD == 631, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCastleEnter, m_StaName1), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleEnter, m_StaLevel1), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleEnter, m_BtnEnter1), CMyButton)
        MK_NEXT(offsetof(CDlgCastleEnter, m_StaLevel0), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleEnter, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleEnter, m_StaName0), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleEnter, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgCastleEnter, m_BtnOther), CMyButton)
        MK_NEXT(offsetof(CDlgCastleEnter, m_BtnEnter0), CMyButton)
        MK_NEXT(offsetof(CDlgCastleEnter, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgCastleEnter, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgCastleEnter, m_dwData1748), DWORD)
        MK_NEXT(offsetof(CDlgCastleEnter, m_nKind), int)
    }
};

TEST_CLASS(ClientDlgCastleEnterHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCastleEnterProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCastleEnter) == RoundUp(o, __alignof(CDlgCastleEnter)));
    }
};
