#include "CppUnitTest.h"
#include <windows.h>
#include <cstring>
#include <cstddef>
#include <type_traits>
#include "Game3DEffectEx.h"
#include "role3d_fakes.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(IGame3DEffect) == 4, "");
static_assert(sizeof(IGame3DEffectHandler) == 4, "");
static_assert(std::is_same<decltype(&Game3DEffectCreate), IGame3DEffect* (*)(IGame3DEffectHandler*)>::value, "");
static_assert(sizeof(Game3DEffectExInfo) == 0xE8, "");
static_assert(offsetof(Game3DEffectExInfo, dwShowCount) == 0xE4, "");
static_assert(offsetof(Game3DEffectExInfo, szIndex) == 0x08, "");
static_assert(offsetof(Game3DEffectExInfo, dwTimeDelay) == 0x48 && offsetof(Game3DEffectExInfo, dwTimeBegin) == 0x50, "");
static_assert(offsetof(Game3DEffectExInfo, dwLoopTime) == 0x58 && offsetof(Game3DEffectExInfo, dwLoopInterval) == 0x5C, "");
static_assert(offsetof(Game3DEffectExInfo, nOffsetZ) == 0x68 && offsetof(Game3DEffectExInfo, nState) == 0x6C, "");
static_assert(offsetof(Game3DEffectExInfo, bAutoDelete) == 0x70 && offsetof(Game3DEffectExInfo, nASB) == 0x74 && offsetof(Game3DEffectExInfo, nADB) == 0x94, "");
static_assert(offsetof(Game3DEffectExInfo, fPosX) == 0xB4 && offsetof(Game3DEffectExInfo, fScaleX) == 0xC0 && offsetof(Game3DEffectExInfo, fRotateX) == 0xCC, "");
static_assert(offsetof(Game3DEffectExInfo, dwColor) == 0xD8 && offsetof(Game3DEffectExInfo, dwPauseTime) == 0xDC && offsetof(Game3DEffectExInfo, nId) == 0xE0, "");
static_assert(sizeof(Game3DEffectIdInfo) == 0x18, "");
static_assert(offsetof(Game3DEffectIdInfo, bLoaded) == 0x14, "");
static_assert(offsetof(Game3DEffectIdInfo, pPtclInfo) == 0x08 && offsetof(Game3DEffectIdInfo, pShapeInfoBuf) == 0x0C && offsetof(Game3DEffectIdInfo, nShapes) == 0x10, "");

namespace
{
    struct Handler : IGame3DEffectHandler
    {
        int nCalls[5];
        IGame3DEffect* pEffect;
        int nFoundOnDelete;
        Handler() : pEffect(NULL), nFoundOnDelete(0) { memset(nCalls, 0, sizeof(nCalls)); }
        virtual void OnStart(int) { nCalls[0]++; }
        virtual void OnLoop(int) { nCalls[1]++; }
        virtual void OnLoopGap(int) { nCalls[2]++; }
        virtual void OnEnd(int) { nCalls[3]++; }
        virtual void OnDelete(int nId) { nCalls[4]++; if (pEffect && (pEffect->GetId("fx") == nId || pEffect->GetId("fx2") == nId)) nFoundOnDelete++; }
    };
}

TEST_CLASS(Game3DEffectEx)
{
public:
    TEST_METHOD(ARecordsLife)
    {
        Fakes::ResetAll();
        Handler handler;
        IGame3DEffect* p = Game3DEffectCreate(&handler);
        int nId0 = p->Add("fx", false);
        int nId1 = p->Add("fx2", false);
        Assert::IsTrue(nId0 != -1 && nId1 == nId0 + 1);
        Assert::IsTrue(p->TestEffect("fx") == 1);
        Assert::AreEqual(nId1, p->GetId("fx2"));
        CMyPos pos = {0, 0};
        Sleep(20);
        p->Process();
        Assert::AreEqual(2, handler.nCalls[0]);
        p->SetColor(0xAAAAAAAA);
        p->SetColor(0xBBBBBBBB, nId1);
        p->Show(pos, nId0);
        Assert::AreEqual(0xAAAAAAAAu, (unsigned) Fakes::g_effect.dwColor);
        p->Show(pos, nId1);
        Assert::AreEqual(0xBBBBBBBBu, (unsigned) Fakes::g_effect.dwColor);
        p->SetBlend(7, 8, nId0);
        Assert::AreEqual(1000u, (unsigned) p->GetFrames());
        p->SetFrameInterval(50, nId0);
        Assert::AreEqual(0u, (unsigned) p->GetDelayFrames(nId0));
        Assert::AreEqual(0u, (unsigned) p->GetDelayFrames(99));
        p->SetDir(nId1, 90);
        p->Show(pos, nId1);
        Assert::AreEqual(1.5707963f, Fakes::g_effect.fRotateZ, 0.0001f);
        p->SetDir(nId0, 180);
        p->Show(pos, nId1);
        Assert::AreEqual(1.5707963f, Fakes::g_effect.fRotateZ, 0.0001f);
        handler.pEffect = p;
        p->Delete(nId0);
        Assert::AreEqual(1, handler.nFoundOnDelete);
        Assert::AreEqual(1, handler.nCalls[4]);
        Assert::IsFalse(p->TestEffect("fx") != 0);
        p->DeleteByName("fx2");
        Assert::AreEqual(2, handler.nFoundOnDelete);
        Assert::AreEqual(2, handler.nCalls[4]);
        handler.pEffect = NULL;
        p->Add("fx", false); p->Add("fx", false);
        p->Clear();
        Assert::AreEqual(4, handler.nCalls[4]);
        Assert::IsFalse(p->TestEffect("fx") != 0);
        Assert::AreEqual(0u, (unsigned) p->Release());
    }

    TEST_METHOD(AnEffectOnAPart)
    {
        Fakes::ResetAll();
        C3DRolePart part;
        Assert::IsTrue(part.Create("part", 5, NULL) != 0);
        CGame3DEffectEx2* p = part.QueryGame3DEffectEx();
        int nId = p->Add("fx9", false);
        Assert::IsTrue(nId != -1);
        Sleep(20);
        p->Process();
        p->SetHeight(10);
        p->Scale(2, 2, 2);
        p->ShowPart(&part);
        Assert::AreEqual(1, Fakes::g_effect.nDraw);
        Assert::IsTrue(Fakes::g_effect.pBoundObj == &Fakes::g_mesh);
        Assert::IsTrue(Fakes::g_effect.matrixBound._11 == 1.0f && Fakes::g_effect.matrixBound._43 == 0.0f);
        Assert::AreEqual(0u, (unsigned) Fakes::g_effect.dwStepCount);
        CMyPos pos = {0, 0};
        p->Show(pos, nId);
        Assert::AreEqual(0u, (unsigned) Fakes::g_effect.dwStepCount);
        typedef void (__fastcall *FnTransform)(void*, void*, bool);
        ((FnTransform) (*(void***) p)[31])(p, 0, true);
        p->ShowPart(&part);
        Assert::AreEqual(2u, (unsigned) Fakes::g_effect.dwStepCount);
        Assert::AreEqual(2.0f, Fakes::g_effect.matrixBound._11, 0.0001f);
        Assert::AreEqual(1.0f, Fakes::g_effect.matrixBound._41, 0.0001f);
        Assert::AreEqual(-4.0f, Fakes::g_effect.matrixBound._42, 0.0001f);
        Assert::AreEqual(16.0f, Fakes::g_effect.matrixBound._43, 0.0001f);
        int nOrder = g_nAdjustEffectOrder;
        p->SetDir(nId, 90);
        g_nAdjustEffectOrder = 0;
        p->ShowPart(&part);
        float f41 = Fakes::g_effect.matrixBound._41, f42 = Fakes::g_effect.matrixBound._42;
        g_nAdjustEffectOrder = 1;
        p->ShowPart(&part);
        g_nAdjustEffectOrder = nOrder;
        Assert::AreEqual(5.0f, f41, 0.0001f);
        Assert::AreEqual(0.0f, f42, 0.0001f);
        Assert::AreEqual(1.0f, Fakes::g_effect.matrixBound._41, 0.0001f);
        Assert::AreEqual(-4.0f, Fakes::g_effect.matrixBound._42, 0.0001f);
        p->SetDir(nId, 0);
        part.GetInfo()->nPart = 0;
        D3DXMATRIXA16 matrixLocal, matrixWorld;
        D3DXMatrixScaling(&matrixLocal, 2, 2, 2);
        D3DXMatrixTranslation(&matrixWorld, 100, 0, 0);
        part.SetPhyMatrix(&matrixLocal, &matrixWorld);
        p->ShowPart(&part);
        Assert::IsNull(Fakes::g_effect.pBoundObj);
        Assert::AreEqual(102.0f, Fakes::g_effect.matrixBound._41, 0.0001f);
        Assert::AreEqual(-8.0f, Fakes::g_effect.matrixBound._42, 0.0001f);
        DWORD dwCount = Fakes::g_effect.dwStepCount;
        part.GetInfo()->nPart = 1;
        part.GetInfo()->idMesh[0] = 99;
        p->ShowPart(&part);
        part.GetInfo()->idMesh[0] = 1;
        p->ShowPart(&part);
        Assert::AreEqual((unsigned) dwCount + 1, (unsigned) Fakes::g_effect.dwStepCount);
    }

    TEST_METHOD(TheExportAndAnEmptyObject)
    {
        HMODULE hThis = NULL;
        GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT, (LPCSTR) &Game3DEffectCreate, &hThis);
        char szPath[MAX_PATH];
        GetModuleFileNameA(hThis, szPath, MAX_PATH);
        strcpy(strrchr(szPath, '\\') + 1, "Role3D.dll");
        HMODULE h = LoadLibraryA(szPath);
        Assert::IsNotNull(h, L"our Role3D.dll beside the test module");
        typedef IGame3DEffect* (*FnCreate)(IGame3DEffectHandler*);
        FnCreate fnCreate = (FnCreate) GetProcAddress(h, "Game3DEffectCreate");
        Assert::IsNotNull((void*) fnCreate, L"");
        IGame3DEffect* pDll = fnCreate(NULL);
        Assert::IsNotNull(pDll);
        Assert::AreEqual(-1, pDll->Add("none"));
        Assert::AreEqual(0u, (unsigned) pDll->Release());

        Handler handler;
        IGame3DEffect* p = Game3DEffectCreate(&handler);
        Assert::IsNotNull(p);
        Assert::AreEqual(-1, p->Add(NULL));
        Assert::AreEqual(-1, p->Add("none"));
        Assert::AreEqual(-1, p->Add("NONE"));
        Assert::IsFalse(p->TestEffect("x") != 0);
        Assert::IsFalse(p->TestEffect(NULL) != 0);
        Assert::AreEqual(-1, p->GetId("x"));
        Assert::IsTrue(p->Process() != 0);
        Assert::IsTrue(p->Show(CMyPos(), -1) != 0);
        typedef int (__fastcall *FnAdd)(void*, void*, const char*, bool);
        Assert::AreEqual(-1, ((FnAdd) (*(void***) p)[4])(p, 0, "none", true));
        typedef BOOL (__fastcall *FnTest)(void*, void*, const char*);
        Assert::IsFalse(((FnTest) (*(void***) p)[24])(p, 0, "x") != 0);
        p->SetOffset(3); p->SetHeight(1.0f); p->SetOblique(FALSE);
        p->SetPos(1, 2, 3); p->Rotate(1, 2, 3); p->Scale(2, 2, 2);
        p->Pause(); p->Resume(); p->EverPlay(); p->SetColor(0xFF00FF00);
        p->Reset();
        p->Clear();
        Assert::AreEqual(0, handler.nCalls[0] + handler.nCalls[1] + handler.nCalls[2] + handler.nCalls[3] + handler.nCalls[4]);
        Assert::AreEqual(0u, (unsigned) p->Release());
    }
};
