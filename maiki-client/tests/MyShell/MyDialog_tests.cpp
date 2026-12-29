#include "stdafx.h"
#include "MyShell.h"
#include "MyDialog.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <list>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_base_of<CDialog, CMyDialog>::value, "");
static_assert(std::is_polymorphic<CMyDialog>::value, "");
static_assert(std::has_virtual_destructor<CMyDialog>::value, "");
static_assert(CMyDialog::SLIDE_DEFAULT_TIME == 0x12C, "");
static_assert(CMyDialog::SLIDE_IN == 1 && CMyDialog::SLIDE_OUT == 2, "");

static size_t RoundUpMyDialog(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUpMyDialog(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct MyDialogProbe
{
    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CMyDialog, m_ptCursor), CPoint)
        MK_NEXT(offsetof(CMyDialog, m_Pnt), CPoint)
        MK_NEXT(offsetof(CMyDialog, m_ptWnd), CPoint)
        MK_NEXT(offsetof(CMyDialog, m_dwSlideBegin), DWORD)
        MK_NEXT(offsetof(CMyDialog, m_fSlideStep), float)
        MK_NEXT(offsetof(CMyDialog, m_nSlideState), int)
        MK_NEXT(offsetof(CMyDialog, m_nSlideTime), int)
        MK_NEXT(offsetof(CMyDialog, m_nSlideFrom), int)
        MK_NEXT(offsetof(CMyDialog, m_bShow), BOOL)
        MK_NEXT(offsetof(CMyDialog, m_bDrag), BOOL)
        MK_NEXT(offsetof(CMyDialog, m_bDragging), BOOL)
        MK_NEXT(offsetof(CMyDialog, m_ptDragPos), CPoint)
        MK_NEXT(offsetof(CMyDialog, m_nIDD), int)
        MK_NEXT(offsetof(CMyDialog, m_bIniPlaced), BOOL)
        MK_NEXT(offsetof(CMyDialog, m_pParent), CWnd*)
        MK_NEXT(offsetof(CMyDialog, m_bCreated), bool)
        MK_NEXT(offsetof(CMyDialog, m_nCmdShow), int)
        MK_NEXT(offsetof(CMyDialog, m_rcPos), CRect)
        MK_NEXT(offsetof(CMyDialog, m_nCreateMode), int)
        MK_NEXT(offsetof(CMyDialog, m_strBg), std::string)
        MK_NEXT(offsetof(CMyDialog, m_dwSerial), DWORD)
        MK_NEXT(offsetof(CMyDialog, m_bSlideReset), BOOL)
    }
};

TEST_CLASS(ClientMyDialogHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CDialog);
        MyDialogProbe::Check(o);
        Assert::IsTrue(sizeof(CMyDialog) == RoundUpMyDialog(o, __alignof(CMyDialog)));
    }

    TEST_METHOD(TheTopmostWindowIsDrawnLast)
    {
        CMyDialog* pTop = (CMyDialog*) 0x1000;
        CMyDialog* pBelow = (CMyDialog*) 0x2000;
        std::list<CMyDialog*> setDlg;
        CMyDialog::AddDrawn(setDlg, pTop);
        CMyDialog::AddDrawn(setDlg, pBelow);
        Assert::AreEqual((size_t) 2, setDlg.size());
        Assert::IsTrue(setDlg.front() == pBelow);
        Assert::IsTrue(setDlg.back() == pTop);
    }

    TEST_METHOD(TheTaskKeepsItsModeTimeAndMap)
    {
        Assert::IsTrue(offsetof(DLG_TASK, nMode) == 0);
        Assert::IsTrue(offsetof(DLG_TASK, dwTime) == 4);
        Assert::IsTrue(offsetof(DLG_TASK, mapProxy) == 8);
        DLG_TASK task(1, 0x1234);
        Assert::AreEqual(1, task.nMode);
        Assert::IsTrue(task.dwTime == 0x1234);
        Assert::IsTrue(task.mapProxy.empty());
    }
};
