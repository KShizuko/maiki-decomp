#include "stdafx.h"
#include "MyShell.h"
#include "DlgListPopup.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgListPopup>::value, "");
static_assert(std::is_polymorphic<CDlgListPopup>::value, "");
static_assert(std::is_same<decltype(&CDlgListPopup::SetMode), void (CDlgListPopup::*)(int)>::value, "");
static_assert(std::is_same<decltype(static_cast<void (CDlgListPopup::*)(int, int)>(&CDlgListPopup::Show)), void (CDlgListPopup::*)(int, int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgListPopupProbe
{
    static_assert(CDlgListPopup::IDD == 490, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgListPopup, m_nMode), int)
        MK_NEXT(offsetof(CDlgListPopup, m_LstMsg), CMyList)
    }
};

TEST_CLASS(ClientDlgListPopupHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgListPopupProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgListPopup) == RoundUp(o, __alignof(CDlgListPopup)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgListPopup, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgListPopup, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgListPopup, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
