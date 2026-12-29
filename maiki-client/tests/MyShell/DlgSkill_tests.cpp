#include "stdafx.h"
#include "MyShell.h"
#include "DlgSkill.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <string>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgSkill>::value, "");
static_assert(std::is_polymorphic<CDlgSkill>::value, "");
static_assert(std::is_same<decltype(&CDlgSkill::Show), void (CDlgSkill::*)(int, int)>::value, "");

static_assert(IDC_SKILL_IMG_1 == 1049 && IDC_SKILL_IMG_6 == 1065 && IDC_SKILL_BTN_UP == 1058 && IDC_SKILL_BTN_DOWN == 1059
	&& IDC_BUTTON1 == 1609 && IDC_BUTTON6 == 1614, "");
static_assert(IDC_STA_NAME1 == 1476 && IDC_STA_NAME6 == 1394 && IDC_STA_EXP1 == 1483 && IDC_STA_DESC1 == 1479 && IDC_STA_DESC6 == 1492, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

typedef CRect		SklRects[6];
typedef CMyImage*	SklImages[6];
typedef CMyStatic*	SklStatics[6];
typedef CMyButton*	SklButtons[6];
typedef int			SklStates[6];

struct DlgSkillProbe
{
    static_assert(CDlgSkill::IDD == 136, "");

    static void Order()
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgSkill, m_DlgSkillCombie), CDlgSkill_SkillCombie)
        MK_NEXT(offsetof(CDlgSkill, m_nSkillListMode), int)
        MK_NEXT(offsetof(CDlgSkill, m_nAppTime), int)
        MK_NEXT(offsetof(CDlgSkill, m_bQueryCombie), BYTE)
        MK_NEXT(offsetof(CDlgSkill, m_nData54AC), int)
        MK_NEXT(offsetof(CDlgSkill, m_PrgRect), SklRects)
        MK_NEXT(offsetof(CDlgSkill, m_nSelIndex), int)
        MK_NEXT(offsetof(CDlgSkill, m_nCurIndex), int)
        MK_NEXT(offsetof(CDlgSkill, m_idPickSkill), int)
        MK_NEXT(offsetof(CDlgSkill, m_nTMagicIndex), int)
        MK_NEXT(offsetof(CDlgSkill, m_nCurTab), int)
        Assert::IsTrue(offsetof(CDlgSkill, m_nCurTab) - offsetof(CDlgSkill, m_nSkillListMode) == 0x80);
        MK_NEXT(offsetof(CDlgSkill, m_pImgKey), SklImages)
        MK_NEXT(offsetof(CDlgSkill, m_pStaName), SklStatics)
        MK_NEXT(offsetof(CDlgSkill, m_pStaExp), SklStatics)
        MK_NEXT(offsetof(CDlgSkill, m_pStaDesc), SklStatics)
        MK_NEXT(offsetof(CDlgSkill, m_pImg), SklImages)
        MK_NEXT(offsetof(CDlgSkill, m_pBtnAddExp), SklButtons)
        MK_NEXT(offsetof(CDlgSkill, m_pImgState), SklImages)
        MK_NEXT(offsetof(CDlgSkill, m_pImgMark), SklImages)
        MK_NEXT(offsetof(CDlgSkill, m_nData6980), int)
        MK_NEXT(offsetof(CDlgSkill, m_nData6984), SklStates)
        Assert::IsTrue(offsetof(CDlgSkill, m_nData6984) - offsetof(CDlgSkill, m_pImgKey) == 0xC4);
        MK_NEXT(offsetof(CDlgSkill, m_ImgMark6), CMyImage)
        MK_NEXT(offsetof(CDlgSkill, m_ImgMark5), CMyImage)
        MK_NEXT(offsetof(CDlgSkill, m_ImgMark4), CMyImage)
        MK_NEXT(offsetof(CDlgSkill, m_ImgMark3), CMyImage)
        MK_NEXT(offsetof(CDlgSkill, m_ImgMark2), CMyImage)
        MK_NEXT(offsetof(CDlgSkill, m_ImgMark1), CMyImage)
        MK_NEXT(offsetof(CDlgSkill, m_BtnAddExp6), CMyButton)
        MK_NEXT(offsetof(CDlgSkill, m_BtnAddExp5), CMyButton)
        MK_NEXT(offsetof(CDlgSkill, m_BtnAddExp4), CMyButton)
        MK_NEXT(offsetof(CDlgSkill, m_BtnAddExp3), CMyButton)
        MK_NEXT(offsetof(CDlgSkill, m_BtnAddExp2), CMyButton)
        MK_NEXT(offsetof(CDlgSkill, m_BtnAddExp1), CMyButton)
        MK_NEXT(offsetof(CDlgSkill, m_ImgState6), CMyImage)
        MK_NEXT(offsetof(CDlgSkill, m_ImgState5), CMyImage)
        MK_NEXT(offsetof(CDlgSkill, m_ImgState4), CMyImage)
        MK_NEXT(offsetof(CDlgSkill, m_ImgState3), CMyImage)
        MK_NEXT(offsetof(CDlgSkill, m_ImgState2), CMyImage)
        MK_NEXT(offsetof(CDlgSkill, m_ImgState1), CMyImage)
        MK_NEXT(offsetof(CDlgSkill, m_StaPage), CMyStatic)
        MK_NEXT(offsetof(CDlgSkill, m_SliPage), CMySlider)
        MK_NEXT(offsetof(CDlgSkill, m_ChkEspecial), CMyCheck)
        MK_NEXT(offsetof(CDlgSkill, m_ChkGeneral), CMyCheck)
        MK_NEXT(offsetof(CDlgSkill, m_ChkCombination), CMyCheck)
        MK_NEXT(offsetof(CDlgSkill, m_ChkLife), CMyCheck)
        MK_NEXT(offsetof(CDlgSkill, m_SkillKey1Img), CMyImage)
        MK_NEXT(offsetof(CDlgSkill, m_SkillKey2Img), CMyImage)
        MK_NEXT(offsetof(CDlgSkill, m_SkillKey3Img), CMyImage)
        MK_NEXT(offsetof(CDlgSkill, m_SkillKey4Img), CMyImage)
        MK_NEXT(offsetof(CDlgSkill, m_SkillKey5Img), CMyImage)
        MK_NEXT(offsetof(CDlgSkill, m_SkillKey6Img), CMyImage)
        MK_NEXT(offsetof(CDlgSkill, m_BtnCombie), CMyButton)
        MK_NEXT(offsetof(CDlgSkill, m_StaName6), CMyStatic)
        MK_NEXT(offsetof(CDlgSkill, m_StaName5), CMyStatic)
        MK_NEXT(offsetof(CDlgSkill, m_StaName4), CMyStatic)
        MK_NEXT(offsetof(CDlgSkill, m_StaName3), CMyStatic)
        MK_NEXT(offsetof(CDlgSkill, m_StaName2), CMyStatic)
        MK_NEXT(offsetof(CDlgSkill, m_StaName1), CMyStatic)
        MK_NEXT(offsetof(CDlgSkill, m_StaExp6), CMyStatic)
        MK_NEXT(offsetof(CDlgSkill, m_StaExp5), CMyStatic)
        MK_NEXT(offsetof(CDlgSkill, m_StaExp4), CMyStatic)
        MK_NEXT(offsetof(CDlgSkill, m_StaExp3), CMyStatic)
        MK_NEXT(offsetof(CDlgSkill, m_StaExp2), CMyStatic)
        MK_NEXT(offsetof(CDlgSkill, m_StaExp1), CMyStatic)
        MK_NEXT(offsetof(CDlgSkill, m_StaDesc6), CMyStatic)
        MK_NEXT(offsetof(CDlgSkill, m_StaDesc5), CMyStatic)
        MK_NEXT(offsetof(CDlgSkill, m_StaDesc4), CMyStatic)
        MK_NEXT(offsetof(CDlgSkill, m_StaDesc3), CMyStatic)
        MK_NEXT(offsetof(CDlgSkill, m_StaDesc2), CMyStatic)
        MK_NEXT(offsetof(CDlgSkill, m_StaDesc1), CMyStatic)
        MK_NEXT(offsetof(CDlgSkill, m_Img6), CMyImage)
        MK_NEXT(offsetof(CDlgSkill, m_Img1), CMyImage)
        MK_NEXT(offsetof(CDlgSkill, m_Img2), CMyImage)
        MK_NEXT(offsetof(CDlgSkill, m_Img3), CMyImage)
        MK_NEXT(offsetof(CDlgSkill, m_Img4), CMyImage)
        MK_NEXT(offsetof(CDlgSkill, m_Img5), CMyImage)
        MK_NEXT(offsetof(CDlgSkill, m_BtnUp), CMyButton)
        MK_NEXT(offsetof(CDlgSkill, m_BtnDown), CMyButton)
        Assert::IsTrue(sizeof(CDlgSkill) == RoundUp(o, __alignof(CDlgSkill)));
    }
};

TEST_CLASS(ClientDlgSkillHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        DlgSkillProbe::Order();
    }
    TEST_METHOD(FaltersDescriptionStaysInTheFrame)
    {
        const char szFalter[] = "The~target~will~have~to~use~more~SP~or~MP~when~it~casts~spells.~NULL";
        Assert::AreEqual((size_t)68, strlen(szFalter));
        SKILL_DESC_FRAME frame;
        frame.Copy(szFalter);
        Assert::AreEqual(szFalter, frame.Text());
        frame.sizeFont.iWidth = 7;
        frame.sizeFont.iHeight = 14;
        Assert::AreEqual((size_t)65, strlen(frame.Text()));
        Assert::AreEqual((char)7, frame.Text()[64]);
        std::string strLong(300, 'a');
        frame.Copy(strLong.c_str());
        Assert::AreEqual(sizeof(frame) - 1, strlen(frame.Text()));

        Assert::AreEqual(10, Lines(szFalter));
        Assert::AreEqual(5, Lines("Decrease~the~damage~taken~from~targets~(Lancealot~required)"));
        Assert::AreEqual(1, Lines("a"));
    }
    static int Lines(const char* pszText)
    {
        SKILL_LINE_FRAME line;
        line.desc.Copy(pszText);
        memmove(line.szTemp, line.desc.Text(), strlen(line.desc.Text()) + 1);
        line.desc.sizeFont.iWidth = 7;
        line.desc.sizeFont.iHeight = 14;
        return line.CountLine(0, 0, 7 * 14);
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgSkill, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgSkill, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
