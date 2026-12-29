#include "stdafx.h"
#include "MyShell.h"
#include "DlgMonsterMorphResult.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgMonsterMorphResult>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterMorphResult::Show), BOOL (CDlgMonsterMorphResult::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgMonsterMorphResultProbe
{
    static_assert(CDlgMonsterMorphResult::IDD == 418, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_nLevel), int)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_nQuality), int)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_nLuck), int)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_btData6C), BYTE)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_strStone), CString)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_idMain), OBJID)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_idMinor), OBJID)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_posRole), CPoint)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_posText), CPoint)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_nStone), int)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_bResult), BOOL)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_bSuccess), BOOL)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_bPackage), BOOL)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_bStarEffect), BOOL)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_nMode), int)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_nRebirth), int)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_nPackageLevel), int)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_3dRole), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_StaSuccess), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_StaMain), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_StaInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterMorphResult, m_StaHead), CMyStatic)
    }
};

TEST_CLASS(ClientDlgMonsterMorphResultHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgMonsterMorphResultProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgMonsterMorphResult) == RoundUp(o, __alignof(CDlgMonsterMorphResult)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgMonsterMorphResult, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMonsterMorphResult, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
