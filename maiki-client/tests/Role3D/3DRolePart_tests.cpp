#include "CppUnitTest.h"
#include <windows.h>
#include <cstddef>
#include "3DRolePart.h"
#include "role3d_fakes.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(RolePartInfo) == 0x74, "");
static_assert(offsetof(C3DRolePart, m_infoPart) == 0x8C + sizeof(CGame3DEffectEx2) + 8, "");
static_assert(sizeof(C3DRolePart) == offsetof(C3DRolePart, m_infoPart) + sizeof(RolePartInfo), "");

struct RolePartProbe : C3DRolePart
{
    static size_t Type()		{ return offsetof(RolePartProbe, m_idType); }
    static size_t Action()		{ return offsetof(RolePartProbe, m_nAction); }
    static size_t Final()		{ return offsetof(RolePartProbe, m_matrixFinal); }
    static size_t Own()			{ return offsetof(RolePartProbe, m_matrixOwn); }
    static size_t Effect()		{ return offsetof(RolePartProbe, m_objGame3DEffectEx); }
    static size_t Flag()		{ return offsetof(RolePartProbe, m_bTextureSet); }
    static size_t TypeFlag()	{ return offsetof(RolePartProbe, m_bDrawTypeSet); }
    static bool TextureSet(C3DRolePart* p, int i)	{ return ((RolePartProbe*) p)->m_bTextureSet[i]; }
    static bool DrawTypeSet(C3DRolePart* p, int i)	{ return ((RolePartProbe*) p)->m_bDrawTypeSet[i]; }
    static D3DXMATRIXA16* OwnOf(C3DRolePart* p)	{ return &((RolePartProbe*) p)->m_matrixOwn; }
};

static bool Near(float a, float b) { return a - b < 0.0001f && b - a < 0.0001f; }

TEST_CLASS(RolePart)
{
public:
    TEST_METHOD(TheLayoutAndAnEmptyPart)
    {
        Assert::IsTrue(RolePartProbe::Type() == 0x04);
        Assert::IsTrue(RolePartProbe::Action() == 0x08);
        Assert::IsTrue(RolePartProbe::Final() == 0x0C);
        Assert::IsTrue(RolePartProbe::Own() == 0x4C);
        Assert::IsTrue(RolePartProbe::Effect() == 0x8C);

        C3DRolePart part;
        Assert::AreEqual(0u, (unsigned) part.GetTypeID());
        Assert::AreEqual(0, part.GetInfo()->nPart);
        part.SetFrame(1); part.ClearMatrix(); part.SetTexture();
        Assert::IsFalse(part.TestEffect("x"));
        Assert::IsFalse(part.TestEffect(NULL));
        D3DXVECTOR3 vFrom(0, 0, 0), vDir(0, 0, 1);
        Assert::IsFalse(part.HitTest(&vFrom, &vDir));
        Assert::IsNull(part.GetVirtualMotion("v_body").lpMotion);
        Assert::IsNull(part.GetVirtualMotion(NULL).lpBlendMotion);
        Assert::IsNull(part.GetVirtualMotion(NULL).lpMatrix);
        Assert::IsNull(part.GetVirtualMotion("v_body").lpMatrix);
        Assert::IsTrue(RolePartProbe::Flag() == 0x8C + sizeof(CGame3DEffectEx2));
        Assert::IsTrue(RolePartProbe::TypeFlag() == RolePartProbe::Flag() + 4);
        Assert::IsTrue(part.IsLoaded() != 0);
        D3DXMATRIXA16 matrix;
        part.GetMatrix(&matrix);
        Assert::IsTrue(matrix._11 == 1.0f && matrix._44 == 1.0f && matrix._12 == 0.0f);
        part.AddEffect("none", TRUE);
        part.Clear3DEffect();
    }

    TEST_METHOD(OneVirtualAndDirectCalls)
    {
        Fakes::ResetAll();
        C3DRolePart part;
        Assert::IsFalse(part.Create("part", 99, NULL) != 0);
        Assert::IsTrue(part.Create("part", 5, NULL) != 0);
        Assert::AreEqual(5u, (unsigned) part.GetTypeID());
        Assert::IsTrue(part.AddPart("part", 6) != 0);
        Assert::AreEqual(2, part.GetInfo()->nPart);
        Assert::IsTrue(part.ReplacePart("part", 5) != 0);
        Assert::AreEqual(1, part.GetInfo()->nPart);
        Assert::AreEqual(8u, (unsigned) part.GetInfo()->idTexture[0]);
        Assert::IsFalse(part.TestEffect("fx"));
        Assert::IsTrue(part.IsLoaded() != 0);
        part.GetInfo()->idTexture[0] = 99;
        Assert::IsFalse(part.IsLoaded() != 0);
        part.SetTexture(Fakes::g_pTexture7, NULL);
        D3DXVECTOR3 vLight(1, 2, 3);
        part.Draw(0, &vLight, 0.5f, -1, -1);
        Assert::AreEqual(0, Fakes::g_mesh.nDraw);
        Assert::IsTrue(RolePartProbe::TextureSet(&part, 0));
        part.GetInfo()->idTexture[0] = 8;
        part.Draw(0, &vLight, 0.5f, -1, -1);
        Assert::AreEqual(1, Fakes::g_mesh.nDraw);
        Assert::IsTrue(Fakes::g_mesh.pLight == &vLight && Fakes::g_mesh.fAlpha == 0.5f);
        Assert::IsFalse(RolePartProbe::TextureSet(&part, 0));
    }

    TEST_METHOD(ThePartsOwnMatrix)
    {
        Fakes::ResetAll();
        C3DRolePart part;
        Assert::IsTrue(part.Create("part", 5, NULL) != 0);
        D3DXMATRIXA16* pOwn = RolePartProbe::OwnOf(&part);
        part.Move(1, 2, 3);
        part.Move(1, 0, 0);
        Assert::AreEqual(0, Fakes::g_mesh.nMove);
        Assert::IsTrue(pOwn->_41 == 2.0f && pOwn->_42 == 2.0f && pOwn->_43 == 3.0f);
        part.Scale(2, 3, 4);
        Assert::IsTrue(pOwn->_11 == 2.0f && pOwn->_22 == 3.0f && pOwn->_33 == 4.0f);
        Assert::IsTrue(pOwn->_41 == 4.0f && pOwn->_42 == 6.0f && pOwn->_43 == 12.0f);
        C3DRolePart turned;
        turned.Rotate(D3DX_PI / 2, D3DX_PI / 2, D3DX_PI / 2);
        D3DXVECTOR3 v(0, 1, 0);
        D3DXVec3TransformCoord(&v, &v, RolePartProbe::OwnOf(&turned));
        Assert::IsTrue(Near(v.x, 0) && Near(v.y, 1) && Near(v.z, 0));
        v = D3DXVECTOR3(1, 0, 0);
        D3DXVec3TransformCoord(&v, &v, RolePartProbe::OwnOf(&turned));
        Assert::IsTrue(Near(v.x, 0) && Near(v.y, 0) && Near(v.z, -1));
        D3DXMATRIXA16 matrix;
        D3DXMatrixTranslation(&matrix, 7, 8, 9);
        C3DRolePart made;
        Assert::IsFalse(made.Create("part", 99, &matrix) != 0);
        Assert::IsTrue(RolePartProbe::OwnOf(&made)->_41 == 0.0f);
        Assert::IsTrue(made.Create("part", 5, &matrix) != 0);
        Assert::IsTrue(RolePartProbe::OwnOf(&made)->_41 == 7.0f);
    }

    TEST_METHOD(SetPhyMatrixMakesTheDrawsMatrix)
    {
        Fakes::ResetAll();
        C3DRolePart part;
        Assert::IsTrue(part.Create("part", 5, NULL) != 0);
        part.Move(1, 0, 0);
        D3DXMATRIXA16 matrixLocal, matrixWorld;
        D3DXMatrixScaling(&matrixLocal, 2, 2, 2);
        D3DXMatrixTranslation(&matrixWorld, 10, 0, 0);
        part.SetPhyMatrix(&matrixLocal, &matrixWorld);
        Assert::IsTrue(Fakes::g_mesh.matrixLocal._41 == 2.0f && Fakes::g_mesh.matrixLocal._11 == 2.0f);
        Assert::IsTrue(Fakes::g_mesh.matrixWorld._41 == 10.0f);
        Assert::IsTrue(Fakes::g_mesh.matrixFinal._41 == 12.0f && Fakes::g_mesh.matrixFinal._11 == 2.0f);
        D3DXMATRIXA16 out;
        part.GetMatrix(&out);
        Assert::IsTrue(out._41 == 12.0f);
        Assert::IsTrue(RolePartProbe::OwnOf(&part)->_41 == 1.0f);
        Fakes::g_mesh.dwPhyAmount = 1;
        D3DXVECTOR3 vDir(0, 0, 1), vHit(13.5f, 0, -10), vOrigin(0, 0, -10);
        Assert::IsTrue(part.HitTest(&vHit, &vDir));
        Assert::IsFalse(part.HitTest(&vOrigin, &vDir));
    }

    TEST_METHOD(TheFlagsArePerMesh)
    {
        Fakes::ResetAll();
        C3DRolePart part;
        Assert::IsTrue(part.Create("part", 7, NULL) != 0);
        D3DXVECTOR3 vLight(0, 0, 0);
        part.SetDrawType(9);
        Assert::IsTrue(RolePartProbe::DrawTypeSet(&part, 0) && !RolePartProbe::DrawTypeSet(&part, 1));
        part.Draw(0, &vLight, 1, -1, -1);
        Assert::AreEqual(9, Fakes::g_mesh3.nLastDrawType);
        Assert::IsFalse(RolePartProbe::DrawTypeSet(&part, 0));
        part.Draw(0, &vLight, 1, -1, -1);
        Assert::AreEqual(3, Fakes::g_mesh3.nLastDrawType);
        part.SetTexture(Fakes::g_pTexture8, NULL);
        Assert::IsTrue(part.AddPart("part", 5) != 0);
        part.SetTexture();
        Assert::AreEqual(1, Fakes::g_mesh3.nChangeTexture);
        Assert::IsTrue(Fakes::g_mesh3.pLastTexture == Fakes::g_pTexture8);
        Assert::AreEqual(1, Fakes::g_mesh.nChangeTexture);
        Assert::IsTrue(RolePartProbe::TextureSet(&part, 0) && !RolePartProbe::TextureSet(&part, 1));
        part.SetTexture(Fakes::g_pTexture8, NULL);
        part.GetInfo()->idTexture[1] = 99;
        part.Draw(0, &vLight, 1, -1, -1);
        Assert::IsTrue(!RolePartProbe::TextureSet(&part, 0) && RolePartProbe::TextureSet(&part, 1));
    }

    TEST_METHOD(SetDefaultMotionGoesToTheMesh)
    {
        Fakes::ResetAll();
        static DWORD s_dwInfo[(sizeof(C3DObjInfo) + 3) / 4];
        C3DObjInfo& info = *(C3DObjInfo*) s_dwInfo;
        info.p3DObj = &Fakes::g_mesh3;
        info.pDefaultMotion = (I3DMotion*) (size_t) 0x5000;
        Fakes::g_pObjInfo = &info;
        C3DRolePart part;
        Assert::IsTrue(part.Create("part", 5, NULL) != 0);
        part.SetDefaultMotion();
        Fakes::g_pObjInfo = NULL;
        Assert::AreEqual(1, Fakes::g_mesh.nSetMotion);
        Assert::AreEqual(0, Fakes::g_mesh3.nSetMotion);
        Assert::IsTrue(Fakes::g_mesh.pSetMotion == (I3DMotion*) (size_t) 0x5000);
    }

    TEST_METHOD(AddPartStopsAtFourMeshes)
    {
        C3DRolePart part;
        Assert::IsTrue(part.Create("part", 5, NULL) != 0);
        for (int i = 0; i < 3; i++)
            Assert::IsTrue(part.AddPart("part", 6) != 0);
        Assert::AreEqual(4, part.GetInfo()->nPart);
        Assert::IsFalse(part.AddPart("part", 6) != 0);
        Assert::AreEqual(4, part.GetInfo()->nPart);
    }

    TEST_METHOD(AddEffectAsksFirstOnlyWithoutTheForce)
    {
        C3DRolePart part;
        part.AddEffect("fx", FALSE);
        part.AddEffect("fx", FALSE);
        CGame3DEffectEx2* pEffect = part.QueryGame3DEffectEx();
        pEffect->DeleteByName("fx");
        Assert::IsFalse(pEffect->TestEffect("fx") != 0);

        part.AddEffect("fx", TRUE);
        part.AddEffect("fx", TRUE);
        pEffect->DeleteByName("fx");
        Assert::IsTrue(pEffect->TestEffect("fx") != 0);
        part.Clear3DEffect("fx");
        Assert::IsFalse(pEffect->TestEffect("fx") != 0);
    }

    TEST_METHOD(SetTextureTakesTheRecordsOwn)
    {
        Fakes::ResetAll();
        C3DRolePart part;
        Assert::IsTrue(part.Create("part", 5, NULL) != 0);
        part.SetTexture();
        part.SetTexture();
        Assert::AreEqual(2, Fakes::g_mesh.nChangeTexture);
        Assert::AreEqual(2, Fakes::g_mesh.nChangeMix);
        Assert::AreEqual(2, Fakes::g_mesh.nSetMaterial);
        Assert::IsTrue(Fakes::g_mesh.pLastTexture == Fakes::g_pTexture7 && Fakes::g_mesh.pLastMix == Fakes::g_pTexture8);
        Assert::IsTrue(part.Create("part", 6, NULL) != 0);
        part.SetTexture();
        Assert::AreEqual(2, Fakes::g_mesh.nSetMaterial);
        part.SetTexture(Fakes::g_pTexture7, NULL);
        Assert::IsTrue(Fakes::g_mesh.pLastTexture == Fakes::g_pTexture7 && Fakes::g_mesh.pLastMix == NULL);
        Assert::AreEqual(4, Fakes::g_mesh.nChangeTexture);
        part.SetTexture();
        Assert::AreEqual(4, Fakes::g_mesh.nChangeTexture);
    }

    TEST_METHOD(GetVirtualMotionAnswersTheFirstMeshThatKnows)
    {
        Fakes::ResetAll();
        C3DRolePart part;
        Assert::IsTrue(part.Create("part", 5, NULL) != 0);
        Assert::IsNull(part.GetVirtualMotion("v_body").lpMotion);
        Fakes::g_mesh.nKnownIndex = 3;
        C3MotionTracker tracker = part.GetVirtualMotion("v_body");
        Assert::IsTrue(tracker.lpMotion == (C3Motion*) (size_t) 0x1003);
        Assert::IsNull(tracker.lpBlendMotion);
        Assert::IsTrue(tracker.lpMatrix == RolePartProbe::OwnOf(&part));
    }

    TEST_METHOD(HitTestAsksTheCountEachRound)
    {
        Fakes::ResetAll();
        C3DRolePart part;
        Assert::IsTrue(part.Create("part", 5, NULL) != 0);
        Fakes::g_mesh.dwPhyAmount = 2;
        Fakes::g_mesh.bHidden = TRUE;
        D3DXVECTOR3 vFrom(0, 0, -10), vDir(0, 0, 1);
        Assert::IsFalse(part.HitTest(&vFrom, &vDir));
        Assert::AreEqual(3, Fakes::g_mesh.nPhyAsked);
        Fakes::g_mesh.bHidden = FALSE;
        Assert::IsTrue(part.HitTest(&vFrom, &vDir));
        D3DXVECTOR3 vAway(0, 1, 0), vMiss(10, 10, -10);
        Assert::IsFalse(part.HitTest(&vMiss, &vAway));
    }
};
