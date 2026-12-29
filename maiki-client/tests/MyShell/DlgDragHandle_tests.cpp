#include "stdafx.h"
#include "MyShell.h"
#include "DlgDragHandle.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgDragHandle>::value, "");
static_assert(std::is_polymorphic<CDlgDragHandle>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgDragHandleProbe
{
    static_assert(CDlgDragHandle::IDD == 2329, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgDragHandle, m_nMouseX), int)
        MK_NEXT(offsetof(CDlgDragHandle, m_nMouseY), int)
        MK_NEXT(offsetof(CDlgDragHandle, m_hNotifyWnd), HWND)
        MK_NEXT(offsetof(CDlgDragHandle, m_bLButtonDown), BOOL)
    }
};

TEST_CLASS(ClientDlgDragHandleHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgDragHandleProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgDragHandle) == RoundUp(o, __alignof(CDlgDragHandle)));
    }
};
