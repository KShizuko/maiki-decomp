#include "stdafx.h"
#include "MyShell.h"
#include "DlgNpcBooth.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgNpcBooth>::value, "");
static_assert(std::is_polymorphic<CDlgNpcBooth>::value, "");
static_assert(std::is_same<decltype(&CDlgNpcBooth::Show), BOOL (CDlgNpcBooth::*)()>::value, "");
static_assert(BOOTHITEM_IMAGE == 8 && BG_IMAGE == 2, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgNpcBoothProbe
{
    static void Order()
    {
        static_assert(CDlgNpcBooth::IDD == 234, "");
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgNpcBooth, m_nCurBase), int)
        MK_NEXT(offsetof(CDlgNpcBooth, m_nCurPage), int)
        MK_NEXT(offsetof(CDlgNpcBooth, m_bEmoney), BYTE[4])
        MK_NEXT(offsetof(CDlgNpcBooth, m_nEmoney), int[4])
        MK_NEXT(offsetof(CDlgNpcBooth, m_nBuyIndex), int)
        MK_NEXT(offsetof(CDlgNpcBooth, m_dwBuyEmoney), DWORD)
        MK_NEXT(offsetof(CDlgNpcBooth, m_idBuyItem), OBJID)
        MK_NEXT(offsetof(CDlgNpcBooth, m_bBuyListed), BYTE)
        MK_NEXT(offsetof(CDlgNpcBooth, m_bStolenWarned), BOOL)
        MK_NEXT(offsetof(CDlgNpcBooth, m_BtnMyStall), CMyButton)
        MK_NEXT(offsetof(CDlgNpcBooth, m_ImgBoothNo), CMyImage)
        MK_NEXT(offsetof(CDlgNpcBooth, m_BtnPetAuthen), CMyButton)
        MK_NEXT(offsetof(CDlgNpcBooth, m_BtnBanish), CMyButton)
        MK_NEXT(offsetof(CDlgNpcBooth, m_StaStolen1), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcBooth, m_StaStolen2), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcBooth, m_StaStolen3), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcBooth, m_StaStolen4), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcBooth, m_StaSign), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcBooth, m_StaSignName), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcBooth, m_StaSignKind), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcBooth, m_BtnBuy), CMyButton)
        MK_NEXT(offsetof(CDlgNpcBooth, m_StaPage), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcBooth, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcBooth, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcBooth, m_ImgMoney4), CMyImage)
        MK_NEXT(offsetof(CDlgNpcBooth, m_ImgMoney3), CMyImage)
        MK_NEXT(offsetof(CDlgNpcBooth, m_ImgMoney2), CMyImage)
        MK_NEXT(offsetof(CDlgNpcBooth, m_ImgMoney1), CMyImage)
        MK_NEXT(offsetof(CDlgNpcBooth, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgNpcBooth, m_StaPrice1), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcBooth, m_StaPrice2), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcBooth, m_StaPrice3), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcBooth, m_StaPrice4), CMyStatic)
        MK_NEXT(offsetof(CDlgNpcBooth, m_NpcBoothImaGood1), CMyImage)
        MK_NEXT(offsetof(CDlgNpcBooth, m_NpcBoothImaGood2), CMyImage)
        MK_NEXT(offsetof(CDlgNpcBooth, m_NpcBoothImaGood3), CMyImage)
        MK_NEXT(offsetof(CDlgNpcBooth, m_NpcBoothImaGood4), CMyImage)
        MK_NEXT(offsetof(CDlgNpcBooth, m_NpcBoothBtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgNpcBooth, m_NpcBoothBtnUp), CMyButton)
        MK_NEXT(offsetof(CDlgNpcBooth, m_NpcBoothBtnDown), CMyButton)
        MK_NEXT(offsetof(CDlgNpcBooth, m_BtnBuy1), CMyButton)
        MK_NEXT(offsetof(CDlgNpcBooth, m_BtnBuy2), CMyButton)
        MK_NEXT(offsetof(CDlgNpcBooth, m_BtnBuy3), CMyButton)
        MK_NEXT(offsetof(CDlgNpcBooth, m_BtnBuy4), CMyButton)
        Assert::IsTrue(sizeof(CDlgNpcBooth) == RoundUp(o, __alignof(CDlgNpcBooth)));
    }
};

TEST_CLASS(ClientDlgNpcBoothHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        DlgNpcBoothProbe::Order();
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgNpcBooth, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgNpcBooth, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
    TEST_METHOD(ThePriceColourBySize)
    {
        Assert::AreEqual((DWORD)0xffffffff, CDlgNpcBooth::GetPriceColor(-5));
        Assert::AreEqual((DWORD)0xffffffff, CDlgNpcBooth::GetPriceColor(100));
        Assert::AreEqual((DWORD)0xff00f0ff, CDlgNpcBooth::GetPriceColor(101));
        Assert::AreEqual((DWORD)0xff00f0ff, CDlgNpcBooth::GetPriceColor(1000));
        Assert::AreEqual((DWORD)0xffffcc00, CDlgNpcBooth::GetPriceColor(1001));
        Assert::AreEqual((DWORD)0xffffcc00, CDlgNpcBooth::GetPriceColor(10000));
        Assert::AreEqual((DWORD)0xffff2626, CDlgNpcBooth::GetPriceColor(10001));
    }
};
