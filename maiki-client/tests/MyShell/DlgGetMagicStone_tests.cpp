#include "stdafx.h"
#include "MyShell.h"
#include "DlgGetMagicStone.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgGetMagicStone>::value, "");
static_assert(std::is_polymorphic<CDlgGetMagicStone>::value, "");
static_assert(std::is_same<decltype(&CDlgGetMagicStone::Show), BOOL (CDlgGetMagicStone::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgGetMagicStoneProbe
{
    static_assert(CDlgGetMagicStone::IDD == 640, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgGetMagicStone, m_BtnGet), CMyButton)
        MK_NEXT(offsetof(CDlgGetMagicStone, m_BtnClose), CMyButton)
    }
};

TEST_CLASS(ClientDlgGetMagicStoneHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgGetMagicStoneProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgGetMagicStone) == RoundUp(o, __alignof(CDlgGetMagicStone)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgGetMagicStone, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgGetMagicStone, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgGetMagicStone, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
