#include "stdafx.h"
#include "MyShell.h"
#include "DlgAct.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgAct>::value, "");
static_assert(std::is_polymorphic<CDlgAct>::value, "");
static_assert(std::is_same<decltype(&CDlgAct::Show), BOOL (CDlgAct::*)()>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgActProbe
{
    static int Idd() { return CDlgAct::IDD; }
    static size_t DataE0() { return offsetof(CDlgAct, m_nDataE0); }
    static size_t CurSel() { return offsetof(CDlgAct, m_nCurSel); }
};

TEST_CLASS(ClientDlgActHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        Assert::IsTrue(DlgActProbe::Idd() == 428);
        MK_NEXT(DlgActProbe::DataE0(), int)
        MK_NEXT(DlgActProbe::CurSel(), int)
        Assert::IsTrue(sizeof(CDlgAct) == RoundUp(o, __alignof(CDlgAct)));
    }
    TEST_METHOD(ARowMoreForAnUnfinishedOne)
    {
        Assert::AreEqual(0, CDlgAct::GetRowAmount(0, 6));
        Assert::AreEqual(1, CDlgAct::GetRowAmount(1, 6));
        Assert::AreEqual(1, CDlgAct::GetRowAmount(6, 6));
        Assert::AreEqual(2, CDlgAct::GetRowAmount(7, 6));
        Assert::AreEqual(8, CDlgAct::GetRowAmount(71, 10));
    }
};