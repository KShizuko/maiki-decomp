#include "stdafx.h"
#include "MyShell.h"
#include "DlgVipShop.h"
#include "CppUnitTest.h"
#include <cstddef>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(CDlgVipShop::IDD == 695, "");
static_assert(sizeof(VIPSHOP_FLY) == 0x18, "");
static_assert(sizeof(VIPSHOP_BUY) == 8, "");
static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(m, T, at, vc6) o = RoundUp(o, __alignof(T)); Assert::IsTrue(offsetof(MK_DLG, m) == o, L#m); o += sizeof(T); \
    v = RoundUp(v, __alignof(T) > 4 ? 4 : __alignof(T)); Assert::AreEqual((size_t)(at), v, L#m); v += vc6;

#define MK_DLG CDlgVipShop

TEST_CLASS(ClientDlgVipShopHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog), v = 0xE0;
        MK_NEXT(m_pStaDesc2, CMyStatic*[6], 0xE0, 24)
        MK_NEXT(m_pStaDesc1, CMyStatic*[4], 0xF8, 16)
        MK_NEXT(m_pImgItem2, CMyImage*[6], 0x108, 24)
        MK_NEXT(m_pImgItem1, CMyImage*[4], 0x120, 16)
        MK_NEXT(m_pStaSold2, CMyStatic*[6], 0x130, 24)
        MK_NEXT(m_pStaSold1, CMyStatic*[4], 0x148, 16)
        MK_NEXT(m_pImgRim2, CMyImage*[6], 0x158, 24)
        MK_NEXT(m_pImgRim1, CMyImage*[4], 0x170, 16)
        MK_NEXT(m_idItem1, OBJID[4], 0x180, 16)
        MK_NEXT(m_idItem2, OBJID[6], 0x190, 24)
        MK_NEXT(m_idItem3, OBJID, 0x1A8, 4)
        v = RoundUp(v, 8);
        MK_NEXT(m_stFly1, VIPSHOP_FLY[4], 0x1B0, 0x60)
        MK_NEXT(m_stFly2, VIPSHOP_FLY[6], 0x210, 0x90)
        MK_NEXT(m_stFly3, VIPSHOP_FLY, 0x2A0, 0x18)
        MK_NEXT(m_nFlyTime, int, 0x2B8, 4)
        MK_NEXT(m_nFlyDelay, int, 0x2BC, 4)
        MK_NEXT(m_dwFly3, DWORD, 0x2C0, 4)
        MK_NEXT(m_dwFly1, DWORD[4], 0x2C4, 16)
        MK_NEXT(m_dwFly2, DWORD[6], 0x2D4, 24)
        MK_NEXT(m_nBagX, int, 0x2EC, 4)
        MK_NEXT(m_nBagY, int, 0x2F0, 4)
        MK_NEXT(m_nState1, int[4], 0x2F4, 16)
        MK_NEXT(m_nState2, int[6], 0x304, 24)
        MK_NEXT(m_nState3, int, 0x31C, 4)
        MK_NEXT(m_objEffect3, CRoleEffect, 0x320, 0x14)
        MK_NEXT(m_objEffect2, CRoleEffect[6], 0x334, 0x78)
        MK_NEXT(m_objEffect1, CRoleEffect[4], 0x3AC, 0x50)
        MK_NEXT(m_bShowTip, BOOL, 0x3FC, 4)
        MK_NEXT(m_nTipX, int, 0x400, 4)
        MK_NEXT(m_nTipY, int, 0x404, 4)
        MK_NEXT(m_nTipGroup, int, 0x408, 4)
        MK_NEXT(m_nTipIndex, int, 0x40C, 4)
        MK_NEXT(m_nTipMode, int, 0x410, 4)
        MK_NEXT(m_nMoreDelay, int, 0x414, 4)
        MK_NEXT(m_setBuy, std::deque<VIPSHOP_BUY>, 0x418, 0x30)
        MK_NEXT(m_bAsked1, bool[4], 0x448, 4)
        MK_NEXT(m_bAsked2, bool[6], 0x44C, 6)
        MK_NEXT(m_bAsked3, bool, 0x452, 1)
        MK_NEXT(m_ImgRim2_6, CMyImage, 0x454, 0x19C)
        MK_NEXT(m_ImgRim2_5, CMyImage, 0x5F0, 0x19C)
        MK_NEXT(m_ImgRim2_4, CMyImage, 0x78C, 0x19C)
        MK_NEXT(m_ImgRim2_3, CMyImage, 0x928, 0x19C)
        MK_NEXT(m_ImgRim2_2, CMyImage, 0xAC4, 0x19C)
        MK_NEXT(m_ImgRim2_1, CMyImage, 0xC60, 0x19C)
        MK_NEXT(m_ImgRim1_4, CMyImage, 0xDFC, 0x19C)
        MK_NEXT(m_ImgRim1_3, CMyImage, 0xF98, 0x19C)
        MK_NEXT(m_ImgRim1_2, CMyImage, 0x1134, 0x19C)
        MK_NEXT(m_ImgRim1_1, CMyImage, 0x12D0, 0x19C)
        MK_NEXT(m_ImgRim3, CMyImage, 0x146C, 0x19C)
        MK_NEXT(m_StaTip, CMyStatic, 0x1608, 0x150)
        MK_NEXT(m_StaSold2_6, CMyStatic, 0x1758, 0x150)
        MK_NEXT(m_StaSold2_5, CMyStatic, 0x18A8, 0x150)
        MK_NEXT(m_StaSold2_4, CMyStatic, 0x19F8, 0x150)
        MK_NEXT(m_StaSold2_3, CMyStatic, 0x1B48, 0x150)
        MK_NEXT(m_StaSold2_2, CMyStatic, 0x1C98, 0x150)
        MK_NEXT(m_StaSold2_1, CMyStatic, 0x1DE8, 0x150)
        MK_NEXT(m_StaSold1_4, CMyStatic, 0x1F38, 0x150)
        MK_NEXT(m_StaSold1_3, CMyStatic, 0x2088, 0x150)
        MK_NEXT(m_StaSold1_2, CMyStatic, 0x21D8, 0x150)
        MK_NEXT(m_StaSold1_1, CMyStatic, 0x2328, 0x150)
        MK_NEXT(m_StaSold3, CMyStatic, 0x2478, 0x150)
        MK_NEXT(m_StaDesc3, CMyStatic, 0x25C8, 0x150)
        MK_NEXT(m_BtnHelp, CMyButton, 0x2718, 0x2A4)
        MK_NEXT(m_BtnClose, CMyButton, 0x29BC, 0x2A4)
        MK_NEXT(m_ImgItem3, CMyImage, 0x2C60, 0x19C)
        MK_NEXT(m_StaDesc2_6, CMyStatic, 0x2DFC, 0x150)
        MK_NEXT(m_StaDesc2_5, CMyStatic, 0x2F4C, 0x150)
        MK_NEXT(m_StaDesc2_4, CMyStatic, 0x309C, 0x150)
        MK_NEXT(m_StaDesc2_3, CMyStatic, 0x31EC, 0x150)
        MK_NEXT(m_StaDesc2_2, CMyStatic, 0x333C, 0x150)
        MK_NEXT(m_StaDesc2_1, CMyStatic, 0x348C, 0x150)
        MK_NEXT(m_StaDesc1_4, CMyStatic, 0x35DC, 0x150)
        MK_NEXT(m_StaDesc1_3, CMyStatic, 0x372C, 0x150)
        MK_NEXT(m_StaDesc1_2, CMyStatic, 0x387C, 0x150)
        MK_NEXT(m_StaDesc1_1, CMyStatic, 0x39CC, 0x150)
        MK_NEXT(m_ImgItem2_6, CMyImage, 0x3B1C, 0x19C)
        MK_NEXT(m_ImgItem2_5, CMyImage, 0x3CB8, 0x19C)
        MK_NEXT(m_ImgItem2_4, CMyImage, 0x3E54, 0x19C)
        MK_NEXT(m_ImgItem2_3, CMyImage, 0x3FF0, 0x19C)
        MK_NEXT(m_ImgItem2_2, CMyImage, 0x418C, 0x19C)
        MK_NEXT(m_ImgItem2_1, CMyImage, 0x4328, 0x19C)
        MK_NEXT(m_ImgItem1_4, CMyImage, 0x44C4, 0x19C)
        MK_NEXT(m_ImgItem1_3, CMyImage, 0x4660, 0x19C)
        MK_NEXT(m_ImgItem1_2, CMyImage, 0x47FC, 0x19C)
        MK_NEXT(m_ImgItem1_1, CMyImage, 0x4998, 0x19C)
        MK_NEXT(m_BtnBuyAll3, CMyButton, 0x4B34, 0x2A4)
        MK_NEXT(m_BtnBuyAll2, CMyButton, 0x4DD8, 0x2A4)
        MK_NEXT(m_BtnBuyAll1, CMyButton, 0x507C, 0x2A4)
        Assert::AreEqual((size_t)0x5320, v);
        Assert::IsTrue(sizeof(CDlgVipShop) == RoundUp(o, __alignof(CDlgVipShop)));
    }

    TEST_METHOD(EachGoodAsksForItsLevel)
    {
        Assert::AreEqual((DWORD)90, VipShopItemLev(813001));
        Assert::AreEqual((DWORD)100, VipShopItemLev(813000));
        Assert::AreEqual((DWORD)110, VipShopItemLev(813002));
        Assert::AreEqual((DWORD)100, VipShopItemLev(729032));
        Assert::AreEqual((DWORD)0, VipShopItemLev(813003));
        Assert::AreEqual((DWORD)90, VipShopNeedLev(1, 813001));
        Assert::AreEqual((DWORD)110, VipShopNeedLev(2, 813002));
        Assert::AreEqual((DWORD)0, VipShopNeedLev(2, 729032));
        Assert::AreEqual((DWORD)100, VipShopNeedLev(3, 729032));
        Assert::AreEqual((DWORD)0, VipShopNeedLev(3, 813000));
        Assert::AreEqual((DWORD)0, VipShopNeedLev(4, 813000));
    }

    TEST_METHOD(TheLeastLevelOfWhatIsLeft)
    {
        int nState1[4] = { 0, 2, 1, 1 }, nState2[6] = { 0, 0, 0, 1, 0, 0 };
        Assert::AreEqual((DWORD)90, VipShopMinLev(1, nState1, nState2));
        nState1[1] = 0;
        Assert::AreEqual((DWORD)100, VipShopMinLev(1, nState1, nState2));
        nState1[2] = 0;
        Assert::AreEqual((DWORD)110, VipShopMinLev(1, nState1, nState2));
        nState1[3] = 0;
        Assert::AreEqual((DWORD)0, VipShopMinLev(1, nState1, nState2));
        Assert::AreEqual((DWORD)90, VipShopMinLev(2, nState1, nState2));
        nState2[3] = 0;
        nState2[5] = 1;
        Assert::AreEqual((DWORD)110, VipShopMinLev(2, nState1, nState2));
        Assert::AreEqual((DWORD)100, VipShopMinLev(3, nState1, nState2));
    }

    TEST_METHOD(TheLeastVipLevelOfWhatIsLeft)
    {
        int nState2[6] = { 0, 0, 1, 2, 0, 0 };
        Assert::AreEqual(4, VipShopMinVip(2, nState2));
        nState2[5] = 2;
        Assert::AreEqual(1, VipShopMinVip(2, nState2));
        Assert::AreEqual(1, VipShopMinVip(3, nState2));
        Assert::AreEqual(0, VipShopMinVip(1, nState2));
    }

    TEST_METHOD(TheKindsTheServerCounts)
    {
        const int nKind1[4] = { 2, 2, 0, 1 }, nKind2[6] = { 6, 6, 6, 6, 4, 5 };
        for (int i = 0; i < 4; i++)
            Assert::AreEqual(nKind1[i], VipShopBuyKind(1, i));
        for (int i = 0; i < 6; i++)
            Assert::AreEqual(nKind2[i], VipShopBuyKind(2, i));
        Assert::AreEqual(7, VipShopBuyKind(3, 0));
        Assert::AreEqual(-1, VipShopBuyKind(1, 4));
        Assert::AreEqual(-1, VipShopBuyKind(2, -1));
        Assert::AreEqual(-1, VipShopBuyKind(0, 0));
        Assert::AreEqual(1, VipShopState(TRUE));
        Assert::AreEqual(2, VipShopState(FALSE));
    }

    TEST_METHOD(AGoodFallsIntoTheBagInItsTime)
    {
        VIPSHOP_FLY stFly;
        VipShopSetFly(stFly, 130, 270, 642, 782, 256);
        CPoint pnt = VipShopFlyPoint(stFly, 0, 642, 782);
        Assert::IsTrue(pnt.x == 130 && pnt.y == 270);
        pnt = VipShopFlyPoint(stFly, 128, 642, 782);
        Assert::IsTrue(pnt.x == 386 && pnt.y == 398);
        pnt = VipShopFlyPoint(stFly, 256, 642, 782);
        Assert::IsTrue(pnt.x == 642 && pnt.y == 782);
        pnt = VipShopFlyPoint(stFly, 300, 642, 782);
        Assert::IsTrue(pnt.x == 642 && pnt.y == 782);
    }

    TEST_METHOD(TheTipIsNeverSmallerThanTheIcon)
    {
        Assert::AreEqual((18 * 3 + 42) * 2 + 10, VipShopTipWidth(18, FALSE));
        Assert::AreEqual((18 * 3 + 42) * 2 + 35, VipShopTipWidth(18, TRUE));
        Assert::AreEqual(84, VipShopTipWidth(-10, FALSE));
        Assert::AreEqual(90 + 17 * 3, VipShopTipHeight(3));
        Assert::AreEqual(90, VipShopTipHeight(0));
    }
};
