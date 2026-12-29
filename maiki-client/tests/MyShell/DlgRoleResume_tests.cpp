#include "stdafx.h"
#include "MyShell.h"
#include "DlgRoleResume.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(CDlgRoleResume::IDD == 692, "");
static_assert(std::is_base_of<CMyDialog, CDlgRoleResume>::value, "");
static_assert(0xE0 + 9 * 0x150 + 3 * 0x2A4 == 0x149C, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

TEST_CLASS(ClientDlgRoleResumeHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgRoleResume, m_StaTip3), CMyStatic)
        MK_NEXT(offsetof(CDlgRoleResume, m_StaTip2), CMyStatic)
        MK_NEXT(offsetof(CDlgRoleResume, m_StaTip1), CMyStatic)
        MK_NEXT(offsetof(CDlgRoleResume, m_StaProText), CMyStatic)
        MK_NEXT(offsetof(CDlgRoleResume, m_StaPro), CMyStatic)
        MK_NEXT(offsetof(CDlgRoleResume, m_StaNameText), CMyStatic)
        MK_NEXT(offsetof(CDlgRoleResume, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgRoleResume, m_StaLevText), CMyStatic)
        MK_NEXT(offsetof(CDlgRoleResume, m_StaLev), CMyStatic)
        MK_NEXT(offsetof(CDlgRoleResume, m_BtnResume), CMyButton)
        MK_NEXT(offsetof(CDlgRoleResume, m_BtnLink), CMyButton)
        MK_NEXT(offsetof(CDlgRoleResume, m_BtnCreate), CMyButton)
        Assert::IsTrue(sizeof(CDlgRoleResume) == RoundUp(o, __alignof(CDlgRoleResume)));
    }
};
