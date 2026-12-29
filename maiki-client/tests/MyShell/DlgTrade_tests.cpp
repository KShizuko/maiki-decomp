#include "stdafx.h"
#include "MyShell.h"
#include "DlgTrade.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgTrade>::value, "");
static_assert(std::is_polymorphic<CDlgTrade>::value, "");
static_assert(std::is_same<decltype(&CDlgTrade::Show), BOOL (CDlgTrade::*)()>::value, "");
static_assert(CDlgTrade::IDD == 137, "");
static_assert(ICON_TYPE_TRADE == 9, "");
static_assert(FACE_IMAGE == 3 && BG_IMAGE == 2, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

typedef int TrdPair[2];

struct DlgTradeProbe
{
    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTrade, m_nChange), int)
        MK_NEXT(offsetof(CDlgTrade, m_bMoneyAdd), BOOL)
        MK_NEXT(offsetof(CDlgTrade, m_bEmoneyAdd), BOOL)
        MK_NEXT(offsetof(CDlgTrade, m_nEdtAmount), TrdPair)
        MK_NEXT(offsetof(CDlgTrade, m_nEdtChange), TrdPair)
        MK_NEXT(offsetof(CDlgTrade, m_nNpcPage), int)
        MK_NEXT(offsetof(CDlgTrade, m_nMpcPage), int)
        MK_NEXT(offsetof(CDlgTrade, m_nUnknown90), int)
        MK_NEXT(offsetof(CDlgTrade, m_bTradeOk), BOOL)
        MK_NEXT(offsetof(CDlgTrade, m_strChaw), std::string)
        MK_NEXT(offsetof(CDlgTrade, m_ImgNpcChaw), CMyImage)
        MK_NEXT(offsetof(CDlgTrade, m_ImgMpcChaw), CMyImage)
        MK_NEXT(offsetof(CDlgTrade, m_BtnPetAuthen), CMyButton)
        MK_NEXT(offsetof(CDlgTrade, m_BtnPartner), CMyButton)
        MK_NEXT(offsetof(CDlgTrade, m_StaPartner), CMyStatic)
        MK_NEXT(offsetof(CDlgTrade, m_TradeBtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgTrade, m_EmoneyNpcOkChk), CMyCheck)
        MK_NEXT(offsetof(CDlgTrade, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgTrade, m_TradeStaNpcLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgTrade, m_TradeStaNpcLev), CMyStatic)
        MK_NEXT(offsetof(CDlgTrade, m_TradeStaMpcLevel), CMyStatic)
        MK_NEXT(offsetof(CDlgTrade, m_TradeStaMpcLev), CMyStatic)
        MK_NEXT(offsetof(CDlgTrade, m_TradeStaNpcEmoney), CMyStatic)
        MK_NEXT(offsetof(CDlgTrade, m_ImgNpcEmoney), CMyImage)
        MK_NEXT(offsetof(CDlgTrade, m_ImgMpcEmoney), CMyImage)
        MK_NEXT(offsetof(CDlgTrade, m_TradeEdtMpcEmoney), CMyEdit)
        MK_NEXT(offsetof(CDlgTrade, m_EmoneyMpcOkChk), CMyImage)
        MK_NEXT(offsetof(CDlgTrade, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgTrade, m_ImgNpcMoney), CMyImage)
        MK_NEXT(offsetof(CDlgTrade, m_ImgMpcMoney), CMyImage)
        MK_NEXT(offsetof(CDlgTrade, m_ImgMpcFace), CMyImage)
        MK_NEXT(offsetof(CDlgTrade, m_ImgNpcFace), CMyImage)
        MK_NEXT(offsetof(CDlgTrade, m_NpcAgreeChk), CMyCheck)
        MK_NEXT(offsetof(CDlgTrade, m_TradeStaMpcName), CMyStatic)
        MK_NEXT(offsetof(CDlgTrade, m_MpcAgreeChk), CMyImage)
        MK_NEXT(offsetof(CDlgTrade, m_MoneyNpcOkChk), CMyCheck)
        MK_NEXT(offsetof(CDlgTrade, m_MoneyMpcOkChk), CMyImage)
        MK_NEXT(offsetof(CDlgTrade, m_TradeCloseB), CMyButton)
        MK_NEXT(offsetof(CDlgTrade, m_TradeGriNpc), CMyGrid)
        MK_NEXT(offsetof(CDlgTrade, m_TradeGriMpc), CMyGrid)
        MK_NEXT(offsetof(CDlgTrade, m_TradeStaNpcName), CMyStatic)
        MK_NEXT(offsetof(CDlgTrade, m_TradeStaNpcMoney), CMyStatic)
        MK_NEXT(offsetof(CDlgTrade, m_TradeEdtMpcMoney), CMyEdit)
        MK_NEXT(offsetof(CDlgTrade, m_SliNpc), CMySlider)
        MK_NEXT(offsetof(CDlgTrade, m_SliMpc), CMySlider)
        MK_NEXT(offsetof(CDlgTrade, m_TradeBtnNpcU), CMyButton)
        MK_NEXT(offsetof(CDlgTrade, m_TradeBtnNpcD), CMyButton)
        MK_NEXT(offsetof(CDlgTrade, m_TradeBtnMpcU), CMyButton)
        MK_NEXT(offsetof(CDlgTrade, m_TradeBtnMpcD), CMyButton)
        MK_NEXT(offsetof(CDlgTrade, m_TradeStaNpcPage), CMyStatic)
        MK_NEXT(offsetof(CDlgTrade, m_TradeStaMpcPage), CMyStatic)
    }
};

TEST_CLASS(ClientDlgTradeHeader)
{
public:
    TEST_METHOD(TheMembersAreInTheCtorsOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgTradeProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgTrade) == RoundUp(o, __alignof(CDlgTrade)));
    }
};
