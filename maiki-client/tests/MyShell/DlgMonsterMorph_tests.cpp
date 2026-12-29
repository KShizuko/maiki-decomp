#include "stdafx.h"
#include "MyShell.h"
#include "DlgMonsterMorph.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgMonsterMorph>::value, "");
static_assert(std::is_polymorphic<CDlgMonsterMorph>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterMorph::Show), BOOL (CDlgMonsterMorph::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterMorph::SetMode), void (CDlgMonsterMorph::*)(int, int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

typedef BOOL MphWarn[1];
typedef CMyCheck* MphCheckTable[6];

struct DlgMonsterMorphProbe
{
    static_assert(CDlgMonsterMorph::IDD == 417, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMonsterMorph, m_idMain), OBJID)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_idMinor), OBJID)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_nMainLevel), int)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_bMain), BOOL)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_bMinor), BOOL)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_bView), BOOL)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_bChecked), BOOL)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_bStone1), BOOL)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_bStone2), BOOL)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_nPick), int)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_posMain), CPoint)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_posMinor), CPoint)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_nMainLuck), int)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_bMouseExp), BOOL)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_nMainQuality), int)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_nMinorQuality), int)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_nMode), int)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_bWarn), MphWarn)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_nMainRebirth), int)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_nStone), int)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_bPetKilled), BOOL)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_3dMain), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_3dMinor), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_strStone1), CString)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_strStone2), CString)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_strStone), CString)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_StaTip), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_ChkFit), CMyCheck)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_ChkMain), CMyCheck)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_ChkLuck), CMyCheck)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_ChkInitial), CMyCheck)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_ChkFigure), CMyCheck)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_ChkCompose), CMyCheck)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_StaInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_BtnRight), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_BtnLeft), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_StaMinorStar), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_StaMainStar), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_StaMinorName), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_StaMainName), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_StaMinor), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_StaMain), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_ImgExpBg), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_PrgExp), CMyProgress)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_BtnMinor), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_BtnMain), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_StaLuckItemName), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_StaLuckName), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_StaLuckMonster), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_ImgLuckItem), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_ImgLuckMonster), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_idLuckItem), OBJID)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_idLuckMonster), OBJID)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_3dLuckMonster), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_bLuckMonster), BOOL)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_nLuckPage), int)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_pChk), MphCheckTable)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_nCheck), int)
        MK_NEXT(offsetof(CDlgMonsterMorph, m_nMaskAsk), int)
    }
};

TEST_CLASS(ClientDlgMonsterMorphHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgMonsterMorphProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgMonsterMorph) == RoundUp(o, __alignof(CDlgMonsterMorph)));
    }
};
