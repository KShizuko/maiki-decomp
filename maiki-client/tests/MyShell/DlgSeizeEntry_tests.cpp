#include "stdafx.h"
#include "MyShell.h"
#include "DlgSeizeEntry.h"
#include "CppUnitTest.h"
#include <cstddef>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(CDlgSeizeEntry::IDD == 699, "");
static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(m, T, at, vc6) o = RoundUp(o, __alignof(T)); Assert::IsTrue(offsetof(MK_DLG, m) == o, L#m); o += sizeof(T); \
    v = RoundUp(v, __alignof(T) > 4 ? 4 : __alignof(T)); Assert::AreEqual((size_t)(at), v, L#m); v += vc6;

#define MK_DLG CDlgSeizeEntry

TEST_CLASS(ClientDlgSeizeEntryHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog), v = 0xE0;
        MK_NEXT(m_nPage, int, 0xE0, 4)
        MK_NEXT(m_nPageNum, int, 0xE4, 4)
        MK_NEXT(m_bGotSeized, BOOL, 0xE8, 4)
        MK_NEXT(m_pStaPriceTip, CMyStatic*[3], 0xEC, 12)
        MK_NEXT(m_pBtnMoney, CMyButton*[3], 0xF8, 12)
        MK_NEXT(m_pStaPrice, CMyStatic*[3], 0x104, 12)
        MK_NEXT(m_nMode, int, 0x110, 4)
        MK_NEXT(m_GriAward, CMyGrid, 0x114, 0x4D5C)
        MK_NEXT(m_BtnKeep, CMyButton, 0x4E70, 0x2A4)
        MK_NEXT(m_BtnAward, CMyButton, 0x5114, 0x2A4)
        MK_NEXT(m_BtnPageR, CMyButton, 0x53B8, 0x2A4)
        MK_NEXT(m_BtnPageL, CMyButton, 0x565C, 0x2A4)
        MK_NEXT(m_StaPage, CMyStatic, 0x5900, 0x150)
        MK_NEXT(m_StaTip, CMyStatic, 0x5A50, 0x150)
        MK_NEXT(m_StaPrice3, CMyStatic, 0x5BA0, 0x150)
        MK_NEXT(m_StaPrice2, CMyStatic, 0x5CF0, 0x150)
        MK_NEXT(m_StaPrice1, CMyStatic, 0x5E40, 0x150)
        MK_NEXT(m_BtnMoney3, CMyButton, 0x5F90, 0x2A4)
        MK_NEXT(m_BtnMoney2, CMyButton, 0x6234, 0x2A4)
        MK_NEXT(m_BtnMoney1, CMyButton, 0x64D8, 0x2A4)
        MK_NEXT(m_StaPriceTip3, CMyStatic, 0x677C, 0x150)
        MK_NEXT(m_StaPriceTip2, CMyStatic, 0x68CC, 0x150)
        MK_NEXT(m_StaPriceTip1, CMyStatic, 0x6A1C, 0x150)
        MK_NEXT(m_GriSeized, CMyGrid, 0x6B6C, 0x4D5C)
        MK_NEXT(m_StaTitle, CMyStatic, 0xB8C8, 0x150)
        Assert::AreEqual((size_t)0xBA18, v);
        Assert::IsTrue(sizeof(CDlgSeizeEntry) == RoundUp(o, __alignof(CDlgSeizeEntry)));
    }

    TEST_METHOD(ThreeSeizedOrNineRewardsAPage)
    {
        Assert::AreEqual(1, SeizeEntryPageNum(1, SEIZE_ENTRY_SEIZED_AMOUNT));
        Assert::AreEqual(1, SeizeEntryPageNum(3, SEIZE_ENTRY_SEIZED_AMOUNT));
        Assert::AreEqual(2, SeizeEntryPageNum(4, SEIZE_ENTRY_SEIZED_AMOUNT));
        Assert::AreEqual(2, SeizeEntryPageNum(6, SEIZE_ENTRY_SEIZED_AMOUNT));
        Assert::AreEqual(1, SeizeEntryPageNum(9, SEIZE_ENTRY_AWARD_AMOUNT));
        Assert::AreEqual(2, SeizeEntryPageNum(10, SEIZE_ENTRY_AWARD_AMOUNT));
        Assert::AreEqual(2, SeizeEntryPageNum(1, 1));
    }
};
