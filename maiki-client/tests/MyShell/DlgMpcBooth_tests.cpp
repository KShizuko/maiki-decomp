#include "stdafx.h"
#include "MyShell.h"
#include "DlgMpcBooth.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgMpcBooth>::value, "");
static_assert(std::is_polymorphic<CDlgMpcBooth>::value, "");
static_assert(std::is_same<decltype(&CDlgMpcBooth::Show), BOOL (CDlgMpcBooth::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgMpcBoothProbe
{
    static constexpr int Idd() { return CDlgMpcBooth::IDD; }
    static void Order()
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgMpcBooth, m_nCurRealID), OBJID)
        MK_NEXT(offsetof(CDlgMpcBooth, m_nCurChangeIndex), int)
        MK_NEXT(offsetof(CDlgMpcBooth, m_bPickUp), BOOL)
        MK_NEXT(offsetof(CDlgMpcBooth, m_nIconRealID), OBJID)
        MK_NEXT(offsetof(CDlgMpcBooth, m_nCurBase), int)
        MK_NEXT(offsetof(CDlgMpcBooth, m_nCurPage), int)
        MK_NEXT(offsetof(CDlgMpcBooth, m_BtnMyStall), CMyButton)
        MK_NEXT(offsetof(CDlgMpcBooth, m_ImgBoothIcon), CMyImage)
        MK_NEXT(offsetof(CDlgMpcBooth, m_StaRemoteTime), CMyStatic)
        MK_NEXT(offsetof(CDlgMpcBooth, m_StaRemoteOff), CMyStatic)
        MK_NEXT(offsetof(CDlgMpcBooth, m_StaRemoteOn), CMyStatic)
        MK_NEXT(offsetof(CDlgMpcBooth, m_BtnRemote), CMyButton)
        MK_NEXT(offsetof(CDlgMpcBooth, m_ImgBoothNo), CMyImage)
        MK_NEXT(offsetof(CDlgMpcBooth, m_BtnReckoning), CMyButton)
        MK_NEXT(offsetof(CDlgMpcBooth, m_StaStolen1), CMyStatic)
        MK_NEXT(offsetof(CDlgMpcBooth, m_StaStolen2), CMyStatic)
        MK_NEXT(offsetof(CDlgMpcBooth, m_StaStolen3), CMyStatic)
        MK_NEXT(offsetof(CDlgMpcBooth, m_StaStolen4), CMyStatic)
        MK_NEXT(offsetof(CDlgMpcBooth, m_StaSign), CMyStatic)
        MK_NEXT(offsetof(CDlgMpcBooth, m_StaSignName), CMyStatic)
        MK_NEXT(offsetof(CDlgMpcBooth, m_StaSignKind), CMyStatic)
        MK_NEXT(offsetof(CDlgMpcBooth, m_BtnBuy), CMyButton)
        MK_NEXT(offsetof(CDlgMpcBooth, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgMpcBooth, m_StaPage), CMyStatic)
        MK_NEXT(offsetof(CDlgMpcBooth, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgMpcBooth, m_StaName), CMyStatic)
        MK_NEXT(offsetof(CDlgMpcBooth, m_ImgMoney4), CMyImage)
        MK_NEXT(offsetof(CDlgMpcBooth, m_ImgMoney3), CMyImage)
        MK_NEXT(offsetof(CDlgMpcBooth, m_ImgMoney2), CMyImage)
        MK_NEXT(offsetof(CDlgMpcBooth, m_ImgMoney1), CMyImage)
        MK_NEXT(offsetof(CDlgMpcBooth, m_BtnCloseBooth), CMyButton)
        MK_NEXT(offsetof(CDlgMpcBooth, m_StaPrice1), CMyStatic)
        MK_NEXT(offsetof(CDlgMpcBooth, m_StaPrice2), CMyStatic)
        MK_NEXT(offsetof(CDlgMpcBooth, m_StaPrice3), CMyStatic)
        MK_NEXT(offsetof(CDlgMpcBooth, m_StaPrice4), CMyStatic)
        MK_NEXT(offsetof(CDlgMpcBooth, m_MpcBoothImaGood1), CMyImage)
        MK_NEXT(offsetof(CDlgMpcBooth, m_MpcBoothImaGood2), CMyImage)
        MK_NEXT(offsetof(CDlgMpcBooth, m_MpcBoothImaGood3), CMyImage)
        MK_NEXT(offsetof(CDlgMpcBooth, m_MpcBoothImaGood4), CMyImage)
        MK_NEXT(offsetof(CDlgMpcBooth, m_BtnChange1), CMyButton)
        MK_NEXT(offsetof(CDlgMpcBooth, m_BtnChange2), CMyButton)
        MK_NEXT(offsetof(CDlgMpcBooth, m_BtnChange3), CMyButton)
        MK_NEXT(offsetof(CDlgMpcBooth, m_BtnChange4), CMyButton)
        MK_NEXT(offsetof(CDlgMpcBooth, m_BtnGetBack1), CMyButton)
        MK_NEXT(offsetof(CDlgMpcBooth, m_BtnGetBack2), CMyButton)
        MK_NEXT(offsetof(CDlgMpcBooth, m_BtnGetBack3), CMyButton)
        MK_NEXT(offsetof(CDlgMpcBooth, m_BtnGetBack4), CMyButton)
        MK_NEXT(offsetof(CDlgMpcBooth, m_MpcBoothBtnUp), CMyButton)
        MK_NEXT(offsetof(CDlgMpcBooth, m_MpcBoothBtnHawk), CMyButton)
        MK_NEXT(offsetof(CDlgMpcBooth, m_MpcBoothBtnDown), CMyButton)
        MK_NEXT(offsetof(CDlgMpcBooth, m_MpcBoothBtnCloseS), CMyButton)
        Assert::IsTrue(sizeof(CDlgMpcBooth) == RoundUp(o, __alignof(CDlgMpcBooth)));
    }
};

static_assert(DlgMpcBoothProbe::Idd() == 233, "");

TEST_CLASS(ClientDlgMpcBoothHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        DlgMpcBoothProbe::Order();
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgMpcBooth, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgMpcBooth, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
