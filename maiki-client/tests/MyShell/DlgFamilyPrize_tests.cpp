#include "stdafx.h"
#include "MyShell.h"
#include "DlgFamilyPrize.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgFamilyPrize>::value, "");
static_assert(std::is_polymorphic<CDlgFamilyPrize>::value, "");
static_assert(std::is_same<decltype(&CDlgFamilyPrize::Show), BOOL (CDlgFamilyPrize::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgFamilyPrize::SetMode), void (CDlgFamilyPrize::*)(int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgFamilyPrizeProbe
{
    static_assert(CDlgFamilyPrize::IDD == 684, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgFamilyPrize, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyPrize, m_StaTip2), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyPrize, m_StaTip), CMyStatic)
        MK_NEXT(offsetof(CDlgFamilyPrize, m_ImgItem2), CMyImage)
        MK_NEXT(offsetof(CDlgFamilyPrize, m_ImgItem1), CMyImage)
        MK_NEXT(offsetof(CDlgFamilyPrize, m_BtnClose), CMyButton)
    }
};

TEST_CLASS(ClientDlgFamilyPrizeHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgFamilyPrizeProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgFamilyPrize) == RoundUp(o, __alignof(CDlgFamilyPrize)));
    }
    TEST_METHOD(TheDrawnPointShownFlagCreatedFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgFamilyPrize, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgFamilyPrize, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgFamilyPrize, m_bCreated) == offsetof(CMyDialog, m_bCreated));
        Assert::IsTrue(offsetof(CDlgFamilyPrize, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
