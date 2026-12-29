#include "stdafx.h"
#include "MyShell.h"
#include "DlgTask.h"
#include "TaskDialog.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(std::is_base_of<CMyDialog, CDlgTask>::value, "");
static_assert(std::is_polymorphic<CDlgTask>::value, "");
static_assert(std::is_same<decltype(&CDlgTask::Show), BOOL (CDlgTask::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTask::IsCaptureKey), BOOL (CDlgTask::*)()>::value, "");
static_assert(std::is_same<decltype(&CDlgTask::OpenTaskDialog), void (CDlgTask::*)(int)>::value, "");
static_assert(CDlgTask::IDD == 173, "");
static_assert(TEXT_LIMIT == 48 && LINK_LIMIT == 36, "");
static_assert(HEADPIC_WIDTH == 90 && HEADPIC_HEIGHT == 90, "");
static_assert(IDC_TASK_EDT_ANSWER == 1093 && IDC_BTN_CLOSE == 1180, "");
static_assert(_TASKDIALOG_TEXT == 0 && _TASKDIALOG_LINK == 1 && _TASKDIALOG_EDIT == 2 && _TASKDIALOG_PIC == 3 && _TASKDIALOG_DEFAULT == 4, "");
static_assert(offsetof(TaskDialogLine, nType) == 0 && offsetof(TaskDialogLine, dwData) == 4 && offsetof(TaskDialogLine, nIndex) == 8 && offsetof(TaskDialogLine, szStr) == 0xC && offsetof(TaskDialogLine, posLine) == 0x10C, "");

static size_t RoundUp(size_t n, size_t a) { return (n + a - 1) / a * a; }

#define MK_NEXT(off, T) o = RoundUp(o, __alignof(T)); Assert::IsTrue((off) == o); o += sizeof(T);

struct DlgTaskProbe
{
    typedef CDlgTask::TaskText Text;
    typedef CDlgTask::TaskLink Link;
    typedef CDlgTask::TaskEdit Edit;

    static void Check(size_t& o)
    {
        MK_NEXT(offsetof(CDlgTask, m_TaskText), Text[8])
        MK_NEXT(offsetof(CDlgTask, m_nTextAmount), int)
        MK_NEXT(offsetof(CDlgTask, m_TaskLink), Link[8])
        MK_NEXT(offsetof(CDlgTask, m_nLinkAmount), int)
        MK_NEXT(offsetof(CDlgTask, m_TaskEdit), Edit)
        MK_NEXT(offsetof(CDlgTask, m_nEditAmount), int)
        MK_NEXT(offsetof(CDlgTask, m_nEditIndex), int)
        MK_NEXT(offsetof(CDlgTask, m_nPicIndex), int)
        MK_NEXT(offsetof(CDlgTask, m_PicPos), CMyPos)
        MK_NEXT(offsetof(CDlgTask, m_PicSize), CMySize)
        MK_NEXT(offsetof(CDlgTask, m_nCloseIndex), int)
        MK_NEXT(offsetof(CDlgTask, m_nDlgHeight), int)
        MK_NEXT(offsetof(CDlgTask, m_bMouseMove), BOOL)
        MK_NEXT(offsetof(CDlgTask, m_btCurLink), BYTE)
        MK_NEXT(offsetof(CDlgTask, m_nAnswerIndex), int)
        MK_NEXT(offsetof(CDlgTask, m_nAnswerAmount), int)
        MK_NEXT(offsetof(CDlgTask, m_DlgRect), CRect)
        MK_NEXT(offsetof(CDlgTask, m_nTalkMode), int)
        MK_NEXT(offsetof(CDlgTask, m_idTalkNpc), OBJID)
        MK_NEXT(offsetof(CDlgTask, m_nEditChange), int)
        MK_NEXT(offsetof(CDlgTask, m_BtnHelp), CMyButton)
        MK_NEXT(offsetof(CDlgTask, m_TaskEdtAnswer), CMyEdit)
        MK_NEXT(offsetof(CDlgTask, m_TaskBtnAnswer), CMyButton)
        MK_NEXT(offsetof(CDlgTask, m_CloseBtn), CMyButton)
    }
};

static_assert(sizeof(DlgTaskProbe::Text) == 0x224, "");
static_assert(offsetof(DlgTaskProbe::Text, nLineIndex) == 0x200 && offsetof(DlgTaskProbe::Text, nLineNum) == 0x220, "");
static_assert(sizeof(DlgTaskProbe::Link) == 0x138, "");
static_assert(offsetof(DlgTaskProbe::Link, Rect) == 0x100 && offsetof(DlgTaskProbe::Link, nLineIndex) == 0x110 && offsetof(DlgTaskProbe::Link, nLineNum) == 0x130 && offsetof(DlgTaskProbe::Link, nIndex) == 0x134, "");
static_assert(sizeof(DlgTaskProbe::Edit) == 0x28 && offsetof(DlgTaskProbe::Edit, dwData) == 0x20 && offsetof(DlgTaskProbe::Edit, nIndex) == 0x24, "");

TEST_CLASS(ClientDlgTaskHeader)
{
public:
    TEST_METHOD(TheMembersSitWhereTheCtorStoresThem)
    {
        size_t o = sizeof(CMyDialog);
        DlgTaskProbe::Check(o);
        Assert::IsTrue(sizeof(CDlgTask) == RoundUp(o, __alignof(CDlgTask)));
    }
    TEST_METHOD(ThePointAndTheShownFlagAreTheBases)
    {
        Assert::IsTrue(offsetof(CDlgTask, m_Pnt) == offsetof(CMyDialog, m_Pnt));
        Assert::IsTrue(offsetof(CDlgTask, m_bShow) == offsetof(CMyDialog, m_bShow));
    }
};
