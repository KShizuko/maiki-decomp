#include "stdafx.h"
#include "MyShell.h"
#include "DlgDiceList.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgDiceList>::value, "");
static_assert(std::is_polymorphic<CDlgDiceList>::value, "");
static_assert(IDC_DICELIST_LIST == 1423, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgDiceListProbe
{
    static int Idd() { return CDlgDiceList::IDD; }
    static size_t Help() { return offsetof(CDlgDiceList, m_DiceListBtnHelp); }
    static size_t Close() { return offsetof(CDlgDiceList, m_DiceListBtnClose); }
    static size_t List() { return offsetof(CDlgDiceList, m_DiceListList); }
};

TEST_CLASS(ClientDlgDiceListHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        Assert::IsTrue(DlgDiceListProbe::Idd() == 267);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(DlgDiceListProbe::Help(), CMyButton)
        MK_NEXT(DlgDiceListProbe::Close(), CMyButton)
        MK_NEXT(DlgDiceListProbe::List(), CMyList)
        Assert::IsTrue(sizeof(CDlgDiceList) == RoundUp(o, __alignof(CDlgDiceList)));
    }
};
