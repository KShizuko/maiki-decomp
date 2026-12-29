#include "stdafx.h"
#include "MyShell.h"
#include "DlgStoneShop.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgStoneShop>::value, "");
static_assert(std::is_polymorphic<CDlgStoneShop>::value, "");
static_assert(std::is_same<decltype(&CDlgStoneShop::Show), BOOL (CDlgStoneShop::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgStoneShop::OpenShop), void (CDlgStoneShop::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CDlgStoneShop::GetMouseGrid), BOOL (CDlgStoneShop::*)(int*)>::value, "");
static_assert(std::is_same<decltype(&CDlgStoneShop::RefreshGoods), void (CDlgStoneShop::*)(int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgStoneShopProbe
{
    static_assert(CDlgStoneShop::IDD == 480, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgStoneShop, m_BtnAuctionDepot), CMyButton)
        MK_NEXT(offsetof(CDlgStoneShop, m_BtnWantedInfo), CMyButton)
        MK_NEXT(offsetof(CDlgStoneShop, m_BtnSalePet), CMyButton)
        MK_NEXT(offsetof(CDlgStoneShop, m_BtnRecruit), CMyButton)
        MK_NEXT(offsetof(CDlgStoneShop, m_BtnBar4), CMyButton)
        MK_NEXT(offsetof(CDlgStoneShop, m_BtnBar3), CMyButton)
        MK_NEXT(offsetof(CDlgStoneShop, m_BtnBar2), CMyButton)
        MK_NEXT(offsetof(CDlgStoneShop, m_BtnBar1), CMyButton)
        MK_NEXT(offsetof(CDlgStoneShop, m_GriRecommend3), CMyGrid)
        MK_NEXT(offsetof(CDlgStoneShop, m_GriRecommend2), CMyGrid)
        MK_NEXT(offsetof(CDlgStoneShop, m_GriRecommend1), CMyGrid)
        MK_NEXT(offsetof(CDlgStoneShop, m_StaRecommend3), CMyStatic)
        MK_NEXT(offsetof(CDlgStoneShop, m_StaRecommend2), CMyStatic)
        MK_NEXT(offsetof(CDlgStoneShop, m_StaRecommend1), CMyStatic)
        MK_NEXT(offsetof(CDlgStoneShop, m_StaPage), CMyStatic)
        MK_NEXT(offsetof(CDlgStoneShop, m_GriGoods), CMyGrid)
        MK_NEXT(offsetof(CDlgStoneShop, m_ChkItem), CMyCheck)
        MK_NEXT(offsetof(CDlgStoneShop, m_ChkEquipment), CMyCheck)
        MK_NEXT(offsetof(CDlgStoneShop, m_ChkEgg), CMyCheck)
        MK_NEXT(offsetof(CDlgStoneShop, m_ChkAll), CMyCheck)
        MK_NEXT(offsetof(CDlgStoneShop, m_BtnPageRight), CMyButton)
        MK_NEXT(offsetof(CDlgStoneShop, m_BtnPageLeft), CMyButton)
        MK_NEXT(offsetof(CDlgStoneShop, m_BtnShopBar), CMyButton)
        MK_NEXT(offsetof(CDlgStoneShop, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgStoneShop, m_BtnBuyPet), CMyButton)
        MK_NEXT(offsetof(CDlgStoneShop, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgStoneShop, m_pGriRecommend), CMyGrid*[3])
        MK_NEXT(offsetof(CDlgStoneShop, m_pStaRecommend), CMyStatic*[3])
        MK_NEXT(offsetof(CDlgStoneShop, m_pChkPage), CMyCheck*[4])
        MK_NEXT(offsetof(CDlgStoneShop, m_nCurPage), int)
        MK_NEXT(offsetof(CDlgStoneShop, m_nPageAmount), int)
        MK_NEXT(offsetof(CDlgStoneShop, m_pBuyItem), CItem*)
        MK_NEXT(offsetof(CDlgStoneShop, m_nBuyAmount), int)
        MK_NEXT(offsetof(CDlgStoneShop, m_nPageEnd), int)
        MK_NEXT(offsetof(CDlgStoneShop, m_nPageKind), int)
        MK_NEXT(offsetof(CDlgStoneShop, m_dwData164A8), DWORD)
        MK_NEXT(offsetof(CDlgStoneShop, m_dwData164AC), DWORD[6])
    }
};

TEST_CLASS(ClientDlgStoneShopHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgStoneShopProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgStoneShop) == RoundUp(o, __alignof(CDlgStoneShop)));
    }
};
