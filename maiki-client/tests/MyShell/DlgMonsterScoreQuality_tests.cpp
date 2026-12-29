#include "stdafx.h"
#include "MyShell.h"
#include "DlgMonsterScoreQuality.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgMonsterScoreQuality>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterScoreQuality::Show), BOOL (CDlgMonsterScoreQuality::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterScoreQuality::SetMonster), void (CDlgMonsterScoreQuality::*)(OBJID, int, int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgMonsterScoreQualityProbe
{
    static_assert(CDlgMonsterScoreQuality::IDD == 423, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_idItem), OBJID)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_nSource), int)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_nIndex), int)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_DlgScoreBase), CDlgMonsterScoreBase)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_DlgScoreGrow), CDlgMonsterScoreGrow)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaRefineScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTRefineScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaRefine), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTRefine), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaAffinity), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaAffinityScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTAffinityScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTAffinity), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_BtnExit), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTRace), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTotal), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTTotal), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTalentScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTTalent), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaRebirthScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTRebirth), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaRareScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTRare), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTQuality), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTName), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaLuckScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTLuck), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTIdent), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaGrowScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTGrow), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaBaseScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTBase), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_BtnDetail2), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_BtnDetail1), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaRace), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTTalentScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaRebirth), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTRebirthScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaRare), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTRareScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaQuality), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaLuck), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTLuckScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaIdent), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_Sta0B9B0), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTBaseScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTGrowScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_Sta0BD58), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreQuality, m_StaTitle), CMyStatic)
    }
};

TEST_CLASS(ClientDlgMonsterScoreQualityHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgMonsterScoreQualityProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgMonsterScoreQuality) == RoundUp(o, __alignof(CDlgMonsterScoreQuality)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgMonsterScoreQuality, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMonsterScoreQuality, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};