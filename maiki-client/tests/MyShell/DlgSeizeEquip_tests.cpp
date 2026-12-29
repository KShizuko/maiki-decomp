#include "stdafx.h"
#include "MyShell.h"
#include "DlgSeizeEquip.h"
#include "CppUnitTest.h"
#include <cstddef>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(CDlgSeizeEquip::IDD == 701, "");
static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(m, T, at, vc6) o = RoundUp(o, __alignof(T)); Assert::IsTrue(offsetof(MK_DLG, m) == o, L#m); o += sizeof(T); \
    v = RoundUp(v, __alignof(T) > 4 ? 4 : __alignof(T)); Assert::AreEqual((size_t)(at), v, L#m); v += vc6;

#define MK_DLG CDlgSeizeEquip

TEST_CLASS(ClientDlgSeizeEquipHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog), v = 0xE0;
        MK_NEXT(m_nPage, int, 0xE0, 4)
        MK_NEXT(m_nPageNum, int, 0xE4, 4)
        MK_NEXT(m_pStaPriceTip, CMyStatic*[4], 0xE8, 16)
        MK_NEXT(m_pBtnMoney, CMyButton*[4], 0xF8, 16)
        MK_NEXT(m_pStaPrice, CMyStatic*[4], 0x108, 16)
        MK_NEXT(m_pBtnRedeem, CMyButton*[4], 0x118, 16)
        MK_NEXT(m_StaPriceTip4, CMyStatic, 0x128, 0x150)
        MK_NEXT(m_StaPriceTip3, CMyStatic, 0x278, 0x150)
        MK_NEXT(m_StaPriceTip2, CMyStatic, 0x3C8, 0x150)
        MK_NEXT(m_StaPriceTip1, CMyStatic, 0x518, 0x150)
        MK_NEXT(m_StaPage, CMyStatic, 0x668, 0x150)
        MK_NEXT(m_StaPrice4, CMyStatic, 0x7B8, 0x150)
        MK_NEXT(m_StaPrice3, CMyStatic, 0x908, 0x150)
        MK_NEXT(m_StaPrice2, CMyStatic, 0xA58, 0x150)
        MK_NEXT(m_StaPrice1, CMyStatic, 0xBA8, 0x150)
        MK_NEXT(m_GriEquip, CMyGrid, 0xCF8, 0x4D5C)
        MK_NEXT(m_BtnTitle, CMyButton, 0x5A54, 0x2A4)
        MK_NEXT(m_BtnPageL, CMyButton, 0x5CF8, 0x2A4)
        MK_NEXT(m_BtnPageR, CMyButton, 0x5F9C, 0x2A4)
        MK_NEXT(m_BtnMoney4, CMyButton, 0x6240, 0x2A4)
        MK_NEXT(m_BtnMoney3, CMyButton, 0x64E4, 0x2A4)
        MK_NEXT(m_BtnMoney2, CMyButton, 0x6788, 0x2A4)
        MK_NEXT(m_BtnMoney1, CMyButton, 0x6A2C, 0x2A4)
        MK_NEXT(m_BtnClose, CMyButton, 0x6CD0, 0x2A4)
        MK_NEXT(m_BtnRedeem4, CMyButton, 0x6F74, 0x2A4)
        MK_NEXT(m_BtnRedeem3, CMyButton, 0x7218, 0x2A4)
        MK_NEXT(m_BtnRedeem2, CMyButton, 0x74BC, 0x2A4)
        MK_NEXT(m_BtnRedeem1, CMyButton, 0x7760, 0x2A4)
        Assert::AreEqual((size_t)0x7A04, v);
        Assert::IsTrue(sizeof(CDlgSeizeEquip) == RoundUp(o, __alignof(CDlgSeizeEquip)));
    }

    TEST_METHOD(AFullLastPageMakesNoEmptyOne)
    {
        Assert::AreEqual(1, SeizePageNum(1, SEIZE_EQUIP_AMOUNT));
        Assert::AreEqual(1, SeizePageNum(3, SEIZE_EQUIP_AMOUNT));
        Assert::AreEqual(1, SeizePageNum(4, SEIZE_EQUIP_AMOUNT));
        Assert::AreEqual(2, SeizePageNum(5, SEIZE_EQUIP_AMOUNT));
        Assert::AreEqual(2, SeizePageNum(8, SEIZE_EQUIP_AMOUNT));
        Assert::AreEqual(3, SeizePageNum(9, SEIZE_EQUIP_AMOUNT));
        Assert::AreEqual(1, SeizePageNum(0, SEIZE_EQUIP_AMOUNT));
    }
};
