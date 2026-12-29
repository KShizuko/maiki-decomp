#include "CppUnitTest.h"
#include <windows.h>
#include <cstddef>
#include "3DTaskNpc.h"
#include "roleview_fakes.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct TaskNpcProbe
{
    static int Dir(C3DTaskNpc* p) { return p->m_nDir; }
    static BOOL Hit(C3DTaskNpc* p) { return p->m_bHit; }
    static int Asb(C3DTaskNpc* p) { return p->m_nAsb; }
    static int Adb(C3DTaskNpc* p) { return p->m_nAdb; }
    static BOOL FixDir(C3DTaskNpc* p) { return p->m_bFixDir; }
    static DWORD BlazeTime(C3DTaskNpc* p) { return p->m_dwBlazeTime; }
    static DWORD Timer(C3DTaskNpc* p) { return p->m_dwTimer; }
    static OBJID Current(C3DTaskNpc* p) { return p->m_idCurrentMotion; }
    static void SetCurrent(C3DTaskNpc* p, OBJID id) { p->m_idCurrentMotion = id; }
    static I3DSimpleObj* Obj(C3DTaskNpc* p) { return p->m_obj3DSimpleObj.p; }
    static size_t OffName() { return offsetof(C3DTaskNpc, m_szName); }
    static size_t OffTimer() { return offsetof(C3DTaskNpc, m_dwTimer); }
    static size_t OffFixDir() { return offsetof(C3DTaskNpc, m_bFixDir); }
    static size_t OffHit() { return offsetof(C3DTaskNpc, m_bHit); }
    static size_t OffObj() { return offsetof(C3DTaskNpc, m_obj3DSimpleObj); }
};

static_assert(sizeof(C3DTaskNpc) == 0x4C, "");
static_assert(sizeof(CSimpleObjPtr) == 4, "");
static_assert(_VAR_DIR == 12 && _VAR_DIRECT_DIR == 13, "");

namespace
{
    NpcTypeInfo s_info;
    void FillInfo(const char* pszEffect)
    {
        memset(&s_info, 0, sizeof(s_info));
        strcpy_s(s_info.szNpcName, "npc");
        strcpy_s(s_info.szEffectIndex, pszEffect);
        s_info.idSimpleObj = 5; s_info.idMotionStandBy = 6; s_info.idMotionBlaze = 7; s_info.idMotionRest = 8;
        s_info.idMotionBlaze1 = 100; s_info.idMotionBlaze2 = 101;
        Fakes::g_pNpc = &s_info;
    }
}

TEST_CLASS(RoleView3DTaskNpc)
{
public:
    TEST_METHOD(TheTaskNpcWithoutALook)
    {
        Fakes::Reset();
        Assert::IsTrue(TaskNpcProbe::OffName() == 0x20 && TaskNpcProbe::OffTimer() == 0x30 && TaskNpcProbe::OffFixDir() == 0x40 && TaskNpcProbe::OffHit() == 0x44 && TaskNpcProbe::OffObj() == 0x48);
        IRoleView* pView = RoleViewCreate(_ROLE_VIEW_TASKNPC);
        Assert::IsNotNull(pView);
        C3DTaskNpc* p = static_cast<C3DTaskNpc*>(pView);
        Assert::IsTrue(TaskNpcProbe::Dir(p) == -1 && TaskNpcProbe::Hit(p) == FALSE && TaskNpcProbe::Asb(p) == 5 && TaskNpcProbe::Adb(p) == 6 && TaskNpcProbe::BlazeTime(p) == 0 && TaskNpcProbe::Obj(p) == NULL);
        Assert::IsTrue(pView->SetVariable(_VAR_DIR, 2) != 0 && TaskNpcProbe::Dir(p) == 2);
        Assert::IsTrue(pView->SetVariable(_VAR_DIRECT_DIR, 5) != 0 && TaskNpcProbe::Dir(p) == 5);
        Assert::IsTrue(pView->SetVariable(_VAR_DIR, 3) != 0 && TaskNpcProbe::Dir(p) == 3);
        Assert::IsFalse(pView->SetVariable(_VAR_HAIR, 1) != 0);
        Assert::IsFalse(pView->SetVariable(14, 1) != 0);
        Assert::IsFalse(pView->SetVariable(_VAR_BLEND, 1) != 0);
        Assert::AreEqual(3u, (unsigned) pView->GetVariable(_VAR_LOOK));
        Assert::AreEqual(3u, (unsigned) pView->GetVariable(_VAR_DIR));
        Assert::AreEqual(0u, (unsigned) pView->GetVariable(_VAR_DIRECT_DIR));
        Assert::AreEqual(10, pView->SetAction(320));
        Assert::IsNull(TaskNpcProbe::Obj(p));
        Assert::IsTrue(pView->SetVariable(_VAR_ROTATEX, 30) != 0);
        Assert::IsNotNull(TaskNpcProbe::Obj(p));
        pView->SetPos(1.0f, 2.0f, 3.0f, 0, 1.0f);
        pView->SetLightOffset(2, 0, 0, 0, 1, 1, 1, 1);
        pView->SetRGBA(1, 1, 1, 1);
        pView->AddKindEffect("body", "x");
        pView->AddPartEffect(_ROLE_PART_BODY, "x");
        Assert::IsTrue(pView->HitTest(0, 0, 0, 0) != 0 && TaskNpcProbe::Hit(p) == TRUE);
        Assert::AreEqual(0u, (unsigned) pView->Release());
    }

    TEST_METHOD(TheLookFromTheRecord)
    {
        Fakes::Reset();
        FillInfo("sparks");
        IRoleView* pView = RoleViewCreate(_ROLE_VIEW_TASKNPC);
        C3DTaskNpc* p = static_cast<C3DTaskNpc*>(pView);
        pView->SetVariable(_VAR_LOOK, 1234);
        Assert::IsTrue(Fakes::Has("GetNpcTypeInfo 123"));
        Assert::IsTrue(TaskNpcProbe::Dir(p) == 4 && TaskNpcProbe::Current(p) == 6 && TaskNpcProbe::Timer(p) == 0);
        Assert::IsTrue(TaskNpcProbe::Asb(p) == 5 && TaskNpcProbe::Adb(p) == 6 && TaskNpcProbe::FixDir(p) == FALSE);
        bool bEffect = false, bCreate = false;
        for (size_t i = 0; i < Fakes::g_log.size(); i++)
        {
            if (Fakes::g_log[i].find("AddEffect sparks") != std::string::npos)
                bEffect = true;
            if (Fakes::g_log[i].find("Create 5") != std::string::npos)
                bCreate = true;
        }
        Assert::IsTrue(!bEffect && bCreate);
        pView->Release();
        Fakes::Reset();
        FillInfo("none");
        pView = RoleViewCreate(_ROLE_VIEW_TASKNPC);
        pView->SetVariable(_VAR_LOOK, 1234);
        for (size_t i = 0; i < Fakes::g_log.size(); i++)
            Assert::IsTrue(Fakes::g_log[i].find("AddEffect") == std::string::npos);
        pView->Release();
    }

    TEST_METHOD(TheTwoIfNotsAndTheirTexts)
    {
        Fakes::Reset();
        IRoleView* pView = RoleViewCreate(_ROLE_VIEW_TASKNPC);
        C3DTaskNpc* p = static_cast<C3DTaskNpc*>(pView);
        pView->SetVariable(_VAR_LOOK, 1234);
        Assert::AreEqual(1, Fakes::Count("LogMsg"));
        Assert::IsTrue(TaskNpcProbe::Obj(p) == NULL);
        Fakes::g_log.clear();
        FillInfo("none");
        Fakes::g_bCreate = FALSE;
        TaskNpcProbe::SetCurrent(p, 99);
        pView->SetVariable(_VAR_LOOK, 1234);
        Assert::AreEqual(1, Fakes::Count("LogMsg"));
        Assert::IsTrue(TaskNpcProbe::Current(p) == 99);
        pView->Release();
    }

    TEST_METHOD(DrawTheBlazeAndTheMotions)
    {
        Fakes::Reset();
        FillInfo("none");
        IRoleView* pView = RoleViewCreate(_ROLE_VIEW_TASKNPC);
        C3DTaskNpc* p = static_cast<C3DTaskNpc*>(pView);
        pView->SetVariable(_VAR_LOOK, 1234);
        Fakes::g_log.clear();
        Assert::IsTrue(pView->Draw(1, 2) != 0);
        Assert::IsTrue(Fakes::Has("RandGet 30"));
        Assert::IsTrue(TaskNpcProbe::Current(p) == 6 && TaskNpcProbe::Timer(p) == Fakes::g_dwTime);
        Fakes::g_log.clear();
        Fakes::g_dwTime = 2000000;
        pView->HitTest(0, 0, 0, 0);
        pView->Draw(1, 2);
        Assert::IsTrue(TaskNpcProbe::Current(p) == 7 && TaskNpcProbe::BlazeTime(p) == 2000000 && TaskNpcProbe::Hit(p) == FALSE);
        Assert::AreEqual("Get3DMotion body 7", Fakes::g_log[1].c_str());
        Fakes::g_log.clear();
        Fakes::g_dwTime += 66;
        pView->Draw(1, 2);
        bool bFrame = false, bDraw = false;
        for (size_t i = 0; i < Fakes::g_log.size(); i++)
        {
            if (Fakes::g_log[i].find("SetFrame 2") != std::string::npos)
                bFrame = true;
            if (Fakes::g_log[i].find("Draw2BG 1 2 5 6") != std::string::npos)
                bDraw = true;
        }
        Assert::IsTrue(bFrame && bDraw);
        Fakes::g_log.clear();
        Fakes::g_bAllMotions = FALSE;
        Fakes::g_idMotionOnly = -1;
        Assert::IsFalse(pView->Draw(1, 2) != 0);
        Assert::AreEqual(0, Fakes::Count("LogMsg"));
        Assert::IsTrue(Fakes::g_nMotionMode == 1 && Fakes::g_dwMotionLife == 0);
        pView->Release();
    }
};
