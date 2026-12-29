#include "stdafx.h"
#include "MyShell.h"
#include "DlgPwdCardActivate.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgPwdCardActivate>::value, "");
static_assert(std::is_polymorphic<CDlgPwdCardActivate>::value, "");
static_assert(std::is_same<decltype(&CDlgPwdCardActivate::Show), BOOL (CDlgPwdCardActivate::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgPwdCardActivate::Reset), void (CDlgPwdCardActivate::*)(int)>::value, "");
static_assert(PWDCARD_SERIAL_MAX == 15, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgPwdCardActivateProbe
{
    static_assert(CDlgPwdCardActivate::IDD == 491, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgPwdCardActivate, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgPwdCardActivate, m_BtnDelete), CMyButton)
        MK_NEXT(offsetof(CDlgPwdCardActivate, m_StaText), CMyStatic)
        MK_NEXT(offsetof(CDlgPwdCardActivate, m_EditSerial), CMyEdit)
        MK_NEXT(offsetof(CDlgPwdCardActivate, m_BtnSubmit), CMyButton)
        MK_NEXT(offsetof(CDlgPwdCardActivate, m_BtnLater), CMyButton)
        MK_NEXT(offsetof(CDlgPwdCardActivate, m_nDataE00), int)
    }
};

TEST_CLASS(ClientDlgPwdCardActivateHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgPwdCardActivateProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgPwdCardActivate) == RoundUp(o, __alignof(CDlgPwdCardActivate)));
    }
};
