#include "stdafx.h"
#include "MyShell.h"
#include "DlgStarOffer.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgStarOffer>::value, "");
static_assert(std::is_polymorphic<CDlgStarOffer>::value, "");
static_assert(std::is_same<decltype(&CDlgStarOffer::Show), BOOL (CDlgStarOffer::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgStarOffer::SetProgress), void (CDlgStarOffer::*)(int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgStarOfferProbe
{
    static_assert(CDlgStarOffer::IDD == 667, "");

    static void CheckWidgets(size_t& o)
    {
        MK_NEXT(offsetof(CDlgStarOffer, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgStarOffer, m_StaText), CMyStatic)
        MK_NEXT(offsetof(CDlgStarOffer, m_BtnOffer), CMyButton)
        MK_NEXT(offsetof(CDlgStarOffer, m_BtnRefuse), CMyButton)
    }
};

TEST_CLASS(ClientDlgStarOfferHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgStarOfferProbe::CheckWidgets(o);
        Assert::IsTrue(sizeof(CDlgStarOffer) == RoundUp(o, __alignof(CDlgStarOffer)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgStarOffer, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgStarOffer, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgStarOffer, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
