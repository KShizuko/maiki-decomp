#include "stdafx.h"
#include "MyShell.h"
#include "DlgEudemonRank.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgEudemonRank>::value, "");
static_assert(std::is_polymorphic<CDlgEudemonRank>::value, "");
static_assert(std::is_same<decltype(&CDlgEudemonRank::Show), BOOL (CDlgEudemonRank::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgEudemonRank::SetRankInfo), void (CDlgEudemonRank::*)(int, int, const char*, const char*)>::value, "");
static_assert(std::is_same<decltype(&CDlgEudemonRank::Refresh), void (CDlgEudemonRank::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEudemonRankProbe
{
    static_assert(CDlgEudemonRank::IDD == 484, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgEudemonRank, m_BtnSecret), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaStar9), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaStar8), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaStar7), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaStar6), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaStar5), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaStar4), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaStar3), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaStar2), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaStar10), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaStar1), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaStarHead), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaRank9), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaRank8), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaRank7), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaRank6), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaRank5), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaRank4), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaRank3), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaRank2), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaRank10), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaRank1), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaRankHead), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaOwner9), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaOwner8), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaOwner7), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaOwner6), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaOwner5), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaOwner4), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaOwner3), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaOwner2), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaOwner10), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaOwner1), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaOwnerHead), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaStar0), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaRank0), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaOwner0), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaEudemon0), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaAttr0), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaEudemon9), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaEudemon8), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaEudemon7), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaEudemon6), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaEudemon5), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaEudemon4), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaEudemon3), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaEudemon2), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaEudemon10), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaEudemon1), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaEudemonHead), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaAttr9), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaAttr8), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaAttr7), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaAttr6), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaAttr5), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaAttr4), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaAttr2), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaAttr3), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaAttr10), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaAttr1), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_StaAttrHead), CMyStatic)
        MK_NEXT(offsetof(CDlgEudemonRank, m_BtnPageL), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonRank, m_BtnPageR), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonRank, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonRank, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonRank, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgEudemonRank, m_dwRefreshInterval), DWORD)
        MK_NEXT(offsetof(CDlgEudemonRank, m_idEudemon), OBJID)
        MK_NEXT(offsetof(CDlgEudemonRank, m_nPageAmount), int)
        MK_NEXT(offsetof(CDlgEudemonRank, m_nRank), int)
        MK_NEXT(offsetof(CDlgEudemonRank, m_nType), int)
        MK_NEXT(offsetof(CDlgEudemonRank, m_szName), char[128])
        MK_NEXT(offsetof(CDlgEudemonRank, m_strAttr), std::string)
        MK_NEXT(offsetof(CDlgEudemonRank, m_dwRefreshTime), DWORD)
        MK_NEXT(offsetof(CDlgEudemonRank, m_nPage), int)
        MK_NEXT(offsetof(CDlgEudemonRank, m_pStaCell), CMyStatic*[5][11])
    }
};

TEST_CLASS(ClientDlgEudemonRankHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgEudemonRankProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgEudemonRank) == RoundUp(o, __alignof(CDlgEudemonRank)));
    }
};
