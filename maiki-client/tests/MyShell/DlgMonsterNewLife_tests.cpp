#include "stdafx.h"
#include "MyShell.h"
#include "DlgMonsterNewLife.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgMonsterNewLife>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterNewLife::Show), BOOL (CDlgMonsterNewLife::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgMonsterNewLifeProbe
{
    static_assert(CDlgMonsterNewLife::IDD == 383, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_objEffect), CRoleEffect)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_nOffsetX), int)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_nOffsetY), int)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_idNpc), OBJID)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_idMonster), OBJID)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_nLook), int)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_3dMonster), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_nChoose), int)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_ImgChoose3), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_ImgChoose2), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_ImgChoose1), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_ImgMonster), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaTMagicGrow3), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaTMagicGrow2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaTMagicGrow1), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaTMagicDef), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaTMagicAtk), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaTLifeGrow3), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaTLifeGrow2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaTLifeGrow1), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaTLife), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaTLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaTGrow), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaTDefence), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaTAtkGrow3), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaTAtkGrow2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaTAtkGrow1), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaTAttack), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaMagicGrow3), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaMagicGrow2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaMagicGrow1), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaMagicDef), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaMagicAtk), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaLifeGrow3), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaLifeGrow2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaLifeGrow1), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaLife), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaGrow), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaDefence), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaAtkGrow3), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaAtkGrow2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaAtkGrow1), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_StaAttack), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_BtnNewLife), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterNewLife, m_BtnCancel), CMyButton)
    }
};

TEST_CLASS(ClientDlgMonsterNewLifeHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgMonsterNewLifeProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgMonsterNewLife) == RoundUp(o, __alignof(CDlgMonsterNewLife)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgMonsterNewLife, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMonsterNewLife, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
