#include "stdafx.h"
#include "MyShell.h"
#include "DlgTeamPrompt.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTeamPrompt>::value, "");
static_assert(std::is_polymorphic<CDlgTeamPrompt>::value, "");
static_assert(std::is_same<decltype(&CDlgTeamPrompt::Show), BOOL (CDlgTeamPrompt::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTeamPrompt::SetText), void (CDlgTeamPrompt::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTeamPromptProbe
{
    static_assert(CDlgTeamPrompt::IDD == 648, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTeamPrompt, m_StaText1), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamPrompt, m_StaText2), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamPrompt, m_BtnConfirm), CMyButton)
        MK_NEXT(offsetof(CDlgTeamPrompt, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgTeamPrompt, m_BtnCloseX), CMyButton)
        MK_NEXT(offsetof(CDlgTeamPrompt, m_BtnCancel), CMyButton)
    }
};

TEST_CLASS(ClientDlgTeamPromptHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgTeamPromptProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgTeamPrompt) == RoundUp(o, __alignof(CDlgTeamPrompt)));
    }
};
