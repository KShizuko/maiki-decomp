#include "stdafx.h"
#include "MyShell.h"
#include "DlgNpcHair.h"
#include "Role.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgNpcHair>::value, "");
static_assert(std::is_polymorphic<CDlgNpcHair>::value, "");
static_assert(std::is_same<decltype(&CDlgNpcHair::Show), BOOL (CDlgNpcHair::*)()>::value, "");
static_assert(CDlgNpcHair::IDD == 389, "");
static_assert(IDC_BTN_CLOSE == 1180 && IDC_BTN_UP == 1477 && IDC_BTN_DOWN == 1478 && IDC_BTN_LEFT == 1463 && IDC_BTN_RIGHT == 1115
	&& IDC_STA_TITLE == 1457, "");
static_assert(SEX_NONE == 0 && SEX_MALE == 1 && SEX_FEMALE == 2, "");
static_assert(SHOPITEM_IMAGE == 11, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgNpcHairProbe
{
    static void Order()
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgNpcHair, m_nRotate), int)
        MK_NEXT(offsetof(CDlgNpcHair, m_nTurn), int)
        MK_NEXT(offsetof(CDlgNpcHair, m_idShopNpc), OBJID)
        MK_NEXT(offsetof(CDlgNpcHair, m_nMaleHairAmount), int)
        MK_NEXT(offsetof(CDlgNpcHair, m_nFemaleHairAmount), int)
        MK_NEXT(offsetof(CDlgNpcHair, m_nCurrentAmount), int)
        MK_NEXT(offsetof(CDlgNpcHair, m_nColor), int)
        MK_NEXT(offsetof(CDlgNpcHair, m_usFocusHair), WORD)
        MK_NEXT(offsetof(CDlgNpcHair, m_ChkColor8), CMyCheck)
        MK_NEXT(offsetof(CDlgNpcHair, m_ChkColor7), CMyCheck)
        MK_NEXT(offsetof(CDlgNpcHair, m_ChkColor6), CMyCheck)
        MK_NEXT(offsetof(CDlgNpcHair, m_ChkColor5), CMyCheck)
        MK_NEXT(offsetof(CDlgNpcHair, m_ChkColor4), CMyCheck)
        MK_NEXT(offsetof(CDlgNpcHair, m_ChkColor3), CMyCheck)
        MK_NEXT(offsetof(CDlgNpcHair, m_ChkColor2), CMyCheck)
        MK_NEXT(offsetof(CDlgNpcHair, m_ChkColor1), CMyCheck)
        MK_NEXT(offsetof(CDlgNpcHair, m_BtnRight), CMyButton)
        MK_NEXT(offsetof(CDlgNpcHair, m_BtnLeft), CMyButton)
        MK_NEXT(offsetof(CDlgNpcHair, m_ImgHair8), CMyImage)
        MK_NEXT(offsetof(CDlgNpcHair, m_ImgHair7), CMyImage)
        MK_NEXT(offsetof(CDlgNpcHair, m_ImgHair6), CMyImage)
        MK_NEXT(offsetof(CDlgNpcHair, m_ImgHair5), CMyImage)
        MK_NEXT(offsetof(CDlgNpcHair, m_ImgHair4), CMyImage)
        MK_NEXT(offsetof(CDlgNpcHair, m_ImgHair3), CMyImage)
        MK_NEXT(offsetof(CDlgNpcHair, m_ImgHair2), CMyImage)
        MK_NEXT(offsetof(CDlgNpcHair, m_ImgHair1), CMyImage)
        MK_NEXT(offsetof(CDlgNpcHair, m_Sta1933), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcHair, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcHair, m_StaPrice), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcHair, m_ImgBg), CMyImage)
        MK_NEXT(offsetof(CDlgNpcHair, m_BtnUp), CMyButton)
        MK_NEXT(offsetof(CDlgNpcHair, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgNpcHair, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgNpcHair, m_BtnDown), CMyButton)
        MK_NEXT(offsetof(CDlgNpcHair, m_BtnClose), CMyButton)
        Assert::IsTrue(sizeof(CDlgNpcHair) == RoundUp(o, __alignof(CDlgNpcHair)));
    }
};

TEST_CLASS(ClientDlgNpcHairHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        DlgNpcHairProbe::Order();
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgNpcHair, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgNpcHair, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
