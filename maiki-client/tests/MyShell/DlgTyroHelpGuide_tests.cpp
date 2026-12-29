#include "stdafx.h"
#include "MyShell.h"
#include "DlgTyroHelpGuide.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CDialog, CDlgTyroHelpGuide>::value, "");
static_assert(std::is_polymorphic<CDlgTyroHelpGuide>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTyroHelpGuideProbe
{
    static_assert(CDlgTyroHelpGuide::IDD == 457, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTyroHelpGuide, m_bShow), BOOL)
        MK_NEXT(offsetof(CDlgTyroHelpGuide, m_Pnt), CPoint)
        MK_NEXT(offsetof(CDlgTyroHelpGuide, m_pGuideInfo), MonsterGuideInfo*)
        MK_NEXT(offsetof(CDlgTyroHelpGuide, m_dwData70), DWORD)
        MK_NEXT(offsetof(CDlgTyroHelpGuide, m_idHelp), OBJID)
        MK_NEXT(offsetof(CDlgTyroHelpGuide, m_BtnClose), CMyButton)
        MK_NEXT(offsetof(CDlgTyroHelpGuide, m_StaText), CMyStatic)
    }
};

TEST_CLASS(ClientDlgTyroHelpGuideHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CDialog);
        DlgTyroHelpGuideProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgTyroHelpGuide) == RoundUp(o, __alignof(CDlgTyroHelpGuide)));
    }
};
