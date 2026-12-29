#include "stdafx.h"
#include "MyShell.h"
#include "DlgSetup.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgSetup>::value, "");
static_assert(std::is_polymorphic<CDlgSetup>::value, "");
static_assert(std::is_same<decltype(&CDlgSetup::Show), BOOL (CDlgSetup::*)()>::value, "");
static_assert(CDlgSetup::IDD == 138, "");
static_assert(IDD_DIALOG_SETUP_GRAPH == 302 && IDD_DIALOG_SETUP_MUSIC == 305 && IDD_DIALOG_SETUP_CHAT == 303 && IDD_DIALOG_SETUP_HOTKEY == 304
              && CDlgSetup_Monster::IDD == 441, "");
static_assert(IDC_SETUP_BTN_EXIT == 1070 && IDC_SETUP_BTN_RELOGIN == 1072 && IDC_SETUP_BTN_HOTKEY == 1081 && IDC_SETUP_BTN_OTHER == 1082
              && IDC_SETUP_BTN_GRAPH == 1087 && IDC_SETUP_BTN_MUSIC == 1088, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgSetupProbe
{
    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgSetup, m_nInterface), int)
        MK_NEXT(offsetof(CDlgSetup, m_nScreenMode), int)
        MK_NEXT(offsetof(CDlgSetup, m_BtnCodeLogout), CMyButton)
        MK_NEXT(offsetof(CDlgSetup, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgSetup, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgSetup, m_SetupBtnRelogin), CMyButton)
        MK_NEXT(offsetof(CDlgSetup, m_SetupBtnChat), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup, m_SetupBtnMusic), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup, m_SetupBtnReturn), CMyButton)
        MK_NEXT(offsetof(CDlgSetup, m_SetupBtnGraph), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup, m_SetupBtnHotkey), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup, m_SetupBtnMonster), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup, m_SetupBtnExit), CMyButton)
        MK_NEXT(offsetof(CDlgSetup, m_SetupBtnDelete), CMyButton)
        MK_NEXT(offsetof(CDlgSetup, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgSetup, m_DlgGraph), CDlgSetup_Graph)
        MK_NEXT(offsetof(CDlgSetup, m_DlgMusic), CDlgSetup_Music)
        MK_NEXT(offsetof(CDlgSetup, m_DlgSChat), CDlgSetup_Chat)
        MK_NEXT(offsetof(CDlgSetup, m_DlgHotkey), CDlgSetup_Hotkey)
        MK_NEXT(offsetof(CDlgSetup, m_DlgMonster), CDlgSetup_Monster)
    }
};

TEST_CLASS(ClientDlgSetupHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgSetupProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgSetup) == RoundUp(o, __alignof(CDlgSetup)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgSetup, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
