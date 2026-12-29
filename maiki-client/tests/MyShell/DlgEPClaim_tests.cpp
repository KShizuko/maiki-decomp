#include "stdafx.h"
#include "MyShell.h"
#include "DlgEPClaim.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgEPClaim>::value, "");
static_assert(std::is_polymorphic<CDlgEPClaim>::value, "");
static_assert(std::is_same<decltype(&CDlgEPClaim::Show), BOOL (CDlgEPClaim::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgEPClaim::SetInfo), void (CDlgEPClaim::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEPClaimProbe
{
    static_assert(CDlgEPClaim::IDD == 657, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgEPClaim, m_StaText), CMyStatic)
        MK_NEXT(offsetof(CDlgEPClaim, m_BtnConfirm), CMyButton)
    }
};

TEST_CLASS(ClientDlgEPClaimHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgEPClaimProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgEPClaim) == RoundUp(o, __alignof(CDlgEPClaim)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgEPClaim, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgEPClaim, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgEPClaim, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
