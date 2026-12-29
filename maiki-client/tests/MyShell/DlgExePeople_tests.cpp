#include "stdafx.h"
#include "MyShell.h"
#include "DlgExePeople.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgExePeople>::value, "");
static_assert(std::is_polymorphic<CDlgExePeople>::value, "");
static_assert(std::is_same<decltype(&CDlgExePeople::Show), BOOL (CDlgExePeople::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgExePeople::FillRows), void (CDlgExePeople::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgExePeople::ArrangeRows), void (CDlgExePeople::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgExePeople::GetSelName), void (CDlgExePeople::*)(char*)>::value, "");
static_assert(EXEPEOPLE_ROWS == 10, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

typedef CMyButton* ExePeopleButtons[10];
typedef CMyImage* ExePeopleImages[10];
typedef CMyStatic* ExePeopleStatics[10];
typedef char ExePeopleName[256];

struct DlgExePeopleProbe
{
    static_assert(CDlgExePeople::IDD == 685, "");

    static void CheckData(size_t& o)
    {
        MK_NEXT(offsetof(CDlgExePeople, m_pBtnSee), ExePeopleButtons)
        MK_NEXT(offsetof(CDlgExePeople, m_pBtnCarry), ExePeopleButtons)
        MK_NEXT(offsetof(CDlgExePeople, m_pImgFace), ExePeopleImages)
        MK_NEXT(offsetof(CDlgExePeople, m_pStaName), ExePeopleStatics)
        MK_NEXT(offsetof(CDlgExePeople, m_pStaPotency), ExePeopleStatics)
        MK_NEXT(offsetof(CDlgExePeople, m_pImgBg), ExePeopleImages)
        MK_NEXT(offsetof(CDlgExePeople, m_rcBg), CRect)
        MK_NEXT(offsetof(CDlgExePeople, m_rcSee), CRect)
        MK_NEXT(offsetof(CDlgExePeople, m_rcCarry), CRect)
        MK_NEXT(offsetof(CDlgExePeople, m_rcFace), CRect)
        MK_NEXT(offsetof(CDlgExePeople, m_rcName), CRect)
        MK_NEXT(offsetof(CDlgExePeople, m_rcPotency), CRect)
        MK_NEXT(offsetof(CDlgExePeople, m_nSel), int)
        MK_NEXT(offsetof(CDlgExePeople, m_nPage), int)
        MK_NEXT(offsetof(CDlgExePeople, m_szName), ExePeopleName)
    }

    static void CheckControls(size_t& o)
    {
        MK_NEXT(offsetof(CDlgExePeople, m_ImgBg1), CMyImage)
        MK_NEXT(offsetof(CDlgExePeople, m_ImgBg2), CMyImage)
        MK_NEXT(offsetof(CDlgExePeople, m_ImgBg3), CMyImage)
        MK_NEXT(offsetof(CDlgExePeople, m_ImgBg4), CMyImage)
        MK_NEXT(offsetof(CDlgExePeople, m_ImgBg5), CMyImage)
        MK_NEXT(offsetof(CDlgExePeople, m_ImgBg6), CMyImage)
        MK_NEXT(offsetof(CDlgExePeople, m_ImgBg7), CMyImage)
        MK_NEXT(offsetof(CDlgExePeople, m_ImgBg8), CMyImage)
        MK_NEXT(offsetof(CDlgExePeople, m_ImgBg9), CMyImage)
        MK_NEXT(offsetof(CDlgExePeople, m_ImgBg10), CMyImage)
        MK_NEXT(offsetof(CDlgExePeople, m_BtnSee1), CMyButton)
        MK_NEXT(offsetof(CDlgExePeople, m_BtnSee2), CMyButton)
        MK_NEXT(offsetof(CDlgExePeople, m_BtnSee3), CMyButton)
        MK_NEXT(offsetof(CDlgExePeople, m_BtnSee4), CMyButton)
        MK_NEXT(offsetof(CDlgExePeople, m_BtnSee5), CMyButton)
        MK_NEXT(offsetof(CDlgExePeople, m_BtnSee6), CMyButton)
        MK_NEXT(offsetof(CDlgExePeople, m_BtnSee7), CMyButton)
        MK_NEXT(offsetof(CDlgExePeople, m_BtnSee8), CMyButton)
        MK_NEXT(offsetof(CDlgExePeople, m_BtnSee9), CMyButton)
        MK_NEXT(offsetof(CDlgExePeople, m_BtnSee10), CMyButton)
        MK_NEXT(offsetof(CDlgExePeople, m_BtnCarry1), CMyButton)
        MK_NEXT(offsetof(CDlgExePeople, m_BtnCarry2), CMyButton)
        MK_NEXT(offsetof(CDlgExePeople, m_BtnCarry3), CMyButton)
        MK_NEXT(offsetof(CDlgExePeople, m_BtnCarry4), CMyButton)
        MK_NEXT(offsetof(CDlgExePeople, m_BtnCarry5), CMyButton)
        MK_NEXT(offsetof(CDlgExePeople, m_BtnCarry6), CMyButton)
        MK_NEXT(offsetof(CDlgExePeople, m_BtnCarry7), CMyButton)
        MK_NEXT(offsetof(CDlgExePeople, m_BtnCarry8), CMyButton)
        MK_NEXT(offsetof(CDlgExePeople, m_BtnCarry9), CMyButton)
        MK_NEXT(offsetof(CDlgExePeople, m_BtnCarry10), CMyButton)
        MK_NEXT(offsetof(CDlgExePeople, m_ImgFace1), CMyImage)
        MK_NEXT(offsetof(CDlgExePeople, m_ImgFace2), CMyImage)
        MK_NEXT(offsetof(CDlgExePeople, m_ImgFace3), CMyImage)
        MK_NEXT(offsetof(CDlgExePeople, m_ImgFace4), CMyImage)
        MK_NEXT(offsetof(CDlgExePeople, m_ImgFace5), CMyImage)
        MK_NEXT(offsetof(CDlgExePeople, m_ImgFace6), CMyImage)
        MK_NEXT(offsetof(CDlgExePeople, m_ImgFace7), CMyImage)
        MK_NEXT(offsetof(CDlgExePeople, m_ImgFace8), CMyImage)
        MK_NEXT(offsetof(CDlgExePeople, m_ImgFace9), CMyImage)
        MK_NEXT(offsetof(CDlgExePeople, m_ImgFace10), CMyImage)
        MK_NEXT(offsetof(CDlgExePeople, m_StaName1), CMyStatic)
        MK_NEXT(offsetof(CDlgExePeople, m_StaName2), CMyStatic)
        MK_NEXT(offsetof(CDlgExePeople, m_StaName3), CMyStatic)
        MK_NEXT(offsetof(CDlgExePeople, m_StaName4), CMyStatic)
        MK_NEXT(offsetof(CDlgExePeople, m_StaName5), CMyStatic)
        MK_NEXT(offsetof(CDlgExePeople, m_StaName6), CMyStatic)
        MK_NEXT(offsetof(CDlgExePeople, m_StaName7), CMyStatic)
        MK_NEXT(offsetof(CDlgExePeople, m_StaName8), CMyStatic)
        MK_NEXT(offsetof(CDlgExePeople, m_StaName9), CMyStatic)
        MK_NEXT(offsetof(CDlgExePeople, m_StaName10), CMyStatic)
        MK_NEXT(offsetof(CDlgExePeople, m_StaPotency1), CMyStatic)
        MK_NEXT(offsetof(CDlgExePeople, m_StaPotency2), CMyStatic)
        MK_NEXT(offsetof(CDlgExePeople, m_StaPotency3), CMyStatic)
        MK_NEXT(offsetof(CDlgExePeople, m_StaPotency4), CMyStatic)
        MK_NEXT(offsetof(CDlgExePeople, m_StaPotency5), CMyStatic)
        MK_NEXT(offsetof(CDlgExePeople, m_StaPotency6), CMyStatic)
        MK_NEXT(offsetof(CDlgExePeople, m_StaPotency7), CMyStatic)
        MK_NEXT(offsetof(CDlgExePeople, m_StaPotency8), CMyStatic)
        MK_NEXT(offsetof(CDlgExePeople, m_StaPotency9), CMyStatic)
        MK_NEXT(offsetof(CDlgExePeople, m_StaPotency10), CMyStatic)
        MK_NEXT(offsetof(CDlgExePeople, m_StaPage), CMyStatic)
        MK_NEXT(offsetof(CDlgExePeople, m_StaTotal), CMyStatic)
        MK_NEXT(offsetof(CDlgExePeople, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgExePeople, m_BtnPageL), CMyButton)
        MK_NEXT(offsetof(CDlgExePeople, m_BtnPageR), CMyButton)
        MK_NEXT(offsetof(CDlgExePeople, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgExePeople, m_BtnClose), CMyButton)
    }
};

TEST_CLASS(ClientDlgExePeopleHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgExePeopleProbe::CheckData(o);
        DlgExePeopleProbe::CheckControls(o);
        Assert::IsTrue(sizeof(CDlgExePeople) == RoundUp(o, __alignof(CDlgExePeople)));
    }
    TEST_METHOD(TheDataBeforeTheControlsHasItsOffsetsFromTheBase)
    {
        Assert::IsTrue(offsetof(CDlgExePeople, m_pBtnCarry) - offsetof(CDlgExePeople, m_pBtnSee) == 0x28);
        Assert::IsTrue(offsetof(CDlgExePeople, m_rcBg) - offsetof(CDlgExePeople, m_pBtnSee) == 0xF0);
        Assert::IsTrue(offsetof(CDlgExePeople, m_nSel) - offsetof(CDlgExePeople, m_pBtnSee) == 0x150);
        Assert::IsTrue(offsetof(CDlgExePeople, m_ImgBg1) - offsetof(CDlgExePeople, m_pBtnSee) == 0x258);
    }
    TEST_METHOD(TheDrawnPointShownFlagCreatedFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgExePeople, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgExePeople, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgExePeople, m_bCreated) == offsetof(CMyDialog, m_bCreated));
        Assert::IsTrue(offsetof(CDlgExePeople, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
