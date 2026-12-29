#include "stdafx.h"
#include "MyShell.h"
#include "DlgMonsterScoreBase.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgMonsterScoreBase>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterScoreBase::Show), BOOL (CDlgMonsterScoreBase::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterScoreBase::SetMonster), void (CDlgMonsterScoreBase::*)(OBJID, int, int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgMonsterScoreBaseProbe
{
    static_assert(CDlgMonsterScoreBase::IDD == 425, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_pDlgOwner), CDlgMonsterScoreQuality*)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_BtnExit), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaPDefScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaTPDefScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaMinPAtkScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaTMinPAtkScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaMinMAtkScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaTMinMAtkScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaMaxPAtkScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaTMaxPAtkScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaMaxMAtkScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaTMaxMAtkScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaTMDefScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaMDefScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaLifeScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaTLifeScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaRace), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaTRace), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaPDef), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaTPDef), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaTName), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaMinPAtk), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaTMinPAtk), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaMinMAtk), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaTMinMAtk), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaMaxPAtk), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaTMaxPAtk), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaMaxMAtk), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaTMaxMAtk), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaMDef), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaTMDef), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaLife), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaTLife), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaTLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaIdent), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaTIdent), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaTBase), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_BtnPageR), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_BtnPageL), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterScoreBase, m_BtnClose), CMyButton)
    }
};

TEST_CLASS(ClientDlgMonsterScoreBaseHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgMonsterScoreBaseProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgMonsterScoreBase) == RoundUp(o, __alignof(CDlgMonsterScoreBase)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgMonsterScoreBase, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMonsterScoreBase, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
