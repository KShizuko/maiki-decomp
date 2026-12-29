#include "stdafx.h"
#include "MyShell.h"
#include "DlgMonsterSkill.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgMonsterSkill>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterSkill::Show), void (CDlgMonsterSkill::*)(int, int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgMonsterSkillProbe
{
    static_assert(CDlgMonsterSkill::IDD == 362, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgMonsterSkill, m_IdMonster), OBJID)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_nData64), int)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_idForgetMagic), OBJID)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_nMonsterIndex), int)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_nListType), int)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_nCurSkillIndex), int)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_ImgBigBack), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_Sta084), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_Sta1BC), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_Sta2F4), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_BtnForget8), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_BtnForget7), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_BtnForget6), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_BtnForget5), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_BtnForget4), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_BtnForget3), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_BtnForget2), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_BtnForget1), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_StaBack8), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_StaBack7), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_StaBack6), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_StaBack5), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_StaBack4), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_StaBack3), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_StaBack2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_StaBack1), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_StaName8), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_StaName7), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_StaName6), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_StaName5), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_StaName4), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_StaName3), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_StaName2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_StaName1), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_StaDescM8), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_StaDescM7), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_StaDescM6), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_StaDescM5), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_StaDescM4), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_StaDescM3), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_StaDescM2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_StaDescM1), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_ImgSkill8), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_ImgSkill7), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_ImgSkill6), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_ImgSkill5), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_ImgSkill4), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_ImgSkill3), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_ImgSkill2), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterSkill, m_ImgSkill1), CMyImage)
    }
};

TEST_CLASS(ClientDlgMonsterSkillHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgMonsterSkillProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgMonsterSkill) == RoundUp(o, __alignof(CDlgMonsterSkill)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgMonsterSkill, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMonsterSkill, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};