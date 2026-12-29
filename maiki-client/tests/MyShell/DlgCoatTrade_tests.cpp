#include "stdafx.h"
#include "MyShell.h"
#include "DlgCoatTrade.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCoatTrade>::value, "");
static_assert(std::is_polymorphic<CDlgCoatTrade>::value, "");
static_assert(std::is_same<decltype(&CDlgCoatTrade::Show), BOOL (CDlgCoatTrade::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCoatTrade::BuildList), void (CDlgCoatTrade::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgCoatTrade::SetNewType), void (CDlgCoatTrade::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CDlgCoatTrade::SetPendingItem), void (CDlgCoatTrade::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CDlgCoatTrade::Confirm), void (CDlgCoatTrade::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCoatTradeProbe
{
    static_assert(CDlgCoatTrade::IDD == 504, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgCoatTrade, m_setItem), std::vector<CItem*>)
        MK_NEXT(offsetof(CDlgCoatTrade, m_idPending), OBJID)
        MK_NEXT(offsetof(CDlgCoatTrade, m_nPage), int)
        MK_NEXT(offsetof(CDlgCoatTrade, m_strConfirm), std::string)
        MK_NEXT(offsetof(CDlgCoatTrade, m_bEditable), BOOL)
        MK_NEXT(offsetof(CDlgCoatTrade, m_StaPage), CMyStatic)
        MK_NEXT(offsetof(CDlgCoatTrade, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgCoatTrade, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgCoatTrade, m_StaCost), CMyStatic)
        MK_NEXT(offsetof(CDlgCoatTrade, m_StaOldPrice), CMyStatic)
        MK_NEXT(offsetof(CDlgCoatTrade, m_StaOldName), CMyStatic)
        MK_NEXT(offsetof(CDlgCoatTrade, m_StaInput), CMyStatic)
        MK_NEXT(offsetof(CDlgCoatTrade, m_StaNewPrice), CMyStatic)
        MK_NEXT(offsetof(CDlgCoatTrade, m_StaNewName), CMyStatic)
        MK_NEXT(offsetof(CDlgCoatTrade, m_BtnPageR), CMyButton)
        MK_NEXT(offsetof(CDlgCoatTrade, m_BtnPageL), CMyButton)
        MK_NEXT(offsetof(CDlgCoatTrade, m_ImgOld), CMyImage)
        MK_NEXT(offsetof(CDlgCoatTrade, m_ImgNew), CMyImage)
        MK_NEXT(offsetof(CDlgCoatTrade, m_GridCoat), CMyGrid)
        MK_NEXT(offsetof(CDlgCoatTrade, m_BtnTrade), CMyButton)
    }
};

TEST_CLASS(ClientDlgCoatTradeHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgCoatTradeProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgCoatTrade) == RoundUp(o, __alignof(CDlgCoatTrade)));
    }
    TEST_METHOD(TheDrawnPointShownFlagSlideAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgCoatTrade, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgCoatTrade, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgCoatTrade, m_nSlideFrom) == offsetof(CMyDialog, m_nSlideFrom));
        Assert::IsTrue(offsetof(CDlgCoatTrade, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
