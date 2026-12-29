#include "stdafx.h"
#include "MyShell.h"
#include "DlgAdItem.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgAdItem>::value, "");
static_assert(std::is_polymorphic<CDlgAdItem>::value, "");
static_assert(std::is_same<decltype(&CDlgAdItem::Show), BOOL (CDlgAdItem::*)()>::value, "");
static_assert(ADITEM_OFFSCREEN == (int)0xFFFFD8F0 && ADITEM_SHOW_DELAY == 0x12C, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgAdItemProbe
{
    static_assert(CDlgAdItem::IDD == 673, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgAdItem, m_nMode), int)
        MK_NEXT(offsetof(CDlgAdItem, m_SimpleRole), C3DSimpleRole)
        MK_NEXT(offsetof(CDlgAdItem, m_nWidth), int)
        MK_NEXT(offsetof(CDlgAdItem, m_nHeight), int)
        MK_NEXT(offsetof(CDlgAdItem, m_nBtnWidth), int)
        MK_NEXT(offsetof(CDlgAdItem, m_dwShowTime), DWORD)
        MK_NEXT(offsetof(CDlgAdItem, m_BtnClose), CMyButton)
    }
};

TEST_CLASS(ClientDlgAdItemHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgAdItemProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgAdItem) == RoundUp(o, __alignof(CDlgAdItem)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgAdItem, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgAdItem, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgAdItem, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
