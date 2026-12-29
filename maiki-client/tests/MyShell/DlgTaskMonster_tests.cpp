#include "stdafx.h"
#include "MyShell.h"
#include "DlgTaskMonster.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTaskMonster>::value, "");
static_assert(std::is_polymorphic<CDlgTaskMonster>::value, "");
static_assert(std::is_same<decltype(&CDlgTaskMonster::Show), BOOL (CDlgTaskMonster::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTaskMonster::IsCaptureKey), BOOL (CDlgTaskMonster::*)()>::value, "");
static_assert(IDC_EDIT_MONSTERTYPE == 1095 && IDC_EDIT_MONSTERLEV == 1093 && IDC_EDIT_MONSTERGROW == 1094, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTaskMonsterProbe
{
    static_assert(CDlgTaskMonster::IDD == 332, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTaskMonster, m_EditMonsterType), CMyEdit)
        MK_NEXT(offsetof(CDlgTaskMonster, m_EditMonsterLev), CMyEdit)
        MK_NEXT(offsetof(CDlgTaskMonster, m_EditMonsterGrow), CMyEdit)
        MK_NEXT(offsetof(CDlgTaskMonster, m_BtnSetOk), CMyButton)
        MK_NEXT(offsetof(CDlgTaskMonster, m_BtnSetCancel), CMyButton)
        MK_NEXT(offsetof(CDlgTaskMonster, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgTaskMonster, m_nMonsterGrow), int)
        MK_NEXT(offsetof(CDlgTaskMonster, m_nMonsterLev), int)
        MK_NEXT(offsetof(CDlgTaskMonster, m_bSetOk), BOOL)
    }
};

TEST_CLASS(ClientDlgTaskMonsterHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgTaskMonsterProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgTaskMonster) == RoundUp(o, __alignof(CDlgTaskMonster)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgTaskMonster, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgTaskMonster, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
