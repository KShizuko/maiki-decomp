#include "stdafx.h"
#include "Path.h"
#include "CppUnitTest.h"
#include <cstddef>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(DEQUE_STEP::value_type) == 12, "");
static_assert(offsetof(StepInfo, cStepDir) == 0 && offsetof(StepInfo, posStep) == 4, "");

static CMyPos MakePos(int x, int y)
{
    CMyPos pos = {x, y};
    return pos;
}

TEST_CLASS(PathBodies)
{
public:
    TEST_METHOD(ConstructedPathIsEmptyWithTheDefaults)
    {
        CPath path;
        StepInfo info;
        info.cStepDir = 9;
        Assert::AreEqual(0, path.GetStepAmount());
        Assert::IsFalse(path.GetNextStep(info) != 0);
        Assert::AreEqual(9, (int)info.cStepDir);
        Assert::AreEqual(-1, path.TestNextStep());
        Assert::AreEqual((int) _ASTAR_CLOSE, path.GetSearchMethod());
        Assert::IsFalse(path.IsReachable());
    }

    TEST_METHOD(StepsComeOutInOrderThenFalse)
    {
        CPath path;
        StepInfo info;
        path.AddStep(MakePos(10, 20), 3);
        path.AddStep(MakePos(11, 21), 5);
        path.AddStep(MakePos(12, 22), -2);
        Assert::AreEqual(3, path.GetStepAmount());
        Assert::IsTrue(path.GetNextStep(info) != 0);
        Assert::AreEqual(3, (int)info.cStepDir);
        Assert::AreEqual(10, info.posStep.x);
        Assert::AreEqual(20, info.posStep.y);
        Assert::AreEqual(2, path.GetStepAmount());
        Assert::IsTrue(path.GetNextStep(info) != 0);
        Assert::AreEqual(5, (int)info.cStepDir);
        Assert::AreEqual(21, info.posStep.y);
        Assert::IsTrue(path.GetNextStep(info) != 0);
        Assert::AreEqual(-2, (int)info.cStepDir);
        Assert::IsFalse(path.GetNextStep(info) != 0);
        Assert::AreEqual(0, path.GetStepAmount());
    }

    TEST_METHOD(GetNextStepKeepPeeks)
    {
        CPath path;
        StepInfo info;
        path.AddStep(MakePos(7, 8), 4);
        Assert::IsTrue(path.GetNextStep(info, TRUE) != 0);
        Assert::AreEqual(4, (int)info.cStepDir);
        Assert::AreEqual(7, info.posStep.x);
        Assert::AreEqual(1, path.GetStepAmount());
        Assert::IsTrue(path.GetNextStep(info, FALSE) != 0);
        Assert::AreEqual(0, path.GetStepAmount());
    }

    TEST_METHOD(CopyStepInsertsAtTheFront)
    {
        CPath path;
        path.AddStep(MakePos(1, 1), 1);
        path.AddStep(MakePos(2, 2), 2);
        DEQUE_STEP setStep;
        StepInfo old;
        old.cStepDir = 7;
        old.posStep = MakePos(9, 9);
        setStep.push_back(old);
        path.CopyStep(setStep);
        Assert::AreEqual((size_t)3, setStep.size());
        Assert::AreEqual(1, (int)setStep[0].cStepDir);
        Assert::AreEqual(2, (int)setStep[1].cStepDir);
        Assert::AreEqual(7, (int)setStep[2].cStepDir);
        Assert::AreEqual(2, path.GetStepAmount());
    }

    TEST_METHOD(TestNextStepPeeksSigned)
    {
        CPath path;
        path.AddStep(MakePos(0, 0), 11);
        Assert::AreEqual(3, path.TestNextStep());
        Assert::AreEqual(1, path.GetStepAmount());
        path.ClearStep();
        path.AddStep(MakePos(0, 0), -3);
        Assert::AreEqual(-3, path.TestNextStep());
    }

    TEST_METHOD(GetStepDirReadsByIndex)
    {
        CPath path;
        Assert::AreEqual(-1, (int)path.GetStepDir(0));
        path.AddStep(MakePos(0, 0), 4);
        path.AddStep(MakePos(0, 0), 6);
        Assert::AreEqual(4, (int)path.GetStepDir(0));
        Assert::AreEqual(6, (int)path.GetStepDir(1));
        Assert::AreEqual(-1, (int)path.GetStepDir(3));
        Assert::AreEqual(-1, (int)path.GetStepDir(-1));
        Assert::AreEqual(2, path.GetStepAmount());
    }

    TEST_METHOD(ClearStepAndTheFields)
    {
        CPath path;
        StepInfo info;
        path.AddStep(MakePos(0, 0), 1); path.AddStep(MakePos(0, 0), 2);
        path.ClearStep();
        Assert::AreEqual(0, path.GetStepAmount());
        Assert::IsFalse(path.GetNextStep(info) != 0);
        path.SetSearchMethod(_ASTAR_LEAVE);
        Assert::AreEqual((int) _ASTAR_LEAVE, path.GetSearchMethod());
        path.SetReachable(true);
        Assert::IsTrue(path.IsReachable());
        path.SetPlayer(NULL);
    }
};
