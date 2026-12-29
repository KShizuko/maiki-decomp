#include "stdafx.h"
#include "MyShell.h"
#include "DlgSeizeAward.h"
#include "DlgSeizeEquip.h"
#include "CppUnitTest.h"
#include <cstddef>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(CDlgSeizeAward::IDD == 702, "");
static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(m, T, at, vc6) o = RoundUp(o, __alignof(T)); Assert::IsTrue(offsetof(MK_DLG, m) == o, L#m); o += sizeof(T); \
    v = RoundUp(v, __alignof(T) > 4 ? 4 : __alignof(T)); Assert::AreEqual((size_t)(at), v, L#m); v += vc6;

#define MK_DLG CDlgSeizeAward

TEST_CLASS(ClientDlgSeizeAwardHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog), v = 0xE0;
        MK_NEXT(m_nPage, int, 0xE0, 4)
        MK_NEXT(m_nPageNum, int, 0xE4, 4)
        MK_NEXT(m_BtnTitle, CMyButton, 0xE8, 0x2A4)
        MK_NEXT(m_StaTip, CMyStatic, 0x38C, 0x150)
        MK_NEXT(m_StaPage, CMyStatic, 0x4DC, 0x150)
        MK_NEXT(m_GriAward, CMyGrid, 0x62C, 0x4D5C)
        MK_NEXT(m_BtnPageL, CMyButton, 0x5388, 0x2A4)
        MK_NEXT(m_BtnPageR, CMyButton, 0x562C, 0x2A4)
        MK_NEXT(m_BtnClose, CMyButton, 0x58D0, 0x2A4)
        Assert::AreEqual((size_t)0x5B74, v);
        Assert::IsTrue(sizeof(CDlgSeizeAward) == RoundUp(o, __alignof(CDlgSeizeAward)));
    }

    TEST_METHOD(APageHoldsTwelve)
    {
        Assert::AreEqual(1, SeizePageNum(12, SEIZE_AWARD_AMOUNT));
        Assert::AreEqual(2, SeizePageNum(13, SEIZE_AWARD_AMOUNT));
    }
};
