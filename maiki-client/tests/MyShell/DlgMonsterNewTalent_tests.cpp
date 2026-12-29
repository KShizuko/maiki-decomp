#include "stdafx.h"
#include "MyShell.h"
#include "DlgMonsterNewTalent.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgMonsterNewTalent>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterNewTalent::Show), BOOL (CDlgMonsterNewTalent::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgMonsterNewTalentProbe
{
    static_assert(CDlgMonsterNewTalent::IDD == 384, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_nOffsetX), int)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_nOffsetY), int)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_idMonster), OBJID)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_nLook), int)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_3dMonster), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_objEffect), CRoleEffect)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_idNpc), OBJID)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_idTalent1), OBJID)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_idTalent2), OBJID)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_idSkill1), OBJID)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_idSkill2), OBJID)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_ImgMonster), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_StaTTalent), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_StaTSkill), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_StaTLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_StaTGrow), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_StaLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_StaGrow), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_GridSkill), CMyGrid)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_GridTalent), CMyGrid)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_BtnNewTalent), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterNewTalent, m_BtnCancel), CMyButton)
    }
};

TEST_CLASS(ClientDlgMonsterNewTalentHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgMonsterNewTalentProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgMonsterNewTalent) == RoundUp(o, __alignof(CDlgMonsterNewTalent)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgMonsterNewTalent, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMonsterNewTalent, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
