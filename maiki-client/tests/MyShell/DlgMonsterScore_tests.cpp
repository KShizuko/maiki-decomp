#include "stdafx.h"
#include "MyShell.h"
#include "DlgMonsterScore.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgMonsterScore>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterScore::Show), BOOL (CDlgMonsterScore::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterScore::InsertMonster), void (CDlgMonsterScore::*)(OBJID, int, int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgMonsterScoreProbe
{
    static_assert(CDlgMonsterScore::IDD == 422, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMonsterScore, m_idType), OBJID)
        MK_NEXT(offsetof(CDlgMonsterScore, m_idMonster), OBJID)
        MK_NEXT(offsetof(CDlgMonsterScore, m_idLast), OBJID)
        MK_NEXT(offsetof(CDlgMonsterScore, m_nIndex), int)
        MK_NEXT(offsetof(CDlgMonsterScore, m_3dMonster), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgMonsterScore, m_bInsert), BOOL)
        MK_NEXT(offsetof(CDlgMonsterScore, m_nOffsetX), int)
        MK_NEXT(offsetof(CDlgMonsterScore, m_nOffsetY), int)
        MK_NEXT(offsetof(CDlgMonsterScore, m_bFree), BOOL)
        MK_NEXT(offsetof(CDlgMonsterScore, m_nSource), int)
        MK_NEXT(offsetof(CDlgMonsterScore, m_StaRace), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScore, m_StaTRace), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScore, m_StaRebirth), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScore, m_StaTRebirth), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScore, m_StaQuality), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScore, m_StaTQuality), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScore, m_StaLuck), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScore, m_StaTLuck), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScore, m_StaLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScore, m_StaTLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScore, m_StaIdent), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScore, m_StaTIdent), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScore, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScore, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterScore, m_ImgMonster), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterScore, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterScore, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterScore, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterScore, m_BtnClose), CMyButton)
    }
};

TEST_CLASS(ClientDlgMonsterScoreHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgMonsterScoreProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgMonsterScore) == RoundUp(o, __alignof(CDlgMonsterScore)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgMonsterScore, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMonsterScore, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
