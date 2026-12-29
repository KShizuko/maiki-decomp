#include "stdafx.h"
#include "MyShell.h"
#include "DlgCoachConfirm.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCoachConfirm>::value, "");
static_assert(std::is_polymorphic<CDlgCoachConfirm>::value, "");
static_assert(std::is_same<decltype(&CDlgCoachConfirm::Show), BOOL (CDlgCoachConfirm::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCoachConfirm::Refresh), void (CDlgCoachConfirm::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCoachConfirm::Answer), void (CDlgCoachConfirm::*)(int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCoachConfirmProbe
{
    static_assert(CDlgCoachConfirm::IDD == 654, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCoachConfirm, m_StaTip2), CMyStatic)
        MK_NEXT(offsetof(CDlgCoachConfirm, m_StaTip1), CMyStatic)
        MK_NEXT(offsetof(CDlgCoachConfirm, m_BtnReluctant), CMyButton)
        MK_NEXT(offsetof(CDlgCoachConfirm, m_BtnWorship), CMyButton)
        MK_NEXT(offsetof(CDlgCoachConfirm, m_BtnHandshake), CMyButton)
    }
};

TEST_CLASS(ClientDlgCoachConfirmHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCoachConfirmProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCoachConfirm) == RoundUp(o, __alignof(CDlgCoachConfirm)));
    }
};
