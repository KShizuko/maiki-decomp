#include "stdafx.h"
#include "MyShell.h"
#include "DlgCastleMapEnter.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCastleMapEnter>::value, "");
static_assert(std::is_polymorphic<CDlgCastleMapEnter>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleMapEnter::Show), BOOL (CDlgCastleMapEnter::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCastleMapEnterProbe
{
    static_assert(CDlgCastleMapEnter::IDD == 632, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCastleMapEnter, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleMapEnter, m_StaTip3), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleMapEnter, m_StaTip2), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleMapEnter, m_StaTip1), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleMapEnter, m_BtnEnter), CMyButton)
        MK_NEXT(offsetof(CDlgCastleMapEnter, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgCastleMapEnter, m_BtnEnterMain), CMyButton)
        MK_NEXT(offsetof(CDlgCastleMapEnter, m_BtnMap), CMyButton)
    }
};

TEST_CLASS(ClientDlgCastleMapEnterHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCastleMapEnterProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCastleMapEnter) == RoundUp(o, __alignof(CDlgCastleMapEnter)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCastleMapEnter, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCastleMapEnter, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCastleMapEnter, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
