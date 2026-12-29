#include "CppUnitTest.h"
#include <windows.h>
#include <cstddef>
#include "3DTarget.h"
#include "roleview_fakes.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct TargetProbe
{
    static int Dir(C3DTarget* p) { return p->m_nDir; }
    static BOOL Hit(C3DTarget* p) { return p->m_bHit; }
    static int FrameAmount(C3DTarget* p) { return p->m_nFrameAmount; }
    static I3DSimpleObj* Obj(C3DTarget* p) { return p->m_p3DSimpleObj; }
    static size_t OffObj() { return offsetof(C3DTarget, m_p3DSimpleObj); }
    static size_t OffTimer() { return offsetof(C3DTarget, m_dwTimer); }
    static size_t OffName() { return offsetof(C3DTarget, m_szName); }
    static const char* Name(C3DTarget* p) { return p->m_szName; }
};

static_assert(sizeof(C3DTarget) == 0x3C, "");

TEST_CLASS(RoleView3DTarget)
{
public:
    TEST_METHOD(TheTargetWithoutALook)
    {
        Fakes::Reset();
        Assert::IsTrue(TargetProbe::OffName() == 0x1C && TargetProbe::OffObj() == 0x2C && TargetProbe::OffTimer() == 0x34);
        IRoleView* pView = RoleViewCreate(_ROLE_VIEW_TARGET);
        Assert::IsNotNull(pView);
        C3DTarget* p = static_cast<C3DTarget*>(pView);
        Assert::IsTrue(TargetProbe::Dir(p) == -1 && TargetProbe::Hit(p) == FALSE && TargetProbe::FrameAmount(p) == 1 && TargetProbe::Obj(p) == NULL);
        Assert::IsTrue(pView->SetVariable(_VAR_DIR, 2) != 0 && TargetProbe::Dir(p) == 2);
        Assert::IsTrue(pView->SetVariable(_VAR_DIR, 4) != 0 && TargetProbe::Dir(p) == 2);
        Assert::IsFalse(pView->SetVariable(_VAR_HAIR, 1) != 0);
        Assert::IsFalse(pView->SetVariable(_VAR_BLEND, 1) != 0);
        Assert::IsNull(TargetProbe::Obj(p));
        Assert::IsTrue(pView->SetVariable(_VAR_ROTATEX, 30) != 0);
        Assert::IsNotNull(TargetProbe::Obj(p));
        Assert::IsTrue(Fakes::Has("Simple3DObjCreate 0"));
        Assert::AreEqual(10, pView->SetAction(100));
        Assert::IsTrue(TargetProbe::Hit(p) == FALSE);
        Assert::AreEqual(10, pView->SetAction(320));
        Assert::IsTrue(TargetProbe::Hit(p) == TRUE);
        pView->SetPos(1.9f, 2.9f, 3.9f, 0, 1.5f);
        pView->SetLightOffset(2, 1, 2, 3, 1, 1, 1, 1);
        pView->SetRGBA(1, 1, 1, 1);
        pView->AddKindEffect("body", "x");
        pView->AddPartEffect(_ROLE_PART_BODY, "x");
        Assert::AreEqual(0u, (unsigned) pView->GetVariable(_VAR_RWEAPON_ID));
        Assert::AreEqual(0, Fakes::Count("role AddEffect"));
        char szLine[64];
        sprintf_s(szLine, "SetPos 1 2 3 %d 1.5", -45*2-45);
        bool bFound = false;
        for (size_t i = 0; i < Fakes::g_log.size(); i++)
            if (Fakes::g_log[i].find(szLine) != std::string::npos)
                bFound = true;
        Assert::IsTrue(bFound);
        Assert::AreEqual(0u, (unsigned) pView->Release());
    }

    TEST_METHOD(TheLookAndTheHit)
    {
        Fakes::Reset();
        NpcTypeInfo info;
        memset(&info, 0, sizeof(info));
        strcpy_s(info.szNpcName, "target");
        info.idSimpleObj = 5; info.idMotionStandBy = 6; info.idMotionBlaze = 7;
        Fakes::g_pNpc = &info;
        IRoleView* pView = RoleViewCreate(_ROLE_VIEW_TARGET);
        C3DTarget* p = static_cast<C3DTarget*>(pView);
        Assert::IsTrue(pView->SetVariable(_VAR_LOOK, 1234) != 0);
        Assert::IsTrue(Fakes::Has("GetNpcTypeInfo 123"));
        Assert::AreEqual("target", TargetProbe::Name(p));
        Assert::IsTrue(TargetProbe::Dir(p) == 4);
        Assert::AreEqual(1, Fakes::Count("Simple3DObjCreate"));
        Fakes::g_log.clear();
        Fakes::g_dwTime += 33;
        Assert::IsTrue(pView->Draw(1, 2) != 0);
        Assert::IsTrue(Fakes::Has("Get3DMotion body 6"));
        Fakes::g_log.clear();
        pView->SetAction(320);
        Fakes::g_dwTime += 66;
        pView->Draw(1, 2);
        Assert::AreEqual("Get3DMotion body 7", Fakes::g_log[0].c_str());
        Assert::AreEqual(10, TargetProbe::FrameAmount(p));
        Assert::IsTrue(TargetProbe::Hit(p) == FALSE);
        pView->Release();
    }
};
