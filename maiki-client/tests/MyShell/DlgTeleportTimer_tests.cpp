#include "stdafx.h"
#include "MyShell.h"
#include "DlgTeleportTimer.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTeleportTimer>::value, "");
static_assert(std::is_polymorphic<CDlgTeleportTimer>::value, "");
static_assert(std::is_same<decltype(&CDlgTeleportTimer::Show), BOOL (CDlgTeleportTimer::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTeleportTimer::Start), void (CDlgTeleportTimer::*)(int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTeleportTimerProbe
{
    static_assert(CDlgTeleportTimer::IDD == 647, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTeleportTimer, m_dwEndTime), DWORD)
        MK_NEXT(offsetof(CDlgTeleportTimer, m_bWarned), BOOL)
        MK_NEXT(offsetof(CDlgTeleportTimer, m_StaBar), CMyStatic)
        MK_NEXT(offsetof(CDlgTeleportTimer, m_PrgTime), CMyProgress)
        MK_NEXT(offsetof(CDlgTeleportTimer, m_ImgCountdown), CMyImage)
        MK_NEXT(offsetof(CDlgTeleportTimer, m_BtnReturn), CMyButton)
    }
};

TEST_CLASS(ClientDlgTeleportTimerHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgTeleportTimerProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgTeleportTimer) == RoundUp(o, __alignof(CDlgTeleportTimer)));
    }
};
