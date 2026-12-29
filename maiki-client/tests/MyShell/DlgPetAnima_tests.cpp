#include "stdafx.h"
#include "MyShell.h"
#include "DlgPetAnima.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgPetAnima>::value, "");
static_assert(std::is_base_of<CMyDialog, CDlgCounsellorTutor>::value, "");
static_assert(std::is_polymorphic<CDlgPetAnima>::value && std::is_polymorphic<CDlgCounsellorTutor>::value, "");
static_assert(std::is_same<decltype(&CDlgPetAnima::Show), BOOL (CDlgPetAnima::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgPetAnima::Refresh), void (CDlgPetAnima::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCounsellorTutor::Show), BOOL (CDlgCounsellorTutor::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCounsellorTutor::SetTopic), void (CDlgCounsellorTutor::*)(int)>::value, "");
static_assert(sizeof(PetAnimaInfo) == 8, "");
static_assert(offsetof(PetAnimaInfo, nData) == 4, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgPetAnimaProbe
{
    static_assert(CDlgPetAnima::IDD == 485, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnPageR), decltype(CDlgPetAnima::m_BtnPageR))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnPageL), decltype(CDlgPetAnima::m_BtnPageL))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnReSign8), decltype(CDlgPetAnima::m_BtnReSign8))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnReSign7), decltype(CDlgPetAnima::m_BtnReSign7))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnReSign6), decltype(CDlgPetAnima::m_BtnReSign6))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnReSign5), decltype(CDlgPetAnima::m_BtnReSign5))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnReSign4), decltype(CDlgPetAnima::m_BtnReSign4))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnReSign3), decltype(CDlgPetAnima::m_BtnReSign3))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnReSign2), decltype(CDlgPetAnima::m_BtnReSign2))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnReSign1), decltype(CDlgPetAnima::m_BtnReSign1))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnRelease8), decltype(CDlgPetAnima::m_BtnRelease8))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnRelease7), decltype(CDlgPetAnima::m_BtnRelease7))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnRelease6), decltype(CDlgPetAnima::m_BtnRelease6))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnRelease5), decltype(CDlgPetAnima::m_BtnRelease5))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnRelease4), decltype(CDlgPetAnima::m_BtnRelease4))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnRelease3), decltype(CDlgPetAnima::m_BtnRelease3))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnRelease2), decltype(CDlgPetAnima::m_BtnRelease2))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnRelease1), decltype(CDlgPetAnima::m_BtnRelease1))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnBgPos), decltype(CDlgPetAnima::m_BtnBgPos))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnHelp), decltype(CDlgPetAnima::m_BtnHelp))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnClose2), decltype(CDlgPetAnima::m_BtnClose2))
        MK_NEXT(offsetof(CDlgPetAnima, m_StaStar8), decltype(CDlgPetAnima::m_StaStar8))
        MK_NEXT(offsetof(CDlgPetAnima, m_StaStar7), decltype(CDlgPetAnima::m_StaStar7))
        MK_NEXT(offsetof(CDlgPetAnima, m_StaStar6), decltype(CDlgPetAnima::m_StaStar6))
        MK_NEXT(offsetof(CDlgPetAnima, m_StaStar5), decltype(CDlgPetAnima::m_StaStar5))
        MK_NEXT(offsetof(CDlgPetAnima, m_StaStar4), decltype(CDlgPetAnima::m_StaStar4))
        MK_NEXT(offsetof(CDlgPetAnima, m_StaStar3), decltype(CDlgPetAnima::m_StaStar3))
        MK_NEXT(offsetof(CDlgPetAnima, m_StaStar2), decltype(CDlgPetAnima::m_StaStar2))
        MK_NEXT(offsetof(CDlgPetAnima, m_StaStar1), decltype(CDlgPetAnima::m_StaStar1))
        MK_NEXT(offsetof(CDlgPetAnima, m_StaName8), decltype(CDlgPetAnima::m_StaName8))
        MK_NEXT(offsetof(CDlgPetAnima, m_StaName7), decltype(CDlgPetAnima::m_StaName7))
        MK_NEXT(offsetof(CDlgPetAnima, m_StaName6), decltype(CDlgPetAnima::m_StaName6))
        MK_NEXT(offsetof(CDlgPetAnima, m_StaName5), decltype(CDlgPetAnima::m_StaName5))
        MK_NEXT(offsetof(CDlgPetAnima, m_StaName4), decltype(CDlgPetAnima::m_StaName4))
        MK_NEXT(offsetof(CDlgPetAnima, m_StaName3), decltype(CDlgPetAnima::m_StaName3))
        MK_NEXT(offsetof(CDlgPetAnima, m_StaName2), decltype(CDlgPetAnima::m_StaName2))
        MK_NEXT(offsetof(CDlgPetAnima, m_StaName1), decltype(CDlgPetAnima::m_StaName1))
        MK_NEXT(offsetof(CDlgPetAnima, m_ImgHead8), decltype(CDlgPetAnima::m_ImgHead8))
        MK_NEXT(offsetof(CDlgPetAnima, m_ImgHead7), decltype(CDlgPetAnima::m_ImgHead7))
        MK_NEXT(offsetof(CDlgPetAnima, m_ImgHead6), decltype(CDlgPetAnima::m_ImgHead6))
        MK_NEXT(offsetof(CDlgPetAnima, m_ImgHead5), decltype(CDlgPetAnima::m_ImgHead5))
        MK_NEXT(offsetof(CDlgPetAnima, m_ImgHead4), decltype(CDlgPetAnima::m_ImgHead4))
        MK_NEXT(offsetof(CDlgPetAnima, m_ImgHead3), decltype(CDlgPetAnima::m_ImgHead3))
        MK_NEXT(offsetof(CDlgPetAnima, m_ImgHead1), decltype(CDlgPetAnima::m_ImgHead1))
        MK_NEXT(offsetof(CDlgPetAnima, m_ImgHead2), decltype(CDlgPetAnima::m_ImgHead2))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnSign1), decltype(CDlgPetAnima::m_BtnSign1))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnOK), decltype(CDlgPetAnima::m_BtnOK))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnClose), decltype(CDlgPetAnima::m_BtnClose))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnSign8), decltype(CDlgPetAnima::m_BtnSign8))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnSign7), decltype(CDlgPetAnima::m_BtnSign7))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnSign6), decltype(CDlgPetAnima::m_BtnSign6))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnSign5), decltype(CDlgPetAnima::m_BtnSign5))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnSign4), decltype(CDlgPetAnima::m_BtnSign4))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnSign3), decltype(CDlgPetAnima::m_BtnSign3))
        MK_NEXT(offsetof(CDlgPetAnima, m_BtnSign2), decltype(CDlgPetAnima::m_BtnSign2))
        MK_NEXT(offsetof(CDlgPetAnima, m_nMode), decltype(CDlgPetAnima::m_nMode))
        MK_NEXT(offsetof(CDlgPetAnima, m_szRelieved), decltype(CDlgPetAnima::m_szRelieved))
        MK_NEXT(offsetof(CDlgPetAnima, m_szRelieve), decltype(CDlgPetAnima::m_szRelieve))
        MK_NEXT(offsetof(CDlgPetAnima, m_szNameBg), decltype(CDlgPetAnima::m_szNameBg))
        MK_NEXT(offsetof(CDlgPetAnima, m_szSign), decltype(CDlgPetAnima::m_szSign))
        MK_NEXT(offsetof(CDlgPetAnima, m_szBtnOK), decltype(CDlgPetAnima::m_szBtnOK))
        MK_NEXT(offsetof(CDlgPetAnima, m_szBtnClose), decltype(CDlgPetAnima::m_szBtnClose))
        MK_NEXT(offsetof(CDlgPetAnima, m_szSigned), decltype(CDlgPetAnima::m_szSigned))
        MK_NEXT(offsetof(CDlgPetAnima, m_setInfo), decltype(CDlgPetAnima::m_setInfo))
        MK_NEXT(offsetof(CDlgPetAnima, m_idChosen), decltype(CDlgPetAnima::m_idChosen))
        MK_NEXT(offsetof(CDlgPetAnima, m_pStaName), decltype(CDlgPetAnima::m_pStaName))
        MK_NEXT(offsetof(CDlgPetAnima, m_pStaStar), decltype(CDlgPetAnima::m_pStaStar))
        MK_NEXT(offsetof(CDlgPetAnima, m_pBtnSign), decltype(CDlgPetAnima::m_pBtnSign))
        MK_NEXT(offsetof(CDlgPetAnima, m_pImgHead), decltype(CDlgPetAnima::m_pImgHead))
        MK_NEXT(offsetof(CDlgPetAnima, m_pBtnRelease), decltype(CDlgPetAnima::m_pBtnRelease))
        MK_NEXT(offsetof(CDlgPetAnima, m_pBtnReSign), decltype(CDlgPetAnima::m_pBtnReSign))
        MK_NEXT(offsetof(CDlgPetAnima, m_nPage), decltype(CDlgPetAnima::m_nPage))
    }
};

struct DlgCounsellorTutorProbe
{
    static_assert(CDlgCounsellorTutor::IDD == 658, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_StaPage), decltype(CDlgCounsellorTutor::m_StaPage))
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_BtnPageR), decltype(CDlgCounsellorTutor::m_BtnPageR))
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_BtnPageL), decltype(CDlgCounsellorTutor::m_BtnPageL))
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_ImgFrame), decltype(CDlgCounsellorTutor::m_ImgFrame))
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_Slider), decltype(CDlgCounsellorTutor::m_Slider))
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_BtnOK), decltype(CDlgCounsellorTutor::m_BtnOK))
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_List), decltype(CDlgCounsellorTutor::m_List))
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_StaTitle), decltype(CDlgCounsellorTutor::m_StaTitle))
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_Chk3175), decltype(CDlgCounsellorTutor::m_Chk3175))
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_Chk3173), decltype(CDlgCounsellorTutor::m_Chk3173))
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_Chk3174), decltype(CDlgCounsellorTutor::m_Chk3174))
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_Chk3176), decltype(CDlgCounsellorTutor::m_Chk3176))
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_Chk3172), decltype(CDlgCounsellorTutor::m_Chk3172))
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_Chk3178), decltype(CDlgCounsellorTutor::m_Chk3178))
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_Chk3171), decltype(CDlgCounsellorTutor::m_Chk3171))
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_Chk3177), decltype(CDlgCounsellorTutor::m_Chk3177))
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_Chk3182), decltype(CDlgCounsellorTutor::m_Chk3182))
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_Chk3183), decltype(CDlgCounsellorTutor::m_Chk3183))
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_Chk3184), decltype(CDlgCounsellorTutor::m_Chk3184))
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_BtnHelp), decltype(CDlgCounsellorTutor::m_BtnHelp))
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_BtnClose), decltype(CDlgCounsellorTutor::m_BtnClose))
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_nPage), decltype(CDlgCounsellorTutor::m_nPage))
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_pChkTopic), decltype(CDlgCounsellorTutor::m_pChkTopic))
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_nType), decltype(CDlgCounsellorTutor::m_nType))
        MK_NEXT(offsetof(CDlgCounsellorTutor, m_nLines), decltype(CDlgCounsellorTutor::m_nLines))
    }
};

TEST_CLASS(ClientDlgPetAnimaHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgPetAnimaProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgPetAnima) == RoundUp(o, __alignof(CDlgPetAnima)));
        o = sizeof(CMyDialog);
        DlgCounsellorTutorProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCounsellorTutor) == RoundUp(o, __alignof(CDlgCounsellorTutor)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgPetAnima, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgPetAnima, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgPetAnima, m_strBg) == offsetof(CMyDialog, m_strBg));
        Assert::IsTrue(offsetof(CDlgCounsellorTutor, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCounsellorTutor, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
