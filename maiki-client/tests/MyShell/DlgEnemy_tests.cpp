#include "stdafx.h"
#include "MyShell.h"
#include "DlgEnemy.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgEnemy>::value, "");
static_assert(std::is_polymorphic<CDlgEnemy>::value, "");
static_assert(CDlgEnemy::IDD == 269, "");
static_assert(ENEMY_LIST_AMOUNT == 7, "");
static_assert(IDC_ENEMY_BTN_CLOSE == 0x590 && IDC_ENEMY_BTN_ADD == 0x598 && IDC_ENEMY_BTN_FRIEND == 0x599 && IDC_ENEMY_BTN_ENEMY == 0x59A
    && IDC_ENEMY_BTN_TEACHER == 0x59B && IDC_BTN_TEACHER == 0x5E0 && IDC_BTN_DELSTUDENT == 0x649, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEnemyProbe
{
    static size_t List() { return offsetof(CDlgEnemy, m_lstInfo); }
    static size_t FirstIndex() { return offsetof(CDlgEnemy, m_nFirstIndex); }
    static size_t FlashTime() { return offsetof(CDlgEnemy, m_dwFlashTime); }
    static size_t Flash() { return offsetof(CDlgEnemy, m_bFlash); }
    static size_t Info() { return offsetof(CDlgEnemy, m_EnemyInfo); }
    static size_t ListTip() { return offsetof(CDlgEnemy, m_bListTip); }
    static size_t TsStatus() { return offsetof(CDlgEnemy, m_nTsStatus); }
    static size_t CurPage() { return offsetof(CDlgEnemy, m_nCurPage); }
    static size_t LastPage() { return offsetof(CDlgEnemy, m_nLastPage); }
    static size_t Query() { return offsetof(CDlgEnemy, m_nCurrentQueryIndex); }
};

TEST_CLASS(ClientDlgEnemyHeader)
{
public:
    TEST_METHOD(TheMembersSitInTheCtorsOrder)
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(DlgEnemyProbe::List(), std::list<ENEMY_LIST_INFO>)
        MK_NEXT(DlgEnemyProbe::FirstIndex(), int)
        o = RoundUp(o, __alignof(DWORD)); Assert::IsTrue(DlgEnemyProbe::FlashTime() == o); o += 7 * sizeof(DWORD);
        o = RoundUp(o, __alignof(BOOL)); Assert::IsTrue(DlgEnemyProbe::Flash() == o); o += 7 * sizeof(BOOL);
        o = RoundUp(o, __alignof(ENEMY_LIST_INFO)); Assert::IsTrue(DlgEnemyProbe::Info() == o); o += 7 * sizeof(ENEMY_LIST_INFO);
        MK_NEXT(DlgEnemyProbe::ListTip(), BYTE)
        MK_NEXT(DlgEnemyProbe::TsStatus(), int)
        MK_NEXT(DlgEnemyProbe::CurPage(), int)
        MK_NEXT(DlgEnemyProbe::LastPage(), int)
        MK_NEXT(DlgEnemyProbe::Query(), int)
        MK_NEXT(offsetof(CDlgEnemy, m_strTalkName), std::string)
        MK_NEXT(offsetof(CDlgEnemy, m_iShowMode), int)
        MK_NEXT(offsetof(CDlgEnemy, m_nSchoolOffset), int)
        MK_NEXT(offsetof(CDlgEnemy, m_bTrackMode), BYTE)
        MK_NEXT(offsetof(CDlgEnemy, m_DlgEnmState), CDlgEnmState)
        MK_NEXT(offsetof(CDlgEnemy, m_DlgSchoolList), CDlgSchoolList)
        MK_NEXT(offsetof(CDlgEnemy, m_BtnPageUp2), CMyButton)
        MK_NEXT(offsetof(CDlgEnemy, m_BtnPageDown2), CMyButton)
        MK_NEXT(offsetof(CDlgEnemy, m_BtnContactFriend), CMyButton)
        MK_NEXT(offsetof(CDlgEnemy, m_ContactListChk), CMyCheck)
        MK_NEXT(offsetof(CDlgEnemy, m_EnemyBtnClose2), CMyButton)
        MK_NEXT(offsetof(CDlgEnemy, m_BtnHelp2), CMyButton)
        MK_NEXT(offsetof(CDlgEnemy, m_SchoolmateListChk), CMyCheck)
        MK_NEXT(offsetof(CDlgEnemy, m_Sta7AB), CMyStatic)
        MK_NEXT(offsetof(CDlgEnemy, m_Sta7AA), CMyStatic)
        MK_NEXT(offsetof(CDlgEnemy, m_BtnRelation), CMyButton)
        MK_NEXT(offsetof(CDlgEnemy, m_ImgTeacherFace), CMyImage)
        MK_NEXT(offsetof(CDlgEnemy, m_Img5F5), CMyImage)
        MK_NEXT(offsetof(CDlgEnemy, m_StaTeacherName), CMyStatic)
        MK_NEXT(offsetof(CDlgEnemy, m_StaTeacherInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgEnemy, m_StaTeacherLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgEnemy, m_Sta7A5), CMyStatic)
        MK_NEXT(offsetof(CDlgEnemy, m_StaTeacherData58), CMyStatic)
        MK_NEXT(offsetof(CDlgEnemy, m_Sta7A7), CMyStatic)
        MK_NEXT(offsetof(CDlgEnemy, m_BtnFellow), CMyButton)
        MK_NEXT(offsetof(CDlgEnemy, m_StaListInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgEnemy, m_BusinessListChk), CMyCheck)
        MK_NEXT(offsetof(CDlgEnemy, m_StaMessage), CMyStatic)
        MK_NEXT(offsetof(CDlgEnemy, m_BtnDetail), CMyButton)
        MK_NEXT(offsetof(CDlgEnemy, m_StaPage), CMyStatic)
        MK_NEXT(offsetof(CDlgEnemy, m_BtnPageDown), CMyButton)
        MK_NEXT(offsetof(CDlgEnemy, m_BtnPageUp), CMyButton)
        MK_NEXT(offsetof(CDlgEnemy, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgEnemy, m_TeacherBtn), CMyButton)
        MK_NEXT(offsetof(CDlgEnemy, m_DelStuBtn), CMyButton)
        MK_NEXT(offsetof(CDlgEnemy, m_TeacherListChk), CMyCheck)
        MK_NEXT(offsetof(CDlgEnemy, m_EnemyListChk), CMyCheck)
        MK_NEXT(offsetof(CDlgEnemy, m_FriendListChk), CMyCheck)
        MK_NEXT(offsetof(CDlgEnemy, m_AddBtn), CMyButton)
        MK_NEXT(offsetof(CDlgEnemy, m_EnemyBtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgEnemy, m_BtnHelp), CMyButton)
        o = RoundUp(o, __alignof(CMyStatic)); Assert::IsTrue(offsetof(CDlgEnemy, m_StaName) == o); o += 7 * sizeof(CMyStatic);
        o = RoundUp(o, __alignof(CMyButton)); Assert::IsTrue(offsetof(CDlgEnemy, m_BtnMessage) == o); o += 7 * sizeof(CMyButton);
        o = RoundUp(o, __alignof(CMyImage)); Assert::IsTrue(offsetof(CDlgEnemy, m_ImgBusiness) == o); o += 7 * sizeof(CMyImage);
        Assert::IsTrue(sizeof(CDlgEnemy) == RoundUp(o, __alignof(CDlgEnemy)));
    }
};
