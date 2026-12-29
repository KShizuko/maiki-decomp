#include "stdafx.h"
#include "MyShell.h"
#include "DlgSkill_SkillCombie.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgSkill_SkillCombie>::value, "");
static_assert(std::is_polymorphic<CDlgSkill_SkillCombie>::value, "");
static_assert(std::is_same<decltype(&CDlgSkill_SkillCombie::Show), BOOL (CDlgSkill_SkillCombie::*)()>::value, "");
static_assert(CDlgSkill_SkillCombie::IDD == 376, "");
static_assert(sizeof(CombieSkillInfo) == 0x24, "");
static_assert(offsetof(CombieSkillInfo, idSkill) == 4 && offsetof(CombieSkillInfo, idMagic) == 8, "");
static_assert(ICON_TYPE_SKILL == 2, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

typedef BYTE	SkcFlags[10];

TEST_CLASS(ClientDlgSkillSkillCombieHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgSkill_SkillCombie, m_nPage), int)
        MK_NEXT(offsetof(CDlgSkill_SkillCombie, m_btCombieFlag), SkcFlags)
        MK_NEXT(offsetof(CDlgSkill_SkillCombie, m_pCombieSkill), CombieSkillInfo*)
        Assert::IsTrue(offsetof(CDlgSkill_SkillCombie, m_pCombieSkill) - offsetof(CDlgSkill_SkillCombie, m_nPage) == 0x10);
        MK_NEXT(offsetof(CDlgSkill_SkillCombie, m_GridCombie), CMyGrid)
        MK_NEXT(offsetof(CDlgSkill_SkillCombie, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgSkill_SkillCombie, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgSkill_SkillCombie, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgSkill_SkillCombie, m_BtnNext), CMyButton)
        MK_NEXT(offsetof(CDlgSkill_SkillCombie, m_BtnPrev), CMyButton)
        MK_NEXT(offsetof(CDlgSkill_SkillCombie, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgSkill_SkillCombie, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgSkill_SkillCombie, m_ImgSash1), CMyImage)
        MK_NEXT(offsetof(CDlgSkill_SkillCombie, m_ImgSash2), CMyImage)
        MK_NEXT(offsetof(CDlgSkill_SkillCombie, m_ImgSash3), CMyImage)
        MK_NEXT(offsetof(CDlgSkill_SkillCombie, m_ImgSash4), CMyImage)
        MK_NEXT(offsetof(CDlgSkill_SkillCombie, m_ImgSash5), CMyImage)
        Assert::IsTrue(sizeof(CDlgSkill_SkillCombie) == RoundUp(o, __alignof(CDlgSkill_SkillCombie)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgSkill_SkillCombie, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgSkill_SkillCombie, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
