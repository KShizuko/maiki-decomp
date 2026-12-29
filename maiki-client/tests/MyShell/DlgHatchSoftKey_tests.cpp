#include "stdafx.h"
#include "MyShell.h"
#include "DlgHatchSoftKey.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgHatchSoftKey>::value, "");
static_assert(std::is_polymorphic<CDlgHatchSoftKey>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgHatchSoftKeyProbe
{
    static_assert(CDlgHatchSoftKey::IDD == 516, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgHatchSoftKey, m_pBtnKey), CMyButton*[10])
        MK_NEXT(offsetof(CDlgHatchSoftKey, m_BtnKey0), CMyButton)
        MK_NEXT(offsetof(CDlgHatchSoftKey, m_BtnKey1), CMyButton)
        MK_NEXT(offsetof(CDlgHatchSoftKey, m_BtnKey2), CMyButton)
        MK_NEXT(offsetof(CDlgHatchSoftKey, m_BtnKey3), CMyButton)
        MK_NEXT(offsetof(CDlgHatchSoftKey, m_BtnKey4), CMyButton)
        MK_NEXT(offsetof(CDlgHatchSoftKey, m_BtnKey5), CMyButton)
        MK_NEXT(offsetof(CDlgHatchSoftKey, m_BtnKey6), CMyButton)
        MK_NEXT(offsetof(CDlgHatchSoftKey, m_BtnKey7), CMyButton)
        MK_NEXT(offsetof(CDlgHatchSoftKey, m_BtnKey8), CMyButton)
        MK_NEXT(offsetof(CDlgHatchSoftKey, m_BtnKey9), CMyButton)
        MK_NEXT(offsetof(CDlgHatchSoftKey, m_BtnClose), CMyButton)
    }
};

TEST_CLASS(ClientDlgHatchSoftKeyHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgHatchSoftKeyProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgHatchSoftKey) == RoundUp(o, __alignof(CDlgHatchSoftKey)));
    }
};
