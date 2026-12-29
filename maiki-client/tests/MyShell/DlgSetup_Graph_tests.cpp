#include "stdafx.h"
#include "MyShell.h"
#include "DlgSetup_Graph.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgSetup_Graph>::value, "");
static_assert(std::is_polymorphic<CDlgSetup_Graph>::value, "");
static_assert(std::is_same<decltype(&CDlgSetup_Graph::Show), void (CDlgSetup_Graph::*)(int, int)>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgSetupGraphProbe
{
    static_assert(CDlgSetup_Graph::IDD == 302, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgSetup_Graph, m_ImgGraph), CMyImage)
        MK_NEXT(offsetof(CDlgSetup_Graph, m_ChkSimpleShadow), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Graph, m_ChkNoShadow), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Graph, m_ChkWeather), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Graph, m_ChkShadow), CMyCheck)
        MK_NEXT(offsetof(CDlgSetup_Graph, m_ChkRoleName), CMyCheck)
    }
};

TEST_CLASS(ClientDlgSetupGraphHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgSetupGraphProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgSetup_Graph) == RoundUp(o, __alignof(CDlgSetup_Graph)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgSetup_Graph, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgSetup_Graph, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
