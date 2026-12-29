#include "stdafx.h"
#include "MyShell.h"
#include "DlgTeacherBoard.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgTeacherBoard>::value, "");
static_assert(std::is_polymorphic<CDlgTeacherBoard>::value, "");
static_assert(std::is_same<decltype(&CDlgTeacherBoard::Show), BOOL (CDlgTeacherBoard::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTeacherBoard::AfterCreate), void (CDlgTeacherBoard::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTeacherBoard::IsCaptureKey), BOOL (CDlgTeacherBoard::*)()>::value, "");
static_assert(IDC_STA_TITLE == 1457 && IDC_EDIT_TITLE == 1094 && IDC_EDIT_INFO == 1093 && IDC_BTN_UPBOARD == 1609 && IDC_BTN_CLOSE == 1180, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTeacherBoardProbe
{
    static_assert(CDlgTeacherBoard::IDD == 335, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTeacherBoard, m_BtnCloseB), CMyButton)
        MK_NEXT(offsetof(CDlgTeacherBoard, m_StaTitleLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgTeacherBoard, m_StaInfoLabel), CMyStatic)
        MK_NEXT(offsetof(CDlgTeacherBoard, m_StaCaption), CMyStatic)
        MK_NEXT(offsetof(CDlgTeacherBoard, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgTeacherBoard, m_EditTitle), CMyEdit)
        MK_NEXT(offsetof(CDlgTeacherBoard, m_EditInfo), CMyEdit)
        MK_NEXT(offsetof(CDlgTeacherBoard, m_BtnUpBoard), CMyButton)
        MK_NEXT(offsetof(CDlgTeacherBoard, m_BtnClose), CMyButton)
    }
};

TEST_CLASS(ClientDlgTeacherBoardHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgTeacherBoardProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgTeacherBoard) == RoundUp(o, __alignof(CDlgTeacherBoard)));
    }
    TEST_METHOD(TheBaseHoldsThePointAndTheShownFlag)
    {
        Assert::IsTrue(offsetof(CDlgTeacherBoard, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgTeacherBoard, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
