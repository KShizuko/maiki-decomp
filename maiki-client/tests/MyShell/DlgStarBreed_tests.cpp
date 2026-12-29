#include "stdafx.h"
#include "MyShell.h"
#include "DlgStarBreed.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgStarBreed>::value, "");
static_assert(std::is_polymorphic<CDlgStarBreed>::value, "");
static_assert(std::is_same<decltype(&CDlgStarBreed::Show), BOOL (CDlgStarBreed::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgStarBreed::SetPet), void (CDlgStarBreed::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CDlgStarBreed::AddProgress), void (CDlgStarBreed::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CDlgStarBreed::GetProgress20), int (CDlgStarBreed::*)(bool)>::value, "");
static_assert(STARBREED_MODE_20 == 1 && STARBREED_MODE_21 == 2, "");
static_assert(STARBREED_STARS == 5, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgStarBreedProbe
{
    static_assert(CDlgStarBreed::IDD == 665, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgStarBreed, m_nMode), int)
        MK_NEXT(offsetof(CDlgStarBreed, m_dwColor), DWORD[5])
        MK_NEXT(offsetof(CDlgStarBreed, m_nData0F8), int)
        MK_NEXT(offsetof(CDlgStarBreed, m_dwAnimBegin), DWORD)
        MK_NEXT(offsetof(CDlgStarBreed, m_bAnim), bool)
        MK_NEXT(offsetof(CDlgStarBreed, m_nAnimX), int)
        MK_NEXT(offsetof(CDlgStarBreed, m_nAnimCurX), int)
        MK_NEXT(offsetof(CDlgStarBreed, m_nAnimY), int)
        MK_NEXT(offsetof(CDlgStarBreed, m_nProgress21), int)
        MK_NEXT(offsetof(CDlgStarBreed, m_nProgress20), int)
        MK_NEXT(offsetof(CDlgStarBreed, m_nAverage), int)
        MK_NEXT(offsetof(CDlgStarBreed, m_nShow21), int)
        MK_NEXT(offsetof(CDlgStarBreed, m_nShow20), int)
        MK_NEXT(offsetof(CDlgStarBreed, m_nAdd21), int)
        MK_NEXT(offsetof(CDlgStarBreed, m_nAdd20), int)
        MK_NEXT(offsetof(CDlgStarBreed, m_bAdd21), bool)
        MK_NEXT(offsetof(CDlgStarBreed, m_bAdd20), bool)
        MK_NEXT(offsetof(CDlgStarBreed, m_fStep21), float)
        MK_NEXT(offsetof(CDlgStarBreed, m_fStep20), float)
        MK_NEXT(offsetof(CDlgStarBreed, m_fStep138), float)
        MK_NEXT(offsetof(CDlgStarBreed, m_objEffect), CRoleEffect)
        MK_NEXT(offsetof(CDlgStarBreed, m_SimpleRole150), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgStarBreed, m_dwData1D8), DWORD)
        MK_NEXT(offsetof(CDlgStarBreed, m_idPetItem), OBJID)
        MK_NEXT(offsetof(CDlgStarBreed, m_dwTextBegin), DWORD)
        MK_NEXT(offsetof(CDlgStarBreed, m_dwData1E4), DWORD)
        MK_NEXT(offsetof(CDlgStarBreed, m_bOffer), bool)
        MK_NEXT(offsetof(CDlgStarBreed, m_SimpleRole), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgStarBreed, m_dwStarBegin), DWORD[5])
        MK_NEXT(offsetof(CDlgStarBreed, m_dwHeadBegin), DWORD)
        MK_NEXT(offsetof(CDlgStarBreed, m_dwShowBegin), DWORD)
        MK_NEXT(offsetof(CDlgStarBreed, m_dwTakeBegin), DWORD)
        MK_NEXT(offsetof(CDlgStarBreed, m_dwTakeEnd), DWORD)
        MK_NEXT(offsetof(CDlgStarBreed, m_nTakeDelay), int)
        MK_NEXT(offsetof(CDlgStarBreed, m_nStarDelay), int)
        MK_NEXT(offsetof(CDlgStarBreed, m_nTakeEffect), int)
        MK_NEXT(offsetof(CDlgStarBreed, m_bShowPet), bool)
        MK_NEXT(offsetof(CDlgStarBreed, m_nStar), int)
        MK_NEXT(offsetof(CDlgStarBreed, m_StaAdd), CMyStatic)
        MK_NEXT(offsetof(CDlgStarBreed, m_ImgRole), CMyImage)
        MK_NEXT(offsetof(CDlgStarBreed, m_ImgStar5), CMyImage)
        MK_NEXT(offsetof(CDlgStarBreed, m_ImgStar4), CMyImage)
        MK_NEXT(offsetof(CDlgStarBreed, m_ImgStar3), CMyImage)
        MK_NEXT(offsetof(CDlgStarBreed, m_ImgStar2), CMyImage)
        MK_NEXT(offsetof(CDlgStarBreed, m_ImgStar1), CMyImage)
        MK_NEXT(offsetof(CDlgStarBreed, m_ImgHead), CMyImage)
        MK_NEXT(offsetof(CDlgStarBreed, m_Sta21), CMyStatic)
        MK_NEXT(offsetof(CDlgStarBreed, m_Sta20), CMyStatic)
        MK_NEXT(offsetof(CDlgStarBreed, m_Prg21), CMyProgress)
        MK_NEXT(offsetof(CDlgStarBreed, m_Prg20), CMyProgress)
        MK_NEXT(offsetof(CDlgStarBreed, m_StaPay), CMyStatic)
        MK_NEXT(offsetof(CDlgStarBreed, m_BtnPay), CMyButton)
        MK_NEXT(offsetof(CDlgStarBreed, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgStarBreed, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgStarBreed, m_pImgStar), CMyImage*[5])
    }
};

TEST_CLASS(ClientDlgStarBreedHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgStarBreedProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgStarBreed) == RoundUp(o, __alignof(CDlgStarBreed)));
    }
    TEST_METHOD(TheDrawnPointWindowPointShownFlagCreatedFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgStarBreed, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgStarBreed, m_ptWnd) == offsetof(CMyDialog, m_ptWnd));
        Assert::IsTrue(offsetof(CDlgStarBreed, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgStarBreed, m_bCreated) == offsetof(CMyDialog, m_bCreated));
        Assert::IsTrue(offsetof(CDlgStarBreed, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
