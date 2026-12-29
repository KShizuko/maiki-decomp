#include "stdafx.h"
#include "MyShell.h"
#include "DlgOfflineExercise.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgOfflineExercise>::value, "");
static_assert(std::is_polymorphic<CDlgOfflineExercise>::value, "");
static_assert(std::is_same<decltype(&CDlgOfflineExercise::Show), BOOL (CDlgOfflineExercise::*)()>::value, "");
static_assert(CDlgOfflineExercise::IDD == 439, "");
static_assert(IDC_BTN_CLOSE == 1180, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

typedef DWORD OexWords[2];
typedef CMyStatic* OexColumn[12];

struct DlgOfflineExerciseProbe
{
    static void Order()
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgOfflineExercise, m_nExeTime), int)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_nPayTime), int)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_nBlessTime), int)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_dwData78), OexWords)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_pStaPetName), OexColumn)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_pStaPetExp), OexColumn)
        Assert::IsTrue(o - sizeof(CMyDialog) == 0x74);
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaPetName12), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaPetName11), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaPetName10), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaPetName9), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaPetExp12), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaPetExp11), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaPetExp10), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaPetExp9), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaResult3), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaSlideBg), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaResult2), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaBlessCost), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaBless), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaBlessMoney), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaLine), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_SliderTime), CMySlider)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaResult1), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaTimeAdjust), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaBalance), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaBalanceBg), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaCost), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaCostBg), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaMoney1), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaMoney2), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaTime), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaTimeBg), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaHeroExp), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaHero), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaPetExp1), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaPetExp2), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaPetExp3), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaPetExp4), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaPetExp5), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaPetExp6), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaPetExp7), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaPetExp8), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaPetName1), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaPetName2), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaPetName3), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaPetName4), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaPetName5), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaPetName6), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaPetName7), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaPetName8), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_StaClock), CMyStatic)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_BtnTimeRight), CMyButton)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_BtnTimeLeft), CMyButton)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_BtnContinue), CMyButton)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgOfflineExercise, m_BtnPay), CMyButton)
        Assert::IsTrue(sizeof(CDlgOfflineExercise) == RoundUp(o, __alignof(CDlgOfflineExercise)));
    }
};

TEST_CLASS(ClientDlgOfflineExerciseHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        DlgOfflineExerciseProbe::Order();
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgOfflineExercise, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgOfflineExercise, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
