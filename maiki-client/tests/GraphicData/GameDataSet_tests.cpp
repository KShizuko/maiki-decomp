#include "CppUnitTest.h"
#include <windows.h>
#include <cstring>
#include <string>
#include <vector>
#include <type_traits>
#include "GameDataSet.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(IGameDataSet) == 4 && sizeof(IDataIcon) == 4, "");
static_assert(std::is_same<decltype(&GameDataSetQuery), IGameDataSet* (*)(void)>::value, "");
static_assert(std::is_same<decltype(&GameDataSetDestroy), void (*)(void)>::value, "");
static_assert(EXIGENCE_NORMAL == 0 && EXIGENCE_IMMEDIATE == 2, "");
static_assert(std::is_same<decltype(&IGameDataSet::Init), void (IGameDataSet::*)(BOOL)>::value, "");
static_assert(std::is_same<decltype(&IGameDataSet::Get3DMotion), I3DMotion* (IGameDataSet::*)(const char*, __int64, int, DWORD)>::value, "");

namespace
{
    struct DataSetCwd
    {
        char old[MAX_PATH];
        DataSetCwd()
        {
            GetCurrentDirectoryA(MAX_PATH, old);
            std::string f = __FILE__;
            SetCurrentDirectoryA((f.substr(0, f.find_last_of("\\/")) + "\\fixtures").c_str());
        }
        ~DataSetCwd() { SetCurrentDirectoryA(old); }
    };
}

static void InitAndDestroy(IGameDataSet* p)
{
    DataSetCwd cwd;
    p->Init(FALSE);
    GameDataSetDestroy();
}

TEST_CLASS(GraphicDataGameDataSet)
{
public:
    TEST_METHOD(TheExportsAreUndecorated)
    {
        HMODULE h = GetModuleHandleA("GraphicData.dll");
        Assert::IsNotNull(h);
        Assert::IsTrue(GetProcAddress(h, "GameDataSetQuery") == (FARPROC) &GameDataSetQuery);
        Assert::IsTrue(GetProcAddress(h, "GameDataSetDestroy") == (FARPROC) &GameDataSetDestroy);
    }

    TEST_METHOD(OneObjectWithTwoInterfaces)
    {
        IGameDataSet* p = GameDataSetQuery();
        Assert::IsNotNull(p);
        Assert::IsTrue(GameDataSetQuery() == p);
        void* icon = p->QueryInterface(0);
        Assert::IsTrue(icon == (BYTE*) p + 4);
        Assert::IsNull(p->QueryInterface(1));
        typedef void* (__fastcall *FnQuery)(void*, void*, int);
        Assert::IsTrue(((FnQuery) (*(void***) p)[22])(p, 0, 0) == icon);
        typedef const char* (__fastcall *FnText)(void*, void*);
        Assert::AreEqual("SE:10426", ((FnText) (*(void***) p)[13])(p, 0));
        Assert::AreEqual("SE:10426", p->GetVersionInfo());
        Assert::IsNull(p->Slot10(123));
        InitAndDestroy(p);
        GameDataSetDestroy();
        IGameDataSet* q = GameDataSetQuery();
        Assert::IsNotNull(q);
        InitAndDestroy(q);
    }

    TEST_METHOD(StringsAndEmotions)
    {
        DataSetCwd cwd;
        IGameDataSet* p = GameDataSetQuery();
        Assert::AreEqual("SE:100", p->GetStr(100));
        p->InitStrRes();
        Assert::AreEqual("Hello", p->GetStr(100));
        typedef const char* (__fastcall *FnStr)(void*, void*, OBJID);
        Assert::AreEqual("Hello", ((FnStr) (*(void***) p)[15])(p, 0, 100));
        Assert::AreEqual("Version text", p->GetVersionInfo());
        Assert::AreEqual(0, p->GetEmotionAmount());
        Assert::IsNull(p->GetEmotionShutCut(0));
        IDataIcon* icon = (IDataIcon*) p->QueryInterface(0);
        Assert::IsNull(icon->GetIcon(3));
        InitAndDestroy(p);
    }

    TEST_METHOD(InitReadsTheTextTables)
    {
        DataSetCwd cwd;
        IGameDataSet* p = GameDataSetQuery();
        Assert::IsNull(p->GetSound(1));
        p->Init(FALSE);
        Assert::AreEqual("sound/one.wav", p->GetSound(1));
        Assert::IsNull(p->GetSound(3));
        Assert::IsNull(p->GetSound(2));
        typedef const char* (__fastcall *FnSound)(void*, void*, OBJID);
        Assert::AreEqual("sound/one.wav", ((FnSound) (*(void***) p)[12])(p, 0, 1));
        Assert::AreEqual(3, p->GetEmotionAmount());
        Assert::AreEqual("/smile", p->GetEmotionShutCut(0));
        Assert::AreEqual("/laugh", p->GetEmotionShutCut(2));
        Assert::IsNull(p->GetEmotionShutCut(3));
        Assert::IsNull(p->GetEmotionShutCut(-1));
        typedef int (__fastcall *FnInt)(void*, void*);
        Assert::AreEqual(3, ((FnInt) (*(void***) p)[23])(p, 0));
        C3DSimpleObjInfo* so = p->Get3DSimpleObjInfo(7);
        Assert::IsNotNull(so);
        Assert::AreEqual<DWORD>(7, so->idType); Assert::AreEqual(1, so->nParts);
        Assert::AreEqual<DWORD>(999, so->idMesh[0]); Assert::AreEqual<DWORD>(998, so->idTexture[0]);
        so = p->Get3DSimpleObjInfo(9);
        Assert::IsNotNull(so);
        Assert::AreEqual(0, so->nParts);
        typedef C3DSimpleObjInfo* (__fastcall *FnSimple)(void*, void*, OBJID);
        Assert::IsTrue(((FnSimple) (*(void***) p)[16])(p, 0, 7) == p->Get3DSimpleObjInfo(7));
        static_assert(sizeof(CMy3DEffectInfo) == 0xC0, "");
        static_assert(sizeof(C3DSimpleObjInfo) == 0x28, "");
        CMy3DEffectInfo* fx = p->GetMy3DEffectInfo("Fire");
        Assert::IsNotNull(fx);
        Assert::AreEqual("Fire", fx->szIndex); Assert::AreEqual(2, fx->nAmount);
        Assert::AreEqual<DWORD>(11, fx->idEffect[0]); Assert::AreEqual<DWORD>(21, fx->idTexture[0]);
        Assert::AreEqual(5, fx->nASB[0]); Assert::AreEqual(6, fx->nADB[0]);
        Assert::AreEqual<DWORD>(12, fx->idEffect[1]); Assert::AreEqual(2, fx->nADB[1]);
        Assert::AreEqual(100, fx->nDelay); Assert::AreEqual(3, fx->nLoopTime); Assert::AreEqual(33, fx->nFrameInterval);
        Assert::AreEqual(0, fx->nLoopInterval); Assert::AreEqual(-4, fx->nOffsetX); Assert::AreEqual(8, fx->nOffsetZ);
        Assert::IsNull(p->GetMy3DEffectInfo("Water"));
        Assert::IsNull(p->GetMy3DEffectInfo(0));
        typedef CMy3DEffectInfo* (__fastcall *FnFx)(void*, void*, const char*);
        Assert::IsTrue(((FnFx) (*(void***) p)[17])(p, 0, "Fire") == fx);
        Assert::AreEqual(2, p->GetMy3DEffectInfo("Twice")->nDelay);
        Assert::IsTrue(p->IsHiddenPhy("v_pet") != FALSE);
        Assert::IsTrue(p->IsHiddenPhy("v_back") != FALSE);
        Assert::IsFalse(p->IsHiddenPhy("body") != FALSE);
        Assert::IsTrue(p->IsHiddenPhy("maiki") != FALSE);
        Assert::IsFalse(p->IsHiddenPhy("") != FALSE);
        typedef BOOL (__fastcall *FnHidden)(void*, void*, const char*);
        Assert::IsTrue(((FnHidden) (*(void***) p)[21])(p, 0, "v_pet") != FALSE);
        static_assert(sizeof(RolePartInfo) == 0x74, "");
        RolePartInfo* rp = p->GetRolePartInfo("Armor", 1001);
        Assert::IsNotNull(rp);
        Assert::AreEqual(2, rp->nPart);
        Assert::AreEqual<DWORD>(11, rp->idMesh[0]); Assert::AreEqual<DWORD>(21, rp->idTexture[0]); Assert::AreEqual<DWORD>(31, rp->idMixTex[0]);
        Assert::AreEqual(1, rp->nMixOpt[0]); Assert::AreEqual(5, rp->nAsb[0]); Assert::AreEqual(6, rp->nAdb[0]);
        Assert::AreEqual<DWORD>(12, rp->idMesh[1]); Assert::AreEqual<DWORD>(22, rp->idTexture[1]); Assert::AreEqual(2, rp->nAdb[1]);
        D3DMATERIAL8* glow = rp->pMaterial[0];
        Assert::IsNotNull(glow);
        Assert::AreEqual(128.0f / 255, glow->Ambient.a, 1e-6f); Assert::AreEqual(1.0f, glow->Ambient.r, 1e-6f); Assert::AreEqual(0.0f, glow->Ambient.g);
        Assert::AreEqual(1.0f, glow->Diffuse.g, 1e-6f); Assert::AreEqual(0.0f, glow->Diffuse.r);
        Assert::AreEqual(1.0f, glow->Specular.b, 1e-6f);
        Assert::AreEqual(64.0f / 255, glow->Emissive.r, 1e-6f);
        Assert::AreEqual(0.0f, glow->Power);
        Assert::IsTrue(rp->pMaterial[1] == glow);
        RolePartInfo* rp2 = p->GetRolePartInfo("Armor", 1002);
        Assert::IsNotNull(rp2);
        Assert::AreEqual(1, rp2->nPart);
        Assert::IsTrue(rp2->pMaterial[0] != glow);
        Assert::AreEqual(128.0f / 255, rp2->pMaterial[0]->Ambient.r, 1e-6f); Assert::AreEqual(10.0f, rp2->pMaterial[0]->Power);
        Assert::IsNull(p->GetRolePartInfo("Armor", 5));
        Assert::IsNull(p->GetRolePartInfo("Helmet", 1001));
        Assert::IsNull(p->GetRolePartInfo(0, 1001));
        Assert::IsNull(p->GetRolePartInfo("Ghost", 1001));
        typedef RolePartInfo* (__fastcall *FnPart)(void*, void*, const char*, OBJID);
        Assert::IsTrue(((FnPart) (*(void***) p)[20])(p, 0, "Armor", 1001) == rp);
        Assert::AreEqual("gdmesh/obj.c3", p->GetMotionRes("Armor", 100));
        Assert::IsNull(p->GetMotionRes("Armor", 101));
        Assert::IsNull(p->GetMotionRes("Helmet", 100));
        Assert::IsNull(p->GetMotionRes(0, 100));
        Assert::IsNull(p->GetMotionRes("Ghost", 100));
        typedef const char* (__fastcall *FnRes)(void*, void*, const char*, OBJID);
        Assert::AreEqual("gdmesh/obj.c3", ((FnRes) (*(void***) p)[14])(p, 0, "Armor", 100));
        typedef I3DEffect* (__fastcall *FnEffect)(void*, void*, OBJID);
        Assert::IsNull(((FnEffect) (*(void***) p)[11])(p, 0, 0));
        Assert::IsNull(p->CreateNew3DEffect(0));
        typedef I3DEffect* (__fastcall *FnEffect3)(void*, void*, OBJID, int, DWORD);
        Assert::IsNull(((FnEffect3) (*(void***) p)[7])(p, 0, 0, 0, 0));
        GameDataSetDestroy();
    }
};
