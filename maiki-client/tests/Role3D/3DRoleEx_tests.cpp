#include "CppUnitTest.h"
#include <windows.h>
#include <cstddef>
#include <type_traits>
#include "3DRoleEx.h"
#include "role3d_fakes.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(I3DRole) == 4 && !std::has_virtual_destructor<I3DRole>::value, "");
static_assert(sizeof(C3DRoleEx) == 4 + sizeof(MAP_ROLEPARTNODE) + 0x1C, "");
static_assert(sizeof(C3MotionTracker) == 0x0C, "");
static_assert(std::is_same<decltype(&I3DRoleCreate), I3DRole* (*)(void)>::value, "");
static_assert(std::is_same<decltype(&LoadAdjustConfig), void (*)(void)>::value, "");

struct TestMotion : C3Motion
{
    D3DXMATRIXA16 matrixBone;
    C3KeyFrame key;
    TestMotion(float fScale, float x, float y)
    {
        D3DXMatrixScaling(&matrixBone, fScale, fScale, fScale);
        matrixBone._41 = x; matrixBone._42 = y;
        key.pos = 0; key.matrix = &matrixBone;
        dwBoneCount = 1; dwFrames = 1; dwKeyFrames = 1; lpKeyFrame = &key; nFrame = 0; fWeight = 0;
    }
};

static D3DXMATRIXA16* OwnOf(I3DRole* p, const char* pszKind)
{
    Fakes::g_mesh.nKnownIndex = 0;
    D3DXMATRIXA16* pMatrix = static_cast<C3DRoleEx*>(p)->GetNode(pszKind)->pPart->GetVirtualMotion("v").lpMatrix;
    Fakes::g_mesh.nKnownIndex = -1;
    return pMatrix;
}

TEST_CLASS(RoleEx)
{
public:
    TEST_METHOD(ABonesMatrixThroughTheChain)
    {
        Fakes::ResetAll();
        I3DRole* p = I3DRoleCreate();
        Assert::IsTrue(p->AddPart("body", NULL, NULL, 5) != 0);
        Assert::IsTrue(p->AddPart("armet", "v_armet", "body", 7) != 0);
        TestMotion motionBody(2, 1, 0), motionArmet(1, 0, 3);
        Fakes::g_mesh.nKnownIndex = 0;		Fakes::g_mesh.pMotion = &motionBody;
        Fakes::g_mesh3.nKnownIndex = 0;		Fakes::g_mesh3.pMotion = &motionArmet;
        p->Move(10, 0, 0, "body");
        p->Scale(2, 2, 2, "body");
        D3DXMATRIXA16 matrix;
        typedef bool (__fastcall *FnGetMatrix)(void*, void*, const char*, const char*, D3DXMATRIXA16*);
        Assert::IsTrue(((FnGetMatrix) (*(void***) p)[28])(p, 0, "armet", "v_x", &matrix));
        Assert::AreEqual(2.0f, matrix._11, 0.0001f);
        Assert::AreEqual(22.0f, matrix._41, 0.0001f);
        Assert::AreEqual(6.0f, matrix._42, 0.0001f);
        Fakes::g_mesh3.nKnownIndex = -1;
        Assert::IsTrue(p->GetMatrix("armet", "v_x", &matrix));
        Assert::AreEqual(22.0f, matrix._41, 0.0001f);
        Assert::AreEqual(0.0f, matrix._42, 0.0001f);
        Assert::IsFalse(p->GetMatrix("mount", "v_x", &matrix));
        Assert::IsTrue(matrix._11 == 1.0f && matrix._41 == 0.0f);
        int* pTail = (int*) ((char*) static_cast<C3DRoleEx*>(p) + sizeof(C3DRoleEx)) - 3;
        Assert::IsTrue(pTail[0] == 2 && pTail[1] == -1 && pTail[2] == -1);
        p->SetLightOffset(3, 1, 2, 3, 0.5f, 6, 7, 8);
        Assert::AreEqual(3, pTail[0]);
        Assert::IsTrue(((float*) pTail)[-1] == 3.0f && ((float*) pTail)[-3] == 1.0f && ((float*) pTail)[-4] == 0.5f);
        p->SetLightOffset(0, 1, 2, 3, 0.5f, 6, 7, 8);
        Assert::AreEqual(1, pTail[0]);
        p->SetLightOffset(-4, 1, 2, 3, 0.5f, 6, 7, 8);
        Assert::AreEqual(1, pTail[0]);
        p->Release();
    }

    TEST_METHOD(AnEmptyRoleAndItsParts)
    {
        I3DRole* p = I3DRoleCreate();
        Assert::IsNotNull(p);
        Assert::IsFalse(p->GetPart("armor") != 0);
        Assert::IsFalse(p->GetPart(NULL) != 0);
        Assert::IsFalse(p->TestEffect("x", "armor"));
        Assert::IsFalse(p->TestEffect("x", NULL));
        Assert::IsFalse(p->AddPartMesh("armor", "armor", 1) != 0);
        p->DelPart(NULL);
        p->DelPart("armor");
        p->SetFrame(1); p->SetARGB(1, 1, 1, 1); p->Move(1, 2, 3);
        Assert::IsTrue(p->AddPart("armor", "none", NULL, 0) != 0);
        C3DRoleEx* pRole = static_cast<C3DRoleEx*>(p);
        RolePartNode* pNode = pRole->GetNode("armor");
        Assert::IsNotNull(pNode);
        Assert::IsTrue(p->GetPart("armor") != 0);
        Assert::IsTrue(pNode->strBone.empty() && pNode->strParent.empty());
        C3DRolePart* pPart = pNode->pPart;
        Assert::IsNotNull(pPart);
        Assert::AreEqual(0, pPart->GetInfo()->nPart);
        Assert::AreEqual(1, pRole->GetPartAmount());
        Assert::IsFalse(p->AddPart("nothing", "v_x", "armor", 99) != 0);
        Assert::IsFalse(p->GetPart("nothing") != 0);
        Assert::IsTrue(p->AddPart("weapon", "v_rweapon", "armor", 0) != 0);
        Assert::IsTrue(pRole->GetNode("weapon")->strBone == "v_rweapon" && pRole->GetNode("weapon")->strParent == "armor");
        Assert::IsTrue(p->AddPart("weapon", "v_lweapon", "armor", 0) != 0);
        Assert::AreEqual(2, pRole->GetPartAmount());
        Assert::IsTrue(pRole->GetNode("weapon")->strBone == "v_lweapon");
        p->SetAttachment("weapon", "v_x", "armor");
        Assert::IsTrue(pRole->GetNode("weapon")->strBone == "v_x" && pRole->GetNode("weapon")->strParent == "armor");
        p->SetAttachment("weapon", "v_x", "NONE");
        Assert::IsTrue(pRole->GetNode("weapon")->strBone.empty() && pRole->GetNode("weapon")->strParent.empty());
        p->ClearMatrix("armor"); p->SetDefaultMotion("armor");
        p->AddEffect("none", NULL, TRUE); p->AddEffect(NULL, NULL, TRUE); p->Clear3DEffect(NULL, "weapon"); p->Clear3DEffect(NULL, NULL);
        Assert::IsFalse(p->TestEffect("x", "weapon"));
        p->DelPart("weapon");
        Assert::IsFalse(p->GetPart("weapon") != 0);
        Assert::AreEqual(1, pRole->GetPartAmount());
        Assert::AreEqual(0u, (unsigned) p->Release());
    }

    TEST_METHOD(EveryPartAndTheEffectWalks)
    {
        Fakes::ResetAll();
        I3DRole* p = I3DRoleCreate();
        Assert::IsTrue(p->AddPart("body", "none", "none", 5) != 0);
        Assert::IsTrue(p->AddPart("armet", "v_armet", "body", 6) != 0);
        p->Move(1, 2, 3);
        Assert::IsTrue(OwnOf(p, "body")->_41 == 1.0f && OwnOf(p, "armet")->_41 == 1.0f);
        p->Move(1, 2, 3, "armet");
        Assert::IsTrue(OwnOf(p, "body")->_41 == 1.0f && OwnOf(p, "armet")->_41 == 2.0f);
        p->Move(1, 2, 3, "none");
        Assert::IsTrue(OwnOf(p, "body")->_41 == 1.0f && OwnOf(p, "armet")->_41 == 2.0f);
        Assert::AreEqual(0, Fakes::g_mesh.nMove);
        Assert::IsTrue(p->IsPartLoaded("armet") != 0);
        Assert::IsFalse(p->IsPartLoaded("mount") != 0);
        Assert::IsFalse(p->IsPartLoaded(NULL) != 0);
        Assert::IsTrue(p->QueryGame3DEffect("armet") == static_cast<C3DRoleEx*>(p)->GetNode("armet")->pPart->QueryGame3DEffectEx());
        Assert::IsNull(p->QueryGame3DEffect("mount"));
        int nDrawType = Fakes::g_mesh.nDrawType;
        p->SetDrawType(1, NULL);
        Assert::AreEqual(nDrawType + 2, Fakes::g_mesh.nDrawType);
        p->SetDrawType(1, "body");
        Assert::AreEqual(nDrawType + 3, Fakes::g_mesh.nDrawType);
        p->SetFrame(1);
        Assert::AreEqual(2, Fakes::g_mesh.nSetFrame);
        Assert::IsTrue(p->AddPartMesh("body", "x", 5) != 0);
        Assert::AreEqual(2, static_cast<C3DRoleEx*>(p)->GetNode("body")->pPart->GetInfo()->nPart);
        Assert::IsTrue(p->ReplacePartMesh("body", "x", 5) != 0);
        Assert::AreEqual(0, static_cast<C3DRoleEx*>(p)->GetNode("body")->pPart->GetInfo()->nPart);
        p->AddEffect("fx", "armet", FALSE);
        Assert::IsTrue(p->TestEffect("fx", "armet"));
        Assert::IsFalse(p->TestEffect("fx", "body"));
        Assert::IsTrue(p->TestEffect("fx", NULL));
        p->Clear3DEffect("fx", NULL);
        Assert::IsFalse(p->TestEffect("fx", NULL));
        typedef void (__fastcall *FnMove)(void*, void*, float, float, float, const char*);
        ((FnMove) (*(void***) p)[1])(p, 0, 1.0f, 2.0f, 3.0f, NULL);
        Assert::IsTrue(OwnOf(p, "armet")->_41 == 3.0f);
        typedef BOOL (__fastcall *FnGetPart)(void*, void*, const char*);
        Assert::IsTrue(((FnGetPart) (*(void***) p)[11])(p, 0, "armet") != 0);
        typedef bool (__fastcall *FnTest)(void*, void*, const char*, const char*);
        Assert::IsFalse(((FnTest) (*(void***) p)[26])(p, 0, "fx", NULL));
        Assert::AreEqual(0u, (unsigned) p->Release());
    }

    TEST_METHOD(LoadAdjustConfigWithoutTheFile)
    {
        LoadAdjustConfig();
        Assert::AreEqual(CMyBitmap::GetObliqueAngle(), g_nAdjustOblique);
        Assert::AreEqual(CMyBitmap::GetObliqueAngle(), g_nAdjustEffect);
        Assert::AreEqual(0, g_nAdjustEffectOrder);
        Assert::AreEqual(0x05BAACFB, _ADJUST_UNSET);
    }
};
