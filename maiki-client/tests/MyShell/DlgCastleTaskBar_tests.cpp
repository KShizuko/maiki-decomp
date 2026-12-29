#include "stdafx.h"
#include "MyShell.h"
#include "DlgCastleTaskBar.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCastleTaskBar>::value, "");
static_assert(std::is_polymorphic<CDlgCastleTaskBar>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleTaskBar::Show), BOOL (CDlgCastleTaskBar::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCastleTaskBarProbe
{
    static_assert(CDlgCastleTaskBar::IDD == 607, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_BtnRemoveBg), CMyButton)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_BtnRemove10), CMyButton)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_BtnRemove9), CMyButton)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_BtnRemove8), CMyButton)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_BtnRemove7), CMyButton)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_BtnRemove6), CMyButton)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_BtnRemove5), CMyButton)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_BtnRemove4), CMyButton)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_BtnRemove3), CMyButton)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_BtnRemove2), CMyButton)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_BtnRemove1), CMyButton)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_ImgRemoveObj10), CMyImage)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_ImgRemoveObj9), CMyImage)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_ImgRemoveObj8), CMyImage)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_ImgRemoveObj7), CMyImage)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_ImgRemoveObj6), CMyImage)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_ImgRemoveObj5), CMyImage)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_ImgRemoveObj4), CMyImage)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_ImgRemoveObj3), CMyImage)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_ImgRemoveObj2), CMyImage)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_ImgRemoveObj1), CMyImage)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_BtnPlace10), CMyButton)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_BtnPlace9), CMyButton)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_BtnPlace8), CMyButton)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_BtnPlace7), CMyButton)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_BtnPlace6), CMyButton)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_BtnPlace5), CMyButton)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_BtnPlace4), CMyButton)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_BtnPlace3), CMyButton)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_BtnPlace2), CMyButton)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_BtnPlace1), CMyButton)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_ImgObj10), CMyImage)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_ImgObj9), CMyImage)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_ImgObj8), CMyImage)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_ImgObj7), CMyImage)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_ImgObj6), CMyImage)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_ImgObj5), CMyImage)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_ImgObj4), CMyImage)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_ImgObj3), CMyImage)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_ImgObj2), CMyImage)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_ImgObj1), CMyImage)
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_pImgObj), CMyImage*[10])
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_pBtnPlace), CMyButton*[10])
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_pImgRemoveObj), CMyImage*[10])
        MK_NEXT(offsetof(CDlgCastleTaskBar, m_pBtnRemove), CMyButton*[10])
    }
};

TEST_CLASS(ClientDlgCastleTaskBarHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCastleTaskBarProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCastleTaskBar) == RoundUp(o, __alignof(CDlgCastleTaskBar)));
    }
    TEST_METHOD(TheDrawnPointShownFlagSlideAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCastleTaskBar, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCastleTaskBar, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCastleTaskBar, m_strBg) == offsetof(CMyDialog, m_strBg));
        Assert::IsTrue(offsetof(CDlgCastleTaskBar, m_nSlideFrom) == offsetof(CMyDialog, m_nSlideFrom));
    }
};
