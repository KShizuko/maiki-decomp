#include "stdafx.h"
#include "MyShell.h"
#include "DlgQueryCount.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgQueryCount>::value, "");
static_assert(std::is_polymorphic<CDlgQueryCount>::value, "");
static_assert(std::is_same<decltype(&CDlgQueryCount::Show), void (CDlgQueryCount::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CDlgQueryCount::Refresh), void (CDlgQueryCount::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgQueryCount::SetPage), void (CDlgQueryCount::*)(BYTE)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgQueryCountProbe
{
    static_assert(CDlgQueryCount::IDD == 478, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgQueryCount, m_btPage), BYTE)
        MK_NEXT(offsetof(CDlgQueryCount, m_btCountType), BYTE)
        MK_NEXT(offsetof(CDlgQueryCount, m_StaSpecial5), CMyStatic)
        MK_NEXT(offsetof(CDlgQueryCount, m_StaKill4), CMyStatic)
        MK_NEXT(offsetof(CDlgQueryCount, m_StaStarEvolveTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQueryCount, m_StaFace4), CMyStatic)
        MK_NEXT(offsetof(CDlgQueryCount, m_StaSpecial4), CMyStatic)
        MK_NEXT(offsetof(CDlgQueryCount, m_StaKill3), CMyStatic)
        MK_NEXT(offsetof(CDlgQueryCount, m_StaAberranceTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQueryCount, m_StaFace3), CMyStatic)
        MK_NEXT(offsetof(CDlgQueryCount, m_StaSpecial3), CMyStatic)
        MK_NEXT(offsetof(CDlgQueryCount, m_StaKill2), CMyStatic)
        MK_NEXT(offsetof(CDlgQueryCount, m_StaComposeTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQueryCount, m_StaFace2), CMyStatic)
        MK_NEXT(offsetof(CDlgQueryCount, m_StaSpecial2), CMyStatic)
        MK_NEXT(offsetof(CDlgQueryCount, m_StaKill1), CMyStatic)
        MK_NEXT(offsetof(CDlgQueryCount, m_StaEvolveTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQueryCount, m_StaFace1), CMyStatic)
        MK_NEXT(offsetof(CDlgQueryCount, m_StaSpecial1), CMyStatic)
        MK_NEXT(offsetof(CDlgQueryCount, m_StaHatchTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQueryCount, m_StaCatalogTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQueryCount, m_StaKillTotal), CMyStatic)
        MK_NEXT(offsetof(CDlgQueryCount, m_StaKillTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgQueryCount, m_ImgFace4), CMyImage)
        MK_NEXT(offsetof(CDlgQueryCount, m_ImgFace3), CMyImage)
        MK_NEXT(offsetof(CDlgQueryCount, m_ImgFace2), CMyImage)
        MK_NEXT(offsetof(CDlgQueryCount, m_ImgFace1), CMyImage)
        MK_NEXT(offsetof(CDlgQueryCount, m_ImgHint), CMyImage)
        MK_NEXT(offsetof(CDlgQueryCount, m_ChkCountType02), CMyCheck)
        MK_NEXT(offsetof(CDlgQueryCount, m_ChkCountType01), CMyCheck)
        MK_NEXT(offsetof(CDlgQueryCount, m_SliPage), CMySlider)
        MK_NEXT(offsetof(CDlgQueryCount, m_BtnPageDown), CMyButton)
        MK_NEXT(offsetof(CDlgQueryCount, m_BtnPageUp), CMyButton)
    }
};

TEST_CLASS(ClientDlgQueryCountHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgQueryCountProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgQueryCount) == RoundUp(o, __alignof(CDlgQueryCount)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndSlideAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgQueryCount, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgQueryCount, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgQueryCount, m_nSlideFrom) == offsetof(CMyDialog, m_nSlideFrom));
    }
};
