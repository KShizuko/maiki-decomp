#include "stdafx.h"
#include "MyShell.h"
#include "DlgCastleMapBuy.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCastleMapBuy>::value, "");
static_assert(std::is_polymorphic<CDlgCastleMapBuy>::value, "");
static_assert(std::is_same<decltype(&CDlgCastleMapBuy::Show), BOOL (CDlgCastleMapBuy::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCastleMapBuyProbe
{
    static_assert(CDlgCastleMapBuy::IDD == 633, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCastleMapBuy, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleMapBuy, m_StaTip3), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleMapBuy, m_StaTip2), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleMapBuy, m_StaTip1), CMyStatic)
        MK_NEXT(offsetof(CDlgCastleMapBuy, m_BtnInvest), CMyButton)
        MK_NEXT(offsetof(CDlgCastleMapBuy, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgCastleMapBuy, m_BtnEnterMain), CMyButton)
        MK_NEXT(offsetof(CDlgCastleMapBuy, m_BtnGiveUp), CMyButton)
    }
};

TEST_CLASS(ClientDlgCastleMapBuyHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCastleMapBuyProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCastleMapBuy) == RoundUp(o, __alignof(CDlgCastleMapBuy)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCastleMapBuy, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCastleMapBuy, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCastleMapBuy, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
