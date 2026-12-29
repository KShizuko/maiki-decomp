#include "stdafx.h"
#include "MyShell.h"
#include "DlgMonsterScoreGrow.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgMonsterScoreGrow>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterScoreGrow::Show), BOOL (CDlgMonsterScoreGrow::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterScoreGrow::SetMonster), void (CDlgMonsterScoreGrow::*)(OBJID, int, int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

typedef BOOL	ScgFlags[7];
typedef float	ScgRates[7];
typedef DWORD	ScgScores[7];
typedef char	ScgNames[7][255];

struct DlgMonsterScoreGrowProbe
{
    static_assert(CDlgMonsterScoreGrow::IDD == 424, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_pDlgOwner), CDlgMonsterScoreQuality*)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_dwData64), DWORD)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_dwData68), DWORD)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_bMainAttr), ScgFlags)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_fGrowRate), ScgRates)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_dwScore), ScgScores)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_szRowName), ScgNames)
        Assert::IsTrue(o - sizeof(CMyDialog) == 0x839 - 0xE0);
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_BtnExit), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaPDefScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaTPDefScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaMinPAtkScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaTMinPAtkScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaMinMAtkScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaTMinMAtkScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaMaxPAtkScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaTMaxPAtkScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaMaxMAtkScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaTMaxMAtkScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaMDefScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaTMDefScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaLifeScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaTLifeScore), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaRace), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaTRace), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaTName), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaTLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaIdent), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaTIdent), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaTMinor), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaTMain), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaPDefGrow), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaTPDefGrow), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaMinPAtkGrow), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaTMinPAtkGrow), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaMinMAtkGrow), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaTMinMAtkGrow), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaMaxMAtkGrow), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaTMaxMAtkGrow), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaMaxPAtkGrow), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaTMaxPAtkGrow), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaMDefGrow), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaTMDefGrow), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaLifeGrow), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaTLifeGrow), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_BtnPageR), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_BtnPageL), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterScoreGrow, m_BtnClose), CMyButton)
    }
};

TEST_CLASS(ClientDlgMonsterScoreGrowHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgMonsterScoreGrowProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgMonsterScoreGrow) == RoundUp(o, __alignof(CDlgMonsterScoreGrow)));
    }
    TEST_METHOD(TheRowsFitBeforeTheFirstControl)
    {
        Assert::IsTrue(offsetof(CDlgMonsterScoreGrow, m_szRowName) - offsetof(CDlgMonsterScoreGrow, m_bMainAttr) == 0x0CC - 0x78);
        Assert::IsTrue(sizeof(((CDlgMonsterScoreGrow*)0)->m_szRowName[0]) == 0xFF);
        Assert::IsTrue(offsetof(CDlgMonsterScoreGrow, m_BtnExit) == RoundUp(offsetof(CDlgMonsterScoreGrow, m_szRowName) + sizeof(((CDlgMonsterScoreGrow*)0)->m_szRowName), __alignof(CMyButton)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgMonsterScoreGrow, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMonsterScoreGrow, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
