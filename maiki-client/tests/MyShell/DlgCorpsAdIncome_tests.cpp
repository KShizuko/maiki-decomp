#include "stdafx.h"
#include "MyShell.h"
#include "DlgCorpsAdIncome.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(CDlgCorpsAdIncome::IDD == 691, "");
static_assert(std::is_base_of<CMyDialog, CDlgCorpsAdIncome>::value, "");
static_assert(0xE0 + 0x150 + 2 * 0x2A4 == 0x778, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

TEST_CLASS(ClientDlgCorpsAdIncomeHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgCorpsAdIncome, m_StaInfo), CMyStatic)
        MK_NEXT(offsetof(CDlgCorpsAdIncome, m_BtnDistill), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsAdIncome, m_BtnClose), CMyButton)
        Assert::IsTrue(sizeof(CDlgCorpsAdIncome) == RoundUp(o, __alignof(CDlgCorpsAdIncome)));
    }
};
