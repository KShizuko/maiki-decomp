#include "stdafx.h"
#include "MyShell.h"
#include "DlgMonsterDetail.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgMonsterDetail>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterDetail::Show), void (CDlgMonsterDetail::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterDetail::ShowRefineTip), void (CDlgMonsterDetail::*)(int, int, CItem*, int)>::value, "");
static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

typedef char		MkChars64[64];

struct DlgMonsterDetailProbe
{
    static_assert(CDlgMonsterDetail::IDD == 410, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMonsterDetail, m_nMonster), int)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_nListType), int)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_RolePnt), CPoint)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_SimpleRole), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_btDataF8), BYTE)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_btDescribe), BYTE)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_setDesc), CStringArray)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_nTurn), int)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_nRotate), int)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_EffectRefine), CRoleEffect)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_ImgSpecial), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_BtnRefine), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_ImgSuspicious), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_ImgUnbind), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_BtnRegister), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_ImgCrown), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_ImgLocked), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_ImgLock), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_ImgType), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_ImgBigBg), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_ImgBg4), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_ImgBg3), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_ImgBg2), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_Img18A8), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_BtnTurnR), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_BtnTurnL), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_ImgRebirthBg), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_StaDesc), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_PrgExp), CMyProgress)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_StaCommand), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_StaRebirth), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_StaInitMagicDef), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_StaMagicDef), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_StaInitMagicAtk), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_StaMagicAtk), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_StaLuck), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_StaLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_StaIdent), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_StaLife), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_StaInitLife), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_StaQuality), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_StaAttack), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_StaInitDef), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_StaDefence), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_StaInitAtk), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_StaExp), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_StaHeadBg), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_BtnRename), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_BtnCollect), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_ImgExpBg), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_Img4318), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_ImgMood), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_ImgBgTop), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_ImgBgBig), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail, m_szPicture4988), MkChars64)
    }
};

TEST_CLASS(ClientDlgMonsterDetailHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgMonsterDetailProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgMonsterDetail) == RoundUp(o, __alignof(CDlgMonsterDetail)));
        Assert::IsTrue(offsetof(CDlgMonsterDetail, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgMonsterDetail, m_Pnt) == offsetof(CMyDialog, m_Pnt));
    }
};
