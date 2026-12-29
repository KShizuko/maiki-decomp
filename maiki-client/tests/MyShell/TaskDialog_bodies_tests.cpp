#include "stdafx.h"
#include "TaskDialog.h"
#include "CppUnitTest.h"
#include <cstddef>
#include <cstring>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static TaskDialogLine* NewLine(int nType, int nIndex, const char* psz)
{
    TaskDialogLine* pLine = new TaskDialogLine;
    memset(pLine, 0, sizeof(*pLine));
    pLine->nType = nType;
    pLine->nIndex = nIndex;
    strcpy(pLine->szStr, psz);
    return pLine;
}

TEST_CLASS(TaskDialogBodies)
{
public:
    TEST_METHOD(ConstructedDialogIsEmpty)
    {
        CTaskDialog dlg;
        Assert::AreEqual(0, dlg.GetLineAmount());
        Assert::IsNull(dlg.GetLineByIndex(0));
        Assert::IsNull(dlg.GetLineByIndex(-1));
    }

    TEST_METHOD(AddLineKeepsOrderAndIgnoresNull)
    {
        CTaskDialog dlg;
        TaskDialogLine* pText = NewLine(_TASKDIALOG_TEXT, 0, "Hello");
        TaskDialogLine* pLink = NewLine(_TASKDIALOG_LINK, 1, "Yes");
        dlg.AddLine(pText);
        dlg.AddLine(NULL);
        dlg.AddLine(pLink);
        Assert::AreEqual(2, dlg.GetLineAmount());
        Assert::IsTrue(dlg.GetLineByIndex(0) == pText);
        Assert::IsTrue(dlg.GetLineByIndex(1) == pLink);
        Assert::IsNull(dlg.GetLineByIndex(2));
        Assert::AreEqual("Yes", dlg.GetLineByIndex(1)->szStr);
    }

    TEST_METHOD(AddLineAfterCreateStartsANewDialog)
    {
        CTaskDialog dlg;
        dlg.AddLine(NewLine(_TASKDIALOG_TEXT, 0, "old"));
        dlg.AddLine(NewLine(_TASKDIALOG_LINK, 1, "old link"));
        dlg.Create();
        TaskDialogLine* pNew = NewLine(_TASKDIALOG_TEXT, 0, "new");
        dlg.AddLine(pNew);
        Assert::AreEqual(1, dlg.GetLineAmount());
        Assert::IsTrue(dlg.GetLineByIndex(0) == pNew);
        dlg.AddLine(NewLine(_TASKDIALOG_LINK, 1, "new link"));
        Assert::AreEqual(2, dlg.GetLineAmount());
    }

    TEST_METHOD(DestroyEmptiesTheDialog)
    {
        CTaskDialog dlg;
        dlg.AddLine(NewLine(_TASKDIALOG_TEXT, 0, "a"));
        dlg.AddLine(NewLine(_TASKDIALOG_PIC, 0, ""));
        dlg.Destroy(-1);
        Assert::AreEqual(0, dlg.GetLineAmount());
        Assert::IsNull(dlg.GetLineByIndex(0));
        dlg.Destroy(-1);
        dlg.AddLine(NewLine(_TASKDIALOG_TEXT, 0, "b"));
        Assert::AreEqual(1, dlg.GetLineAmount());
    }

    TEST_METHOD(DestroyByTypeKeepsTheOtherKind)
    {
        CTaskDialog dlg;
        TaskDialogLine* pA = NewLine(_TASKDIALOG_TEXT, 0, "a");
        TaskDialogLine* p8 = NewLine(8, 0, "eight");
        TaskDialogLine* pB = NewLine(_TASKDIALOG_LINK, 1, "b");
        TaskDialogLine* p8b = NewLine(8, 1, "eight b");
        dlg.AddLine(pA);
        dlg.AddLine(p8);
        dlg.AddLine(pB);
        dlg.AddLine(p8b);
        dlg.Destroy(_TASKDIALOG_TEXT);
        Assert::AreEqual(2, dlg.GetLineAmount());
        Assert::IsTrue(dlg.GetLineByIndex(0) == p8);
        Assert::IsTrue(dlg.GetLineByIndex(1) == p8b);
        TaskDialogLine* pC = NewLine(_TASKDIALOG_TEXT, 0, "c");
        dlg.AddLine(pC);
        dlg.Destroy(8);
        Assert::AreEqual(1, dlg.GetLineAmount());
        Assert::IsTrue(dlg.GetLineByIndex(0) == pC);
        dlg.Destroy(-1);
    }

    TEST_METHOD(AddLineAfterCreateKeepsTheOtherKind)
    {
        CTaskDialog dlg;
        TaskDialogLine* pOld = NewLine(_TASKDIALOG_TEXT, 0, "old");
        dlg.AddLine(pOld);
        dlg.AddLine(NewLine(8, 0, "old eight"));
        dlg.Create();
        TaskDialogLine* p8 = NewLine(8, 0, "new eight");
        dlg.AddLine(p8);
        Assert::AreEqual(2, dlg.GetLineAmount());
        Assert::IsTrue(dlg.GetLineByIndex(0) == pOld);
        Assert::IsTrue(dlg.GetLineByIndex(1) == p8);
        dlg.Destroy(-1);
    }
};
