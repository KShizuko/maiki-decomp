#include "CppUnitTest.h"
#include <windows.h>
#include <cstddef>
#include <type_traits>
#include "roleview_fakes.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(offsetof(C3DRole, m_fPosX) == 0x04 && offsetof(C3DRole, m_nRotateX) == 0x10 && offsetof(C3DRole, m_fScale) == 0x1C, "");
static_assert(offsetof(C3DRole, m_nActionType) == 0x20 && offsetof(C3DRole, m_idArmor) == 0x24 && offsetof(C3DRole, m_idMisc) == 0x38, "");
static_assert(offsetof(C3DRole, m_idArmorType) == 0x3C && offsetof(C3DRole, m_idMiscType) == 0x50, "");
static_assert(offsetof(C3DRole, m_idHead) == 0x54 && offsetof(C3DRole, m_nHair) == 0x58 && offsetof(C3DRole, m_idHeadType) == 0x5C && offsetof(C3DRole, m_nHairType) == 0x60, "");
static_assert(offsetof(C3DRole, m_setBodyEffect) == 0x64, "");
static_assert(offsetof(C3DRole, m_setWeaponEffect) < offsetof(C3DRole, m_setMiscEffect) && offsetof(C3DRole, m_setMiscEffect) < offsetof(C3DRole, m_LightOffset)
    && offsetof(C3DRole, m_LightOffset) < offsetof(C3DRole, m_nShadowType) && offsetof(C3DRole, m_nShadowType) < offsetof(C3DRole, m_nLook)
    && offsetof(C3DRole, m_nLook) < offsetof(C3DRole, m_nLookClone) && offsetof(C3DRole, m_nLookClone) < offsetof(C3DRole, m_a)
    && offsetof(C3DRole, m_b) < offsetof(C3DRole, m_nAsb) && offsetof(C3DRole, m_nAsb) < offsetof(C3DRole, m_nAdb) && offsetof(C3DRole, m_nAdb) < offsetof(C3DRole, m_pRole)
    && offsetof(C3DRole, m_pRole) < offsetof(C3DRole, m_matrix) && offsetof(C3DRole, m_matrix) < offsetof(C3DRole, m_dwData108)
    && offsetof(C3DRole, m_dwData108) < offsetof(C3DRole, m_dwMiscEffectData) && offsetof(C3DRole, m_dwMiscEffectData) < offsetof(C3DRole, m_nEffectHeight)
    && offsetof(C3DRole, m_nEffectHeight) < offsetof(C3DRole, m_pMotionArmor) && offsetof(C3DRole, m_pMotionMisc) < offsetof(C3DRole, m_pEffect), "");
static_assert(offsetof(C3DRole, m_pEffect) + sizeof(void*) == sizeof(C3DRole), "");
static_assert(_VAR_TRANSFORM == 2 && _VAR_FRAME == 8 && _VAR_ROTATEX == 9 && _VAR_HEAD == 24 && _VAR_ROTATEY == 28 && _VAR_MISC == 35 && _VAR_BLEND == 36 && _VAR_MISC_EFFECT_DATA == 40, "");
static_assert(_VAR_RWEAPON_ID == 10 && _VAR_WEAPON_ACTION_DATA == 11 && _VAR_LOOKCLONE == 18 && _VAR_ACTION_DATA == 25 && _VAR_LWEAPON_ID == 30 && _VAR_MOUNT_ID == 34 && _VAR_FRAME_AMOUNT == 38 && _VAR_BODY_LOADED == 39, "");
static_assert(_ROLE_PART_ARMET == 1 && _ROLE_PART_BODY == 3 && _ROLE_PART_RWEAPON == 5 && _ROLE_PART_MISC == 35, "");
static_assert(_ROLE_VIEW_TERRAIN2 == 11, "");
static_assert(sizeof(RoleMiscEffect) > 2 * sizeof(DWORD), "");
static_assert(std::is_same<decltype(&IRoleView::SetPos), void (IRoleView::*)(float, float, float, int, float)>::value, "");
static_assert(std::is_same<decltype(&IRoleView::SetAction), int (IRoleView::*)(int, BOOL, BOOL, int, int, BOOL, DWORD)>::value, "");
static_assert(std::is_same<decltype(&IRoleView::GetVariable), __int64 (IRoleView::*)(int)>::value, "");
static_assert(std::is_same<decltype(&IRoleView::PrepareAction), BOOL (IRoleView::*)(int)>::value, "");

namespace
{
    C3DRole* NewRole()
    {
        Fakes::Reset();
        C3DRole* p = static_cast<C3DRole*>(RoleViewCreate(_ROLE_VIEW_ROLE));
        Fakes::g_log.clear();
        return p;
    }
    void SyncAsked(C3DRole* p)
    {
        p->m_idArmorType = p->m_idArmor; p->m_idArmetType = p->m_idArmet; p->m_idLWeaponType = p->m_idLWeapon; p->m_idRWeaponType = p->m_idRWeapon;
        p->m_idMountType = p->m_idMount; p->m_idMiscType = p->m_idMisc; p->m_idHeadType = p->m_idHead; p->m_nHairType = p->m_nHair;
    }
}

TEST_CLASS(RoleView3DRole)
{
public:
    TEST_METHOD(TheCtorMakesTheSixPartsAndTheTwoObjects)
    {
        Fakes::Reset();
        IRoleView* pView = RoleViewCreate(_ROLE_VIEW_ROLE);
        Assert::IsNotNull(pView);
        C3DRole* p = static_cast<C3DRole*>(pView);
        const char* const szCalls[] = { "I3DRoleCreate", "AddPart body v_mount mount 0", "AddPart armet v_armet body 0", "AddPart r_weapon v_r_weapon body 0",
            "AddPart l_weapon v_l_weapon body 0", "AddPart misc v_mantle body 0", "AddPart mount none none 0", "Game3DEffectCreate (null)" };
        Assert::AreEqual(8u, (unsigned) Fakes::g_log.size());
        for (int i = 0; i < 8; i++)
            Assert::AreEqual(szCalls[i], Fakes::g_log[i].c_str());
        Assert::IsTrue(p->m_nRotateX == -37 && p->m_nRotateY == 0 && p->m_nRotateZ == 0);
        Assert::IsTrue(p->m_fScale == 1.0f && p->m_a == 1.0f && p->m_r == 0.3f && p->m_g == 0.3f && p->m_b == 0.3f);
        Assert::IsTrue(p->m_LightOffset.x == 0 && p->m_LightOffset.y == 0 && p->m_LightOffset.z == -1000.0f && p->m_nShadowType == 2);
        Assert::IsTrue(p->m_nAsb == -1 && p->m_nAdb == -1);
        Assert::IsTrue(p->m_idArmor == 0 && p->m_idArmet == 0 && p->m_idLWeapon == 0 && p->m_idRWeapon == 0 && p->m_idMount == 0 && p->m_idMisc == 0);
        Assert::IsTrue(p->m_idArmorType == 0 && p->m_idArmetType == 0 && p->m_idLWeaponType == 0 && p->m_idRWeaponType == 0 && p->m_idMountType == 0 && p->m_idMiscType == 0);
        Assert::IsTrue(p->m_nLook == 0 && p->m_nHair == 0 && p->m_idHead == 0 && p->m_nLookClone == 0 && p->m_nEffectHeight == 0);
        Assert::IsTrue(p->m_idHeadType == 0 && p->m_nHairType == 0 && p->m_dwData108 == 0 && p->m_dwMiscEffectData == 0);
        Assert::IsTrue(p->m_setBodyEffect.empty() && p->m_setWeaponEffect.empty() && p->m_setMiscEffect.empty());
        Assert::IsTrue(p->m_pMotionArmor == NULL && p->m_pMotionMisc == NULL && p->m_pEffect != NULL);
        Fakes::g_log.clear();
        Assert::AreEqual(0u, (unsigned) pView->Release());
        Assert::AreEqual("effect Release", Fakes::g_log[0].c_str());
        Assert::AreEqual("role Release", Fakes::g_log[1].c_str());
    }

    TEST_METHOD(NoRoleNoParts)
    {
        Fakes::Reset();
        Fakes::g_bNoRole = TRUE;
        IRoleView* pView = RoleViewCreate(_ROLE_VIEW_ROLE);
        Assert::AreEqual(0, Fakes::Count("AddPart"));
        Assert::AreEqual(1, Fakes::Count("Game3DEffectCreate"));
        Assert::IsFalse(pView->Draw(0, 0) != 0);
        Assert::IsFalse(pView->HitTest(0, 0, 0, 0) != 0);
        Assert::AreEqual(0LL, pView->GetVariable(_VAR_BODY_LOADED));
        pView->SetVariable(_VAR_FRAME, 1); pView->SetRGBA(1, 1, 1, 1); pView->AddPartEffect(_ROLE_PART_BODY, "x");
        pView->SetLightOffset(1, 0, 0, 0, 1, 1, 1, 1);
        pView->Release();
    }

    TEST_METHOD(SetVariableFollowsItsTable)
    {
        C3DRole* p = NewRole();
        IRoleView* pView = p;
        for (int i = 10; i <= 23; i++)
            Assert::IsFalse(pView->SetVariable(i, 1) != 0);
        for (int i = 25; i <= 27; i++)
            Assert::IsFalse(pView->SetVariable(i, 1) != 0);
        for (int i = 30; i <= 34; i++)
            Assert::IsFalse(pView->SetVariable(i, 1) != 0);
        for (int i = 37; i <= 39; i++)
            Assert::IsFalse(pView->SetVariable(i, 1) != 0);
        Assert::IsFalse(pView->SetVariable(41, 1) != 0);
        Assert::IsFalse(pView->SetVariable(-1, 1) != 0);
        Assert::IsTrue(pView->SetVariable(_VAR_ROTATEX, 11) != 0 && p->m_nRotateX == 11);
        Assert::IsTrue(pView->SetVariable(_VAR_ROTATEY, 22) != 0 && p->m_nRotateY == 22);
        Assert::IsTrue(pView->SetVariable(_VAR_EFFECT_HEIGHT, 33) != 0 && p->m_nEffectHeight == 33);
        Assert::IsTrue(pView->SetVariable(_VAR_MISC_EFFECT_DATA, 44) != 0 && p->m_dwMiscEffectData == 44);
        Assert::IsTrue(pView->SetVariable(_VAR_BLEND, (6 << 16) | 5) != 0 && p->m_nAsb == 5 && p->m_nAdb == 6);
        Assert::IsTrue(pView->SetVariable(_VAR_FRAME, 7) != 0 && Fakes::Has("role SetFrame 7"));
        Fakes::g_log.clear();
        Assert::IsTrue(pView->SetVariable(_VAR_RWEAPON, 410000) != 0 && p->m_idRWeaponType == 410000 && p->m_idRWeapon == 0);
        Assert::IsTrue(pView->SetVariable(_VAR_LWEAPON, 900000) != 0 && p->m_idLWeaponType == 900000 && p->m_idLWeapon == 0);
        Assert::IsTrue(pView->SetVariable(_VAR_MOUNT, 45000) != 0 && p->m_idMountType == 45000 && p->m_idMount == 0);
        Assert::IsTrue(pView->SetVariable(_VAR_MISC, 200007) != 0 && p->m_idMiscType == 200007 && p->m_idMisc == 0);
        Assert::IsTrue(pView->SetVariable(_VAR_ARMET, 112000) != 0 && p->m_idArmetType == 112000 && p->m_idArmet == 0);
        Assert::IsTrue(pView->SetVariable(_VAR_ARMOR, 130005) != 0 && p->m_idArmorType == 130005 && p->m_idArmor == 0);
        Assert::AreEqual(0u, (unsigned) Fakes::g_log.size());
        Assert::IsTrue(pView->SetVariable(_VAR_LOOK, 7) != 0 && p->m_nLook == 7 && p->m_idArmor == 7000000 && p->m_idArmorType == 7000000);
        Assert::IsTrue(pView->SetVariable(_VAR_HAIR, 3) != 0 && p->m_nHair == 3 && p->m_idArmet == 7119003 && p->m_nHairType == 3 && p->m_idArmetType == 7119003);
        Assert::IsTrue(pView->SetVariable(_VAR_HEAD, 4) != 0 && p->m_idHead == 4 && p->m_idHeadType == 4);
        Assert::IsTrue(pView->SetVariable(_VAR_HAIR, 5) != 0 && p->m_nHair == 3 && p->m_nHairType == 5);
        Assert::IsTrue(pView->SetVariable(_VAR_HEAD, 6) != 0 && p->m_idHead == 6 && p->m_idHeadType == 4);
        Assert::IsTrue(pView->SetVariable(_VAR_TRANSFORM, 9) != 0 && p->m_nLook == 9 && p->m_idArmor == 9000000 && p->m_idArmet == 9119003);
        Assert::IsTrue(p->m_idRWeaponType == 0 && p->m_idLWeaponType == 0 && p->m_idMountType == 0 && p->m_idMiscType == 0);
        pView->Release();
    }

    TEST_METHOD(GetVariableFollowsItsTable)
    {
        C3DRole* p = NewRole();
        IRoleView* pView = p;
        p->m_nActionType = 100;
        p->m_nLook = 3; p->m_idRWeapon = 410123; p->m_idLWeapon = 900000; p->m_idArmet = 3112000; p->m_idArmor = 3130000; p->m_idMisc = 3200007; p->m_idMount = 45000; p->m_nLookClone = 21;
        Assert::AreEqual(3LL, pView->GetVariable(_VAR_LOOK));
        Assert::AreEqual(410123LL, pView->GetVariable(_VAR_RWEAPON_ID));
        Assert::AreEqual(900000LL, pView->GetVariable(_VAR_LWEAPON_ID));
        Assert::AreEqual(3112000LL, pView->GetVariable(_VAR_ARMET_ID));
        Assert::AreEqual(130000LL, pView->GetVariable(_VAR_ARMOR_ID));
        Assert::AreEqual(200007LL, pView->GetVariable(_VAR_MISC_ID));
        Assert::AreEqual(45000LL, pView->GetVariable(_VAR_MOUNT_ID));
        Assert::AreEqual(21LL, pView->GetVariable(_VAR_LOOKCLONE));
        Assert::AreEqual(100LL, pView->GetVariable(_VAR_ACTION_TYPE));
        Assert::AreEqual(741LL, pView->GetVariable(_VAR_WEAPON_ACTION_DATA));
        Assert::AreEqual(45LL*1000000000 + 3000000 + 741000 + 100, pView->GetVariable(_VAR_ACTION_DATA));
        p->m_nActionType = -1;
        Assert::AreEqual(-1LL, pView->GetVariable(_VAR_ACTION_TYPE));
        Assert::AreEqual(45LL*1000000000 + 3000000 + 741000 - 1, pView->GetVariable(_VAR_ACTION_DATA));
        Assert::AreEqual(0LL, pView->GetVariable(_VAR_FRAME_AMOUNT));
        Fakes::g_log.clear();
        Assert::AreEqual(1LL, pView->GetVariable(_VAR_BODY_LOADED));
        Assert::AreEqual("role IsPartLoaded body", Fakes::g_log[0].c_str());
        Assert::AreEqual(0LL, pView->GetVariable(26));
        Assert::AreEqual(0LL, pView->GetVariable(40));
        Assert::AreEqual(0LL, pView->GetVariable(-1));
        pView->Release();
    }

    TEST_METHOD(TheArmorIsAPartTheArmetAMesh)
    {
        C3DRole* p = NewRole();
        p->m_nLook = 3; p->m_idHead = 5; p->m_idArmet = 3112000;
        p->SetArmor(190007);
        Assert::AreEqual("DelPart body", Fakes::g_log[0].c_str());
        Assert::AreEqual("AddPart body v_mount mount 3190000", Fakes::g_log[1].c_str());
        Assert::AreEqual("AddPartMesh body head 5", Fakes::g_log[2].c_str());
        Assert::AreEqual("AddPartMesh body armet 3112000", Fakes::g_log[3].c_str());
        Assert::IsTrue(p->m_idArmor == 3190000);
        Fakes::g_log.clear();
        Fakes::g_bAddPart = FALSE;
        p->SetArmor(130000);
        Assert::IsTrue(p->m_idArmor == 0);
        Assert::AreEqual(0, Fakes::Count("AddPartMesh"));
        p->m_nLook = 0; p->m_idHead = 0; p->m_idArmet = 0;
        ((IRoleView*) p)->Release();
    }


    TEST_METHOD(TheArmetCases)
    {
        C3DRole* p = NewRole();
        p->m_nLook = 3;
        p->SetArmet(112345);
        Assert::AreEqual("ReplacePartMesh body armet 0", Fakes::g_log[0].c_str());
        Assert::AreEqual("AddPartMesh body armet 3112340", Fakes::g_log[1].c_str());
        Assert::IsTrue(p->m_idArmet == 3112340);
        Fakes::g_log.clear();
        p->m_nHair = 7;
        p->SetArmet(119007);
        Assert::AreEqual(0u, (unsigned) Fakes::g_log.size());
        p->SetArmet(177000);
        Assert::AreEqual("ReplacePartMesh body armet 3112340", Fakes::g_log[0].c_str());
        Assert::AreEqual("AddPartMesh body armet 3119007", Fakes::g_log[1].c_str());
        Assert::IsTrue(p->m_idArmet == 3119007);
        Fakes::g_log.clear();
        p->SetArmet(119000);
        Assert::AreEqual("ReplacePartMesh body armet 3119007", Fakes::g_log[0].c_str());
        Assert::AreEqual(1u, (unsigned) Fakes::g_log.size());
        Assert::IsTrue(p->m_idArmet == 0);
        Fakes::g_log.clear();
        p->SetArmet(0);
        Assert::AreEqual(0u, (unsigned) Fakes::g_log.size());
        p->m_idArmet = 3112000;
        Fakes::g_bAddMesh = FALSE;
        p->SetArmet(0);
        Assert::IsTrue(p->m_idArmet == 0 && Fakes::Has("AddPartMesh body armet 3119007"));
        p->m_nHair = 0;
        ((IRoleView*) p)->Release();
    }

    TEST_METHOD(TheHeadTakesTheSexsMillion)
    {
        C3DRole* p = NewRole();
        p->m_nLook = 1;
        p->SetHead(5);
        Assert::AreEqual("ReplacePartMesh body head 0", Fakes::g_log[0].c_str());
        Assert::AreEqual("AddPartMesh body head 1000005", Fakes::g_log[1].c_str());
        Assert::IsTrue(p->m_idHead == 1000005);
        Fakes::g_log.clear();
        p->SetHead(p->m_idHead);
        Assert::AreEqual(0u, (unsigned) Fakes::g_log.size());
        Assert::IsTrue(p->m_idHead == 1000005);
        p->m_idHead = 0;
        p->m_nLook = 2;
        p->SetHead(5);
        Assert::IsTrue(p->m_idHead == 2000005);
        p->m_idHead = 0;
        p->m_nLook = 3;
        p->SetHead(5);
        Assert::IsTrue(p->m_idHead == 5);
        Fakes::g_log.clear();
        p->SetHead(5);
        Assert::AreEqual(0u, (unsigned) Fakes::g_log.size());
        Fakes::g_bAddMesh = FALSE;
        p->SetHead(6);
        Assert::IsTrue(p->m_idHead == 0);
        ((IRoleView*) p)->Release();
    }

    TEST_METHOD(SetLookPutsEveryPartBack)
    {
        C3DRole* p = NewRole();
        p->m_nLook = 3; p->m_idArmor = 3130000; p->m_idHead = 5; p->m_nHair = 7; p->m_idRWeapon = 410000; p->m_idLWeapon = 900000; p->m_idMount = 45000; p->m_idMisc = 3200007;
        p->SetLook(4);
        Assert::AreEqual("AddPart body v_mount mount 4000000", Fakes::g_log[0].c_str());
        Assert::IsTrue(p->m_idArmor == 4000000 && p->m_idArmorType == 4000000 && p->m_nLook == 4);
        Assert::IsTrue(Fakes::IndexOf("AddPart r_weapon v_r_weapon body 410000") < Fakes::IndexOf("AddPart l_weapon v_l_weapon body 900000"));
        Assert::IsTrue(Fakes::IndexOf("AddPart l_weapon v_l_weapon body 900000") < Fakes::IndexOf("AddPart mount none none 45000"));
        Assert::IsTrue(Fakes::IndexOf("AddPart mount none none 45000") < Fakes::IndexOf("AddPart misc v_mantle body 4200007"));
        Assert::IsTrue(p->m_idMisc == 4200007 && p->m_idArmet == 4119007 && p->m_idArmetType == 4119007);
        Fakes::g_bAddPart = FALSE;
        Fakes::g_log.clear();
        p->SetLook(5);
        Assert::IsTrue(p->m_nLook == 5 && p->m_idArmor == 4000000);
        Assert::AreEqual(1u, (unsigned) Fakes::g_log.size());
        ((IRoleView*) p)->Release();
    }

    TEST_METHOD(TheWeaponSlots)
    {
        C3DRole* p = NewRole();
        Assert::IsTrue(p->SetRWeapon(500123) != 0 && p->m_idLWeapon == 500123 && p->m_idRWeapon == 0);
        Assert::AreEqual(500u, (unsigned) p->GetWeaponActionData());
        Assert::IsTrue(p->SetLWeapon(1051234) != 0 && p->m_idRWeapon == 1051234);
        Assert::IsTrue(p->SetLWeapon(0) != 0 && p->m_idRWeapon == 0);
        Assert::IsTrue(p->m_idLWeapon == 500123);
        ((IRoleView*) p)->Release();
    }

    TEST_METHOD(SetActionKeysAndTheSignedAction)
    {
        C3DRole* p = NewRole();
        p->m_nLook = 3; p->m_idArmor = 3130000; p->m_idMisc = 3200012; p->m_idMount = 45000; p->m_idArmet = 3112005; p->m_idRWeapon = 410000; p->m_idLWeapon = 480000;
        IRoleView* pView = p;
        Assert::AreEqual(10, pView->SetAction(100));
        Assert::IsTrue(p->m_nActionType == 100);
        Assert::IsTrue(Fakes::g_nMotionMode == 0 && Fakes::g_dwMotionLife == 0);
        char szLine[128];
        sprintf_s(szLine, "Get3DMotion body %I64d", 45LL*1000000000 + 3000000 + 618000 + 100);
        Assert::IsTrue(Fakes::Has(szLine));
        Assert::IsTrue(Fakes::Has("Get3DMotion misc 4501003000100"));
        Assert::IsTrue(Fakes::Has("Get3DMotion mount 45000100"));
        Assert::IsTrue(Fakes::Has("Get3DMotion armet 4505003000100"));
        char szWeapon[128];
        sprintf_s(szWeapon, "Get3DMotion r_weapon %I64d", (((__int64) 45*10000000 + 410000) * 1000000) + 3000 + 100);
        Assert::IsTrue(Fakes::Has(szWeapon));
        Assert::IsTrue(Fakes::IndexOf("SetMotion body motion") < Fakes::IndexOf("SetMotion misc motion"));
        Assert::IsTrue(Fakes::IndexOf("SetMotion misc motion") < Fakes::IndexOf("SetMotion mount motion"));
        Assert::IsTrue(Fakes::IndexOf("SetMotion mount motion") < Fakes::IndexOf("SetMotion armet motion"));
        Assert::IsTrue(Fakes::IndexOf("SetMotion armet motion") < Fakes::IndexOf("SetMotion r_weapon motion"));
        Assert::IsTrue(Fakes::IndexOf("SetMotion r_weapon motion") < Fakes::IndexOf("SetMotion l_weapon motion"));
        Fakes::g_log.clear();
        pView->SetAction(200, FALSE);
        Assert::AreEqual(0, Fakes::Count("Get3DMotion"));
        Assert::AreEqual(6, Fakes::Count("SetMotion"));
        Assert::IsTrue(p->m_nActionType == 200);
        Fakes::g_log.clear();
        p->m_idMount = 0; p->m_idLWeapon = 0; p->m_idMisc = 0; p->m_idArmet = 0;
        p->ResetMotion();
        Fakes::g_bAllMotions = FALSE;
        Fakes::g_idMotionOnly = 3000000 + 410*1000 - 1;
        pView->SetAction(-1);
        char szNeg[128];
        sprintf_s(szNeg, "Get3DMotion r_weapon %I64d", ((__int64) 410000 * 1000000) + 3000 - 1);
        Assert::IsTrue(Fakes::Has(szNeg));
        ((IRoleView*) p)->Release();
    }

    TEST_METHOD(SetActionWithoutTheMotion)
    {
        C3DRole* p = NewRole();
        p->m_nLook = 3;
        IRoleView* pView = p;
        Fakes::g_bAllMotions = FALSE;
        Fakes::g_idMotionOnly = 1;
        Assert::AreEqual(0, pView->SetAction(100));
        Assert::AreEqual("Get3DMotion body 3000100", Fakes::g_log[0].c_str());
        Assert::AreEqual("Get3DMotion body 3000100", Fakes::g_log[1].c_str());
        Assert::AreEqual(2u, (unsigned) Fakes::g_log.size());
        Fakes::g_log.clear();
        p->m_idMount = 45000;
        Fakes::g_idMotionOnly = 3000100;
        Assert::AreEqual(10, pView->SetAction(100));
        Assert::AreEqual(2, Fakes::Count("Get3DMotion body"));
        p->m_idMount = 0;
        ((IRoleView*) p)->Release();
    }

    TEST_METHOD(TheMountsSecondKey)
    {
        C3DRole* p = NewRole();
        Fakes::g_bAllMotions = FALSE;
        Fakes::g_idMotionOnly = 1;
        p->GetMountMotion(45123, 100);
        Assert::AreEqual("Get3DMotion mount 45123100", Fakes::g_log[0].c_str());
        Assert::AreEqual("Get3DMotion mount 45999100", Fakes::g_log[1].c_str());
        ((IRoleView*) p)->Release();
    }

    TEST_METHOD(PrepareActionAsksTheBodyAtOnce)
    {
        C3DRole* p = NewRole();
        IRoleView* pView = p;
        p->m_nLook = 3; p->m_nActionType = 7;
        Assert::IsTrue(pView->PrepareAction(100) != 0);
        Assert::AreEqual("Get3DMotion body 3000100", Fakes::g_log[0].c_str());
        Assert::IsTrue(Fakes::g_nMotionMode == 1 && Fakes::g_dwMotionLife == 0);
        Assert::IsTrue(p->m_nActionType == 7 && p->m_pMotionArmor != NULL);
        Fakes::g_bAllMotions = FALSE;
        Assert::IsFalse(pView->PrepareAction(100) != 0);
        Assert::IsTrue(p->m_pMotionArmor == NULL);
        void** pTable = *(void***) pView;
        typedef BOOL (__thiscall *PFN_SLOT2)(void*, int);
        Fakes::g_log.clear();
        ((PFN_SLOT2) pTable[2])(pView, 5);
        Assert::AreEqual("Get3DMotion body 3000005", Fakes::g_log[0].c_str());
        pView->Release();
    }

    TEST_METHOD(SetActionTheSoundAndItsTerrain)
    {
        C3DRole* p = NewRole();
        p->m_nLook = 3;
        IRoleView* pView = p;
        pView->SetAction(100, TRUE, FALSE, 1, 2, FALSE, 9);
        Assert::AreEqual(0, Fakes::Count("GetActionSound"));
        pView->SetAction(100, TRUE, TRUE, 11, 22, FALSE, 9);
        Assert::IsTrue(Fakes::Has("GetActionSound 3 0 100 9"));
        Assert::AreEqual(0, Fakes::Count("DXPlaySound"));
        Fakes::g_pszSound = "step";
        pView->SetAction(100, TRUE, TRUE, 11, 22, FALSE, 9);
        Assert::IsTrue(Fakes::Has("DXPlaySound step 11 22 3000 0 100"));
        ((IRoleView*) p)->Release();
    }

    TEST_METHOD(SetPartEffectTheBodyListsEveryEffect)
    {
        C3DRole* p = NewRole();
        p->m_nLook = 3;
        Fakes::g_pszPartEffect = "fx";
        Fakes::g_pszPartEffect2 = "fx2";
        p->SetPartEffect("body", 7130005, 100, 0);
        const char* const szCalls[] = { "GetRolePart3DEffect 3 100 130 5 0", "effect TestEffect fx",
            "effect TestEffect fx", "effect Add fx 1", "GetRolePart3DEffect 3 100 130 5 1",
            "effect TestEffect fx2", "effect Add fx2 1", "GetRolePart3DEffect 3 100 130 5 2" };
        Assert::AreEqual(8u, (unsigned) Fakes::g_log.size());
        for (int i = 0; i < 8; i++)
            Assert::AreEqual(szCalls[i], Fakes::g_log[i].c_str());
        Assert::AreEqual(2u, (unsigned) p->m_setBodyEffect.size());
        Assert::AreEqual("fx2", p->m_setBodyEffect[1].c_str());
        Fakes::g_log.clear();
        Fakes::g_bEffectThere = TRUE;
        p->SetPartEffect("body", 7130005, 100, 0);
        Assert::AreEqual(0, Fakes::Count("effect DeleteByName"));
        Assert::AreEqual(0, Fakes::Count("effect Add"));
        Assert::AreEqual(2u, (unsigned) p->m_setBodyEffect.size());
        Fakes::g_log.clear();
        Fakes::g_bEffectThere = FALSE;
        Fakes::g_pszPartEffect = NULL;
        p->SetPartEffect("body", 7130005, 100, 0);
        Assert::AreEqual("effect DeleteByName [fx]", Fakes::g_log[1].c_str());
        Assert::AreEqual("effect DeleteByName [fx2]", Fakes::g_log[2].c_str());
        Assert::AreEqual(3u, (unsigned) Fakes::g_log.size());
        Assert::IsTrue(p->m_setBodyEffect.empty());
        ((IRoleView*) p)->Release();
    }

    TEST_METHOD(SetPartEffectTheWeaponTheMiscAndNoOther)
    {
        C3DRole* p = NewRole();
        p->m_nLook = 3;
        Fakes::g_pszPartEffect = "fx";
        p->SetPartEffect("r_weapon", 410123, 100, 0);
        Assert::AreEqual("GetRolePart3DEffect 3 100 410 123 0", Fakes::g_log[0].c_str());
        Assert::AreEqual("role TestEffect fx r_weapon", Fakes::g_log[1].c_str());
        Assert::AreEqual("role TestEffect fx r_weapon", Fakes::g_log[2].c_str());
        Assert::AreEqual("role AddEffect fx r_weapon 1", Fakes::g_log[3].c_str());
        Assert::AreEqual(1u, (unsigned) p->m_setWeaponEffect.size());
        Fakes::g_log.clear();
        Fakes::g_pszPartEffect = "fy";
        p->SetPartEffect("r_weapon", 410123, 101, 0);
        Assert::AreEqual("role Clear3DEffect fx r_weapon", Fakes::g_log[2].c_str());
        Assert::AreEqual("role AddEffect fy r_weapon 1", Fakes::g_log[4].c_str());
        Assert::AreEqual("fy", p->m_setWeaponEffect[0].c_str());
        Fakes::g_log.clear();
        p->SetPartEffect("misc", 3200007, 100, 1234);
        Assert::AreEqual("role TestEffect fy misc", Fakes::g_log[1].c_str());
        Assert::AreEqual("role AddEffect fy misc 1", Fakes::g_log[3].c_str());
        Assert::AreEqual(1u, (unsigned) p->m_setMiscEffect.size());
        Assert::IsTrue(p->m_setMiscEffect[0].strEffect == "fy" && p->m_setMiscEffect[0].dwData0 == 0 && p->m_setMiscEffect[0].dwData1 == 0);
        Fakes::g_log.clear();
        Fakes::g_pszPartEffect = NULL;
        p->SetPartEffect("armet", 3112000, 100, 0);
        p->SetPartEffect(NULL, 3112000, 100, 0);
        Assert::AreEqual(1u, (unsigned) Fakes::g_log.size());
        Assert::AreEqual(1, Fakes::Count("GetRolePart3DEffect"));
        ((IRoleView*) p)->Release();
    }

    TEST_METHOD(SetActionHandsTheMiscItsData)
    {
        C3DRole* p = NewRole();
        IRoleView* pView = p;
        p->m_nLook = 3; p->m_idArmor = 3130000; p->m_idMisc = 3200007;
        Fakes::g_pszPartEffect = "fx";
        pView->SetAction(100, TRUE, FALSE, 0, 0, TRUE, 0);
        Assert::IsTrue(Fakes::Has("effect Add fx 1"));
        Assert::IsTrue(Fakes::Has("role AddEffect fx misc 1"));
        Assert::IsTrue(Fakes::IndexOf("effect Add fx 1") < Fakes::IndexOf("SetMotion body motion"));
        ((IRoleView*) p)->Release();
    }

    TEST_METHOD(TheStoresAndWhatTheRoleIsGiven)
    {
        C3DRole* p = NewRole();
        IRoleView* pView = p;
        pView->SetPos(1.0f, 2.0f, 3.0f, 45, 0.5f);
        Assert::IsTrue(p->m_fPosX == 1.0f && p->m_fPosY == 2.0f && p->m_fPosH == 6.0f && p->m_nRotateZ == 45 && p->m_fScale == 0.5f);
        Fakes::g_bProject = TRUE;
        pView->SetPos(1.0f, 2.0f, 3.0f, 45, 0.5f);
        Assert::IsTrue(p->m_fPosH == 3.0f);
        pView->SetLightOffset(1, 2.0f, 3.0f, 4.0f, 0.5f, 0.6f, 0.7f, 0.8f);
        Assert::IsTrue(p->m_nShadowType == 1 && p->m_LightOffset.x == 2.0f && p->m_LightOffset.y == -3.0f && p->m_LightOffset.z == -4.0f);
        Assert::IsTrue(p->m_a == 0.5f && p->m_r == 0.6f && p->m_g == 0.7f && p->m_b == 0.8f);
        Assert::IsTrue(Fakes::Has("role SetLightOffset 1 2 -3 -4 0.5 1 1 1"));
        pView->SetRGBA(0.1f, 0.2f, 0.3f, 0.4f);
        Assert::IsTrue(Fakes::Has("role SetARGB 0.1 0.2 0.3 0.4"));
        pView->Release();
    }

    TEST_METHOD(TheEffectSlotsByNumber)
    {
        C3DRole* p = NewRole();
        IRoleView* pView = p;
        void** pTable = *(void***) pView;
        typedef void (__thiscall *PFN_SLOT7)(void*, const char*, const char*);
        typedef void (__thiscall *PFN_SLOT8)(void*, int, const char*);
        ((PFN_SLOT7) pTable[7])(pView, "body", "fx");
        Assert::AreEqual("role AddEffect fx body 1", Fakes::g_log[0].c_str());
        Fakes::g_log.clear();
        PFN_SLOT8 pfn = (PFN_SLOT8) pTable[8];
        pfn(pView, 1, "fx"); pfn(pView, 3, "fx"); pfn(pView, 5, "fx"); pfn(pView, 6, "fx"); pfn(pView, 7, "fx"); pfn(pView, 35, "fx");
        const char* const szKinds[] = { "role AddEffect fx armet 1", "role AddEffect fx body 1", "role AddEffect fx r_weapon 1", "role AddEffect fx l_weapon 1", "role AddEffect fx mount 1", "role AddEffect fx misc 1" };
        Assert::AreEqual(6u, (unsigned) Fakes::g_log.size());
        for (int i = 0; i < 6; i++)
            Assert::AreEqual(szKinds[i], Fakes::g_log[i].c_str());
        Fakes::g_log.clear();
        pfn(pView, 0, "fx"); pfn(pView, 2, "fx"); pfn(pView, 4, "fx"); pfn(pView, 8, "fx"); pfn(pView, 9, "fx"); pfn(pView, 34, "fx"); pfn(pView, 36, "fx"); pfn(pView, 1, NULL);
        Assert::AreEqual(0u, (unsigned) Fakes::g_log.size());
        Assert::AreEqual(0, Fakes::Count("GetPart"));
        pView->Release();
    }

    TEST_METHOD(DrawTheProjectiveCamera)
    {
        C3DRole* p = NewRole();
        p->m_fPosX = 10.0f; p->m_fPosY = 20.0f; p->m_fPosH = 30.0f; p->m_fScale = 2.0f; p->m_nRotateX = 90; p->m_nRotateY = 180; p->m_nRotateZ = 450; p->m_nEffectHeight = 5;
        Fakes::g_bProject = TRUE;
        Assert::IsTrue(((IRoleView*) p)->Draw(0, 0) != 0);
        const char* const szCalls[] = { "role IsPartLoaded body", "PrepareModle", "Common_Scale 2 2 2", "Common_Translate 0 0 30", "Common_Rotate 0.0000 0.0000 1.5708", "Common_Rotate 1.5708 0.0000 3.1416", "Common_Translate 10 20 0",
            "Draw mount 0", "Draw head 0", "Draw armet 0", "Draw body 0", "Draw misc 1", "Draw r_weapon 1", "Draw l_weapon 1", "ClearMatrix body", "effect Show 10 15 -1" };
        Assert::AreEqual(16u, (unsigned) Fakes::g_log.size());
        for (int i = 0; i < 16; i++)
            Assert::AreEqual(szCalls[i], Fakes::g_log[i].c_str());
        Fakes::g_log.clear();
        Fakes::g_bBodyLoaded = FALSE;
        Assert::IsFalse(((IRoleView*) p)->Draw(0, 0) != 0);
        Assert::AreEqual(1u, (unsigned) Fakes::g_log.size());
        ((IRoleView*) p)->Release();
    }

    TEST_METHOD(DrawTheObliqueCameraAndTheRules)
    {
        C3DRole* p = NewRole();
        p->m_fPosX = 10.0f; p->m_fPosY = 20.0f; p->m_nRotateX = 0;
        p->m_idMount = 45000; p->m_idRWeapon = 1051234; p->m_nActionType = 100;
        p->m_idArmor = 3137050;
        SyncAsked(p);
        ((IRoleView*) p)->Draw(0, 0);
        Assert::IsTrue(Fakes::Has("Common_Translate 10 0 20"));
        Assert::IsTrue(p->m_nRotateX == 0);
        Assert::IsFalse(Fakes::Has("Draw armet 0"));
        Assert::IsFalse(Fakes::Has("Draw r_weapon 1"));
        Assert::IsTrue(Fakes::Has("ClearMatrix mount"));
        const int nActions[] = { 401, 402, 403, 520, 620 };
        for (int i = 0; i < 5; i++)
        {
            Fakes::g_log.clear();
            p->m_nActionType = nActions[i];
            ((IRoleView*) p)->Draw(0, 0);
            Assert::IsTrue(Fakes::Has("Draw r_weapon 1"));
        }
        Fakes::g_log.clear();
        p->m_nActionType = 404;
        p->m_idArmor = 3180000;
        p->m_idArmorType = p->m_idArmor;
        ((IRoleView*) p)->Draw(0, 0);
        Assert::IsFalse(Fakes::Has("Draw r_weapon 1"));
        Assert::IsTrue(Fakes::Has("Draw armet 0"));
        ((IRoleView*) p)->Release();
    }

    TEST_METHOD(DrawAppliesWhatWasAskedOnceLoaded)
    {
        C3DRole* p = NewRole();
        IRoleView* pView = p;
        p->m_nLook = 3;
        pView->SetVariable(_VAR_ARMOR, 130005);
        pView->SetVariable(_VAR_RWEAPON, 410000);
        pView->SetVariable(_VAR_MOUNT, 45000);
        RolePartInfo info;
        memset(&info, 0, sizeof(info));
        info.nPart = 2; info.idMesh[0] = 11; info.idMesh[1] = 12; info.idTexture[0] = 21;
        Fakes::g_pPartInfo = &info;
        Fakes::g_idResMissing = 12;
        Fakes::g_log.clear();
        pView->Draw(0, 0);
        Assert::IsTrue(Fakes::Has("GetRolePartInfo body 3130000"));
        Assert::IsTrue(Fakes::IndexOf("Get3DObj 11") < Fakes::IndexOf("Get3DTexture 21"));
        Assert::IsTrue(Fakes::IndexOf("Get3DTexture 21") < Fakes::IndexOf("Get3DObj 12"));
        Assert::AreEqual(0, Fakes::Count("Get3DTexture 0"));
        Assert::IsTrue(Fakes::IndexOf("GetRolePartInfo body 3130000") < Fakes::IndexOf("GetRolePartInfo r_weapon 410000"));
        Assert::IsTrue(Fakes::IndexOf("GetRolePartInfo r_weapon 410000") < Fakes::IndexOf("GetRolePartInfo mount 45000"));
        Assert::AreEqual(0, Fakes::Count("AddPart"));
        Assert::IsTrue(p->m_idArmor == 0 && p->m_idRWeapon == 0 && p->m_idMount == 0);
        Fakes::g_idResMissing = 0;
        info.idMesh[1] = 0;
        Fakes::g_log.clear();
        pView->Draw(0, 0);
        Assert::IsTrue(Fakes::Has("AddPart body v_mount mount 3130000"));
        Assert::IsTrue(p->m_idArmor == 3130000 && p->m_idArmorType == 3130000);
        Assert::IsTrue(p->m_idRWeapon == 410000 && p->m_idRWeaponType == 410000 && p->m_idMount == 45000 && p->m_idMountType == 45000);
        Assert::IsTrue(Fakes::IndexOf("AddPart body v_mount mount 3130000") < Fakes::IndexOf("AddPart r_weapon v_r_weapon body 410000"));
        Fakes::g_pPartInfo = NULL;
        Fakes::g_log.clear();
        pView->Draw(0, 0);
        Assert::AreEqual(0, Fakes::Count("GetRolePartInfo"));
        pView->Release();
    }

    TEST_METHOD(HitTestTheBox)
    {
        C3DRole* p = NewRole();
        IRoleView* pView = p;
        pView->Draw(0, 0);
        Fakes::g_vRayFrom = D3DXVECTOR3(0, 0, -1000); Fakes::g_vRayDir = D3DXVECTOR3(0, 0, 1);
        Assert::IsTrue(pView->HitTest(0, 0, 0, 0) != 0);
        Fakes::g_vRayFrom = D3DXVECTOR3(39, -39, -1000);
        Assert::IsTrue(pView->HitTest(0, 0, 0, 0) != 0);
        Fakes::g_vRayFrom = D3DXVECTOR3(41, 0, -1000);
        Assert::IsFalse(pView->HitTest(0, 0, 0, 0) != 0);
        pView->Release();
    }

    TEST_METHOD(TheAssertTextIsRight)
    {
        C3DRole* p = NewRole();
        p->SetLook(0);
        Assert::AreEqual("LogMsg \xA1\xEF""ASSERT(nLook > 0 && nLook < 1000) in %d line of %s\xA1\xEF", Fakes::g_log[0].c_str());
        ((IRoleView*) p)->Release();
    }
};
