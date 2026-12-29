#include "stdafx.h"
#include "MyShell.h"
#include "DlgMonsterDrop.h"
#include "DlgMonsterDropStar.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgMonsterDrop>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterDrop::Show), BOOL (CDlgMonsterDrop::*)()>::value, "");
static_assert(std::is_base_of<CMyDialog, CDlgMonsterDropStar>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterDropStar::Show), BOOL (CDlgMonsterDropStar::*)()>::value, "");
static_assert(CDlgMonsterDrop::IDD == 430, "");
static_assert(CDlgMonsterDropStar::IDD == 449, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

TEST_CLASS(ClientDlgMonsterDropHeader)
{
public:
    TEST_METHOD(TheReleaseDialogsMembersAreInTheCtorsOrder)
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgMonsterDrop, m_RolePnt), CPoint)
        MK_NEXT(offsetof(CDlgMonsterDrop, m_SimpleRole), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgMonsterDrop, m_nMonster), int)
        MK_NEXT(offsetof(CDlgMonsterDrop, m_nTurn), int)
        MK_NEXT(offsetof(CDlgMonsterDrop, m_nRotate), int)
        MK_NEXT(offsetof(CDlgMonsterDrop, m_ImgMood), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDrop, m_StaHead), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDrop, m_StaRace), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDrop, m_StaQuality), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDrop, m_StaName2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDrop, m_StaLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDrop, m_StaIdent), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDrop, m_BtnType), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDrop, m_BtnTurnR), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterDrop, m_BtnTurnL), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterDrop, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDrop, m_ImgBg), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDrop, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterDrop, m_BtnCancel), CMyButton)
        Assert::IsTrue(sizeof(CDlgMonsterDrop) == RoundUp(o, __alignof(CDlgMonsterDrop)));
        Assert::IsTrue(offsetof(CDlgMonsterDrop, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMonsterDrop, m_bShow) == offsetof(CMyDialog, m_bShow));
    }

    TEST_METHOD(TheStarDialogKeepsTheReleaseDialogsHead)
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgMonsterDropStar, m_RolePnt), CPoint)
        MK_NEXT(offsetof(CDlgMonsterDropStar, m_SimpleRole), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgMonsterDropStar, m_nMonster), int)
        MK_NEXT(offsetof(CDlgMonsterDropStar, m_nTurn), int)
        MK_NEXT(offsetof(CDlgMonsterDropStar, m_nRotate), int)
        MK_NEXT(offsetof(CDlgMonsterDropStar, m_nType), int)
        MK_NEXT(offsetof(CDlgMonsterDropStar, m_ImgMood), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDropStar, m_StaHead), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDropStar, m_StaRace), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDropStar, m_StaQuality), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDropStar, m_StaName2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDropStar, m_StaLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDropStar, m_StaIdent), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDropStar, m_BtnType), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDropStar, m_BtnTurnR), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterDropStar, m_BtnTurnL), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterDropStar, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDropStar, m_ImgBg), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterDropStar, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterDropStar, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterDropStar, m_StaText1), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterDropStar, m_StaText2), CMyStatic)
        Assert::IsTrue(sizeof(CDlgMonsterDropStar) == RoundUp(o, __alignof(CDlgMonsterDropStar)));
        Assert::IsTrue(offsetof(CDlgMonsterDropStar, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMonsterDropStar, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
