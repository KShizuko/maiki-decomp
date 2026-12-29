#include "stdafx.h"
#include "MyShell.h"
#include "DlgFamilyWarPrompt.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgFamilyWarPrompt>::value, "");
static_assert(std::is_polymorphic<CDlgFamilyWarPrompt>::value, "");
static_assert(std::is_same<decltype(&CDlgFamilyWarPrompt::Show), BOOL (CDlgFamilyWarPrompt::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgFamilyWarPrompt::Popup), void (CDlgFamilyWarPrompt::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgFamilyWarPromptProbe
{
    static_assert(CDlgFamilyWarPrompt::IDD == 500, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgFamilyWarPrompt, m_StaText), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyWarPrompt, m_BtnConfirm), CMyButton)
        MK_NEXT(offsetof(CDlgFamilyWarPrompt, m_BtnCancel), CMyButton)
    }
};

TEST_CLASS(ClientDlgFamilyWarPromptHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgFamilyWarPromptProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgFamilyWarPrompt) == RoundUp(o, __alignof(CDlgFamilyWarPrompt)));
    }
};
