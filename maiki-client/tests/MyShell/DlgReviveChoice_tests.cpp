#include "stdafx.h"
#include "MyShell.h"
#include "DlgReviveChoice.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgReviveChoice>::value, "");
static_assert(std::is_polymorphic<CDlgReviveChoice>::value, "");
static_assert(std::is_same<decltype(&CDlgReviveChoice::Show), BOOL (CDlgReviveChoice::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgReviveChoice::Open), void (CDlgReviveChoice::*)(int, OBJID)>::value, "");
static_assert(REVIVECHOICE_HERO == 0 && REVIVECHOICE_PET == 1, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgReviveChoiceProbe
{
    static_assert(CDlgReviveChoice::IDD == 620, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgReviveChoice, m_StaTip), CMyStatic)
        MK_NEXT(offsetof(CDlgReviveChoice, m_BtnRevive), CMyButton)
        MK_NEXT(offsetof(CDlgReviveChoice, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgReviveChoice, m_BtnWait), CMyButton)
        MK_NEXT(offsetof(CDlgReviveChoice, m_idDeadPet), OBJID)
        MK_NEXT(offsetof(CDlgReviveChoice, m_idSubstitute), OBJID)
        MK_NEXT(offsetof(CDlgReviveChoice, m_nState), int)
    }
};

TEST_CLASS(ClientDlgReviveChoiceHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgReviveChoiceProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgReviveChoice) == RoundUp(o, __alignof(CDlgReviveChoice)));
    }
    TEST_METHOD(TheDrawnPointShownFlagCreatedFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgReviveChoice, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgReviveChoice, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgReviveChoice, m_bCreated) == offsetof(CMyDialog, m_bCreated));
        Assert::IsTrue(offsetof(CDlgReviveChoice, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
