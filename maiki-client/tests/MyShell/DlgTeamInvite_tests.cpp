#include "stdafx.h"
#include "MyShell.h"
#include "DlgTeamInvite.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTeamInvite>::value, "");
static_assert(std::is_polymorphic<CDlgTeamInvite>::value, "");
static_assert(std::is_same<decltype(&CDlgTeamInvite::Show), BOOL (CDlgTeamInvite::*)()>::value, "");
static_assert(IDC_STA_TITLE == 1457, "");
static_assert(ICON_TYPE_SKILL == 2, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTeamInviteProbe
{
    static_assert(CDlgTeamInvite::IDD == 392, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTeamInvite, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamInvite, m_StaTeamXp), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamInvite, m_StaProfession), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamInvite, m_StaInviter), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamInvite, m_StaInviteText), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamInvite, m_StaLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamInvite, m_StaTime), CMyStatic)
        MK_NEXT(offsetof(CDlgTeamInvite, m_GridXp), CMyGrid)
        MK_NEXT(offsetof(CDlgTeamInvite, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgTeamInvite, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgTeamInvite, m_BtnRefuse), CMyButton)
        MK_NEXT(offsetof(CDlgTeamInvite, m_BtnAgree), CMyButton)
    }
};

TEST_CLASS(ClientDlgTeamInviteHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgTeamInviteProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgTeamInvite) == RoundUp(o, __alignof(CDlgTeamInvite)));
    }
    TEST_METHOD(TheDrawnPointAndShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgTeamInvite, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgTeamInvite, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgTeamInvite, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
