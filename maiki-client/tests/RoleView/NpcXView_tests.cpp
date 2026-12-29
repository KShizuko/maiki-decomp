#include "CppUnitTest.h"
#include <windows.h>
#include <cstddef>
#include "NpcXView.h"
#include "roleview_fakes.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct NpcXViewProbe
{
    static int Dir(CNpcXView* p) { return p->m_nDir; }
    static NpcXTypeInfo* Info(CNpcXView* p) { return p->m_pInfo; }
    static size_t OffDir() { return offsetof(CNpcXView, m_nDir); }
    static size_t OffInfo() { return offsetof(CNpcXView, m_pInfo); }
};

static_assert(sizeof(CNpcXView) == sizeof(C3DRole) + 8, "");
static_assert(_ROLE_VIEW_NPCX == 10, "");

TEST_CLASS(RoleViewNpcXView)
{
public:
    TEST_METHOD(TheNpcWithoutARecord)
    {
        Assert::IsTrue(NpcXViewProbe::OffDir() == sizeof(C3DRole) && NpcXViewProbe::OffInfo() == sizeof(C3DRole) + 4);
        Fakes::Reset();
        IRoleView* pView = RoleViewCreate(_ROLE_VIEW_NPCX);
        Assert::IsNotNull(pView);
        CNpcXView* p = static_cast<CNpcXView*>(pView);
        Assert::IsTrue(NpcXViewProbe::Dir(p) == -1 && NpcXViewProbe::Info(p) == NULL && p->m_pRole != NULL);
        Assert::IsTrue(pView->SetVariable(_VAR_ROTATEX, 1) != 0 && p->m_nRotateX == 1);
        Assert::IsTrue(pView->SetVariable(16, 1) != 0);
        Fakes::g_log.clear();
        Assert::IsTrue(pView->SetVariable(_VAR_LOOK, 123) != 0);
        Assert::IsTrue(Fakes::Has("GetNpcXTypeInfo 12"));
        Assert::IsTrue(p->m_nLook == 123 && p->m_idArmor == 123000000);
        Assert::IsTrue(pView->SetVariable(_VAR_DIR, 2) != 0 && NpcXViewProbe::Dir(p) == 2 && p->m_nRotateZ == -135);
        pView->SetPos(1.0f, 2.0f, 3.0f, 90, 1.0f);
        Assert::IsTrue(p->m_nRotateZ == 90 && p->m_fPosX == 1.0f);
        Fakes::g_pszSound = "step";
        Fakes::g_log.clear();
        pView->SetAction(200, TRUE, TRUE, 3, 4, FALSE, 9);
        Assert::IsTrue(p->C3DRole::m_nActionType == 200);
        Assert::IsTrue(Fakes::Has("GetActionSound 123 0 200 9"));
        Assert::IsTrue(Fakes::Has("DXPlaySound step 3 4 3000 0 100"));
        Assert::AreEqual(200u, (unsigned) pView->GetVariable(_VAR_ACTION_TYPE));
        pView->SetRGBA(1, 1, 1, 1);
        pView->SetLightOffset(2, 0, 0, 0, 1, 1, 1, 1);
        Assert::IsTrue(p->m_nShadowType == 2);
        Assert::AreEqual(0u, (unsigned) pView->Release());
    }

    TEST_METHOD(TheNpcFromItsRecord)
    {
        Fakes::Reset();
        NpcXTypeInfo info;
        memset(&info, 0, sizeof(info));
        info.bFixDir = TRUE; info.nLook = 3; info.nHead = 4; info.nHair = 5; info.idArmor = 130000; info.idArmet = 112000;
        info.idRWeapon = 410000; info.idLWeapon = 900000; info.idMisc = 200000; info.idMount = 45000;
        Fakes::g_pNpcX = &info;
        IRoleView* pView = RoleViewCreate(_ROLE_VIEW_NPCX);
        CNpcXView* p = static_cast<CNpcXView*>(pView);
        Fakes::g_log.clear();
        Assert::IsTrue(pView->SetVariable(_VAR_LOOK, 7777) != 0);
        Assert::IsTrue(p->m_nLook == 3 && p->m_idArmor == 3130000 && p->m_idHead == 4 && p->m_idRWeapon == 410000 && p->m_idLWeapon == 900000);
        Assert::IsTrue(p->m_idMisc == 3200000 && p->m_idMount == 45000 && p->m_nHair == 5 && p->m_idArmet == 3112000);
        Assert::IsTrue(Fakes::IndexOf("AddPartMesh body armet 3119005") < Fakes::IndexOf("AddPartMesh body armet 3112000"));
        Assert::IsTrue(Fakes::IndexOf("AddPart body v_mount mount 3130000") < Fakes::IndexOf("AddPart r_weapon v_r_weapon body 410000"));
        Assert::IsTrue(Fakes::IndexOf("AddPart l_weapon v_l_weapon body 900000") < Fakes::IndexOf("AddPart misc v_mantle body 3200000"));
        Assert::IsTrue(Fakes::IndexOf("AddPart misc v_mantle body 3200000") < Fakes::IndexOf("AddPart mount none none 45000"));
        Assert::IsTrue(pView->SetVariable(_VAR_DIRECT_DIR, 2) != 0 && NpcXViewProbe::Dir(p) == 2);
        Assert::IsTrue(pView->SetVariable(_VAR_DIRECT_DIR, 4) != 0 && NpcXViewProbe::Dir(p) == 2);
        pView->SetPos(1.0f, 2.0f, 3.0f, 90, 1.0f);
        Assert::IsTrue(p->m_nRotateZ == -135);
        pView->Release();
    }
};
