#include "stdafx.h"
#include "MyShell.h"
#include "DlgCoachTip.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCoachTip>::value, "");
static_assert(std::is_polymorphic<CDlgCoachTip>::value, "");
static_assert(std::is_same<decltype(&CDlgCoachTip::Show), BOOL (CDlgCoachTip::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCoachTip::Refresh), void (CDlgCoachTip::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCoachTip::ShowEffect), void (CDlgCoachTip::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCoachTipProbe
{
    static_assert(CDlgCoachTip::IDD == 655, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCoachTip, m_BtnEffect), CMyButton)
        MK_NEXT(offsetof(CDlgCoachTip, m_StaTip2), CMyStatic)
        MK_NEXT(offsetof(CDlgCoachTip, m_StaTip1), CMyStatic)
        MK_NEXT(offsetof(CDlgCoachTip, m_objEffect), CRoleEffect)
        MK_NEXT(offsetof(CDlgCoachTip, m_dwShowTime), DWORD)
        MK_NEXT(offsetof(CDlgCoachTip, m_dwShowSpan), DWORD)
    }
};

TEST_CLASS(ClientDlgCoachTipHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCoachTipProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCoachTip) == RoundUp(o, __alignof(CDlgCoachTip)));
    }
};
