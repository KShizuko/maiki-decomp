#include "stdafx.h"
#include "MyShell.h"
#include "DlgCodeSubmit.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCodeSubmit>::value, "");
static_assert(std::is_polymorphic<CDlgCodeSubmit>::value, "");
static_assert(std::is_same<decltype(&CDlgCodeSubmit::Show), BOOL (CDlgCodeSubmit::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCodeSubmit::AfterCreate), void (CDlgCodeSubmit::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCodeSubmit::IsCaptureKey), BOOL (CDlgCodeSubmit::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCodeSubmitProbe
{
    static_assert(CDlgCodeSubmit::IDD == 660, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCodeSubmit, m_EdtCode), CMyEdit)
        MK_NEXT(offsetof(CDlgCodeSubmit, m_BtnSubmit), CMyButton)
    }
};

TEST_CLASS(ClientDlgCodeSubmitHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCodeSubmitProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCodeSubmit) == RoundUp(o, __alignof(CDlgCodeSubmit)));
    }
};
