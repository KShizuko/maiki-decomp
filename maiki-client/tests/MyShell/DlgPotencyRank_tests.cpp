#include "stdafx.h"
#include "MyShell.h"
#include "DlgPotencyRank.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgPotencyRank>::value, "");
static_assert(std::is_polymorphic<CDlgPotencyRank>::value, "");
static_assert(std::is_same<decltype(&CDlgPotencyRank::Show), BOOL (CDlgPotencyRank::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgPotencyRank::SetData), void (CDlgPotencyRank::*)(DWORD)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgPotencyRankProbe
{
    static_assert(CDlgPotencyRank::IDD == 470, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgPotencyRank, m_dwData), DWORD)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta2421), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1481), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1480), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1479), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1478), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1485), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1486), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1487), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1484), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1483), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1482), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Btn1180), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Btn1113), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Btn2234), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1459), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1458), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1457), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1468), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1467), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1466), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1465), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1464), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1463), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1462), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1461), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1477), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1476), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1475), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1474), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1473), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1472), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1471), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1470), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta1469), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_Sta2337), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyRank, m_pStaRank), CMyStatic*[9])
        MK_NEXT(offsetof(CDlgPotencyRank, m_pStaPotency), CMyStatic*[9])
    }
};

TEST_CLASS(ClientDlgPotencyRankHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgPotencyRankProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgPotencyRank) == RoundUp(o, __alignof(CDlgPotencyRank)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgPotencyRank, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgPotencyRank, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgPotencyRank, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
