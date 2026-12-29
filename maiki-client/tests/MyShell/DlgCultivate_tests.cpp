#include "stdafx.h"
#include "MyShell.h"
#include "DlgCultivate.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgCultivate>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgCultivateProbe
{
    static size_t Time() { return offsetof(CDlgCultivate, m_nTime); }
};

TEST_CLASS(ClientDlgCultivateHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheHandlersReadThem)
    {
        Assert::IsTrue(CDlgCultivate::IDD == 440);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(DlgCultivateProbe::Time(), int)
        MK_NEXT(offsetof(CDlgCultivate, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgCultivate, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgCultivate, m_BtnCancel), CMyButton)
        Assert::IsTrue(sizeof(CDlgCultivate) == RoundUp(o, __alignof(CDlgCultivate)));
    }
};
