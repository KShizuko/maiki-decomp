#include "stdafx.h"
#include "MyShell.h"
#include "DlgEudCheckIn.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgEudCheckIn>::value, "");
static_assert(std::is_polymorphic<CDlgEudCheckIn>::value, "");
static_assert(std::is_same<decltype(&CDlgEudCheckIn::Show), BOOL (CDlgEudCheckIn::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgEudCheckIn::SetMode), void (CDlgEudCheckIn::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CDlgEudCheckIn::ShowRows), void (CDlgEudCheckIn::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgEudCheckIn::CancelRegister), void (CDlgEudCheckIn::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEudCheckInProbe
{
    static_assert(CDlgEudCheckIn::IDD == 493, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgEudCheckIn, m_nMode), int)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_nPage), int)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_nSel), int)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_pStaContri), decltype(CDlgEudCheckIn::m_pStaContri))
        MK_NEXT(offsetof(CDlgEudCheckIn, m_pStaName), decltype(CDlgEudCheckIn::m_pStaName))
        MK_NEXT(offsetof(CDlgEudCheckIn, m_pStaStar), decltype(CDlgEudCheckIn::m_pStaStar))
        MK_NEXT(offsetof(CDlgEudCheckIn, m_pBtnLogOn), decltype(CDlgEudCheckIn::m_pBtnLogOn))
        MK_NEXT(offsetof(CDlgEudCheckIn, m_BtnRight), CMyButton)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_BtnLeft), CMyButton)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaDetail), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaContri1), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaContri2), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaContri3), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaContri4), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaContri5), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaContri6), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaContri7), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaContri8), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaContri9), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaContri10), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaNameTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaStarTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaContriTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaStar1), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaStar2), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaStar3), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaStar4), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaStar5), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaStar6), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaStar7), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaStar8), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaStar9), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaStar10), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaName1), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaName2), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaName3), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaName4), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaName5), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaName6), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaName7), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaName8), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaName9), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_StaName10), CMyStatic)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_BtnLogOn1), CMyButton)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_BtnLogOn2), CMyButton)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_BtnLogOn3), CMyButton)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_BtnLogOn4), CMyButton)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_BtnLogOn5), CMyButton)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_BtnLogOn6), CMyButton)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_BtnLogOn7), CMyButton)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_BtnLogOn8), CMyButton)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_BtnLogOn9), CMyButton)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_BtnLogOn10), CMyButton)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_BtnEudTotem), CMyButton)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_BtnTotemBookIn), CMyButton)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_BtnRankInfo), CMyButton)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgEudCheckIn, m_BtnClose), CMyButton)
        static_assert(sizeof(CDlgEudCheckIn::m_pStaContri) == 0x28, "");
    }
};

TEST_CLASS(ClientDlgEudCheckInHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgEudCheckInProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgEudCheckIn) == RoundUp(o, __alignof(CDlgEudCheckIn)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgEudCheckIn, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgEudCheckIn, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgEudCheckIn, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
