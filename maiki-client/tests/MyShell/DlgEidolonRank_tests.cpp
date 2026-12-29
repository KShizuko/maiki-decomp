#include "stdafx.h"
#include "MyShell.h"
#include "DlgEidolonRank.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgEidolonRank>::value, "");
static_assert(std::is_polymorphic<CDlgEidolonRank>::value, "");
static_assert(CDlgEidolonRank::IDD == 433, "");
static_assert(EIDOLONRANK_STA_AMOUNT == 34, "");
static_assert(EIDOLONRANK_BTN_AMOUNT == 16, "");

static_assert(sizeof(EIDOLON_RANK_QUERY) == 0x108, "");
static_assert(offsetof(EIDOLON_RANK_QUERY, nPlace) == 0x00, "");
static_assert(offsetof(EIDOLON_RANK_QUERY, dwType) == 0x04, "");
static_assert(offsetof(EIDOLON_RANK_QUERY, szName) == 0x08, "");
static_assert(offsetof(EIDOLON_RANK_QUERY, szText) == 0x88, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEidolonRankProbe
{
    static size_t Table() { return offsetof(CDlgEidolonRank, m_pStaRank); }
    static size_t TableSize() { return sizeof(CDlgEidolonRank::m_pStaRank); }
    static size_t BtnTable() { return offsetof(CDlgEidolonRank, m_pBtnQuery); }
    static size_t BtnTableSize() { return sizeof(CDlgEidolonRank::m_pBtnQuery); }
    static size_t SetQuery() { return offsetof(CDlgEidolonRank, m_setQuery); }
    static size_t SetQuerySize() { return sizeof(CDlgEidolonRank::m_setQuery); }
};

TEST_CLASS(ClientDlgEidolonRankHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        const size_t b = sizeof(CMyDialog);
        Assert::IsTrue(DlgEidolonRankProbe::Table() == b + 0x00);
        Assert::IsTrue(DlgEidolonRankProbe::TableSize() == 0x88);
        Assert::IsTrue(DlgEidolonRankProbe::BtnTable() == b + 0x88);
        Assert::IsTrue(DlgEidolonRankProbe::BtnTableSize() == 0x40);
        Assert::IsTrue(offsetof(CDlgEidolonRank, m_nIndex) == b + 0xC8);
        size_t o = b + 0xCC;
        MK_NEXT(DlgEidolonRankProbe::SetQuery(), std::vector<EIDOLON_RANK_QUERY>)
        MK_NEXT(offsetof(CDlgEidolonRank, m_infoQuery), EIDOLON_RANK_QUERY)
        MK_NEXT(offsetof(CDlgEidolonRank, m_nList), int)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Btn2278), CMyButton)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Btn2276), CMyButton)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Btn2280), CMyButton)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Btn2272), CMyButton)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Btn2270), CMyButton)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Btn2274), CMyButton)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Btn2281), CMyButton)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Btn2273), CMyButton)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Btn2277), CMyButton)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Btn2275), CMyButton)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Btn2279), CMyButton)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Btn2271), CMyButton)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Btn2269), CMyButton)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Btn2238), CMyButton)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Btn2237), CMyButton)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Btn2299), CMyButton)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2256), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2254), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2252), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2250), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2248), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2246), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2244), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2242), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2268), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2266), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2264), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2262), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2260), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2258), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2240), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2255), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2253), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2251), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2249), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2247), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2245), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2243), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2241), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2267), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2265), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2263), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2261), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2259), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2257), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2239), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_StaTypeText), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_StaType), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2234), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2233), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_StaNameText), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2232), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_Sta2231), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgEidolonRank, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgEidolonRank, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgEidolonRank, m_BtnOk), CMyButton)
        Assert::IsTrue(sizeof(CDlgEidolonRank) == RoundUp(o, __alignof(CDlgEidolonRank)));
    }
};
