#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "c3_phy.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(C3Motion) == 0x18, "");
static_assert(offsetof(C3Motion, dwBoneCount) == 0x00 && offsetof(C3Motion, dwFrames) == 0x04 && offsetof(C3Motion, dwKeyFrames) == 0x08, "");
static_assert(offsetof(C3Motion, lpKeyFrame) == 0x0C && offsetof(C3Motion, nFrame) == 0x10, "");
static_assert(offsetof(C3Motion, fWeight) == 0x14, "");
static_assert(sizeof(C3KeyFrame) == 8, "");
static_assert(sizeof(C3MotionTracker) == 0xC && offsetof(C3MotionTracker, lpMatrix) == 8, "");

static_assert(sizeof(C3Phy) == 0x14C, "");
static_assert(__alignof(C3Phy) == 4, "");
static_assert(offsetof(C3Phy, lpName) == 0x00 && offsetof(C3Phy, bNormal) == 0x04 && offsetof(C3Phy, bTwoSide) == 0x08, "");
static_assert(offsetof(C3Phy, dwVecCount) == 0x0C && offsetof(C3Phy, lpVB) == 0x10 && offsetof(C3Phy, vb) == 0x14, "");
static_assert(offsetof(C3Phy, dwTriCount) == 0x18 && offsetof(C3Phy, lpIB) == 0x1C && offsetof(C3Phy, ib) == 0x20, "");
static_assert(offsetof(C3Phy, nTex) == 0x24 && offsetof(C3Phy, nTex2) == 0x28, "");
static_assert(offsetof(C3Phy, bboxMin) == 0x2C && offsetof(C3Phy, bboxMax) == 0x38 && offsetof(C3Phy, lpMotion) == 0x44 && offsetof(C3Phy, lpBlendMotion) == 0x48, "");
static_assert(offsetof(C3Phy, fA) == 0x4C && offsetof(C3Phy, fB) == 0x58 && offsetof(C3Phy, dwColor) == 0x5C, "");
static_assert(offsetof(C3Phy, Key) == 0x60 && offsetof(C3Phy, bDraw) == 0x78 && offsetof(C3Phy, dwTexRow) == 0x7C, "");
static_assert(offsetof(C3Phy, matrixLocal) == 0x80 && offsetof(C3Phy, matrixWorld) == 0xC0 && offsetof(C3Phy, matrix) == 0x100, "");
static_assert(offsetof(C3Phy, uvstep) == 0x140 && offsetof(C3Phy, dwStepCount) == 0x148, "");

static_assert(sizeof(PhyVertex) == 0x34, "");
static_assert(offsetof(PhyVertex, u) == 0x0C && offsetof(PhyVertex, color) == 0x14 && offsetof(PhyVertex, index) == 0x18 && offsetof(PhyVertex, weight) == 0x20 && offsetof(PhyVertex, normal) == 0x28, "");
static_assert(sizeof(PhyOutVertex) == 0x24 && PHY_OUT_VERTEX == 0x152, "");
static_assert(offsetof(PhyOutVertex, nx) == 0x0C && offsetof(PhyOutVertex, color) == 0x18 && offsetof(PhyOutVertex, u) == 0x1C, "");
static_assert(_BONE_MAX_ == 2, "");
static_assert(sizeof(D3DMATERIAL8) == 0x44 && sizeof(D3DMATERIAL8) == sizeof(D3DMATERIAL9) && offsetof(D3DMATERIAL8, Power) == offsetof(D3DMATERIAL9, Power), "");

static_assert(std::is_same<decltype(&Motion_GetMatrix), void (*)(C3Motion*, DWORD, D3DXMATRIXA16*)>::value, "");
static_assert(std::is_same<decltype(&Motion_GetMatrix_Blend), void (*)(C3MotionTracker, DWORD, D3DXMATRIXA16*)>::value, "");
static_assert(std::is_same<decltype(&Motion_Load), BOOL (*)(C3Motion**, void*)>::value, "");
static_assert(std::is_same<decltype(&Phy_Load), BOOL (*)(C3Phy**, void*, BOOL, BOOL, BOOL)>::value, "");
static_assert(std::is_same<decltype(&Phy_Calculate), BOOL (*)(C3Phy*, BOOL, int, D3DXVECTOR3)>::value, "");
static_assert(std::is_same<decltype(&Phy_SetLight), void (*)(BOOL, float, float, float, DWORD, DWORD, float)>::value, "");
static_assert(std::is_same<decltype(&Phy_DrawNormal), BOOL (*)(C3Phy*, const D3DMATERIAL8&, D3DXMATRIXA16*, BOOL, DWORD, DWORD, int, float)>::value, "");
static_assert(std::is_same<decltype(&Phy_Draw), BOOL (*)(PhyOutVertex*, DWORD, C3Texture*, const D3DMATERIAL8*, DWORD, DWORD, BOOL, BOOL)>::value, "");
static_assert(std::is_same<decltype(&Phy_DrawAlpha), BOOL (*)(C3Phy*, BOOL, DWORD, DWORD)>::value, "");
static_assert(std::is_same<decltype(&Phy_ChangeTexture), void (*)(C3Phy*, int)>::value && std::is_same<decltype(&Phy_ChangeMixTexture), void (*)(C3Phy*, int)>::value, "");
static_assert(std::is_same<decltype(&Phy_Muliply), void (*)(C3Phy*, D3DXMATRIXA16*)>::value, "");
static_assert(std::is_same<decltype(&Phy_SetColor), void (*)(C3Phy*, float, float, float, float)>::value && std::is_same<decltype(&Phy_SetFrame), void (*)(C3Phy*, DWORD)>::value, "");
static_assert(std::is_same<decltype(&Phy_SetBlendFrame), void (*)(C3Phy*, DWORD)>::value && std::is_same<decltype(&Phy_SetStepCount), void (*)(C3Phy*, DWORD)>::value, "");

TEST_CLASS(C3PhyHeader)
{
public:
    TEST_METHOD(ClearImage)
    {
        C3Phy p;
        memset(&p, 0xCD, sizeof(p));
        Phy_Clear(&p);
        const DWORD* w = reinterpret_cast<const DWORD*>(&p);
        const float* f = reinterpret_cast<const float*>(&p);
        for (int i = 0; i < 0x24 / 4; i++) Assert::AreEqual<DWORD>(0, w[i]);
        Assert::AreEqual<DWORD>(0xFFFFFFFF, w[0x24 / 4]);
        Assert::AreEqual<DWORD>(0xFFFFFFFF, w[0x28 / 4]);
        for (int i = 0x2C / 4; i <= 0x34 / 4; i++) Assert::AreEqual(999999.0f, f[i]);
        for (int i = 0x38 / 4; i <= 0x40 / 4; i++) Assert::AreEqual(-999999.0f, f[i]);
        Assert::AreEqual<DWORD>(0, w[0x44 / 4]); Assert::AreEqual<DWORD>(0, w[0x48 / 4]);
        for (int i = 0x4C / 4; i <= 0x58 / 4; i++) Assert::AreEqual<DWORD>(0x3F800000, w[i]);
        Assert::AreEqual<DWORD>(0xFFFFFFFF, w[0x5C / 4]);
        for (int i = 0x60 / 4; i <= 0x74 / 4; i++) Assert::AreEqual<DWORD>(0, w[i]);
        Assert::AreEqual<DWORD>(1, w[0x78 / 4]);
        Assert::AreEqual<DWORD>(1, w[0x7C / 4]);
        for (int m = 0x80 / 4; m <= 0x100 / 4; m += 16)
            for (int i = 0; i < 16; i++) Assert::AreEqual<DWORD>(i % 5 == 0 ? 0x3F800000 : 0, w[m + i]);
        for (int i = 0x140 / 4; i < 0x14C / 4; i++) Assert::AreEqual<DWORD>(0, w[i]);
    }
};

#include <string>
#include <vector>
#include <cstring>
#include "c3_datafile.h"
#include "maiki_fixtures.h"
#include "c3_key.h"
#include "c3_main.h"

namespace
{
    struct PhyDevice
    {
        LPDIRECT3D9 d3d;
        LPDIRECT3DDEVICE9 dev;
        LPDIRECT3DDEVICE9* slot;
        D3DCAPS9* caps;
        PhyDevice() : d3d(0), dev(0), slot(0), caps(0)
        {
            HMODULE h = GetModuleHandleA("C3_CORE_DLL.dll");
            slot = h ? (LPDIRECT3DDEVICE9*) GetProcAddress(h, "?g_D3DDevice@@3PAUIDirect3DDevice8@@A") : 0;
            caps = h ? (D3DCAPS9*) GetProcAddress(h, "?g_D3DCaps@@3U_D3DCAPS8@@A") : 0;
            d3d = Direct3DCreate9(D3D_SDK_VERSION);
            if (!d3d || !slot) return;
            D3DPRESENT_PARAMETERS pp;
            ZeroMemory(&pp, sizeof(pp));
            pp.Windowed = TRUE;
            pp.SwapEffect = D3DSWAPEFFECT_DISCARD;
            pp.hDeviceWindow = GetDesktopWindow();
            if (FAILED(d3d->CreateDevice(D3DADAPTER_DEFAULT, D3DDEVTYPE_NULLREF, GetDesktopWindow(),
                                         D3DCREATE_SOFTWARE_VERTEXPROCESSING, &pp, &dev)))
                dev = 0;
            if (dev) *slot = dev;
        }
        ~PhyDevice()
        {
            if (slot) *slot = 0;
            if (dev) dev->Release();
            if (d3d) d3d->Release();
        }
    };

    struct Blob
    {
        std::vector<BYTE> v;
        void Raw(const void* p, size_t n) { const BYTE* b = (const BYTE*) p; v.insert(v.end(), b, b + n); }
        void U32(DWORD d) { Raw(&d, 4); }
        void U16(WORD w) { Raw(&w, 2); }
        void F32(float f) { Raw(&f, 4); }
        void Str(const char* s) { U32((DWORD) strlen(s)); Raw(s, strlen(s)); }
        void Mat(const D3DXMATRIX& m) { Raw(&m, 64); }
        void Vertex(bool morph, bool normal, float x, float y, float z, float u, float v, float nx = 0, float ny = 0, float nz = 0)
        {
            F32(x); F32(y); F32(z);
            if (morph) for (int i = 0; i < 9; i++) F32(0.0f);
            F32(u); F32(v); U32(0);
            U32(0); U32(0);
            F32(1.0f); F32(0.0f);
            if (normal) { F32(nx); F32(ny); F32(nz); }
        }
        void Frame(int nFrame, float f, BOOL b, int n) { U32((DWORD) nFrame); F32(f); U32((DWORD) b); U32((DWORD) n); }
        void Write(const std::string& path, bool header)
        {
            std::vector<BYTE> out;
            if (header) { const char* h = "MAXFILE C3 00001"; out.insert(out.end(), h, h + 16); }
            out.insert(out.end(), v.begin(), v.end());
            MaikiFixtures::WriteBlob(path, out.empty() ? "" : (const void*) &out[0], (DWORD) out.size());
        }
    };

    D3DXMATRIX Translation(float x, float y, float z)
    {
        D3DXMATRIX m;
        D3DXMatrixIdentity(&m);
        m._41 = x; m._42 = y; m._43 = z;
        return m;
    }

    void PhyTail(Blob& ph, bool twoSide, const D3DXMATRIX* init = 0, const char* tag = 0)
    {
        D3DXMATRIX id; D3DXMatrixIdentity(&id);
        if (init) id = *init;
        ph.U32(1); ph.U32(1);
        for (WORD i = 0; i < 6; i++) ph.U16(i);
        ph.Str("none.bmp");
        ph.F32(-1); ph.F32(-1); ph.F32(-1); ph.F32(1); ph.F32(1); ph.F32(1);
        ph.Mat(id);
        ph.U32(2);
        ph.U32(0);
        ph.U32(0);
        ph.U32(1); ph.Frame(3, 0, 0, 3);
        ph.Raw("STEP", 4); ph.F32(0.25f); ph.F32(0.5f);
        if (twoSide) ph.Raw("2SID", 4);
        if (tag) ph.Raw(tag, 4);
        ph.Raw("END ", 4);
    }

    void BuildPhyFixtures(const std::string& dir)
    {
        CreateDirectoryA(dir.c_str(), 0);
        C3DataFileHeader hdr(0);
        MaikiFixtures::WriteBlob(dir + "\\phy.dnp", &hdr, sizeof(hdr));
        std::string sub = dir + "\\phy";
        CreateDirectoryA(sub.c_str(), 0);

        D3DXMATRIX id; D3DXMatrixIdentity(&id);
        Blob mo;
        mo.U32(1); mo.U32(4); mo.Raw("KKEY", 4); mo.U32(2);
        mo.U32(0); mo.Mat(id);
        mo.U32(2); mo.Mat(Translation(2, 4, 6));
        mo.U32(0);
        mo.Write(sub + "\\motion.c3", true);

        Blob mz;
        mz.U32(1); mz.U32(2); mz.Raw("ZKEY", 4); mz.U32(2);
        mz.U16(0); mz.F32(0); mz.F32(0); mz.F32(0); mz.F32(1); mz.F32(0); mz.F32(0); mz.F32(0);
        mz.U16(1); mz.F32(0); mz.F32(0); mz.F32(0.70710678f); mz.F32(0.70710678f); mz.F32(5); mz.F32(0); mz.F32(0);
        mz.U32(0);
        mz.Write(sub + "\\motion_z.c3", true);

        Blob mx;
        mx.U32(1); mx.U32(2); mx.Raw("XKEY", 4); mx.U32(2);
        mx.U16(0); mx.F32(1); mx.F32(0); mx.F32(0); mx.F32(0); mx.F32(1); mx.F32(0); mx.F32(0); mx.F32(0); mx.F32(1); mx.F32(0); mx.F32(0); mx.F32(0);
        mx.U16(1); mx.F32(0); mx.F32(1); mx.F32(0); mx.F32(-1); mx.F32(0); mx.F32(0); mx.F32(0); mx.F32(0); mx.F32(1); mx.F32(5); mx.F32(0); mx.F32(0);
        mx.U32(0);
        mx.Write(sub + "\\motion_x.c3", true);

        Blob mp;
        mp.U32(1); mp.U32(2); mp.Mat(id); mp.Mat(Translation(5, 0, 0)); mp.U32(0);
        mp.Write(sub + "\\motion_raw.c3", true);

        Blob ph;
        ph.Str("maiki"); ph.U32(0); ph.U32(3); ph.U32(3);
        ph.Vertex(true, false, 0, 0, 0, 0.0f, 0.0f); ph.Vertex(true, false, 1, 0, 0, 0.25f, 0.0f); ph.Vertex(true, false, 0, 1, 0, 0.0f, 0.25f);
        ph.Vertex(true, false, 0, 0, 1, 0.5f, 0.5f); ph.Vertex(true, false, 1, 0, 1, 0.75f, 0.5f); ph.Vertex(true, false, 0, 1, 1, 0.5f, 0.75f);
        PhyTail(ph, false);
        ph.Write(sub + "\\phy.c3", true);

        Blob pn;
        pn.Str("normals"); pn.U32(0); pn.U32(3); pn.U32(3);
        pn.Vertex(true, true, 0, 0, 0, 0.0f, 0.0f, 1, 0, 0); pn.Vertex(true, true, 1, 0, 0, 0.25f, 0.0f, 0, 1, 0); pn.Vertex(true, true, 0, 1, 0, 0.0f, 0.25f, 0, 0, 1);
        pn.Vertex(true, true, 0, 0, 1, 0.5f, 0.5f, 1, 0, 0); pn.Vertex(true, true, 1, 0, 1, 0.75f, 0.5f, 0, 1, 0); pn.Vertex(true, true, 0, 1, 1, 0.5f, 0.75f, 0, 0, 1);
        D3DXMATRIX twice; D3DXMatrixIdentity(&twice); twice._11 = twice._22 = twice._33 = 2.0f;
        PhyTail(pn, true, &twice, "BIB3");
        pn.Write(sub + "\\phy_mn.c3", true);

        Blob pm;
        pm.Str("merge"); pm.U32(0); pm.U32(3); pm.U32(3);
        pm.Vertex(false, false, 0, 0, 0, 0, 0); pm.Vertex(false, false, 1, 0, 0, 0, 0); pm.Vertex(false, false, 0, 1, 0, 0, 0);
        pm.Vertex(false, false, 0, 0, 0, 0, 0); pm.Vertex(false, false, 0, 0, 1, 0, 0); pm.Vertex(false, false, 1, 0, 0, 0, 0);
        D3DXMATRIX aside = Translation(10, 0, 0);
        PhyTail(pm, false, &aside, "BILB");
        pm.Write(sub + "\\phy_merge.c3", true);

        Blob empty;
        empty.Write(sub + "\\phy_save.c3", true);
        empty.Write(sub + "\\motion_save.c3", true);
    }

    D3DMATERIAL8 White()
    {
        D3DMATERIAL8 m;
        ZeroMemory(&m, sizeof(m));
        m.Diffuse.a = m.Diffuse.r = m.Diffuse.g = m.Diffuse.b = 1.0f;
        m.Ambient = m.Diffuse;
        return m;
    }
}

TEST_CLASS(C3PhyFunctions)
{
public:
    TEST_METHOD(FrameArithmeticAndMatrices)
    {
        C3Motion m;
        Motion_Clear(&m);
        Assert::AreEqual<DWORD>(0, m.dwBoneCount); Assert::IsNull(m.lpKeyFrame);
        m.dwBoneCount = 2; m.dwFrames = 5;
        C3Motion m2;
        Motion_Clear(&m2);
        m2.dwFrames = 4;
        C3Phy p;
        Phy_Clear(&p);

        Phy_SetFrame(&p, 12);
        Phy_SetBlendFrame(&p, 12);
        p.lpMotion = &m;

        Phy_NextFrame(&p, 3); Assert::AreEqual(3, m.nFrame);
        Phy_NextFrame(&p, 3); Assert::AreEqual(1, m.nFrame);
        Phy_SetFrame(&p, 12); Assert::AreEqual(2, m.nFrame);
        Phy_SetBlendFrame(&p, 7); Assert::AreEqual(0, m2.nFrame);
        p.lpBlendMotion = &m2;
        Phy_SetBlendFrame(&p, 7); Assert::AreEqual(3, m2.nFrame);
        Assert::AreEqual(2, m.nFrame);

        Phy_SetStepCount(&p, 5); Assert::AreEqual<DWORD>(5, p.dwStepCount);
        Phy_SetStepCount(0, 5);

        D3DXMATRIXA16 t; D3DXMatrixIdentity(&t); t._41 = 7;
        Phy_Muliply(&p, &t);
        Phy_Muliply(&p, &t);
        Assert::AreEqual(14.0f, p.matrix._41); Assert::AreEqual(0.0f, p.matrixWorld._41); Assert::AreEqual(0.0f, p.matrixLocal._41);
        D3DXMATRIXA16 scale; D3DXMatrixIdentity(&scale); scale._11 = 2;
        Phy_Muliply(&p, &scale);
        Assert::AreEqual(28.0f, p.matrix._41);
        p.matrixLocal = t; p.matrixWorld = t; p.lpMotion = 0;
        Phy_ClearMatrix(&p);
        Assert::AreEqual(0.0f, p.matrix._41); Assert::AreEqual(0.0f, p.matrixLocal._41); Assert::AreEqual(0.0f, p.matrixWorld._41);
        Assert::AreEqual(1.0f, p.matrix._11);
        p.lpMotion = &m;

        Phy_SetColor(&p, 0.5f, 0.25f, 0.125f, 1.0f);
        Assert::AreEqual(0.5f, p.fA); Assert::AreEqual(0.25f, p.fR); Assert::AreEqual(0.125f, p.fG); Assert::AreEqual(1.0f, p.fB);
        Phy_ChangeTexture(&p, 9);
        Assert::AreEqual(9, p.nTex); Assert::AreEqual(-1, p.nTex2);
        Phy_ChangeMixTexture(&p, 4);
        Assert::AreEqual(9, p.nTex); Assert::AreEqual(4, p.nTex2);
    }

    TEST_METHOD(GetMatrixPicksTheKeyFramesAroundTheFrame)
    {
        D3DXMATRIXA16 k[4][2];
        C3KeyFrame key[4];
        const DWORD pos[4] = { 2, 4, 4, 8 };
        for (int i = 0; i < 4; i++)
        {
            D3DXMatrixIdentity(&k[i][0]); D3DXMatrixIdentity(&k[i][1]);
            k[i][1]._41 = 10.0f * (i + 1);
            key[i].pos = pos[i]; key[i].matrix = k[i];
        }
        C3Motion m;
        Motion_Clear(&m);
        m.dwBoneCount = 2; m.dwFrames = 10; m.dwKeyFrames = 4; m.lpKeyFrame = key;
        D3DXMATRIXA16 out; D3DXMatrixIdentity(&out); out._41 = -1.0f;
        Motion_GetMatrix(&m, 2, &out); Assert::AreEqual(-1.0f, out._41);
        m.nFrame = 0; Motion_GetMatrix(&m, 1, &out); Assert::AreEqual(10.0f, out._41);
        m.nFrame = 2; Motion_GetMatrix(&m, 1, &out); Assert::AreEqual(10.0f, out._41);
        m.nFrame = 3; Motion_GetMatrix(&m, 1, &out); Assert::AreEqual(15.0f, out._41);
        m.nFrame = 4; Motion_GetMatrix(&m, 1, &out); Assert::AreEqual(30.0f, out._41);
        m.nFrame = 5; Motion_GetMatrix(&m, 1, &out); Assert::AreEqual(32.5f, out._41);
        m.nFrame = 8; Motion_GetMatrix(&m, 1, &out); Assert::AreEqual(40.0f, out._41);
        m.nFrame = -1; Motion_GetMatrix(&m, 1, &out); Assert::AreEqual(40.0f, out._41);
    }

    TEST_METHOD(LoadCalculateDrawSave)
    {
        PhyDevice dd;
        if (!dd.dev) { Logger::WriteMessage("no NULLREF device; skipped"); return; }
        std::string dir = MaikiFixtures::Dir();
        BuildPhyFixtures(dir);
        MaikiFixtures::CwdGuard cwd(dir);
        DataFile_Open("phy.dnp");
        int nMotion0 = g_nMotionCount;

        void* f = MaikiFixtures::OpenC3("phy/motion.c3");
        Assert::IsNotNull(f);
        C3Motion* m = 0;
        Assert::IsTrue(Motion_Load(&m, f));
        Common_CloseRes(f);
        Assert::AreEqual<DWORD>(1, m->dwBoneCount); Assert::AreEqual<DWORD>(4, m->dwFrames);
        Assert::AreEqual<DWORD>(2, m->dwKeyFrames);
        Assert::AreEqual<DWORD>(0, m->lpKeyFrame[0].pos); Assert::AreEqual<DWORD>(2, m->lpKeyFrame[1].pos);
        Assert::AreEqual(6.0f, m->lpKeyFrame[1].matrix[0]._43);
        D3DXMATRIXA16 mm;
        m->nFrame = 1; Motion_GetMatrix(m, 0, &mm);
        Assert::AreEqual(1.0f, mm._41); Assert::AreEqual(2.0f, mm._42); Assert::AreEqual(3.0f, mm._43); Assert::AreEqual(1.0f, mm._11);
        m->nFrame = 3; Motion_GetMatrix(m, 0, &mm);
        Assert::AreEqual(2.0f, mm._41);
        m->nFrame = 0; Motion_GetMatrix(m, 0, &mm);
        Assert::AreEqual(0.0f, mm._41); Assert::AreEqual(1.0f, mm._22);
        Assert::AreEqual(1, g_nMotionCount - nMotion0);
        mm._41 = 9.0f;
        Motion_GetMatrix(0, 0, &mm);
        Assert::AreEqual(9.0f, mm._41);

        f = MaikiFixtures::OpenC3("phy/motion_raw.c3");
        Assert::IsNotNull(f);
        C3Motion* mp = 0;
        Assert::IsTrue(Motion_Load(&mp, f));
        Common_CloseRes(f);
        Assert::AreEqual<DWORD>(2, mp->dwKeyFrames); Assert::AreEqual<DWORD>(1, mp->lpKeyFrame[1].pos);
        Assert::AreEqual(5.0f, mp->lpKeyFrame[1].matrix[0]._41); Assert::AreEqual(0.0f, mp->lpKeyFrame[0].matrix[0]._41);
        Assert::AreEqual(2, g_nMotionCount - nMotion0);

        C3MotionTracker tracker;
        tracker.lpMatrix = 0;
        tracker.lpMotion = 0; tracker.lpBlendMotion = mp;
        mm._41 = 9.0f;
        Motion_GetMatrix_Blend(tracker, 0, &mm);
        Assert::AreEqual(9.0f, mm._41);
        tracker.lpMotion = m; tracker.lpBlendMotion = 0;
        m->nFrame = 1;
        Motion_GetMatrix_Blend(tracker, 0, &mm);
        Assert::AreEqual(1.0f, mm._41); Assert::AreEqual(3.0f, mm._43);
        tracker.lpBlendMotion = mp;
        mp->nFrame = 1; mp->fWeight = 0.25f;
        Motion_GetMatrix_Blend(tracker, 0, &mm);
        Assert::AreEqual(0.75f * 1.0f + 0.25f * 5.0f, mm._41, 1e-5f); Assert::AreEqual(1.5f, mm._42, 1e-5f); Assert::AreEqual(2.25f, mm._43, 1e-5f);
        Assert::AreEqual(1.0f, mm._11, 1e-5f); Assert::AreEqual(1.0f, mm._44, 1e-5f);
        m->nFrame = 0;

        f = MaikiFixtures::OpenC3("phy/motion_z.c3");
        Assert::IsNotNull(f);
        Assert::IsTrue(Motion_Load(&mp, f));
        Common_CloseRes(f);
        Assert::AreEqual(2, g_nMotionCount - nMotion0);
        Assert::AreEqual<DWORD>(2, mp->dwKeyFrames); Assert::AreEqual<DWORD>(0, mp->lpKeyFrame[0].pos); Assert::AreEqual<DWORD>(1, mp->lpKeyFrame[1].pos);
        Assert::AreEqual(1.0f, mp->lpKeyFrame[0].matrix[0]._11); Assert::AreEqual(0.0f, mp->lpKeyFrame[0].matrix[0]._41);
        Assert::AreEqual(0.0f, mp->lpKeyFrame[1].matrix[0]._11, 1e-5f); Assert::AreEqual(1.0f, mp->lpKeyFrame[1].matrix[0]._12, 1e-5f);
        Assert::AreEqual(-1.0f, mp->lpKeyFrame[1].matrix[0]._21, 1e-5f); Assert::AreEqual(1.0f, mp->lpKeyFrame[1].matrix[0]._33, 1e-5f);
        Assert::AreEqual(5.0f, mp->lpKeyFrame[1].matrix[0]._41); Assert::AreEqual(0.0f, mp->lpKeyFrame[1].matrix[0]._34); Assert::AreEqual(1.0f, mp->lpKeyFrame[1].matrix[0]._44);

        f = MaikiFixtures::OpenC3("phy/motion_x.c3");
        Assert::IsNotNull(f);
        Assert::IsTrue(Motion_Load(&mp, f));
        Common_CloseRes(f);
        Assert::AreEqual(2, g_nMotionCount - nMotion0);
        Assert::AreEqual<DWORD>(1, mp->lpKeyFrame[1].pos);
        Assert::AreEqual(1.0f, mp->lpKeyFrame[0].matrix[0]._22); Assert::AreEqual(0.0f, mp->lpKeyFrame[0].matrix[0]._14);
        Assert::AreEqual(1.0f, mp->lpKeyFrame[1].matrix[0]._12); Assert::AreEqual(-1.0f, mp->lpKeyFrame[1].matrix[0]._21);
        Assert::AreEqual(5.0f, mp->lpKeyFrame[1].matrix[0]._41); Assert::AreEqual(0.0f, mp->lpKeyFrame[1].matrix[0]._24); Assert::AreEqual(1.0f, mp->lpKeyFrame[1].matrix[0]._44);
        Motion_Unload(&mp);
        Assert::IsNull(mp);
        Assert::AreEqual(1, g_nMotionCount - nMotion0);

        f = MaikiFixtures::OpenC3("phy/phy.c3");
        Assert::IsNotNull(f);
        C3Phy* p = 0;
        Assert::IsTrue(Phy_Load(&p, f, FALSE, FALSE, TRUE));
        char end[4] = { 0 };
        Common_ReadRes(f, end, 4);
        Assert::IsTrue(memcmp(end, "END ", 4) == 0);
        Common_CloseRes(f);
        Assert::AreEqual("maiki", p->lpName);
        Assert::AreEqual<DWORD>(6, p->dwVecCount); Assert::AreEqual<DWORD>(2, p->dwTriCount);
        Assert::AreEqual(-1, p->nTex); Assert::AreEqual(-1, p->nTex2); Assert::IsNotNull(p->vb); Assert::IsNotNull(p->ib);
        Assert::IsNotNull(p->lpIB); Assert::AreEqual<WORD>(5, p->lpIB[5]);
        Assert::IsTrue(p->bNormal == FALSE); Assert::IsTrue(p->bTwoSide == FALSE);
        Assert::AreEqual(1.0f, p->bboxMax.y); Assert::AreEqual(-1.0f, p->bboxMin.z);
        Assert::AreEqual<DWORD>(2, p->dwTexRow); Assert::AreEqual<DWORD>(1, p->Key.dwChangeTexs);
        Assert::AreEqual(3, p->Key.lpChangeTexs[0].nFrame); Assert::AreEqual(3, p->Key.lpChangeTexs[0].nParam[0]);
        Assert::AreEqual(0.25f, p->uvstep.x); Assert::AreEqual(0.5f, p->uvstep.y); Assert::AreEqual<DWORD>(0, p->dwStepCount);
        Assert::AreEqual(1.0f, p->fA); Assert::IsTrue(p->bDraw == TRUE);
        Assert::AreEqual(0.75f, p->lpVB[4].u); Assert::AreEqual(1.0f, p->lpVB[4].pos.z); Assert::AreEqual(1.0f, p->lpVB[4].weight[0]);
        Assert::AreEqual(0.0f, p->lpVB[4].normal.x);
        Assert::IsNull(p->Key.lpAlphas); Assert::IsNull(p->Key.lpDraws);
        Assert::AreEqual<DWORD>(0xFFFFFFFF, p->dwColor); Assert::AreEqual(1.0f, p->matrix._11); Assert::AreEqual(1.0f, p->matrixLocal._11); Assert::AreEqual(1.0f, p->matrixWorld._44);
        PhyOutVertex* ov = 0;
        Assert::IsTrue(SUCCEEDED(p->vb->Lock(0, 0, (void**) &ov, 0)));
        Assert::AreEqual(1.0f, ov[4].x); Assert::AreEqual(1.0f, ov[4].z); Assert::AreEqual(0.75f, ov[4].u); Assert::AreEqual<DWORD>(0xFFFFFFFF, ov[4].color);
        p->vb->Unlock();

        f = MaikiFixtures::OpenC3("phy/phy_mn.c3");
        Assert::IsNotNull(f);
        C3Phy* pn = 0;
        Assert::IsTrue(Phy_Load(&pn, f, TRUE, FALSE, TRUE));
        Common_ReadRes(f, end, 4);
        Assert::IsTrue(memcmp(end, "END ", 4) == 0);
        Common_CloseRes(f);
        Assert::IsTrue(pn->bNormal == TRUE); Assert::IsTrue(pn->bTwoSide == TRUE);
        Assert::AreEqual(0.75f, pn->lpVB[4].u); Assert::AreEqual(1.0f, pn->lpVB[4].normal.y); Assert::AreEqual(1.0f, pn->lpVB[5].normal.z);
        Assert::AreEqual(1.0f, pn->lpVB[3].normal.x);
        Assert::AreEqual(2.0f, pn->lpVB[5].pos.y); Assert::AreEqual(2.0f, pn->lpVB[5].pos.z);
        Assert::IsTrue(SUCCEEDED(pn->vb->Lock(0, 0, (void**) &ov, 0)));
        Assert::AreEqual(2.0f, ov[5].y); Assert::AreEqual(1.0f, ov[5].nz);
        pn->vb->Unlock();
        Assert::AreEqual(0.5f, pn->uvstep.y);

        f = MaikiFixtures::OpenC3("phy/phy_merge.c3");
        Assert::IsNotNull(f);
        C3Phy* pc = 0;
        Assert::IsTrue(Phy_Load(&pc, f, FALSE, TRUE, FALSE));
        Common_ReadRes(f, end, 4);
        Assert::IsTrue(memcmp(end, "END ", 4) == 0);
        Common_CloseRes(f);
        Assert::AreEqual(11.0f, pc->lpVB[1].pos.x);
        Assert::IsTrue(pc->bNormal == TRUE);
        const float h = 0.70710678f;
        Assert::AreEqual(0.0f, pc->lpVB[2].normal.x, 1e-5f); Assert::AreEqual(0.0f, pc->lpVB[2].normal.y, 1e-5f); Assert::AreEqual(-1.0f, pc->lpVB[2].normal.z, 1e-5f);
        Assert::AreEqual(0.0f, pc->lpVB[4].normal.x, 1e-5f); Assert::AreEqual(-1.0f, pc->lpVB[4].normal.y, 1e-5f); Assert::AreEqual(0.0f, pc->lpVB[4].normal.z, 1e-5f);
        const int shared[4] = { 0, 1, 3, 5 };
        for (int i = 0; i < 4; i++)
        {
            Assert::AreEqual(0.0f, pc->lpVB[shared[i]].normal.x, 1e-5f);
            Assert::AreEqual(-h, pc->lpVB[shared[i]].normal.y, 1e-5f);
            Assert::AreEqual(-h, pc->lpVB[shared[i]].normal.z, 1e-5f);
        }
        Assert::IsTrue(SUCCEEDED(pc->vb->Lock(0, 0, (void**) &ov, 0)));
        Assert::AreEqual(-h, ov[3].ny, 1e-5f); Assert::AreEqual(-1.0f, ov[2].nz, 1e-5f);
        pc->vb->Unlock();

        D3DXVECTOR3 nolight(0.0f, 0.0f, 0.0f);
        p->lpMotion = m;
        m->nFrame = 1;
        Assert::IsTrue(Phy_Calculate(p, FALSE, 0, nolight));
        Assert::IsTrue(SUCCEEDED(p->vb->Lock(0, 0, (void**) &ov, 0)));
        Assert::AreEqual<DWORD>(0xFFFFFFFF, ov[0].color); Assert::AreEqual<DWORD>(0xFFFFFFFF, ov[5].color);
        Assert::AreEqual(1.0f + 1.0f, ov[1].x); Assert::AreEqual(2.0f, ov[1].y); Assert::AreEqual(3.0f, ov[1].z);
        Assert::AreEqual(0.25f, ov[1].u); Assert::AreEqual(0.0f, ov[1].v);
        Assert::AreEqual(0.0f + 1.0f, ov[5].x); Assert::AreEqual(1.0f + 2.0f, ov[5].y); Assert::AreEqual(1.0f + 3.0f, ov[5].z);
        p->vb->Unlock();
        Phy_SetStepCount(p, 2);
        Assert::IsTrue(Phy_Calculate(p, FALSE, 0, nolight));
        Assert::IsTrue(SUCCEEDED(p->vb->Lock(0, 0, (void**) &ov, 0)));
        Assert::AreEqual(0.25f + 2 * 0.25f, ov[1].u); Assert::AreEqual(0.0f + 2 * 0.5f, ov[1].v);
        Assert::AreEqual(0.5f + 2 * 0.25f, ov[5].u); Assert::AreEqual(0.75f + 2 * 0.5f, ov[5].v);
        p->vb->Unlock();
        m->nFrame = 3;
        Assert::IsTrue(Phy_Calculate(p, FALSE, 0, nolight));
        Assert::IsTrue(SUCCEEDED(p->vb->Lock(0, 0, (void**) &ov, 0)));
        Assert::AreEqual(1.0f + 2.0f, ov[1].x);
        Assert::AreEqual(0.25f + 0.5f, ov[1].u); Assert::AreEqual(0.0f + 0.5f, ov[1].v);
        p->vb->Unlock();
        Phy_SetStepCount(p, 0);
        D3DXMATRIXA16 shift; D3DXMatrixIdentity(&shift); shift._41 = 7.0f;
        Phy_Muliply(p, &shift);
        m->nFrame = 1;
        Assert::IsTrue(Phy_Calculate(p, FALSE, 0, nolight));
        Assert::IsTrue(SUCCEEDED(p->vb->Lock(0, 0, (void**) &ov, 0)));
        Assert::AreEqual(1.0f + 1.0f, ov[1].x);
        p->vb->Unlock();
        Assert::IsTrue(Phy_Calculate_CPU(p, FALSE, 0, nolight, false));
        Assert::IsTrue(SUCCEEDED(p->vb->Lock(0, 0, (void**) &ov, 0)));
        Assert::AreEqual(1.0f, ov[1].x); Assert::AreEqual(0.0f, ov[1].y);
        p->vb->Unlock();
        Assert::AreEqual<DWORD>(0xFFFFFFFF, p->dwColor);
        Phy_SetColor(p, 1.0f, 0.0f, 1.0f, 0.0f);
        Assert::IsTrue(Phy_Calculate_Lite(p));
        Assert::AreEqual<DWORD>(0xFF00FF00, p->dwColor);
        Assert::IsTrue(SUCCEEDED(p->vb->Lock(0, 0, (void**) &ov, 0)));
        Assert::AreEqual<DWORD>(0xFF00FF00, ov[0].color); Assert::AreEqual<DWORD>(0xFF00FF00, ov[5].color); Assert::AreEqual(1.0f, ov[1].x);
        ov[5].color = 0x12345678;
        p->vb->Unlock();
        Assert::IsTrue(Phy_Calculate_Lite(p));
        Assert::IsTrue(SUCCEEDED(p->vb->Lock(0, 0, (void**) &ov, 0)));
        Assert::AreEqual<DWORD>(0x12345678, ov[5].color);
        p->vb->Unlock();
        Phy_SetColor(p, 1, 1, 1, 1);
        p->bDraw = FALSE;
        Assert::IsTrue(Phy_Calculate(p, FALSE, 0, nolight));
        p->bDraw = TRUE;

        pc->lpMotion = m;
        m->nFrame = 0;
        D3DXVECTOR3 light(0.0f, 0.0f, 3.0f);
        Assert::IsTrue(Phy_Calculate(pc, TRUE, 0x15, light));
        Assert::IsTrue(SUCCEEDED(pc->vb->Lock(0, 0, (void**) &ov, 0)));
        Assert::AreEqual(-1.0f, ov[2].nz, 1e-5f);
        PhyOutVertex lit15[6]; memcpy(lit15, ov, sizeof(lit15));
        pc->vb->Unlock();
        D3DXVECTOR3 back(0.0f, 0.0f, -1.0f);
        Assert::IsTrue(Phy_Calculate(pc, TRUE, 0x16, back));
        Assert::IsTrue(SUCCEEDED(pc->vb->Lock(0, 0, (void**) &ov, 0)));
        Assert::IsTrue(memcmp(lit15, ov, sizeof(lit15)) == 0);
        pc->vb->Unlock();

        pn->lpMotion = m;
        m->lpKeyFrame[0].matrix[0]._22 = 3.0f;
        Assert::IsTrue(Phy_Calculate(pn, TRUE, 0, light));
        Assert::IsTrue(SUCCEEDED(pn->vb->Lock(0, 0, (void**) &ov, 0)));
        Assert::AreEqual(3.0f, ov[1].ny); Assert::AreEqual(1.0f, ov[0].nx);
        pn->vb->Unlock();
        m->lpKeyFrame[0].matrix[0]._22 = 1.0f;

        dd.dev->SetRenderState(D3DRS_DITHERENABLE, TRUE);
        dd.dev->SetRenderState(D3DRS_ALPHAREF, 0);
        if (dd.caps) dd.caps->MaxAnisotropy = 0;
        Phy_Prepare();
        DWORD st = 1;
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_DITHERENABLE, &st))); Assert::AreEqual<DWORD>(FALSE, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_ALPHATESTENABLE, &st))); Assert::AreEqual<DWORD>(TRUE, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_ALPHAREF, &st))); Assert::AreEqual<DWORD>(8, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_ALPHAFUNC, &st))); Assert::AreEqual<DWORD>(D3DCMP_GREATEREQUAL, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_CULLMODE, &st))); Assert::AreEqual<DWORD>(D3DCULL_CW, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetSamplerState(0, D3DSAMP_MINFILTER, &st))); Assert::AreEqual<DWORD>(D3DTEXF_LINEAR, st);
        if (dd.caps)
        {
            dd.caps->MaxAnisotropy = 4;
            Phy_Prepare();
            Assert::IsTrue(SUCCEEDED(dd.dev->GetSamplerState(0, D3DSAMP_MINFILTER, &st))); Assert::AreEqual<DWORD>(D3DTEXF_ANISOTROPIC, st);
            Assert::IsTrue(SUCCEEDED(dd.dev->GetSamplerState(0, D3DSAMP_MAXANISOTROPY, &st))); Assert::AreEqual<DWORD>(2, st);
            Assert::IsTrue(SUCCEEDED(dd.dev->GetSamplerState(0, D3DSAMP_MIPFILTER, &st))); Assert::AreEqual<DWORD>(D3DTEXF_LINEAR, st);
            dd.caps->MaxAnisotropy = 0;
        }

        D3DXMatrixIdentity(&g_IDMatrix);
        D3DXMatrixIdentity(&g_ViewMatrix);
        g_ViewMatrix._43 = 100.0f;
        Assert::IsTrue(Begin3D());
        DWORD nTri0 = g_dwTriTotal;
        D3DMATERIAL9 got, mark;
        ZeroMemory(&mark, sizeof(mark));
        mark.Diffuse.r = 0.75f;
        dd.dev->SetMaterial(&mark);
        dd.dev->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ZERO);
        dd.dev->SetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, D3DMCS_COLOR2);
        Assert::IsTrue(Phy_DrawNormal(p, White(), NULL, FALSE, D3DBLEND_ONE, D3DBLEND_ONE, 0, 0.0f));
        Assert::AreEqual<DWORD>(2, g_dwTriTotal - nTri0);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_SRCBLEND, &st))); Assert::AreEqual<DWORD>(D3DBLEND_ONE, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_ZWRITEENABLE, &st))); Assert::AreEqual<DWORD>(FALSE, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_ALPHABLENDENABLE, &st))); Assert::AreEqual<DWORD>(TRUE, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_CULLMODE, &st))); Assert::AreEqual<DWORD>(D3DCULL_CW, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, &st))); Assert::AreEqual<DWORD>(D3DMCS_COLOR2, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_LIGHTING, &st))); Assert::AreEqual<DWORD>(FALSE, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetMaterial(&got))); Assert::AreEqual(0.75f, got.Diffuse.r);
        D3DMATRIX world;
        Assert::IsTrue(SUCCEEDED(dd.dev->GetTransform(D3DTS_WORLD, &world))); Assert::AreEqual(7.0f, world._41);
        Phy_SetColor(p, 0.5f, 0.25f, 1, 1);
        p->matrixLocal._42 = 2.0f; p->matrixWorld._41 = 3.0f; p->matrixWorld._43 = 5.0f;
        Assert::IsTrue(Phy_DrawNormal(p, White(), &shift, TRUE, D3DBLEND_ONE, D3DBLEND_ONE, 0, 0.125f));
        Assert::AreEqual<DWORD>(6, g_dwTriTotal - nTri0);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_ZWRITEENABLE, &st))); Assert::AreEqual<DWORD>(TRUE, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_SRCBLEND, &st))); Assert::AreEqual<DWORD>(D3DBLEND_SRCALPHA, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_DESTBLEND, &st))); Assert::AreEqual<DWORD>(D3DBLEND_INVSRCALPHA, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_ZFUNC, &st))); Assert::AreEqual<DWORD>(D3DCMP_LESSEQUAL, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetMaterial(&got)));
        Assert::AreEqual(0.125f, got.Diffuse.a); Assert::AreEqual(0.0f, got.Diffuse.r); Assert::AreEqual(0.0f, got.Ambient.a);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetTransform(D3DTS_WORLD, &world)));
        Assert::AreEqual(7.0f + 3.0f, world._41); Assert::AreEqual(2.0f, world._42); Assert::AreEqual(150.0f, world._43); Assert::AreEqual(0.0f, world._33);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetTransform(D3DTS_VIEW, &world))); Assert::AreEqual(100.0f, world._43);
        nTri0 -= 2;
        Phy_SetColor(p, 0, 1, 1, 1);
        dd.dev->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ZERO);
        Assert::IsTrue(Phy_DrawNormal(p, White(), NULL, FALSE, D3DBLEND_ONE, D3DBLEND_ONE, 0, 0.0f));
        Assert::AreEqual<DWORD>(8, g_dwTriTotal - nTri0);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_SRCBLEND, &st))); Assert::AreEqual<DWORD>(D3DBLEND_ZERO, st);
        Phy_SetColor(p, 1, 1, 1, 1);
        p->bDraw = FALSE;
        Assert::IsTrue(Phy_DrawNormal(p, White(), NULL, FALSE, D3DBLEND_ONE, D3DBLEND_ONE, 0, 0.0f));
        Assert::AreEqual<DWORD>(8, g_dwTriTotal - nTri0);
        p->bDraw = TRUE;
        Assert::IsTrue(Phy_DrawAlpha(p, TRUE));
        Assert::AreEqual<DWORD>(8, g_dwTriTotal - nTri0);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_SRCBLEND, &st))); Assert::AreEqual<DWORD>(D3DBLEND_ZERO, st);

        Assert::IsTrue(Phy_Calculate(pn, TRUE, 0, light));
        nTri0 = g_dwTriTotal;
        Assert::IsTrue(Phy_DrawNormal(pn, White(), NULL, FALSE, D3DBLEND_ONE, D3DBLEND_ZERO, 0x14, 0.0f));
        Assert::AreEqual<DWORD>(2, g_dwTriTotal - nTri0);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_CULLMODE, &st))); Assert::AreEqual<DWORD>(D3DCULL_NONE, st);

        C3Texture* t1 = 0; C3Texture* t2 = 0;
        Assert::IsTrue(Texture_Create(&t1, 8, 8, 1, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, 0, TRUE));
        Assert::IsTrue(Texture_Create(&t2, 8, 8, 1, D3DFMT_A8R8G8B8, D3DPOOL_MANAGED, 0, TRUE));
        Phy_ChangeTexture(pn, t1->nID);
        Assert::IsTrue(Phy_DrawNormal(pn, White(), NULL, FALSE, D3DBLEND_ONE, D3DBLEND_ZERO, 0x13, 0.0f));
        Assert::IsTrue(SUCCEEDED(dd.dev->GetTextureStageState(0, D3DTSS_COLORARG2, &st))); Assert::AreEqual<DWORD>(D3DTA_DIFFUSE, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetTextureStageState(0, D3DTSS_TEXCOORDINDEX, &st))); Assert::AreEqual<DWORD>(0, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetTextureStageState(1, D3DTSS_COLOROP, &st))); Assert::AreEqual<DWORD>(D3DTOP_DISABLE, st);
        Phy_ChangeMixTexture(pn, t2->nID);
        Phy_SetFluidReflectSpeed(0.0f, 2.0f);
        Assert::IsTrue(Phy_DrawNormal(pn, White(), NULL, FALSE, D3DBLEND_ONE, D3DBLEND_ZERO, 0x17, 0.0f));
        Assert::IsTrue(SUCCEEDED(dd.dev->GetTextureStageState(1, D3DTSS_COLOROP, &st))); Assert::AreEqual<DWORD>(D3DTOP_MODULATE2X, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetTextureStageState(1, D3DTSS_TEXCOORDINDEX, &st))); Assert::AreEqual<DWORD>(D3DTSS_TCI_CAMERASPACENORMAL, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetTextureStageState(1, D3DTSS_TEXTURETRANSFORMFLAGS, &st))); Assert::AreEqual<DWORD>(D3DTTFF_DISABLE, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetTransform(D3DTS_TEXTURE1, &world)));
        Assert::AreEqual(0.0f, world._41); Assert::IsTrue(world._42 > 0.0f); Assert::AreEqual(1.0f, world._11);
        LPDIRECT3DBASETEXTURE9 set = 0;
        dd.dev->GetTexture(1, &set);
        Assert::IsTrue(set == t2->lpTex);
        if (set) set->Release();
        Assert::IsTrue(Phy_DrawNormal(pn, White(), NULL, FALSE, D3DBLEND_ONE, D3DBLEND_ZERO, 0x15, 0.0f));
        Assert::IsTrue(SUCCEEDED(dd.dev->GetTextureStageState(1, D3DTSS_COLOROP, &st))); Assert::AreEqual<DWORD>(D3DTOP_DISABLE, st);
        Phy_SetFluidReflectSpeed(1.0f, 0.0f);
        Phy_ChangeTexture(pn, -1); Phy_ChangeMixTexture(pn, -1);
        dd.dev->SetTexture(0, 0); dd.dev->SetTexture(1, 0);
        g_lpTex[t1->nID] = 0; g_lpTex[t2->nID] = 0;
        t1->lpTex->Release(); t2->lpTex->Release();

        Phy_SetLight(TRUE, 0.0f, 0.0f, 2.0f, 0x00FF8000, 0x00204080, 0.0f);
        dd.dev->SetRenderState(D3DRS_AMBIENT, 0x12345678);
        dd.dev->SetRenderState(D3DRS_AMBIENTMATERIALSOURCE, D3DMCS_COLOR2);
        Assert::IsTrue(Phy_DrawNormal(p, White(), NULL, FALSE, D3DBLEND_ONE, D3DBLEND_ONE, 0, 0.0f));
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_AMBIENTMATERIALSOURCE, &st))); Assert::AreEqual<DWORD>(D3DMCS_COLOR2, st);
        Phy_SetColor(p, 0.5f, 0.5f, 1, 1);
        Assert::IsTrue(Phy_DrawNormal(p, White(), NULL, TRUE, D3DBLEND_ONE, D3DBLEND_ONE, 0, 0.0f));
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, &st))); Assert::AreEqual<DWORD>(D3DMCS_MATERIAL, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_SPECULARENABLE, &st))); Assert::AreEqual<DWORD>(FALSE, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_LIGHTING, &st))); Assert::AreEqual<DWORD>(FALSE, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_AMBIENTMATERIALSOURCE, &st))); Assert::AreEqual<DWORD>(D3DMCS_MATERIAL, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_AMBIENT, &st))); Assert::AreEqual<DWORD>(0x12345678, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetMaterial(&got)));
        Assert::AreEqual(0.5f, got.Diffuse.a); Assert::AreEqual(1.0f, got.Diffuse.r); Assert::AreEqual(1.0f, got.Ambient.r);
        Phy_SetColor(p, 1, 1, 1, 1);
        D3DLIGHT9 l;
        if (SUCCEEDED(dd.dev->GetLight(0, &l)))
        {
            Assert::IsTrue(l.Type == D3DLIGHT_DIRECTIONAL);
            Assert::AreEqual(0.0f, l.Direction.x); Assert::AreEqual(1.0f, l.Direction.z, 1e-5f);
            Assert::AreEqual(1.0f, l.Diffuse.r, 1e-5f); Assert::AreEqual(128.0f / 255.0f, l.Diffuse.g, 1e-5f); Assert::AreEqual(0.0f, l.Diffuse.b);
            Assert::AreEqual(128.0f / 255.0f, l.Specular.g, 1e-5f); Assert::AreEqual(1.0f, l.Specular.a);
            Assert::AreEqual(0.5f * 32.0f / 255.0f, l.Ambient.r, 1e-5f); Assert::AreEqual(128.0f / 255.0f, l.Ambient.b, 1e-5f); Assert::AreEqual(1.0f, l.Ambient.a);
            Assert::AreEqual(1000.0f, l.Range); Assert::AreEqual(1.0f, l.Attenuation0);
        }
        D3DMATERIAL8 shiny = White();
        shiny.Power = 4.0f;
        Assert::IsTrue(Phy_DrawNormal(p, shiny, NULL, TRUE, D3DBLEND_ONE, D3DBLEND_ONE, 0, 0.0f));
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_SPECULARENABLE, &st))); Assert::AreEqual<DWORD>(TRUE, st);

        PhyOutVertex tri3[3];
        ZeroMemory(tri3, sizeof(tri3));
        tri3[1].x = 1.0f; tri3[2].y = 1.0f;
        Assert::IsFalse(Phy_Draw(0, 1, 0, 0, D3DBLEND_ONE, D3DBLEND_ZERO, TRUE, FALSE) != FALSE);
        nTri0 = g_dwTriTotal;
        Assert::IsTrue(Phy_Draw(tri3, 1, 0, 0, D3DBLEND_ONE, D3DBLEND_ZERO, TRUE, TRUE));
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_CULLMODE, &st))); Assert::AreEqual<DWORD>(D3DCULL_NONE, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_DESTBLEND, &st))); Assert::AreEqual<DWORD>(D3DBLEND_ZERO, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_SPECULARENABLE, &st))); Assert::AreEqual<DWORD>(TRUE, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_LIGHTING, &st))); Assert::AreEqual<DWORD>(FALSE, st);
        D3DMATERIAL8 white = White();
        Assert::IsTrue(Phy_Draw(tri3, 1, 0, &white, D3DBLEND_ONE, D3DBLEND_ZERO, FALSE, TRUE));
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_CULLMODE, &st))); Assert::AreEqual<DWORD>(D3DCULL_CW, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_SPECULARENABLE, &st))); Assert::AreEqual<DWORD>(FALSE, st);
        Assert::AreEqual<DWORD>(0, g_dwTriTotal - nTri0);
        Phy_SetLight(FALSE, 1.0f, 1.0f, 1.0f, 0x00FFFFFF, 0x00666666, 0.0f);
        Assert::IsTrue(Phy_Draw(tri3, 1, 0, &white, D3DBLEND_ONE, D3DBLEND_ZERO, FALSE, TRUE));
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_DIFFUSEMATERIALSOURCE, &st))); Assert::AreEqual<DWORD>(D3DMCS_COLOR1, st);
        End3D();

        Assert::IsFalse(Phy_Save((char*) "phy\\phy_save.c3", pn, FALSE) != FALSE);
        Assert::IsFalse(Motion_Save((char*) "phy\\motion_save.c3", m, FALSE) != FALSE);
        WIN32_FILE_ATTRIBUTE_DATA size;
        Assert::IsTrue(GetFileAttributesExA("phy\\phy_save.c3", GetFileExInfoStandard, &size) != FALSE); Assert::AreEqual<DWORD>(16, size.nFileSizeLow);
        Assert::IsTrue(GetFileAttributesExA("phy\\motion_save.c3", GetFileExInfoStandard, &size) != FALSE); Assert::AreEqual<DWORD>(16, size.nFileSizeLow);

        p->lpMotion = 0; pn->lpMotion = 0; pc->lpMotion = 0;
        Phy_Unload(&p);
        Assert::IsNull(p);
        Phy_Unload(&pn);
        Phy_Unload(&pc);
        Motion_Unload(&m);
        Assert::IsNull(m);
        Assert::AreEqual(0, g_nMotionCount - nMotion0);
    }
};
