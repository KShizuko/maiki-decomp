#include "stdafx.h"
#include "MyShell.h"
#include "DlgVip.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgVip>::value, "");
static_assert(std::is_base_of<CMyDialog, CDlgVipInfo>::value, "");
static_assert(std::is_polymorphic<CDlgVip>::value, "");
static_assert(std::is_polymorphic<CDlgVipInfo>::value, "");
static_assert(std::is_same<decltype(&CDlgVip::Show), BOOL (CDlgVip::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgVipInfo::Show), BOOL (CDlgVipInfo::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgVipInfo::SetVipLevel), void (CDlgVipInfo::*)(int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgVipProbe
{
    static_assert(CDlgVip::IDD == 476, "");
    static_assert(CDlgVipInfo::IDD == 600, "");

    static void CheckVip(size_t& o)
    {
        MK_NEXT(offsetof(CDlgVip, m_BtnLottery), CMyButton)
        MK_NEXT(offsetof(CDlgVip, m_BtnValueGoods), CMyButton)
        MK_NEXT(offsetof(CDlgVip, m_BtnWebLink), CMyButton)
        MK_NEXT(offsetof(CDlgVip, m_BtnHatch3), CMyButton)
        MK_NEXT(offsetof(CDlgVip, m_BtnHatch2), CMyButton)
        MK_NEXT(offsetof(CDlgVip, m_BtnHatch1), CMyButton)
        MK_NEXT(offsetof(CDlgVip, m_BtnHatch0), CMyButton)
        MK_NEXT(offsetof(CDlgVip, m_BtnQuery), CMyButton)
        MK_NEXT(offsetof(CDlgVip, m_BtnSpecialRepair), CMyButton)
        MK_NEXT(offsetof(CDlgVip, m_ImgHatchery), CMyImage)
        MK_NEXT(offsetof(CDlgVip, m_ImgEudDepot), CMyImage)
        MK_NEXT(offsetof(CDlgVip, m_BtnEudDepotEx), CMyButton)
        MK_NEXT(offsetof(CDlgVip, m_BtnRepair), CMyButton)
        MK_NEXT(offsetof(CDlgVip, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgVip, m_ImgFunction), CMyImage)
        MK_NEXT(offsetof(CDlgVip, m_BtnDepot7), CMyButton)
        MK_NEXT(offsetof(CDlgVip, m_BtnDepot6), CMyButton)
        MK_NEXT(offsetof(CDlgVip, m_BtnDepot5), CMyButton)
        MK_NEXT(offsetof(CDlgVip, m_BtnDepot4), CMyButton)
        MK_NEXT(offsetof(CDlgVip, m_BtnDepot3), CMyButton)
        MK_NEXT(offsetof(CDlgVip, m_BtnDepot2), CMyButton)
        MK_NEXT(offsetof(CDlgVip, m_BtnDepot1), CMyButton)
        MK_NEXT(offsetof(CDlgVip, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgVip, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgVip, m_BtnDepot0), CMyButton)
    }

    static void CheckVipInfo(size_t& o)
    {
        MK_NEXT(offsetof(CDlgVipInfo, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgVipInfo, m_BtnReturn), CMyButton)
    }
};

TEST_CLASS(ClientDlgVipHeader)
{
public:
    TEST_METHOD(TheVipPanelsMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgVipProbe::CheckVip(o);
        Assert::IsTrue(sizeof(CDlgVip) == RoundUp(o, __alignof(CDlgVip)));
    }
    TEST_METHOD(TheVipNoticesMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgVipProbe::CheckVipInfo(o);
        Assert::IsTrue(sizeof(CDlgVipInfo) == RoundUp(o, __alignof(CDlgVipInfo)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgVip, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgVip, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgVip, m_nSlideFrom) == offsetof(CMyDialog, m_nSlideFrom));
        Assert::IsTrue(offsetof(CDlgVip, m_strBg) == offsetof(CMyDialog, m_strBg));
        Assert::IsTrue(offsetof(CDlgVipInfo, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgVipInfo, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgVipInfo, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
