#include "stdafx.h"
#include "MyShell.h"
#include "DlgPotencyTips.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgPotencyTips>::value, "");
static_assert(std::is_polymorphic<CDlgPotencyTips>::value, "");
static_assert(std::is_same<decltype(&CDlgPotencyTips::Show), BOOL (CDlgPotencyTips::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgPotencyTips::Set), void (CDlgPotencyTips::*)(int, int)>::value, "");
static_assert(POTENCYTIPS_ROWS == 10, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgPotencyTipsProbe
{
    static_assert(CDlgPotencyTips::IDD == 668, "");

    static void CheckWidgets(size_t& o)
    {
        MK_NEXT(offsetof(CDlgPotencyTips, m_StaCastle), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyTips, m_BtnDetail10), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyTips, m_BtnAnchor), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyTips, m_BtnTotem), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyTips, m_BtnContribute), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyTips, m_BtnLegion), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyTips, m_StaPage), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyTips, m_BtnPageL), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyTips, m_BtnPageR), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyTips, m_BtnReturn), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyTips, m_BtnFunction), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyTips, m_StaMentor), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyTips, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyTips, m_StaLegionRow), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyTips, m_StaOther), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyTips, m_StaNobility), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyTips, m_StaDomain), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyTips, m_StaFamily), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyTips, m_StaCounsellor), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyTips, m_StaEquip), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyTips, m_StaPetOut), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyTips, m_StaBaseText), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyTips, m_StaBase), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyTips, m_StaChange), CMyStatic)
        MK_NEXT(offsetof(CDlgPotencyTips, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyTips, m_BtnDetail9), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyTips, m_BtnDetail8), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyTips, m_BtnDetail7), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyTips, m_BtnDetail6), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyTips, m_BtnDetail5), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyTips, m_BtnDetail4), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyTips, m_BtnDetail3), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyTips, m_BtnDetail2), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyTips, m_BtnDetail1), CMyButton)
        MK_NEXT(offsetof(CDlgPotencyTips, m_BtnClose), CMyButton)
    }

    static void CheckState(size_t& o)
    {
        MK_NEXT(offsetof(CDlgPotencyTips, m_nPage), int)
        MK_NEXT(offsetof(CDlgPotencyTips, m_nPageLines), int)
        MK_NEXT(offsetof(CDlgPotencyTips, m_nMode), int)
        MK_NEXT(offsetof(CDlgPotencyTips, m_nTopic), int)
        MK_NEXT(offsetof(CDlgPotencyTips, m_dwColorHead), DWORD)
        MK_NEXT(offsetof(CDlgPotencyTips, m_dwColorText), DWORD)
        MK_NEXT(offsetof(CDlgPotencyTips, m_pStaRow), CMyStatic*[POTENCYTIPS_ROWS])
        MK_NEXT(offsetof(CDlgPotencyTips, m_pBtnRow), CMyButton*[POTENCYTIPS_ROWS])
    }

    static size_t StateSize()
    {
        return offsetof(CDlgPotencyTips, m_pBtnRow) + sizeof(CMyButton*) * POTENCYTIPS_ROWS - offsetof(CDlgPotencyTips, m_nPage);
    }
};

TEST_CLASS(ClientDlgPotencyTipsHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgPotencyTipsProbe::CheckWidgets(o);
        DlgPotencyTipsProbe::CheckState(o);
        Assert::IsTrue(sizeof(CDlgPotencyTips) == RoundUp(o, __alignof(CDlgPotencyTips)));
    }
    TEST_METHOD(TheStateAfterTheWidgetsIs68hBytes)
    {
        Assert::IsTrue(DlgPotencyTipsProbe::StateSize() == 0x68);
    }
    TEST_METHOD(TheDrawnPointShownFlagCreatedFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgPotencyTips, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgPotencyTips, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgPotencyTips, m_strBg) == offsetof(CMyDialog, m_strBg));
        Assert::IsTrue(offsetof(CDlgPotencyTips, m_bCreated) == offsetof(CMyDialog, m_bCreated));
    }
};
