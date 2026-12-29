#include "stdafx.h"
#include "MyShell.h"
#include "DlgExeSkillBook.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgExeSkillBook>::value, "");
static_assert(std::is_polymorphic<CDlgExeSkillBook>::value, "");
static_assert(std::is_same<decltype(&CDlgExeSkillBook::Show), BOOL (CDlgExeSkillBook::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgExeSkillBook::Refresh), void (CDlgExeSkillBook::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgExeSkillBook::PlayExercise), void (CDlgExeSkillBook::*)(OBJID)>::value, "");
static_assert(EXESKILLBOOK_COLUMNS == 4, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgExeSkillBookProbe
{
    static_assert(CDlgExeSkillBook::IDD == 686, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgExeSkillBook, m_idMagicType), OBJID)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_idPet), OBJID)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_bConceal), BOOL)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_nBaseWidth), int)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_nColWidth), int)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_nColGap), int)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_nHeight), int)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_nColumns), int)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_nData100), int[4][2])
        MK_NEXT(offsetof(CDlgExeSkillBook, m_nData120), int[4])
        MK_NEXT(offsetof(CDlgExeSkillBook, m_nData130), int[4])
        MK_NEXT(offsetof(CDlgExeSkillBook, m_dwExeTime), DWORD[4])
        MK_NEXT(offsetof(CDlgExeSkillBook, m_BtnProgress4), CMyButton)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_BtnProgress3), CMyButton)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_BtnProgress2), CMyButton)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_BtnProgress1), CMyButton)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_StaHour4), CMyStatic)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_StaHour3), CMyStatic)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_StaHour2), CMyStatic)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_StaHour1), CMyStatic)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_StaRole), CMyStatic)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_StaEudemon), CMyStatic)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_StaLevel4), CMyStatic)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_StaLevel3), CMyStatic)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_StaLevel2), CMyStatic)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_StaLevel1), CMyStatic)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_BtnBook4), CMyButton)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_BtnBook3), CMyButton)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_BtnBook2), CMyButton)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_BtnBook1), CMyButton)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_ImgSkill), CMyImage)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_BtnConceal), CMyButton)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_BtnEnd), CMyButton)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_BtnChange), CMyButton)
        MK_NEXT(offsetof(CDlgExeSkillBook, m_pBtnProgress), CMyButton*[4])
        MK_NEXT(offsetof(CDlgExeSkillBook, m_pStaHour), CMyStatic*[4])
        MK_NEXT(offsetof(CDlgExeSkillBook, m_pStaLevel), CMyStatic*[4])
        MK_NEXT(offsetof(CDlgExeSkillBook, m_pBtnBook), CMyButton*[4])
    }
};

TEST_CLASS(ClientDlgExeSkillBookHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgExeSkillBookProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgExeSkillBook) == RoundUp(o, __alignof(CDlgExeSkillBook)));
    }
    TEST_METHOD(TheDrawnPointShownFlagCreatedFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgExeSkillBook, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgExeSkillBook, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgExeSkillBook, m_bCreated) == offsetof(CMyDialog, m_bCreated));
        Assert::IsTrue(offsetof(CDlgExeSkillBook, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
