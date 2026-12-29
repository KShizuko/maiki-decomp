#include "stdafx.h"
#include "MyShell.h"
#include "DlgTitleBar.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CDialog, CDlgTitleBar>::value, "");
static_assert(std::is_polymorphic<CDlgTitleBar>::value, "");
static_assert(CDlgTitleBar::IDD == 195, "");
static_assert(IDC_BTN_MIN == 1196 && IDC_BTN_CLOSE == 1180, "");
static_assert(IDC_CURSOR_POINT == 144, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

TEST_CLASS(ClientDlgTitleBarHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheHandlersReadThem)
    {
        size_t o = sizeof(CDialog);
        MK_NEXT(offsetof(CDlgTitleBar, m_bLBtnDown), BOOL)
        MK_NEXT(offsetof(CDlgTitleBar, m_InitDlgRect), CRect)
        MK_NEXT(offsetof(CDlgTitleBar, m_InitDlgPnt), CPoint)
        MK_NEXT(offsetof(CDlgTitleBar, m_MouseMovePnt), CPoint)
        MK_NEXT(offsetof(CDlgTitleBar, m_Hbr), HBRUSH)
        MK_NEXT(offsetof(CDlgTitleBar, m_pParentWnd), CWnd*)
        MK_NEXT(offsetof(CDlgTitleBar, m_hBmp), HBITMAP)
        MK_NEXT(offsetof(CDlgTitleBar, m_hCursor), HCURSOR)
        MK_NEXT(offsetof(CDlgTitleBar, m_5), CButton)
        MK_NEXT(offsetof(CDlgTitleBar, m_BtnMin), CButton)
        MK_NEXT(offsetof(CDlgTitleBar, m_BtnClose), CButton)
        Assert::IsTrue(sizeof(CDlgTitleBar) == RoundUp(o, __alignof(CDlgTitleBar)));
    }
};
