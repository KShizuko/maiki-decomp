#include "stdafx.h"
#include "MyShell.h"
#include "DlgReturnClaim.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgReturnClaim>::value, "");
static_assert(std::is_polymorphic<CDlgReturnClaim>::value, "");
static_assert(std::is_same<decltype(&CDlgReturnClaim::Show), BOOL (CDlgReturnClaim::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgReturnClaim::BeginClaim), void (CDlgReturnClaim::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgReturnClaim::ClearClaim), void (CDlgReturnClaim::*)()>::value, "");
static_assert(std::is_same<decltype(CDlgReturnClaim::m_DlgType), CDlgListPopup>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgReturnClaimProbe
{
    static_assert(CDlgReturnClaim::IDD == 661, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgReturnClaim, m_BtnType), CMyButton)
        MK_NEXT(offsetof(CDlgReturnClaim, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgReturnClaim, m_StaType), CMyStatic)
        MK_NEXT(offsetof(CDlgReturnClaim, m_EdtTarget), CMyEdit)
        MK_NEXT(offsetof(CDlgReturnClaim, m_EdtAmount), CMyEdit)
        MK_NEXT(offsetof(CDlgReturnClaim, m_EdtFrom), CMyEdit)
        MK_NEXT(offsetof(CDlgReturnClaim, m_EdtCase), CMyEdit)
        MK_NEXT(offsetof(CDlgReturnClaim, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgReturnClaim, m_BtnSubmit), CMyButton)
        MK_NEXT(offsetof(CDlgReturnClaim, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgReturnClaim, m_BtnCloseX), CMyButton)
        MK_NEXT(offsetof(CDlgReturnClaim, m_nAmount), int)
        MK_NEXT(offsetof(CDlgReturnClaim, m_nChange), int)
        MK_NEXT(offsetof(CDlgReturnClaim, m_nType), int)
        MK_NEXT(offsetof(CDlgReturnClaim, m_DlgType), CDlgListPopup)
        MK_NEXT(offsetof(CDlgReturnClaim, m_dwOpenTime), DWORD)
        MK_NEXT(offsetof(CDlgReturnClaim, m_dwCloseDelay), DWORD)
    }
};

TEST_CLASS(ClientDlgReturnClaimHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgReturnClaimProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgReturnClaim) == RoundUp(o, __alignof(CDlgReturnClaim)));
    }
};
