#include "stdafx.h"
#include "MyShell.h"
#include "DlgSetup_Monster.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgSetup_Monster>::value, "");
static_assert(std::is_polymorphic<CDlgSetup_Monster>::value, "");
static_assert(std::is_same<decltype(&CDlgSetup_Monster::Show), void (CDlgSetup_Monster::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CDlgSetup_Monster::SetAutoAttach), void (CDlgSetup_Monster::*)(BOOL)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgSetupMonsterProbe
{
    static_assert(CDlgSetup_Monster::IDD == 441, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgSetup_Monster, m_StaManual), CMyStatic)
        MK_NEXT(offsetof(CDlgSetup_Monster, m_ChkManual), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Monster, m_ChkAuto), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Monster, m_StaAuto), CMyStatic)
    }
};

TEST_CLASS(ClientDlgSetupMonsterHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgSetupMonsterProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgSetup_Monster) == RoundUp(o, __alignof(CDlgSetup_Monster)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgSetup_Monster, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgSetup_Monster, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
