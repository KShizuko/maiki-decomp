#include "stdafx.h"
#include "MyShell.h"
#include "DlgEggExchange.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgEggExchange>::value, "");
static_assert(std::is_polymorphic<CDlgEggExchange>::value, "");
static_assert(std::is_base_of<CMyDialog, CDlgDragHandle>::value, "");
static_assert(std::is_same<decltype(&CDlgEggExchange::Show), BOOL (CDlgEggExchange::*)()>::value, "");
static_assert(sizeof(EGG_CHOICE) == 8, "");
static_assert(std::is_same<VECTOR_EGGCHOICE::value_type, EGG_CHOICE>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEggExchangeProbe
{
    static_assert(CDlgEggExchange::IDD == 675, "");
    static_assert(std::is_same<decltype(&CDlgEggExchange::TestChoiceList), bool (CDlgEggExchange::*)(bool)>::value, "");
    static_assert(std::is_same<decltype(&CDlgEggExchange::TestEggList), bool (CDlgEggExchange::*)(bool)>::value, "");
    static_assert(std::is_same<decltype(&CDlgEggExchange::BuildChoiceList), void (CDlgEggExchange::*)()>::value, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgEggExchange, m_StaLine), CMyStatic)
        MK_NEXT(offsetof(CDlgEggExchange, m_StaChoose), CMyStatic)
        MK_NEXT(offsetof(CDlgEggExchange, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgEggExchange, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgEggExchange, m_BtnCancel), CMyButton)
        MK_NEXT(offsetof(CDlgEggExchange, m_BtnLocate2), CMyButton)
        MK_NEXT(offsetof(CDlgEggExchange, m_BtnLocate1), CMyButton)
        MK_NEXT(offsetof(CDlgEggExchange, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgEggExchange, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgEggExchange, m_DlgDrag1), CDlgDragHandle)
        MK_NEXT(offsetof(CDlgEggExchange, m_DlgDrag2), CDlgDragHandle)
        MK_NEXT(offsetof(CDlgEggExchange, m_rcEggList), CRect)
        MK_NEXT(offsetof(CDlgEggExchange, m_rcChoiceList), CRect)
        MK_NEXT(offsetof(CDlgEggExchange, m_bShowEggList), bool)
        MK_NEXT(offsetof(CDlgEggExchange, m_bShowChoiceList), bool)
        MK_NEXT(offsetof(CDlgEggExchange, m_idEgg), OBJID)
        MK_NEXT(offsetof(CDlgEggExchange, m_dwChoiceData), DWORD)
        MK_NEXT(offsetof(CDlgEggExchange, m_idChoiceType), OBJID)
        MK_NEXT(offsetof(CDlgEggExchange, m_nEggCol), int)
        MK_NEXT(offsetof(CDlgEggExchange, m_nEggRow), int)
        MK_NEXT(offsetof(CDlgEggExchange, m_nChoiceCol), int)
        MK_NEXT(offsetof(CDlgEggExchange, m_nChoiceRow), int)
        MK_NEXT(offsetof(CDlgEggExchange, m_nChoiceRows), int)
        MK_NEXT(offsetof(CDlgEggExchange, m_dwChangeCost), DWORD)
        MK_NEXT(offsetof(CDlgEggExchange, m_setChoice), VECTOR_EGGCHOICE[3])
        MK_NEXT(offsetof(CDlgEggExchange, m_nDlgWidth), int)
        MK_NEXT(offsetof(CDlgEggExchange, m_nDlgHeight), int)
        MK_NEXT(offsetof(CDlgEggExchange, m_str1708), std::string)
        MK_NEXT(offsetof(CDlgEggExchange, m_dw1718), DWORD)
        MK_NEXT(offsetof(CDlgEggExchange, m_dwCost), DWORD)
        MK_NEXT(offsetof(CDlgEggExchange, m_dwEggCount), DWORD)
        MK_NEXT(offsetof(CDlgEggExchange, m_nMode), int)
    }
};

TEST_CLASS(ClientDlgEggExchangeHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgEggExchangeProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgEggExchange) == RoundUp(o, __alignof(CDlgEggExchange)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgEggExchange, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgEggExchange, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgEggExchange, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
    TEST_METHOD(TheChildsWindowToPostToIsItsThirdMember)
    {
        Assert::IsTrue(offsetof(CDlgDragHandle, m_hNotifyWnd) == sizeof(CMyDialog) + 2 * sizeof(int));
    }
};
