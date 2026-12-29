#include "stdafx.h"
#include "MyShell.h"
#include "DlgBigmap.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgBigmap>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgBigmapProbe
{
    static size_t Close() { return offsetof(CDlgBigmap, m_BtnClose); }
    static int Idd() { return CDlgBigmap::IDD; }
};

TEST_CLASS(ClientDlgBigmapHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheHandlersReadThem)
    {
        Assert::IsTrue(DlgBigmapProbe::Idd() == 325);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(DlgBigmapProbe::Close(), CMyButton)
        Assert::IsTrue(sizeof(CDlgBigmap) == RoundUp(o, __alignof(CDlgBigmap)));
    }
};
