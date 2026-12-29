#include "stdafx.h"
#include "MyShell.h"
#include "DlgTaskKiller.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTaskKiller>::value, "");
static_assert(std::is_polymorphic<CDlgTaskKiller>::value, "");
static_assert(std::is_same<decltype(&CDlgTaskKiller::Show), BOOL (CDlgTaskKiller::*)()>::value, "");
static_assert(IDC_EDIT_KILLNAME == 1093 && IDC_BTN_SETOK == 1615 && IDC_BTN_SETCANCEL == 1616, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTaskKillerProbe
{
    static_assert(CDlgTaskKiller::IDD == 330, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTaskKiller, m_bSetOk), BOOL)
        MK_NEXT(offsetof(CDlgTaskKiller, m_BtnSetOk), CMyButton)
        MK_NEXT(offsetof(CDlgTaskKiller, m_BtnSetCancel), CMyButton)
        MK_NEXT(offsetof(CDlgTaskKiller, m_EditKillName), CMyEdit)
        MK_NEXT(offsetof(CDlgTaskKiller, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgTaskKiller, m_szWantKiller), char[16])
    }
};

TEST_CLASS(ClientDlgTaskKillerHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgTaskKillerProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgTaskKiller) == RoundUp(o, __alignof(CDlgTaskKiller)));
    }
};
