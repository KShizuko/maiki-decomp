#include "CppUnitTest.h"
#include <cstddef>
#include <cstring>
#include <string>
#include <vector>
#include <type_traits>
#include "3DEffect.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(I3DEffect) == 4, "");
static_assert(_EFFECT_PART_MAX_ == 32, "");
static_assert(std::is_same<decltype(&EffectCreate), I3DEffect* (*)(char*)>::value, "");
static_assert(std::is_same<decltype(&DestroyShapeInfo), void (*)(ShapeBackupInfo*&, int)>::value && std::is_same<decltype(&DestroyPtclInfo), void (*)(PTCL_INFO*&)>::value, "");

namespace
{
    struct FxDevice
    {
        LPDIRECT3D9 d3d;
        LPDIRECT3DDEVICE9 dev;
        LPDIRECT3DDEVICE9* slot;
        FxDevice() : d3d(0), dev(0), slot(0)
        {
            HMODULE h = GetModuleHandleA("C3_CORE_DLL.dll");
            slot = h ? (LPDIRECT3DDEVICE9*) GetProcAddress(h, "?g_D3DDevice@@3PAUIDirect3DDevice8@@A") : 0;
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
        ~FxDevice()
        {
            if (slot) *slot = 0;
            if (dev) dev->Release();
            if (d3d) d3d->Release();
        }
    };

    struct FxBlob
    {
        std::vector<BYTE> v;
        void Raw(const void* p, size_t n) { const BYTE* b = (const BYTE*) p; v.insert(v.end(), b, b + n); }
        void U32(DWORD d) { Raw(&d, 4); }
        void U16(WORD w) { Raw(&w, 2); }
        void F32(float f) { Raw(&f, 4); }
        void Vec(float x, float y, float z) { F32(x); F32(y); F32(z); }
        void Str(const char* s) { U32((DWORD) strlen(s)); Raw(s, strlen(s)); }
        void Mat(const D3DXMATRIX& m) { Raw(&m, 64); }
        void Chunk(const char* id, const FxBlob& body) { Raw(id, 4); U32((DWORD) body.v.size()); Raw(&body.v[0], body.v.size()); }
        void Vertex(float x, float y, float z, float u, float tv)
        {
            F32(x); F32(y); F32(z);
            for (int i = 0; i < 9; i++) F32(0.0f);
            F32(u); F32(tv); U32(0);
            U32(0); U32(0);
            F32(1.0f); F32(0.0f);
        }
    };

    void FxWrite(const std::string& path, const void* data, DWORD size)
    {
        HANDLE h = CreateFileA(path.c_str(), GENERIC_WRITE, 0, 0, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, 0);
        if (h == INVALID_HANDLE_VALUE) return;
        DWORD w = 0;
        ::WriteFile(h, data, size, &w, 0);
        CloseHandle(h);
    }

    std::string FxDir()
    {
        std::string f = __FILE__;
        return f.substr(0, f.find_last_of("\\/")) + "\\fixtures";
    }

    void BuildFxFixtures(const std::string& dir)
    {
        CreateDirectoryA(dir.c_str(), 0);
        DWORD hdr[3] = { 0, 0, 12 };
        FxWrite(dir + "\\gfx.wdf", hdr, sizeof(hdr));
        CreateDirectoryA((dir + "\\gfx").c_str(), 0);

        D3DXMATRIX id; D3DXMatrixIdentity(&id);
        D3DXMATRIX tr; D3DXMatrixIdentity(&tr); tr._41 = 2; tr._42 = 4; tr._43 = 6;
        FxBlob ph;
        ph.Str("fxmesh"); ph.U32(0); ph.U32(3); ph.U32(3);
        ph.Vertex(0, 0, 0, 0.0f, 0.0f); ph.Vertex(1, 0, 0, 0.25f, 0.0f); ph.Vertex(0, 1, 0, 0.0f, 0.25f);
        ph.Vertex(0, 0, 1, 0.5f, 0.5f); ph.Vertex(1, 0, 1, 0.75f, 0.5f); ph.Vertex(0, 1, 1, 0.5f, 0.75f);
        ph.U32(1); ph.U32(1);
        for (WORD i = 0; i < 6; i++) ph.U16(i);
        ph.Str("none.bmp");
        ph.Vec(-1, -1, -1); ph.Vec(1, 1, 1);
        ph.Mat(id);
        ph.U32(1); ph.U32(0); ph.U32(0); ph.U32(0);
        ph.Raw("STEP", 4); ph.F32(0.0f); ph.F32(0.0f);
        FxBlob mo;
        mo.U32(1); mo.U32(4); mo.Raw("KKEY", 4); mo.U32(2);
        mo.U32(0); mo.Mat(id);
        mo.U32(2); mo.Mat(tr);
        mo.U32(0);
        FxBlob pt;
        pt.Str("spark"); pt.Str("gfx/tex.bmp"); pt.U32(2); pt.U32(2); pt.U32(2);
        pt.U32(2); pt.Vec(0, 0, 0); pt.Vec(1, 1, 1); pt.F32(0.0f); pt.F32(0.75f); pt.F32(0.5f); pt.F32(1.0f); pt.Mat(id);
        pt.U32(0);
        FxBlob ex;
        ex.Str("sparkex"); ex.Str("gfx/tex.bmp"); ex.U32(2); ex.U32(2); ex.U32(2);
        ex.U32(2); ex.U16(7); ex.U16(9); ex.Vec(0, 0, 0); ex.Vec(1, 1, 1); ex.F32(0.0f); ex.F32(0.75f); ex.F32(0.5f); ex.F32(1.0f); ex.Mat(id);
        ex.U32(0);

        FxBlob fx;
        fx.Raw("MAXFILE C3 00001", 16);
        fx.Chunk("PHY ", ph);
        fx.Chunk("MOTI", mo);
        fx.Chunk("PTCL", pt);
        fx.Chunk("PTCX", ex);
        FxWrite(dir + "\\gfx\\fx.c3", &fx.v[0], (DWORD) fx.v.size());
        FxBlob mesh;
        mesh.Raw("MAXFILE C3 00001", 16);
        mesh.Chunk("PHY ", ph);
        mesh.Chunk("MOTI", mo);
        FxWrite(dir + "\\gfx\\mesh.c3", &mesh.v[0], (DWORD) mesh.v.size());
        FxWrite(dir + "\\gfx\\empty.c3", "MAXFILE C3 00001", 16);
        FxBlob sh;
        sh.Str("blade"); sh.U32(1); sh.U32(2); sh.Vec(0, 0, 0); sh.Vec(0, 1, 0); sh.Str("none"); sh.U32(2);
        FxBlob sm;
        sm.U32(2); sm.Mat(id); sm.Mat(id);
        FxBlob shape;
        shape.Raw("MAXFILE C3 00001", 16);
        shape.Chunk("SHAP", sh);
        shape.Chunk("SMOT", sm);
        FxWrite(dir + "\\gfx\\shape.c3", &shape.v[0], (DWORD) shape.v.size());

        FxBlob bmp;
        const int w = 8, h = 4; const DWORD pitch = (w * 3 + 3) & ~3, size = 54 + pitch * h;
        bmp.Raw("BM", 2); bmp.U32(size); bmp.U32(0); bmp.U32(54);
        bmp.U32(40); bmp.U32(w); bmp.U32(h); bmp.U16(1); bmp.U16(24); bmp.U32(0); bmp.U32(pitch * h); bmp.U32(0); bmp.U32(0); bmp.U32(0); bmp.U32(0);
        for (DWORD i = 0; i < pitch * h; i++) bmp.v.push_back(0x80);
        FxWrite(dir + "\\gfx\\tex.bmp", &bmp.v[0], (DWORD) bmp.v.size());
    }

    struct FxCwd
    {
        char old[MAX_PATH];
        FxCwd(const std::string& dir) { GetCurrentDirectoryA(MAX_PATH, old); SetCurrentDirectoryA(dir.c_str()); }
        ~FxCwd() { SetCurrentDirectoryA(old); }
    };

    template <class T> T At(void* obj, size_t off) { T t; memcpy(&t, (BYTE*) obj + off, sizeof(T)); return t; }

    void FillShape(C3Shape* s, BYTE b)
    {
        void* p = 0;
        Assert::IsTrue(SUCCEEDED(s->vb->Lock(0, 0, &p, 0)));
        memset(p, b, s->dwVecPairs * 2 * sizeof(ShapeOutVertex));
        s->vb->Unlock();
    }
}

TEST_CLASS(Graphic3DEffect)
{
public:
    TEST_METHOD(LoadBindDrawAndRelease)
    {
        FxDevice dd;
        if (!dd.dev) { Logger::WriteMessage("no NULLREF device; skipped"); return; }
        std::string dir = FxDir();
        BuildFxFixtures(dir);
        FxCwd cwd(dir);
        CMyBitmap::PackFileOpen("gfx.wdf");

        Assert::IsNull(EffectCreate(0));
        Assert::IsNull(EffectCreate((char*) "gfx/missing.c3"));
        I3DEffect* none = EffectCreate((char*) "gfx/empty.c3");
        Assert::IsNotNull(none);
        Assert::AreEqual<DWORD>(0, none->GetFrames());
        Assert::IsNull(none->CreateShapeInfo());
        Assert::IsNull(none->CreatePtclInfo());
        none->Draw(TRUE, 5, 6, 0);
        Assert::AreEqual<DWORD>(0, none->Release());

        I3DEffect* fx = EffectCreate((char*) "gfx/fx.c3");
        Assert::IsNotNull(fx);
        Assert::AreEqual<DWORD>(1, fx->GetPhyAmount());
        Assert::AreEqual<DWORD>(1, fx->GetPtclAmount());
        Assert::AreEqual<DWORD>(0, fx->GetShapeAmount());
        Assert::AreEqual<DWORD>(4, fx->GetPhyFrames(0));
        Assert::AreEqual<DWORD>(2, fx->GetPtclFrames(0));
        Assert::AreEqual<DWORD>(4, fx->GetFrames());
        void** vt = *(void***) fx;
        typedef DWORD (__fastcall *FnDword)(void*, void*);
        Assert::AreEqual<DWORD>(1, ((FnDword) vt[12])(fx, 0));
        Assert::AreEqual<DWORD>(1, ((FnDword) vt[15])(fx, 0));
        Assert::AreEqual<DWORD>(4, ((FnDword) vt[18])(fx, 0));
        Assert::AreEqual<DWORD>(0, ((FnDword) vt[20])(fx, 0));

        fx->SetFrames(1);
        fx->SetPtclCurFrame(0, 0);
        fx->SetPhyCurFrame(0, 2);
        fx->ResetShape();
        Assert::IsNull(fx->CreateShapeInfo());
        fx->BackupShapeInfo(0); fx->RestoreShapeInfo(0);
        ShapeBackupInfo* pShapeInfo = 0;
        DestroyShapeInfo(pShapeInfo, 3);

        PTCL_INFO* pInfo = fx->CreatePtclInfo();
        Assert::IsNotNull(pInfo);
        fx->SetPtclInfo(0);
        fx->SetPtclInfo(pInfo);

        I3DMotion* mo = MotionCreate((char*) "gfx/mesh.c3");
        I3DObj* obj = MeshCreate((char*) "gfx/mesh.c3");
        Assert::IsNotNull(mo); Assert::IsNotNull(obj);
        obj->SetMotion(mo);
        obj->Move(3.0f, 0.0f, 0.0f);
        D3DXMATRIXA16 moved = *obj->GetPhyMatrix(0);
        obj->Muliply(&moved);
        typedef void (__fastcall *FnBind2)(void*, void*, void*, void*);
        typedef void (__fastcall *FnBind)(void*, void*, void*);
        ((FnBind2) vt[3])(fx, 0, obj, 0);
        D3DXMATRIX own = At<D3DXMATRIX>(fx, 0x314);
        Assert::AreEqual(6.0f, own._41); Assert::AreEqual(1.0f, own._11);
        D3DXMATRIXA16 m; D3DXMatrixIdentity(&m); m._41 = 1.0f; m._42 = 5.0f;
        D3DXMATRIXA16 twice; D3DXMatrixIdentity(&twice); twice._11 = 2.0f;
        obj->Muliply(&twice);
        fx->Bind(obj, &m);
        own = At<D3DXMATRIX>(fx, 0x314);
        Assert::AreEqual(14.0f, own._41); Assert::AreEqual(5.0f, own._42); Assert::AreEqual(2.0f, own._11);
        ((FnBind) vt[10])(fx, 0, &m);
        own = At<D3DXMATRIX>(fx, 0x314);
        Assert::AreEqual(1.0f, own._41); Assert::AreEqual(5.0f, own._42); Assert::AreEqual(1.0f, own._11);

        I3DTexture* tex = TextureCreate("gfx/tex.bmp", 0, 0);
        Assert::IsNotNull(tex);
        fx->SetTexture(0);
        fx->SetTexture(tex);
        fx->SetColor(0x80FF8040);
        fx->Move(1.0f, 2.0f, 3.0f); fx->Rotate(0.1f, 0.0f, 0.0f); fx->Scale(2.0f, 2.0f, 2.0f);

        Assert::IsTrue(CMyBitmap::Begin3D() != FALSE);
        DWORD nTri0 = CMyBitmap::GetShowTriTotal();
        ((void (__fastcall *)(void*, void*, BOOL, int, int, DWORD)) vt[4])(fx, 0, TRUE, D3DBLEND_SRCALPHA, D3DBLEND_INVSRCALPHA, 7);
        Assert::AreEqual<DWORD>(7, At<C3Phy*>(fx, 0x214)->dwStepCount);
        Assert::AreEqual(0.0f, At<D3DXMATRIX>(fx, 0x314)._41);
        Assert::IsTrue(CMyBitmap::GetShowTriTotal() - nTri0 >= 2);
        fx->Draw(FALSE, D3DBLEND_SRCALPHA, D3DBLEND_ONE, 3);
        Assert::AreEqual<DWORD>(3, At<C3Phy*>(fx, 0x214)->dwStepCount);
        Assert::IsTrue(CMyBitmap::End3D() != FALSE);

        DestroyPtclInfo(pInfo);
        Assert::IsNull(pInfo);
        DestroyPtclInfo(pInfo);
        Assert::AreEqual<DWORD>(0, ((FnDword) vt[0])(fx, 0));
        Assert::AreEqual<DWORD>(0, obj->Release());
        Assert::AreEqual<DWORD>(0, mo->Release());
        CMyBitmap::PrepareSprite();
    }

    TEST_METHOD(ShapeBackupAndRestore)
    {
        FxDevice dd;
        if (!dd.dev) { Logger::WriteMessage("no NULLREF device; skipped"); return; }
        std::string dir = FxDir();
        BuildFxFixtures(dir);
        FxCwd cwd(dir);
        CMyBitmap::PackFileOpen("gfx.wdf");
        I3DEffect* fx = EffectCreate((char*) "gfx/shape.c3");
        Assert::IsNotNull(fx);
        Assert::AreEqual<DWORD>(1, fx->GetShapeAmount());
        C3Shape* s = At<C3Shape*>(fx, 8);
        Assert::IsNotNull(s->vb);
        const size_t bytes = (s->dwSegment + 1) * 2 * sizeof(ShapeOutVertex);
        ShapeBackupInfo* info = fx->CreateShapeInfo();
        Assert::IsNotNull(info);
        FillShape(s, 0x5A);
        s->dwSegmentCur = 3; s->bFrist = FALSE;
        s->last[0] = D3DXVECTOR3(1, 2, 3); s->last[1] = D3DXVECTOR3(4, 5, 6);
        fx->BackupShapeInfo(info);
        for (size_t i = 0; i < bytes; i++) Assert::AreEqual<int>(0x5A, ((BYTE*) info->vb)[i]);
        Assert::AreEqual<DWORD>(3, info->dwSegmentCur); Assert::AreEqual(2.0f, info->last[0].y); Assert::AreEqual(6.0f, info->last[1].z);

        FillShape(s, 0x11);
        fx->ResetShape();
        Assert::AreEqual<DWORD>(0, s->dwSegmentCur); Assert::IsTrue(s->bFrist != FALSE);
        fx->RestoreShapeInfo(info);
        Assert::AreEqual<DWORD>(3, s->dwSegmentCur); Assert::IsTrue(s->bFrist == FALSE);
        void* p = 0;
        Assert::IsTrue(SUCCEEDED(s->vb->Lock(0, 0, &p, D3DLOCK_READONLY)));
        bool same = memcmp(p, info->vb, bytes) == 0 && *(BYTE*) p == 0x5A;
        s->vb->Unlock();
        Assert::IsTrue(same);
        DestroyShapeInfo(info, 1);
        Assert::IsNull(info);
        Assert::AreEqual<DWORD>(0, fx->Release());
        CMyBitmap::PrepareSprite();
    }
};
