#include "stdafx.h"
#include "MyShell.h"
#include "DlgPortalRequire.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgPortalRequire>::value, "");
static_assert(std::is_polymorphic<CDlgPortalRequire>::value, "");
static_assert(std::is_same<decltype(&CDlgPortalRequire::Show), BOOL (CDlgPortalRequire::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgPortalRequire::ClearLines), void (CDlgPortalRequire::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgPortalRequire::GetRequireText), BOOL (CDlgPortalRequire::*)(int, const char*, int, std::string*, BYTE*)>::value, "");
static_assert(std::is_same<decltype(&CDlgPortalRequire::AddLine), void (CDlgPortalRequire::*)(const char*, BYTE)>::value, "");
static_assert(offsetof(PORTAL_REQUIRE_LINE, ucMet) == 0, "");
static_assert(offsetof(PORTAL_REQUIRE_LINE, strText) == 4, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgPortalRequireProbe
{
    static_assert(CDlgPortalRequire::IDD == 664, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgPortalRequire, m_setLine), std::vector<PORTAL_REQUIRE_LINE>)
        MK_NEXT(offsetof(CDlgPortalRequire, m_nPage), int)
        MK_NEXT(offsetof(CDlgPortalRequire, m_nPageMax), int)
        MK_NEXT(offsetof(CDlgPortalRequire, m_nPageLines), int)
        MK_NEXT(offsetof(CDlgPortalRequire, m_nFontSize), int)
        MK_NEXT(offsetof(CDlgPortalRequire, m_nLineSpace), int)
        MK_NEXT(offsetof(CDlgPortalRequire, m_nLineWidth), int)
        MK_NEXT(offsetof(CDlgPortalRequire, m_StaPage), CMyStatic)
        MK_NEXT(offsetof(CDlgPortalRequire, m_BtnPageR), CMyButton)
        MK_NEXT(offsetof(CDlgPortalRequire, m_BtnPageL), CMyButton)
        MK_NEXT(offsetof(CDlgPortalRequire, m_StaText), CMyStatic)
        MK_NEXT(offsetof(CDlgPortalRequire, m_BtnOk), CMyButton)
    }
};

TEST_CLASS(ClientDlgPortalRequireHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgPortalRequireProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgPortalRequire) == RoundUp(o, __alignof(CDlgPortalRequire)));
    }
};
