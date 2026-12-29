#include "stdafx.h"
#include "MyShell.h"
#include "DlgMonsterExpCrystal.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgMonsterExpCrystal>::value, "");
static_assert(std::is_same<decltype(&CDlgMonsterExpCrystal::Show), BOOL (CDlgMonsterExpCrystal::*)()>::value, "");
static_assert(CDlgMonsterExpCrystal::IDD == 432, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

TEST_CLASS(ClientDlgMonsterExpCrystalHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgMonsterExpCrystal, m_nCost), int)
        MK_NEXT(offsetof(CDlgMonsterExpCrystal, m_idItem), OBJID)
        MK_NEXT(offsetof(CDlgMonsterExpCrystal, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterExpCrystal, m_StaText3), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterExpCrystal, m_StaText2), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterExpCrystal, m_StaText1), CMyStatic)
        MK_NEXT(offsetof(CDlgMonsterExpCrystal, m_ImgItem), CMyImage)
        MK_NEXT(offsetof(CDlgMonsterExpCrystal, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterExpCrystal, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterExpCrystal, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgMonsterExpCrystal, m_BtnClose), CMyButton)
        Assert::IsTrue(sizeof(CDlgMonsterExpCrystal) == RoundUp(o, __alignof(CDlgMonsterExpCrystal)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgMonsterExpCrystal, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMonsterExpCrystal, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
