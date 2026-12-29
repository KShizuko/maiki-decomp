#include "stdafx.h"
#include "MyShell.h"
#include "DlgDelay.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgDelay>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgDelayProbe
{
    static size_t OpenTime() { return offsetof(CDlgDelay, m_dwOpenTime); }
    static size_t Second() { return offsetof(CDlgDelay, m_nSecond); }
    static size_t Type() { return offsetof(CDlgDelay, m_nType); }
    static size_t Mode() { return offsetof(CDlgDelay, m_nMode); }
};

TEST_CLASS(ClientDlgDelayHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheHandlersReadThem)
    {
        Assert::IsTrue(CDlgDelay::IDD == 406);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgDelay, m_BtnContinue), CMyButton)
        MK_NEXT(DlgDelayProbe::OpenTime(), DWORD)
        MK_NEXT(DlgDelayProbe::Second(), int)
        MK_NEXT(DlgDelayProbe::Type(), int)
        MK_NEXT(DlgDelayProbe::Mode(), int)
        Assert::IsTrue(sizeof(CDlgDelay) == RoundUp(o, __alignof(CDlgDelay)));
    }
};
