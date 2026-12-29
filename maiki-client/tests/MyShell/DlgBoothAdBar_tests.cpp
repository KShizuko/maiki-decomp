#include "stdafx.h"
#include "MyShell.h"
#include "DlgBoothAdBar.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgBoothAdBar>::value, "");
static_assert(std::is_polymorphic<CDlgBoothAdBar>::value, "");
static_assert(std::is_same<decltype(&CDlgBoothAdBar::Show), BOOL (CDlgBoothAdBar::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgBoothAdBar::AfterCreate), void (CDlgBoothAdBar::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgBoothAdBar::IsCaptureKey), BOOL (CDlgBoothAdBar::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgBoothAdBar::OpenBar), void (CDlgBoothAdBar::*)(BYTE)>::value, "");
static_assert(std::is_same<decltype(&CDlgBoothAdBar::SetMyBoothEnable), void (CDlgBoothAdBar::*)(bool)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgBoothAdBarProbe
{
    static_assert(CDlgBoothAdBar::IDD == 603, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgBoothAdBar, m_dwQueryTime), DWORD)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_bMyBoothEnable), bool)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_nHeight), int)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_nHeightMax), int)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_nSlide), int)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_dwData0F4), DWORD)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_nFirst), int)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_nPage), int)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_bEmoney), bool[6])
        MK_NEXT(offsetof(CDlgBoothAdBar, m_dwEmoney), DWORD[6])
        MK_NEXT(offsetof(CDlgBoothAdBar, m_nSelIndex), int)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_dwSelEmoney), DWORD)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_idSelItem), OBJID)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_bSelListed), bool)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_bWarned), BOOL)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_pImgItem), CMyImage*[6])
        MK_NEXT(offsetof(CDlgBoothAdBar, m_pImgSign), CMyImage*[6])
        MK_NEXT(offsetof(CDlgBoothAdBar, m_pStaPrice), CMyStatic*[6])
        MK_NEXT(offsetof(CDlgBoothAdBar, m_pBtnBuy), CMyButton*[6])
        MK_NEXT(offsetof(CDlgBoothAdBar, m_StaGoto), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_BtnMyBooth), CMyButton)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_BtnView), CMyButton)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_EdtNum), CMyEdit)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_StaPrice6), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_StaPrice5), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_StaPrice4), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_StaPrice3), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_StaPrice2), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_StaPrice1), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_StaPage), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_ImgSign6), CMyImage)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_ImgSign5), CMyImage)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_ImgSign4), CMyImage)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_ImgSign3), CMyImage)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_ImgSign2), CMyImage)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_ImgSign1), CMyImage)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_ImgNum), CMyImage)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_ImgItem6), CMyImage)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_ImgItem5), CMyImage)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_ImgItem4), CMyImage)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_ImgItem3), CMyImage)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_ImgItem2), CMyImage)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_ImgItem1), CMyImage)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_BtnPrev), CMyButton)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_BtnNext), CMyButton)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_BtnNextBooth), CMyButton)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_BtnBuy6), CMyButton)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_BtnBuy5), CMyButton)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_BtnBuy4), CMyButton)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_BtnBuy3), CMyButton)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_BtnBuy2), CMyButton)
        MK_NEXT(offsetof(CDlgBoothAdBar, m_BtnBuy1), CMyButton)
    }
};

TEST_CLASS(ClientDlgBoothAdBarHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgBoothAdBarProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgBoothAdBar) == RoundUp(o, __alignof(CDlgBoothAdBar)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgBoothAdBar, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgBoothAdBar, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgBoothAdBar, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
