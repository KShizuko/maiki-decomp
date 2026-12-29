#include "stdafx.h"
#include "MyShell.h"
#include "DlgXp.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgXp>::value, "");
static_assert(std::is_polymorphic<CDlgXp>::value, "");
static_assert(std::is_same<decltype(&CDlgXp::Show), BOOL (CDlgXp::*)()>::value, "");
static_assert(XPDLG_IMAGE_AMOUNT == 14, "");
static_assert(EFFECT_IMAGE == 13 && NORMAL_IMAGE == 0 && BG_IMAGE == 2, "");
static_assert(IDC_XP_IMG1 == 1186 && IDC_XP_IMG2 == 1187 && IDC_XP_IMG3 == 1188 && IDC_XP_IMG8 == 1193 && IDC_XP_IMG10 == 1195, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgXpProbe
{
    static_assert(CDlgXp::IDD == 189, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgXp, m_btBoothType), BYTE)
        MK_NEXT(offsetof(CDlgXp, m_bDie), BOOL)
        MK_NEXT(offsetof(CDlgXp, m_bTransform), BOOL)
        MK_NEXT(offsetof(CDlgXp, m_bFly), BOOL)
        MK_NEXT(offsetof(CDlgXp, m_bSkillEnable), BOOL[14])
        MK_NEXT(offsetof(CDlgXp, m_btXpType), BYTE)
        MK_NEXT(offsetof(CDlgXp, m_pXpImg), CMyImage*[14])
        MK_NEXT(offsetof(CDlgXp, m_objEffect), CRoleEffect)
        MK_NEXT(offsetof(CDlgXp, m_btScaleTimes), BYTE)
        MK_NEXT(offsetof(CDlgXp, m_bLeaderFar), bool)
        MK_NEXT(offsetof(CDlgXp, m_bTeamEffect), bool)
        MK_NEXT(offsetof(CDlgXp, m_bXpSkill), bool)
        MK_NEXT(offsetof(CDlgXp, m_bTeamSkill), bool)
        MK_NEXT(offsetof(CDlgXp, m_bInJustNow), bool)
        MK_NEXT(offsetof(CDlgXp, m_dwInTime), DWORD)
        MK_NEXT(offsetof(CDlgXp, m_dwXpTime), DWORD)
        MK_NEXT(offsetof(CDlgXp, m_btChoose), BYTE)
        MK_NEXT(offsetof(CDlgXp, m_XpIdType), DWORD[14])
        MK_NEXT(offsetof(CDlgXp, m_nCurBase), int)
        MK_NEXT(offsetof(CDlgXp, m_btMode), BYTE)
        MK_NEXT(offsetof(CDlgXp, m_nReviveMode), int)
        MK_NEXT(offsetof(CDlgXp, m_XpImg14), CMyImage)
        MK_NEXT(offsetof(CDlgXp, m_XpImg13), CMyImage)
        MK_NEXT(offsetof(CDlgXp, m_XpImg12), CMyImage)
        MK_NEXT(offsetof(CDlgXp, m_XpImg11), CMyImage)
        MK_NEXT(offsetof(CDlgXp, m_XpImg10), CMyImage)
        MK_NEXT(offsetof(CDlgXp, m_XpImg9), CMyImage)
        MK_NEXT(offsetof(CDlgXp, m_XpImg8), CMyImage)
        MK_NEXT(offsetof(CDlgXp, m_XpImg7), CMyImage)
        MK_NEXT(offsetof(CDlgXp, m_XpImg6), CMyImage)
        MK_NEXT(offsetof(CDlgXp, m_XpImg5), CMyImage)
        MK_NEXT(offsetof(CDlgXp, m_XpImg4), CMyImage)
        MK_NEXT(offsetof(CDlgXp, m_XpImg3), CMyImage)
        MK_NEXT(offsetof(CDlgXp, m_XpImg2), CMyImage)
        MK_NEXT(offsetof(CDlgXp, m_XpImg1), CMyImage)
        MK_NEXT(offsetof(CDlgXp, m_bMouseMove), BOOL)
    }
};

TEST_CLASS(ClientDlgXpHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgXpProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgXp) == RoundUp(o, __alignof(CDlgXp)));
    }
    TEST_METHOD(TheDrawnPointAndShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgXp, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgXp, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
