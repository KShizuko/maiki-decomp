#include "stdafx.h"
#include "MyShell.h"
#include "DlgBoothAdvertise.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgBoothAdvertise>::value, "");
static_assert(std::is_polymorphic<CDlgBoothAdvertise>::value, "");
static_assert(std::is_same<decltype(&CDlgBoothAdvertise::Show), BOOL (CDlgBoothAdvertise::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgBoothAdvertise::AfterCreate), void (CDlgBoothAdvertise::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgBoothAdvertise::SetMode), void (CDlgBoothAdvertise::*)(int, int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgBoothAdvertiseProbe
{
    static_assert(CDlgBoothAdvertise::IDD == 602, "");

    static void CheckMembers(size_t& o)
    {
        MK_NEXT(offsetof(CDlgBoothAdvertise, m_nMode), int)
        MK_NEXT(offsetof(CDlgBoothAdvertise, m_StaResult), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothAdvertise, m_BtnResultOk), CMyButton)
        MK_NEXT(offsetof(CDlgBoothAdvertise, m_StaText), CMyStatic)
        MK_NEXT(offsetof(CDlgBoothAdvertise, m_EdtHours), CMyEdit)
        MK_NEXT(offsetof(CDlgBoothAdvertise, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgBoothAdvertise, m_BtnCancel), CMyButton)
    }
};

TEST_CLASS(ClientDlgBoothAdvertiseHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        DlgBoothAdvertiseProbe::CheckMembers(o);
        Assert::IsTrue(sizeof(CDlgBoothAdvertise) == RoundUp(o, __alignof(CDlgBoothAdvertise)));
    }
    TEST_METHOD(TheDrawnPointShownFlagAndBackgroundAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgBoothAdvertise, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgBoothAdvertise, m_bShow) == offsetof(CMyDialog, m_bShow));
        Assert::IsTrue(offsetof(CDlgBoothAdvertise, m_strBg) == offsetof(CMyDialog, m_strBg));
    }
};
