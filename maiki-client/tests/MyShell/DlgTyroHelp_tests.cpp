#include "stdafx.h"
#include "MyShell.h"
#include "DlgTyroHelp.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CDialog, CDlgTyroHelp>::value, "");
static_assert(std::is_polymorphic<CDlgTyroHelp>::value, "");
static_assert(!std::is_polymorphic<CDlgTyroHelpMgr>::value, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTyroHelpProbe
{
    static_assert(CDlgTyroHelp::IDD == 459, "");

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTyroHelp, m_bShow), BOOL)
        MK_NEXT(offsetof(CDlgTyroHelp, m_Pnt), CPoint)
        MK_NEXT(offsetof(CDlgTyroHelp, m_bPending), BOOL)
        MK_NEXT(offsetof(CDlgTyroHelp, m_dwData), DWORD)
        MK_NEXT(offsetof(CDlgTyroHelp, m_nCorner), int)
        MK_NEXT(offsetof(CDlgTyroHelp, m_dwData78), DWORD)
        MK_NEXT(offsetof(CDlgTyroHelp, m_dwBeginTime), DWORD)
        MK_NEXT(offsetof(CDlgTyroHelp, m_idHelp), OBJID)
        MK_NEXT(offsetof(CDlgTyroHelp, m_dwTime), DWORD)
        MK_NEXT(offsetof(CDlgTyroHelp, m_nTextOffsetX), int)
        MK_NEXT(offsetof(CDlgTyroHelp, m_nOffsetY), int)
        MK_NEXT(offsetof(CDlgTyroHelp, m_rcWnd), CRect)
        MK_NEXT(offsetof(CDlgTyroHelp, m_rcClose), CRect)
        MK_NEXT(offsetof(CDlgTyroHelp, m_rcSketch), CRect)
        MK_NEXT(offsetof(CDlgTyroHelp, m_rcText), CRect)
        MK_NEXT(offsetof(CDlgTyroHelp, m_bNoShow), bool)
        MK_NEXT(offsetof(CDlgTyroHelp, m_BtnSketch), CMyButton)
        MK_NEXT(offsetof(CDlgTyroHelp, m_StaText), CMyStatic)
        MK_NEXT(offsetof(CDlgTyroHelp, m_BtnClose), CMyButton)
    }

    static void CheckMgr()
    {
        Assert::IsTrue(offsetof(CDlgTyroHelpMgr, m_deqTyroHelp) == 0);
        Assert::IsTrue(sizeof(CDlgTyroHelpMgr) == sizeof(std::deque<CDlgTyroHelp*>));
    }
};

TEST_CLASS(ClientDlgTyroHelpHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CDialog);
        DlgTyroHelpProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgTyroHelp) == RoundUp(o, __alignof(CDlgTyroHelp)));
    }
    TEST_METHOD(TheManagerIsItsDeque)
    {
        DlgTyroHelpProbe::CheckMgr();
    }
};
