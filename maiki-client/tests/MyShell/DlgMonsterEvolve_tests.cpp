#include "stdafx.h"
#include "MyShell.h"
#include "DlgMonsterEvolve.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgMonsterEvolve>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterEvolve::Show), BOOL (CDlgMonsterEvolve::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

typedef BYTE		MkBytes4[4];

struct DlgMonsterEvolveProbe
{
    static_assert(CDlgMonsterEvolve::IDD == 366, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMonsterEvolve, m_BeforePnt), CPoint)
        MK_NEXT(offsetof(CDlgMonsterEvolve, m_AfterPnt), CPoint)
        MK_NEXT(offsetof(CDlgMonsterEvolve, m_bPreview), BOOL)
        MK_NEXT(offsetof(CDlgMonsterEvolve, m_StaMonsterName), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterEvolve, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterEvolve, m_ImgAfterEvolve), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterEvolve, m_ImgMonster), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterEvolve, m_BtnEvolve), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterEvolve, m_BtnView), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterEvolve, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterEvolve, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterEvolve, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterEvolve, m_GridStone), CMyGrid)
        MK_NEXT(offsetof(CDlgMonsterEvolve, m_IdMonster), OBJID)
        MK_NEXT(offsetof(CDlgMonsterEvolve, m_nEvoMode), int)
        MK_NEXT(offsetof(CDlgMonsterEvolve, m_idNpc), OBJID)
        MK_NEXT(offsetof(CDlgMonsterEvolve, m_3dPetEvoBefore), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgMonsterEvolve, m_3dPetEvoAfter), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgMonsterEvolve, m_idTypeBefore), OBJID)
        MK_NEXT(offsetof(CDlgMonsterEvolve, m_idTypeAfter), OBJID)
    }
};

TEST_CLASS(ClientDlgMonsterEvolveHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgMonsterEvolveProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgMonsterEvolve) == RoundUp(o, __alignof(CDlgMonsterEvolve)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgMonsterEvolve, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMonsterEvolve, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
