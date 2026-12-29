#include "CppUnitTest.h"
#include <windows.h>
#include <cstddef>
#include "SynStone.h"
#include "roleview_fakes.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct SynStoneProbe
{
    static int Dir(CSynStone* p) { return p->m_nDir; }
    static int Look(CSynStone* p) { return p->m_nLook; }
    static int Amount(CSynStone* p) { return p->m_nAmount; }
    static I3DSimpleObj* Obj(CSynStone* p) { return p->m_obj3DSimpleObj.p; }
    static size_t OffName() { return offsetof(CSynStone, m_szName); }
    static size_t OffObj() { return offsetof(CSynStone, m_obj3DSimpleObj); }
    static size_t OffAmount() { return offsetof(CSynStone, m_nAmount); }
    static size_t OffVar() { return offsetof(CSynStone, m_nVarSet); }
    static size_t OffLook() { return offsetof(CSynStone, m_nLookSet); }
    static size_t OffMaxLife() { return offsetof(CSynStone, m_i64MaxLife); }
    static size_t OffLife() { return offsetof(CSynStone, m_i64Life); }
};

static_assert(sizeof(CSynStone) == 0x238, "");
static_assert(_VAR_MAX_LIFE == 14 && _VAR_LIFE == 15, "");

TEST_CLASS(RoleViewSynStone)
{
public:
    TEST_METHOD(TheStoneWithoutALook)
    {
        Fakes::Reset();
        Assert::IsTrue(SynStoneProbe::OffName() == 0x0C && SynStoneProbe::OffObj() == 0x20 && SynStoneProbe::OffAmount() == 0x24);
        Assert::IsTrue(SynStoneProbe::OffVar() == 0x28 && SynStoneProbe::OffLook() == 0x128 && SynStoneProbe::OffMaxLife() == 0x228 && SynStoneProbe::OffLife() == 0x230);
        IRoleView* pView = RoleViewCreate(_ROLE_VIEW_SYNSTONE);
        Assert::IsNotNull(pView);
        CSynStone* p = static_cast<CSynStone*>(pView);
        Assert::IsTrue(SynStoneProbe::Look(p) == 0 && SynStoneProbe::Dir(p) == -1 && SynStoneProbe::Obj(p) == NULL);
        Assert::IsFalse(pView->SetVariable(_VAR_HAIR, 1) != 0);
        Assert::IsFalse(pView->SetVariable(_VAR_DIR, 1) != 0);
        Assert::IsFalse(pView->SetVariable(16, 1) != 0);
        Assert::IsFalse(pView->SetVariable(_VAR_BLEND, 1) != 0);
        Assert::AreEqual(5, pView->SetAction(100));
        Assert::AreEqual(0xFFFFFFFFu, (unsigned) pView->GetVariable(_VAR_LOOK));
        Assert::AreEqual(0u, (unsigned) pView->GetVariable(_VAR_DIR));
        Assert::IsTrue(pView->SetVariable(_VAR_ROTATEX, 30) != 0);
        Assert::IsNotNull(SynStoneProbe::Obj(p));
        pView->SetPos(1.0f, 2.0f, 3.0f, 0, 1.0f);
        pView->SetLightOffset(2, 0, 0, 0, 1, 1, 1, 1);
        pView->SetRGBA(1, 1, 1, 1);
        pView->AddKindEffect("body", "x");
        pView->AddPartEffect(_ROLE_PART_BODY, "x");
        Assert::AreEqual(0u, (unsigned) pView->Release());
    }

    TEST_METHOD(TheLookAndTheLives)
    {
        Fakes::Reset();
        NpcTypeInfo info;
        memset(&info, 0, sizeof(info));
        strcpy_s(info.szNpcName, "stone");
        info.idSimpleObj = 5;
        Fakes::g_pNpc = &info;
        Fakes::IniSet("NpcType12", "Amount", 3);
        Fakes::IniSet("NpcType12", "Var0", 100);    Fakes::IniSet("NpcType12", "Look0", 101);
        Fakes::IniSet("NpcType12", "Var1", 50);     Fakes::IniSet("NpcType12", "Look1", 202);
        Fakes::IniSet("NpcType12", "Var2", 20);     Fakes::IniSet("NpcType12", "Look2", 303);
        IRoleView* pView = RoleViewCreate(_ROLE_VIEW_SYNSTONE);
        CSynStone* p = static_cast<CSynStone*>(pView);
        Assert::IsTrue(pView->SetVariable(_VAR_LOOK, 123) != 0);
        Assert::AreEqual("IniDataGet ini/npcex.ini NpcType12 Amount 1", Fakes::g_log[0].c_str());
        Assert::IsTrue(SynStoneProbe::Amount(p) == 3 && SynStoneProbe::Look(p) == 101 && SynStoneProbe::Dir(p) == 1);
        Assert::IsTrue(pView->SetVariable(_VAR_MAX_LIFE, 1000) != 0);
        Assert::IsTrue(pView->SetVariable(_VAR_LIFE, 100) != 0);
        Assert::IsTrue(SynStoneProbe::Look(p) == 303);
        pView->SetVariable(_VAR_LIFE, 400);
        Assert::IsTrue(SynStoneProbe::Look(p) == 202);
        pView->SetVariable(_VAR_LIFE, 2000);
        Assert::IsTrue(SynStoneProbe::Look(p) == 101);
        pView->SetVariable(_VAR_LIFE, 100);
        pView->SetVariable(_VAR_MAX_LIFE, 0);
        Assert::IsTrue(SynStoneProbe::Look(p) == 101);
        pView->SetVariable(_VAR_MAX_LIFE, 100000000);
        pView->SetVariable(_VAR_LIFE, 50000000);
        Assert::IsTrue(SynStoneProbe::Look(p) == 202);
        pView->Release();
    }
};
