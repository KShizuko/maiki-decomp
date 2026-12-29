#include "stdafx.h"
#include "MyShell.h"
#include "DlgAddAuction.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgAddAuction>::value, "");
static_assert(std::is_polymorphic<CDlgAddAuction>::value, "");
static_assert(std::is_same<decltype(&CDlgAddAuction::Show), BOOL (CDlgAddAuction::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgAddAuctionProbe
{
    static size_t Npc() { return offsetof(CDlgAddAuction, m_AucNpcID); }
    static size_t Item() { return offsetof(CDlgAddAuction, m_AucItemID); }
};

TEST_CLASS(ClientDlgAddAuctionHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        Assert::IsTrue(CDlgAddAuction::IDD == 350);
        MK_NEXT(offsetof(CDlgAddAuction, m_nAucMoney), int)
        MK_NEXT(offsetof(CDlgAddAuction, m_nMoney), int)
        MK_NEXT(offsetof(CDlgAddAuction, m_bPriceAsked), BOOL)
        MK_NEXT(offsetof(CDlgAddAuction, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgAddAuction, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgAddAuction, m_StaAucMoney), CMyStatic)
        MK_NEXT(offsetof(CDlgAddAuction, m_ImgAucItem), CMyImage)
        MK_NEXT(offsetof(CDlgAddAuction, m_BtnAddCancel), CMyButton)
        MK_NEXT(offsetof(CDlgAddAuction, m_BtnAddOk), CMyButton)
        MK_NEXT(offsetof(CDlgAddAuction, m_EditAucMoney), CMyEdit)
        MK_NEXT(offsetof(CDlgAddAuction, m_BtnClose), CMyButton)
        MK_NEXT(DlgAddAuctionProbe::Npc(), OBJID)
        MK_NEXT(DlgAddAuctionProbe::Item(), OBJID)
        Assert::IsTrue(sizeof(CDlgAddAuction) == RoundUp(o, __alignof(CDlgAddAuction)));
    }
};
