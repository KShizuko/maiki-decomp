#include "stdafx.h"
#include "MyShell.h"
#include "DlgCorpsAdAmend.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(CDlgCorpsAdAmend::IDD == 690, "");
static_assert(std::is_base_of<CMyDialog, CDlgCorpsAdAmend>::value, "");
static_assert(0xE0 + 0x140 + 2 * 0x2A4 == 0x768, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

TEST_CLASS(ClientDlgCorpsAdAmendHeader)
{
public:
    TEST_METHOD(TheMembersKeepTheirOrder)
    {
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgCorpsAdAmend, m_EdtText), CMyEdit)
        MK_NEXT(offsetof(CDlgCorpsAdAmend, m_BtnAmend), CMyButton)
        MK_NEXT(offsetof(CDlgCorpsAdAmend, m_BtnClose), CMyButton)
        Assert::IsTrue(sizeof(CDlgCorpsAdAmend) == RoundUp(o, __alignof(CDlgCorpsAdAmend)));
    }
};
