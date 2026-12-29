#include "stdafx.h"
#include "MyShell.h"
#include "DlgCandidate.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCandidate>::value, "");
static_assert(std::is_polymorphic<CDlgCandidate>::value, "");
static_assert(std::is_same<decltype(&CDlgCandidate::Show), BOOL (CDlgCandidate::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCandidate::SetList), void (CDlgCandidate::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CDlgCandidate::SetAppoint), void (CDlgCandidate::*)(bool)>::value, "");
static_assert(std::is_same<decltype(&CDlgCandidate::SetPage), void (CDlgCandidate::*)(int)>::value, "");
static_assert(CANDIDATE_PAGE_AMOUNT == 5 && CANDIDATE_OFFICE_AMOUNT == 11, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCandidateProbe
{
    static_assert(CDlgCandidate::IDD == 659, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCandidate, m_nPage), int)
        MK_NEXT(offsetof(CDlgCandidate, m_nKind), int)
        MK_NEXT(offsetof(CDlgCandidate, m_idChosen), OBJID)
        MK_NEXT(offsetof(CDlgCandidate, m_nOffice), int[5])
        MK_NEXT(offsetof(CDlgCandidate, m_bAppoint), bool)
        MK_NEXT(offsetof(CDlgCandidate, m_SimpleRole), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgCandidate, m_idOfficeDesc), OBJID[11])
        MK_NEXT(offsetof(CDlgCandidate, m_idOfficeName), OBJID[11])
        MK_NEXT(offsetof(CDlgCandidate, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgCandidate, m_StaPage), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_BtnPageR), CMyButton)
        MK_NEXT(offsetof(CDlgCandidate, m_BtnPageL), CMyButton)
        MK_NEXT(offsetof(CDlgCandidate, m_BtnAppoint5), CMyButton)
        MK_NEXT(offsetof(CDlgCandidate, m_BtnAppoint4), CMyButton)
        MK_NEXT(offsetof(CDlgCandidate, m_BtnAppoint3), CMyButton)
        MK_NEXT(offsetof(CDlgCandidate, m_BtnAppoint2), CMyButton)
        MK_NEXT(offsetof(CDlgCandidate, m_BtnAppoint1), CMyButton)
        MK_NEXT(offsetof(CDlgCandidate, m_ImgListBg5), CMyImage)
        MK_NEXT(offsetof(CDlgCandidate, m_ImgListBg4), CMyImage)
        MK_NEXT(offsetof(CDlgCandidate, m_ImgListBg3), CMyImage)
        MK_NEXT(offsetof(CDlgCandidate, m_ImgListBg2), CMyImage)
        MK_NEXT(offsetof(CDlgCandidate, m_ImgListBg1), CMyImage)
        MK_NEXT(offsetof(CDlgCandidate, m_ImgMonsterHead5), CMyImage)
        MK_NEXT(offsetof(CDlgCandidate, m_ImgMonsterHead4), CMyImage)
        MK_NEXT(offsetof(CDlgCandidate, m_ImgMonsterHead3), CMyImage)
        MK_NEXT(offsetof(CDlgCandidate, m_ImgMonsterHead2), CMyImage)
        MK_NEXT(offsetof(CDlgCandidate, m_ImgMonsterHead1), CMyImage)
        MK_NEXT(offsetof(CDlgCandidate, m_StaMonsterName5), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaMonsterName4), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaMonsterName3), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaMonsterName2), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaMonsterName1), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaExp5), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaExp4), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaExp3), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaExp2), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaExp1), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaLev5), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaLev4), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaLev3), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaLev2), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaLev1), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaEffect5), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaEffect4), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaEffect3), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaEffect2), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaEffect1), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaQuality5), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaQuality4), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaQuality3), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaQuality2), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaQuality1), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaOfficial5), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaOfficial4), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaOfficial3), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaOfficial2), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaOfficial1), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaPos5), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaPos4), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaPos3), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaPos2), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_StaPos1), CMyStatic)
        MK_NEXT(offsetof(CDlgCandidate, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgCandidate, m_pBtnAppoint), CMyButton*[5])
        MK_NEXT(offsetof(CDlgCandidate, m_pStaMonsterName), CMyStatic*[5])
        MK_NEXT(offsetof(CDlgCandidate, m_pStaEffect), CMyStatic*[5])
        MK_NEXT(offsetof(CDlgCandidate, m_pStaLev), CMyStatic*[5])
        MK_NEXT(offsetof(CDlgCandidate, m_pStaExp), CMyStatic*[5])
        MK_NEXT(offsetof(CDlgCandidate, m_pImgMonsterHead), CMyImage*[5])
        MK_NEXT(offsetof(CDlgCandidate, m_pImgListBg), CMyImage*[5])
        MK_NEXT(offsetof(CDlgCandidate, m_pStaQuality), CMyStatic*[5])
        MK_NEXT(offsetof(CDlgCandidate, m_pStaOfficial), CMyStatic*[5])
        MK_NEXT(offsetof(CDlgCandidate, m_pStaPos), CMyStatic*[5])
    }
};

TEST_CLASS(ClientDlgCandidateHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCandidateProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCandidate) == RoundUp(o, __alignof(CDlgCandidate)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCandidate, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCandidate, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCandidate, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
