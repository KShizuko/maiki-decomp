#include "stdafx.h"
#include "MyShell.h"
#include "DlgConverge.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CMyDialog, CDlgConverge>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

typedef CMyStatic* ConvergeStaText[4];

struct DlgConvergeProbe
{
    static size_t StaText() { return offsetof(CDlgConverge, m_pStaText); }
};

TEST_CLASS(ClientDlgConvergeHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheHandlersReadThem)
    {
        Assert::IsTrue(CDlgConverge::IDD == 442);
        size_t o = sizeof(CMyDialog);
        MK_NEXT(DlgConvergeProbe::StaText(), ConvergeStaText)
        MK_NEXT(offsetof(CDlgConverge, m_BtnModify), CMyButton)
        MK_NEXT(offsetof(CDlgConverge, m_BtnOk), CMyButton)
        MK_NEXT(offsetof(CDlgConverge, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgConverge, m_StaText1), CMyStatic)
        MK_NEXT(offsetof(CDlgConverge, m_StaText2), CMyStatic)
        MK_NEXT(offsetof(CDlgConverge, m_StaText3), CMyStatic)
        MK_NEXT(offsetof(CDlgConverge, m_StaText4), CMyStatic)
        Assert::IsTrue(sizeof(CDlgConverge) == RoundUp(o, __alignof(CDlgConverge)));
    }
};
