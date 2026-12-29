#include "stdafx.h"
#include "MyShell.h"
#include "DlgInduct.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgInduct>::value, "");
static_assert(std::is_polymorphic<CDlgInduct>::value, "");
static_assert(std::is_same<decltype(&CDlgInduct::Show), BOOL (CDlgInduct::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgInduct::SetState), void (CDlgInduct::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CDlgInduct::TestDragonBall), bool (CDlgInduct::*)(DWORD*)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgInductProbe
{
    static_assert(CDlgInduct::IDD == 511, "");
    static_assert(sizeof(((CDlgInduct*)0)->m_nBand) == 0x12 * 4, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgInduct, m_BtnBuyHelp), CMyButton)
        MK_NEXT(offsetof(CDlgInduct, m_BtnBuyClose), CMyButton)
        MK_NEXT(offsetof(CDlgInduct, m_BtnBuy), CMyButton)
        MK_NEXT(offsetof(CDlgInduct, m_BtnBuyLater), CMyButton)
        MK_NEXT(offsetof(CDlgInduct, m_StaTip6), CMyStatic)
        MK_NEXT(offsetof(CDlgInduct, m_StaTip5), CMyStatic)
        MK_NEXT(offsetof(CDlgInduct, m_StaTip4), CMyStatic)
        MK_NEXT(offsetof(CDlgInduct, m_StaTip3), CMyStatic)
        MK_NEXT(offsetof(CDlgInduct, m_StaTip2), CMyStatic)
        MK_NEXT(offsetof(CDlgInduct, m_StaTip1), CMyStatic)
        MK_NEXT(offsetof(CDlgInduct, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgInduct, m_BtnLater), CMyButton)
        MK_NEXT(offsetof(CDlgInduct, m_BtnUpLev), CMyButton)
        MK_NEXT(offsetof(CDlgInduct, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgInduct, m_nBand), int[9][2])
        MK_NEXT(offsetof(CDlgInduct, m_nNeed), int)
        MK_NEXT(offsetof(CDlgInduct, m_nState), int)
        MK_NEXT(offsetof(CDlgInduct, m_nBuy), int)
    }
};

TEST_CLASS(ClientDlgInductHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgInductProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgInduct) == RoundUp(o, __alignof(CDlgInduct)));
    }
    TEST_METHOD(ABandsPairIsTheBallsThenTheRate)
    {
        Assert::IsTrue(offsetof(CDlgInduct, m_nBand[1][0]) - offsetof(CDlgInduct, m_nBand[0][0]) == 8);
        Assert::IsTrue(offsetof(CDlgInduct, m_nBand[0][1]) - offsetof(CDlgInduct, m_nBand[0][0]) == 4);
    }
    TEST_METHOD(TheDrawnPointShownFlagCreatedAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgInduct, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgInduct, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgInduct, m_bCreated) == offsetof(CMyDialog, m_bCreated));
        Assert::IsTrue(offsetof(CDlgInduct, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
