#include "stdafx.h"
#include "MyShell.h"
#include "DlgMonsterDetail2.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgMonsterDetail2>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterDetail2::Show), void (CDlgMonsterDetail2::*)(int, int)>::value, "");
static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

typedef char		MkChars64[64];

struct DlgMonsterDetail2Probe
{
    static_assert(CDlgMonsterDetail2::IDD == 416, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_nMonster), int)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_nListType), int)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_RolePnt), CPoint)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_SimpleRole), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_btDataF8), BYTE)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_btDescribe), BYTE)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_setDesc), CStringArray)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_nTurn), int)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_nRotate), int)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_ImgSpecial), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_ImgSuspicious), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_ImgUnbind), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_BtnRegister), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_ImgCrown), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_ImgLocked), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_ImgLock), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_ImgType), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_ImgBigBg), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_Img111C), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_BtnTurnR), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_BtnTurnL), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_Sta808), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_Img940), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_StaDesc), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_PrgExp), CMyProgress)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_StaCommand), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_StaInitMagicDef), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_StaInitMagicAtk), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_StaLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_StaIdent), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_StaLife), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_StaInitLife), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_StaInitDef), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_Sta167C), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_StaInitAtk), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_StaExp), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_StaHeadBg), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_BtnRename), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_BtnCollect), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_ImgExpBg), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_Img34FC), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_ImgMood), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_ImgBg1), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_ImgBg2), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_ImgBg3), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_ImgBg4), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDetail2, m_szPicture4D0), MkChars64)
    }
};

TEST_CLASS(ClientDlgMonsterDetail2Header)
{
public:
    TEST_METHOD(TheSecondPageKeepsTheFirstsHead)
    {
        size_t o = sizeof(CMyDialog);
        DlgMonsterDetail2Probe::Check(o);
        Assert::IsTrue(sizeof(CDlgMonsterDetail2) == RoundUp(o, __alignof(CDlgMonsterDetail2)));
        Assert::IsTrue(offsetof(CDlgMonsterDetail2, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgMonsterDetail2, m_Pnt) == offsetof(CMyDialog, m_Pnt));
    }
};
