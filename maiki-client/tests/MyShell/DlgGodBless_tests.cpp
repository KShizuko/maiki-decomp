#include "stdafx.h"
#include "MyShell.h"
#include "DlgGodBless.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgGodBless>::value, "");
static_assert(std::is_polymorphic<CDlgGodBless>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgGodBlessProbe
{
    static int Idd() { return CDlgGodBless::IDD; }
};

TEST_CLASS(ClientDlgGodBlessHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheBodiesReadThem)
    {
        Assert::IsTrue(DlgGodBlessProbe::Idd() == 443);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(offsetof(CDlgGodBless, m_StaText), CMyStatic)
        MK_NEXT(offsetof(CDlgGodBless, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgGodBless, m_StaTitle), CMyStatic)
        MK_NEXT(offsetof(CDlgGodBless, m_BtnClose), CMyButton)
        Assert::IsTrue(sizeof(CDlgGodBless) == RoundUp(o, __alignof(CDlgGodBless)));
    }
};
