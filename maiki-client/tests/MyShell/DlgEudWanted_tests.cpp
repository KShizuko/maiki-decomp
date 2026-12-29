#include "stdafx.h"
#include "MyShell.h"
#include "DlgEudWanted.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgEudWanted>::value, "");
static_assert(std::is_polymorphic<CDlgEudWanted>::value, "");
static_assert(std::is_same<decltype(&CDlgEudWanted::Show), BOOL (CDlgEudWanted::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgEudWantedProbe
{
    static_assert(CDlgEudWanted::IDD == 479, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgEudWanted, m_BtnAuctionDepot), CMyButton)
        MK_NEXT(offsetof(CDlgEudWanted, m_BtnSellEud), CMyButton)
        MK_NEXT(offsetof(CDlgEudWanted, m_BtnMyWanted), CMyButton)
        MK_NEXT(offsetof(CDlgEudWanted, m_BtnSendWanted), CMyButton)
        MK_NEXT(offsetof(CDlgEudWanted, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgEudWanted, m_BtnClose), CMyButton)
    }
};

TEST_CLASS(ClientDlgEudWantedHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgEudWantedProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgEudWanted) == RoundUp(o, __alignof(CDlgEudWanted)));
    }
    TEST_METHOD(TheDrawnPointShownFlagSlideAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgEudWanted, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgEudWanted, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgEudWanted, m_nSlideFrom) == offsetof(CMyDialog, m_nSlideFrom));
        Assert::IsTrue(offsetof(CDlgEudWanted, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
