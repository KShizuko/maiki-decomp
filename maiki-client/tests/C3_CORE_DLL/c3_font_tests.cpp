#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include <string>
#include <vector>
#include "c3_font.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(offsetof(C3Font, lpBuffer) == 0x000 && offsetof(C3Font, hDC) == 0x004, "");
static_assert(offsetof(C3Font, font) == 0x008 && offsetof(C3Font, bitmap) == 0x00C, "");
static_assert(offsetof(C3Font, szName) == 0x010 && sizeof(((C3Font*) 0)->szName) == 256, "");
static_assert(offsetof(C3Font, nSize) == 0x110, "");
static_assert(offsetof(C3Font, lpChar) == 0x114 && sizeof(((C3Font*) 0)->lpChar) == 0x40000, "");
static_assert(offsetof(C3Font, vecTexture) == 0x40114 && offsetof(C3Font, nTexX) == 0x40114 + sizeof(std::vector<LPDIRECT3DTEXTURE9>) && offsetof(C3Font, nTexY) == offsetof(C3Font, nTexX) + 4, "");
#ifdef _DEBUG
static_assert(sizeof(C3Font) == 0x4012C, "");
#endif

static_assert(sizeof(C3Char) == 0x14, "");
static_assert(offsetof(C3Char, Char) == 0 && offsetof(C3Char, nTexture) == 2 && offsetof(C3Char, fLeft) == 4 && offsetof(C3Char, fTop) == 8, "");
static_assert(offsetof(C3Char, fRight) == 0xC && offsetof(C3Char, fBottom) == 0x10, "");

static_assert(sizeof(FontVertex) == 0x1C, "");
static_assert(offsetof(FontVertex, x) == 0 && offsetof(FontVertex, y) == 4 && offsetof(FontVertex, z) == 8 && offsetof(FontVertex, rhw) == 0xC, "");
static_assert(offsetof(FontVertex, color) == 0x10 && offsetof(FontVertex, u) == 0x14 && offsetof(FontVertex, v) == 0x18, "");
static_assert(FONT_VERTEX == 0x144, "");

static_assert(std::is_same<decltype(&Font_Create), BOOL (*)(C3Font**, LPCSTR, int)>::value, "");
static_assert(std::is_same<decltype(&Font_Draw), BOOL (*)(C3Font*, float, float, D3DCOLOR, LPCSTR)>::value, "");
static_assert(std::is_same<decltype(&Font_DrawBegin), void (*)(void)>::value && std::is_same<decltype(&Font_DrawEnd), bool (*)(void)>::value, "");
static_assert(std::is_same<decltype(&Font_SaveFontTexture), bool (*)(void)>::value, "");
static_assert(std::is_same<decltype(&Font_Release), void (*)(C3Font**)>::value && std::is_same<decltype(&Font_Prepare), void (*)(void)>::value, "");
static_assert(std::is_same<decltype(&Font_CheckPixel), BOOL (*)(C3Font*, LPCSTR, DWORD)>::value, "");
static_assert(std::is_same<decltype(&Font_Clear),void (*)(C3Font*)>::value && std::is_same<decltype(&Char_Clear), void (*)(C3Char*)>::value, "");

namespace
{
    struct DllDevice
    {
        LPDIRECT3D9 d3d;
        LPDIRECT3DDEVICE9 dev;
        LPDIRECT3DDEVICE9* slot;
        DllDevice() : d3d(0), dev(0), slot(0)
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
        ~DllDevice()
        {
            if (slot) *slot = 0;
            if (dev) dev->Release();
            if (d3d) d3d->Release();
        }
    };

    WORD Texel(LPDIRECT3DTEXTURE9 tex, UINT x, UINT y)
    {
        D3DLOCKED_RECT lr;
        Assert::IsTrue(SUCCEEDED(tex->LockRect(0, &lr, 0, D3DLOCK_READONLY)));
        WORD v = *(const WORD*) ((const BYTE*) lr.pBits + y * lr.Pitch + x * 2);
        tex->UnlockRect(0);
        return v;
    }
}

TEST_CLASS(C3FontHeader)
{
public:
    TEST_METHOD(GlyphTableIndexIsLeadByteTimes256PlusTrail)
    {
        C3Font* f = 0;
        const char* gbk = "\xB0\xA1";
        size_t off = (size_t) &f->lpChar[(BYTE) gbk[0]][(BYTE) gbk[1]];
        Assert::AreEqual<size_t>(0x114 + 4 * (0xB0 * 256 + 0xA1), off);
        Assert::AreEqual<size_t>(0x114 + 4 * 'A', (size_t) &f->lpChar[0]['A']);
    }
};

TEST_CLASS(C3FontFunctions)
{
public:
    TEST_METHOD(CharClearAndFontClear)
    {
        C3Char c; memset(&c, 0xCD, sizeof(c));
        Char_Clear(&c);
        Assert::AreEqual('\0', c.Char[0]); Assert::AreEqual('\0', c.Char[1]);
        Assert::AreEqual<int>((short) 0xCDCD, c.nTexture);

        C3Font* f = new C3Font;
        memset(f, 0xCD, offsetof(C3Font, vecTexture));
        f->nTexX = f->nTexY = 5;
        f->nSize = 20;
        Font_Clear(f);
        Assert::IsNull(f->lpBuffer); Assert::IsNull(f->hDC);
        Assert::AreEqual(0, f->nSize);
        Assert::AreEqual(0, f->nTexX); Assert::AreEqual(0, f->nTexY);
        Assert::IsNull(f->font); Assert::IsNull(f->bitmap);
        Assert::IsNull(f->lpChar[0][0]); Assert::IsNull(f->lpChar[255][255]);
        delete f;
    }

    TEST_METHOD(CreateBuildsTheGdiSurfaceAndSizes)
    {
        C3Font* f = 0;
        Assert::IsTrue(Font_Create(&f, "Arial", 18));
        Assert::IsNotNull(f);
        Assert::AreEqual(18, f->nSize);
        BITMAP bmp;
        Assert::IsTrue(GetObjectA(f->bitmap, sizeof(bmp), &bmp) != 0); Assert::AreEqual<long>(32, bmp.bmWidth);
        Assert::AreEqual("Arial", f->szName);
        Assert::IsNotNull(f->hDC); Assert::IsNotNull(f->font); Assert::IsNotNull(f->bitmap); Assert::IsNotNull(f->lpBuffer);
        Font_Release(&f);
        Assert::IsNull(f);
        Font_Release(&f);
    }

    TEST_METHOD(DrawPacksTheCharactersIntoSharedTextures)
    {
        DllDevice dd;
        if (!dd.dev) { Logger::WriteMessage("no NULLREF device; skipped"); return; }
        C3Font* f = 0;
        Assert::IsTrue(Font_Create(&f, "Arial", 20));
        Assert::IsTrue(Begin3D());
        DWORD nTri0 = g_dwTriTotal;
        Assert::IsTrue(Font_Draw(f, 10.0f, 20.0f, 0xFFFFFFFF, "H"));
        Assert::AreEqual<DWORD>(2, g_dwTriTotal - nTri0);
        C3Char* a = f->lpChar[0]['H'];
        Assert::IsNotNull(a);
        Assert::IsNull(f->lpChar['H'][0]);
        Assert::AreEqual<size_t>(1, f->vecTexture.size());
        D3DSURFACE_DESC desc;
        f->vecTexture[0]->GetLevelDesc(0, &desc);
        Assert::AreEqual<int>(D3DFMT_A4R4G4B4, desc.Format);
        Assert::AreEqual<unsigned>(512, desc.Width); Assert::AreEqual<unsigned>(512, desc.Height);
        Assert::AreEqual(0.0f, a->fLeft); Assert::AreEqual(0.0f, a->fTop); Assert::AreEqual(12.0f / 512.0f, a->fRight); Assert::AreEqual(32.0f / 512.0f, a->fBottom);
        Assert::AreEqual(14, f->nTexX); Assert::AreEqual(0, f->nTexY);
        int nInk = 0;
        for (UINT y = 0; y < 32; y++)
            for (UINT x = 0; x < 12; x++)
            {
                WORD t = Texel(f->vecTexture[0], x, y);
                Assert::IsTrue(t == 0 || t == 0xFFFF);
                Assert::IsTrue((t != 0) == (((f->lpBuffer[y * 32 + x] >> 4) & 0xF) != 0));
                if (t) nInk++;
            }
        Assert::IsTrue(nInk > 0);
        Assert::IsTrue(Font_Draw(f, 0.0f, 0.0f, 0xFF00FF00, "H"));
        Assert::IsTrue(a == f->lpChar[0]['H']);
        Assert::AreEqual(14, f->nTexX);
        Assert::AreEqual<DWORD>(4, g_dwTriTotal - nTri0);
        int n = 1;
        for (int c = 0x20; n < 37; c++)
            if (c != 'H') { char s[2] = { (char) c, 0 }; Assert::IsTrue(Font_Draw(f, 0.0f, 0.0f, 0xFFFFFFFF, s)); n++; }
        Assert::AreEqual(14, f->nTexX); Assert::AreEqual(34, f->nTexY);
        f->nTexX = 505; f->nTexY = 14 * 34;
        Assert::IsTrue(Font_Draw(f, 0.0f, 0.0f, 0xFFFFFFFF, "z"));
        Assert::AreEqual<size_t>(2, f->vecTexture.size());
        Assert::AreEqual(14, f->nTexX); Assert::AreEqual(0, f->nTexY);
        Assert::AreEqual<int>(a->nTexture + 1, f->lpChar[0]['z']->nTexture);
        Assert::IsTrue(Font_Draw(f, 0.0f, 0.0f, 0xFFFFFFFF, "\xB0\xA1"));
        C3Char* g = IsDBCSLeadByte(0xB0) ? f->lpChar[0xB0][0xA1] : f->lpChar[0][0xB0];
        Assert::IsNotNull(g);
        Assert::AreEqual((IsDBCSLeadByte(0xB0) ? 20.0f : 12.0f) / 512.0f, g->fRight - g->fLeft, 1e-6f);
        End3D();
        Font_Release(&f);
        Assert::IsNull(f);
    }

    TEST_METHOD(DrawBeginAndEndCollectTheQuads)
    {
        DllDevice dd;
        if (!dd.dev) { Logger::WriteMessage("no NULLREF device; skipped"); return; }
        C3Font* f = 0;
        Assert::IsTrue(Font_Create(&f, "Arial", 16));
        Assert::IsFalse(Font_DrawEnd());
        Assert::IsTrue(Begin3D());
        DWORD nTri0 = g_dwTriTotal;
        Font_DrawBegin();
        Assert::IsTrue(Font_Draw(f, 1.0f, 2.0f, 0xFFFFFFFF, "a"));
        Assert::IsTrue(Font_Draw(f, 9.0f, 2.0f, 0xFFFFFFFF, "b"));
        Assert::IsTrue(Font_Draw(f, 17.0f, 2.0f, 0xFFFFFFFF, "a"));
        Assert::AreEqual<DWORD>(0, g_dwTriTotal - nTri0);
        Assert::IsTrue(Font_DrawEnd());
        Assert::AreEqual<DWORD>(6, g_dwTriTotal - nTri0);
        LPDIRECT3DBASETEXTURE9 set = 0;
        dd.dev->GetTexture(0, &set);
        Assert::IsTrue(set == f->vecTexture[0]);
        if (set) set->Release();
        Assert::IsFalse(Font_DrawEnd());
        Font_DrawBegin();
        Assert::IsTrue(Font_DrawEnd());
        Assert::AreEqual<DWORD>(6, g_dwTriTotal - nTri0);
        End3D();
        dd.dev->SetTexture(0, 0);
        Font_Release(&f);
    }

    TEST_METHOD(CheckPixelCountsTheInkOfACharacter)
    {
        C3Font* f = 0;
        Assert::IsTrue(Font_Create(&f, "Arial", 16));
        Assert::IsFalse(Font_CheckPixel(f, " ", 1) != FALSE);
        Assert::IsFalse(Font_CheckPixel(f, " ", 0) != FALSE);
        Assert::IsTrue(Font_CheckPixel(f, "A", 1) != FALSE);
        Assert::IsTrue(Font_CheckPixel(f, "A", 4) != FALSE);
        Assert::IsFalse(Font_CheckPixel(f, "A", 100000) != FALSE);
        Assert::IsTrue(Font_CheckPixel(f, "A", 0) != FALSE);
        Assert::IsFalse(Font_CheckPixel(f, " ", 1) != FALSE);
        Font_Release(&f);
    }

    TEST_METHOD(PrepareSetsTheStateList)
    {
        DllDevice dd;
        if (!dd.dev) { Logger::WriteMessage("no NULLREF device; skipped"); return; }
        dd.dev->SetRenderState(D3DRS_FILLMODE, D3DFILL_WIREFRAME);
        dd.dev->SetRenderState(D3DRS_LIGHTING, TRUE);
        dd.dev->SetRenderState(D3DRS_DITHERENABLE, TRUE);
        Font_Prepare();
        DWORD st = 0;
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_FILLMODE, &st))); Assert::AreEqual<DWORD>(D3DFILL_SOLID, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_LIGHTING, &st))); Assert::AreEqual<DWORD>(FALSE, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_DITHERENABLE, &st))); Assert::AreEqual<DWORD>(FALSE, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_CULLMODE, &st))); Assert::AreEqual<DWORD>(D3DCULL_NONE, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetRenderState(D3DRS_SHADEMODE, &st))); Assert::AreEqual<DWORD>(D3DSHADE_FLAT, st);
        Assert::IsTrue(SUCCEEDED(dd.dev->GetSamplerState(0, D3DSAMP_MINFILTER, &st))); Assert::AreEqual<DWORD>(D3DTEXF_POINT, st);
    }
};
