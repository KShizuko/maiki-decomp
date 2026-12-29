#include "stdafx.h"
#include "MyShell.h"
#include "DlgHuanSheng.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgHuanSheng>::value, "");
static_assert(std::is_polymorphic<CDlgHuanSheng>::value, "");
static_assert(std::is_same<decltype(&CDlgHuanSheng::Show), BOOL (CDlgHuanSheng::*)()>::value, "");
static_assert(HUANSHENG_ROWS == 5, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgHuanShengProbe
{
    static_assert(CDlgHuanSheng::IDD == 671, "");

    static void CheckWidgets(size_t& o)
    {
        MK_NEXT(offsetof(CDlgHuanSheng, m_ImgRank5), CMyImage)
        MK_NEXT(offsetof(CDlgHuanSheng, m_ImgRank4), CMyImage)
        MK_NEXT(offsetof(CDlgHuanSheng, m_ImgRank3), CMyImage)
        MK_NEXT(offsetof(CDlgHuanSheng, m_ImgRank2), CMyImage)
        MK_NEXT(offsetof(CDlgHuanSheng, m_ImgRank1), CMyImage)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaPreviewTi5), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaPreviewTi4), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaPreviewTi3), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaPreviewTi2), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaPreviewTi1), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaPreview5), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaPreview4), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaPreview3), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaPreview2), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaPreview1), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaPlace5), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaPlace4), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaPlace3), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaPlace2), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaPlace1), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaLev5), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaLev4), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaLev3), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaLev2), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaLev1), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaReborned5), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaReborned4), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaReborned3), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaReborned2), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaReborned1), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaTip), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaRebornTimesTx5), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaRebornTimesTx4), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaRebornTimesTx3), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaRebornTimesTx2), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaRebornTimesTx1), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaRebornTimesTi5), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaRebornTimesTi4), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaRebornTimesTi3), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaRebornTimesTi2), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaRebornTimesTi1), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaScoreTi5), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaScoreTi4), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaScoreTi3), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaScoreTi2), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaScoreTi1), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaQualityTx5), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaQualityTx4), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaQualityTx3), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaQualityTx2), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaQualityTx1), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaQualityTi5), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaQualityTi4), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaQualityTi3), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaQualityTi2), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaQualityTi1), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaPageNum), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaNameTx5), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaNameTx4), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaNameTx3), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaNameTx2), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaNameTx1), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaNameTi5), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaNameTi4), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaNameTi3), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaNameTi2), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_StaNameTi1), CMyStatic)
        MK_NEXT(offsetof(CDlgHuanSheng, m_ImgHead5), CMyImage)
        MK_NEXT(offsetof(CDlgHuanSheng, m_ImgHead4), CMyImage)
        MK_NEXT(offsetof(CDlgHuanSheng, m_ImgHead3), CMyImage)
        MK_NEXT(offsetof(CDlgHuanSheng, m_ImgHead2), CMyImage)
        MK_NEXT(offsetof(CDlgHuanSheng, m_ImgHead1), CMyImage)
        MK_NEXT(offsetof(CDlgHuanSheng, m_ImgBg5), CMyImage)
        MK_NEXT(offsetof(CDlgHuanSheng, m_ImgBg4), CMyImage)
        MK_NEXT(offsetof(CDlgHuanSheng, m_ImgBg3), CMyImage)
        MK_NEXT(offsetof(CDlgHuanSheng, m_ImgBg2), CMyImage)
        MK_NEXT(offsetof(CDlgHuanSheng, m_ImgBg1), CMyImage)
        MK_NEXT(offsetof(CDlgHuanSheng, m_BtnUp), CMyButton)
        MK_NEXT(offsetof(CDlgHuanSheng, m_BtnDown), CMyButton)
        MK_NEXT(offsetof(CDlgHuanSheng, m_BtnReborn5), CMyButton)
        MK_NEXT(offsetof(CDlgHuanSheng, m_BtnReborn4), CMyButton)
        MK_NEXT(offsetof(CDlgHuanSheng, m_BtnReborn3), CMyButton)
        MK_NEXT(offsetof(CDlgHuanSheng, m_BtnReborn2), CMyButton)
        MK_NEXT(offsetof(CDlgHuanSheng, m_BtnReborn1), CMyButton)
        MK_NEXT(offsetof(CDlgHuanSheng, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgHuanSheng, m_BtnClose), CMyButton)
    }
    static void CheckTail(size_t& o)
    {
        typedef CMyStatic* PSTA[HUANSHENG_ROWS];
        typedef CMyButton* PBTN[HUANSHENG_ROWS];
        typedef CMyImage* PIMG[HUANSHENG_ROWS];
        typedef DWORD DW5[HUANSHENG_ROWS];
        typedef int INT5[HUANSHENG_ROWS];
        MK_NEXT(offsetof(CDlgHuanSheng, m_pStaNameTi), PSTA)
        MK_NEXT(offsetof(CDlgHuanSheng, m_pStaQualityTi), PSTA)
        MK_NEXT(offsetof(CDlgHuanSheng, m_pStaRebornTimesTi), PSTA)
        MK_NEXT(offsetof(CDlgHuanSheng, m_pStaNameTx), PSTA)
        MK_NEXT(offsetof(CDlgHuanSheng, m_pStaQualityTx), PSTA)
        MK_NEXT(offsetof(CDlgHuanSheng, m_pStaRebornTimesTx), PSTA)
        MK_NEXT(offsetof(CDlgHuanSheng, m_pStaScoreTi), PSTA)
        MK_NEXT(offsetof(CDlgHuanSheng, m_pBtnReborn), PBTN)
        MK_NEXT(offsetof(CDlgHuanSheng, m_pImgHead), PIMG)
        MK_NEXT(offsetof(CDlgHuanSheng, m_pImgBg), PIMG)
        MK_NEXT(offsetof(CDlgHuanSheng, m_pStaReborned), PSTA)
        MK_NEXT(offsetof(CDlgHuanSheng, m_pStaPlace), PSTA)
        MK_NEXT(offsetof(CDlgHuanSheng, m_pStaPreviewTi), PSTA)
        MK_NEXT(offsetof(CDlgHuanSheng, m_pStaPreview), PSTA)
        MK_NEXT(offsetof(CDlgHuanSheng, m_pStaLev), PSTA)
        MK_NEXT(offsetof(CDlgHuanSheng, m_dwData84A4), DW5)
        MK_NEXT(offsetof(CDlgHuanSheng, m_nPageAmount), int)
        MK_NEXT(offsetof(CDlgHuanSheng, m_nPage), int)
        MK_NEXT(offsetof(CDlgHuanSheng, m_setItem), std::vector<CItem*>)
        MK_NEXT(offsetof(CDlgHuanSheng, m_dwData84D0), DWORD)
        MK_NEXT(offsetof(CDlgHuanSheng, m_nPreview), INT5)
        MK_NEXT(offsetof(CDlgHuanSheng, m_nTipX), int)
        MK_NEXT(offsetof(CDlgHuanSheng, m_nTipY), int)
        MK_NEXT(offsetof(CDlgHuanSheng, m_nTipWidth), int)
        MK_NEXT(offsetof(CDlgHuanSheng, m_dwTipColor), DWORD)
    }
};

TEST_CLASS(ClientDlgHuanShengHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgHuanShengProbe::CheckWidgets(o);
        DlgHuanShengProbe::CheckTail(o);
        Assert::IsTrue(sizeof(CDlgHuanSheng) == RoundUp(o, __alignof(CDlgHuanSheng)));
    }
    TEST_METHOD(TheDrawnPointShownFlagCreatedAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgHuanSheng, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgHuanSheng, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgHuanSheng, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
