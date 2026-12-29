#include "stdafx.h"
#include "MyShell.h"
#include "DlgDifferentPlace.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgDifferentPlace>::value, "");
static_assert(std::is_polymorphic<CDlgDifferentPlace>::value, "");
static_assert(std::is_same<decltype(&CDlgDifferentPlace::Show), BOOL (CDlgDifferentPlace::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgDifferentPlace::SetLoginIp), void (CDlgDifferentPlace::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgDifferentPlace::SetMode), void (CDlgDifferentPlace::*)(int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgDifferentPlaceProbe
{
    static_assert(CDlgDifferentPlace::IDD == 666, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgDifferentPlace, m_nMode), int)
        MK_NEXT(offsetof(CDlgDifferentPlace, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgDifferentPlace, m_BtnUnchain), CMyButton)
        MK_NEXT(offsetof(CDlgDifferentPlace, m_BtnConfirm2), CMyButton)
        MK_NEXT(offsetof(CDlgDifferentPlace, m_BtnBlockage), CMyButton)
        MK_NEXT(offsetof(CDlgDifferentPlace, m_BtnConfirm), CMyButton)
        MK_NEXT(offsetof(CDlgDifferentPlace, m_BtnChgcode), CMyButton)
        MK_NEXT(offsetof(CDlgDifferentPlace, m_StaText), CMyStatic)
    }
};

TEST_CLASS(ClientDlgDifferentPlaceHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgDifferentPlaceProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgDifferentPlace) == RoundUp(o, __alignof(CDlgDifferentPlace)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgDifferentPlace, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgDifferentPlace, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgDifferentPlace, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
