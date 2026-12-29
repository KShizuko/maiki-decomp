#include "stdafx.h"
#include "MyShell.h"
#include "DlgAucPackage.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgAucPackage>::value, "");
static_assert(std::is_polymorphic<CDlgAucPackage>::value, "");
static_assert(std::is_same<decltype(&CDlgAucPackage::Show), BOOL (CDlgAucPackage::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgAucPackage::SetAuctionNpcId), void (CDlgAucPackage::*)(OBJID, BOOL)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgAucPackageProbe
{
    static size_t InfoAsked() { return offsetof(CDlgAucPackage, m_bInfoAsked); }
    static size_t Npc() { return offsetof(CDlgAucPackage, m_AuctionNpcId); }
};

TEST_CLASS(ClientDlgAucPackageHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        Assert::IsTrue(CDlgAucPackage::IDD == 349);
        MK_NEXT(offsetof(CDlgAucPackage, m_StaMoney), CMyStatic)
        MK_NEXT(offsetof(CDlgAucPackage, m_StaItemName5), CMyStatic)
        MK_NEXT(offsetof(CDlgAucPackage, m_StaItemName4), CMyStatic)
        MK_NEXT(offsetof(CDlgAucPackage, m_StaItemName3), CMyStatic)
        MK_NEXT(offsetof(CDlgAucPackage, m_StaItemName2), CMyStatic)
        MK_NEXT(offsetof(CDlgAucPackage, m_StaItemName1), CMyStatic)
        MK_NEXT(offsetof(CDlgAucPackage, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgAucPackage, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgAucPackage, m_ImgMoneyItem), CMyImage)
        MK_NEXT(offsetof(CDlgAucPackage, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgAucPackage, m_GridAucitem), CMyGrid)
        MK_NEXT(DlgAucPackageProbe::InfoAsked(), BOOL[5])
        MK_NEXT(DlgAucPackageProbe::Npc(), OBJID)
        Assert::IsTrue(sizeof(CDlgAucPackage) == RoundUp(o, __alignof(CDlgAucPackage)));
    }
};
