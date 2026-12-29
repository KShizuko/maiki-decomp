#include "CppUnitTest.h"
#include <windows.h>
#include <cstddef>
#include "3DStatuary.h"
#include "roleview_fakes.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(C3DStatuary) == sizeof(C3DRole) + 0x10, "");
static_assert(offsetof(C3DStatuary, m_nActionType) == sizeof(C3DRole) && offsetof(C3DStatuary, m_fScale) == sizeof(C3DRole) + 4 && offsetof(C3DStatuary, m_nFrame) == sizeof(C3DRole) + 8 && offsetof(C3DStatuary, m_nDir) == sizeof(C3DRole) + 0xC, "");
static_assert(_VAR_DIR == 12, "");

TEST_CLASS(RoleView3DStatuary)
{
public:
    TEST_METHOD(TheStatueAndItsOneShotVariables)
    {
        Fakes::Reset();
        IRoleView* pView = RoleViewCreate(_ROLE_VIEW_STATUARY);
        Assert::IsNotNull(pView);
        C3DStatuary* p = static_cast<C3DStatuary*>(pView);
        Assert::IsTrue(p->m_nActionType == -1 && p->m_fScale == -1.0f && p->m_nFrame == -1 && p->m_nDir == -1);
        Assert::IsNotNull(p->m_pRole);
        Fakes::g_log.clear();
        Assert::IsTrue(pView->SetVariable(_VAR_FRAME, 7) != 0 && p->m_nFrame == 7);
        Assert::IsTrue(pView->SetVariable(_VAR_FRAME, 9) != 0 && p->m_nFrame == 7);
        Assert::AreEqual(1, Fakes::Count("role SetFrame"));
        Assert::IsTrue(pView->SetVariable(_VAR_DIR, 3) != 0 && p->m_nDir == 3);
        Assert::IsTrue(pView->SetVariable(_VAR_DIR, 5) != 0 && p->m_nDir == 3);
        Assert::IsTrue(pView->SetVariable(_VAR_ROTATEX, 11) != 0 && p->C3DRole::m_nRotateX == 11);
        Assert::IsTrue(pView->SetVariable(13, 1) != 0);
        Assert::IsTrue(pView->SetVariable(_VAR_RWEAPON, 0) != 0);
        Assert::AreEqual(0u, (unsigned) pView->GetVariable(_VAR_RWEAPON_ID));
        Assert::AreEqual(0u, (unsigned) pView->Release());
    }

    TEST_METHOD(TheFirstActionStays)
    {
        Fakes::Reset();
        Fakes::g_pszSound = "step";
        IRoleView* pView = RoleViewCreate(_ROLE_VIEW_STATUARY);
        C3DStatuary* p = static_cast<C3DStatuary*>(pView);
        p->C3DRole::m_nLook = 3;
        Fakes::g_log.clear();
        Assert::AreEqual(10, pView->SetAction(100, TRUE, TRUE, 5, 6, TRUE, 9));
        Assert::IsTrue(p->m_nActionType == 100 && p->C3DRole::m_nActionType == 100);
        Assert::AreEqual(0, Fakes::Count("GetActionSound"));
        Assert::AreEqual(0, Fakes::Count("GetRolePart3DEffect"));
        pView->SetAction(200, TRUE);
        Assert::IsTrue(p->m_nActionType == 100 && p->C3DRole::m_nActionType == 100);
        pView->Release();
    }

    TEST_METHOD(DrawGoesGreyAndOnTheFirstFrame)
    {
        Fakes::Reset();
        IRoleView* pView = RoleViewCreate(_ROLE_VIEW_STATUARY);
        pView->SetVariable(_VAR_FRAME, 7);
        Fakes::g_log.clear();
        Assert::IsTrue(pView->Draw(1, 2) != 0);
        Assert::AreEqual("role SetARGB 1 0.5 0.5 0.5", Fakes::g_log[0].c_str());
        Assert::AreEqual("role SetFrame 7", Fakes::g_log[1].c_str());
        Assert::AreEqual("role IsPartLoaded body", Fakes::g_log[2].c_str());
        Assert::AreEqual("PrepareModle", Fakes::g_log[3].c_str());
        pView->Release();
    }
};
