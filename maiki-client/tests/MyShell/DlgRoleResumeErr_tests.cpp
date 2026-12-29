#include "stdafx.h"
#include "MyShell.h"
#include "DlgRoleResumeErr.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(CDlgRoleResumeErr::IDD == 693, "");
static_assert(std::is_base_of<CMyDialog, CDlgRoleResumeErr>::value, "");
static_assert(0xE0 + 0x150 + 0x2A4 == 0x4D4, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

TEST_CLASS(ClientDlgRoleResumeErrHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgRoleResumeErr, m_StaTip), CMyStatic)
        MK_NEXT(offsetof(CDlgRoleResumeErr, m_BtnLink), CMyButton)
        Assert::IsTrue(sizeof(CDlgRoleResumeErr) == RoundUp(o, __alignof(CDlgRoleResumeErr)));
    }
};
