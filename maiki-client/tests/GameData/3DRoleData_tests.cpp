#include "CppUnitTest.h"
#include <windows.h>
#include <type_traits>
#include <string>
#include <cstdio>
#include <cstdlib>
#include <cstddef>
#include <float.h>
#include "3DRoleData.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(IRoleData) == 4, "");
static_assert(std::is_same<decltype(&RoleDataQuery), IRoleData* (*)(void)>::value, "");
static_assert(std::is_same<decltype(&RoleDataDestroy), void (*)(void)>::value, "");

static_assert(sizeof(CMonsterInfo) == 0x138, "");
static_assert(offsetof(CMonsterInfo, szMonster) == 4, "");
static_assert(offsetof(CMonsterInfo, szDisappearEffect) == 0x38 && offsetof(CMonsterInfo, szDisappearSound) == 0xB8, "");
static_assert(offsetof(CMonsterInfo, dwReserved) == 0x28 && offsetof(CMonsterInfo, dwReserved) + 3*sizeof(DWORD) == 0x34, "");
static_assert(sizeof(ActionMapEffectInfo) == 0x30, "");
static_assert(offsetof(ActionMapEffectInfo, szEffect) == 0x0C, "");
static_assert(offsetof(ActionMapEffectInfo, nType) == 0x2C, "");
static_assert(sizeof(CTransformInfo) == 0x14, "");
static_assert(sizeof(NpcTypeInfo) == 0x108, "");
static_assert(offsetof(NpcTypeInfo, nZoomPercent) == 0xEC, "");
static_assert(offsetof(NpcTypeInfo, nRight) == 0x104, "");
static_assert(sizeof(NpcXTypeInfo) == 0x44, "");
static_assert(sizeof(StatusEffectInfo) == 0x210, "");
static_assert(offsetof(StatusEffectInfo, sz3DEffect) == 0x10 && offsetof(StatusEffectInfo, sz2DEffect) == 0x110, "");
static_assert(sizeof(MapMagicItemInfo) == 0x10C, "");
static_assert(offsetof(MapMagicItemInfo, szName) == 0xC4 && offsetof(MapMagicItemInfo, dwNameColor) == 0x104 && offsetof(MapMagicItemInfo, nNameHeight) == 0x108, "");
static_assert(sizeof(ChangeEggInfo) == 8, "");
static_assert(offsetof(GlobalVariableInfo, nData) == 4 && offsetof(GlobalVariableInfo, strName) == 0x1C, "");
static_assert(offsetof(SocialityActionInfo, ucHidden) == 0x0B && offsetof(SocialityActionInfo, strName) == 0x0C, "");
static_assert(std::is_same<decltype(&TrimLeft), bool (*)(char*)>::value && std::is_same<decltype(&TrimRight), bool (*)(char*)>::value, "");
static_assert(sizeof(CActionCtrlInfo) == 0x48, "");
static_assert(sizeof(GradeInfo) == 0x18, "");
static_assert(sizeof(DisdainInfo) == 8, "");
static_assert(sizeof(PlayInfo) == 0x108, "");
static_assert(sizeof(MonsterGuidePos) == 0x10, "");
static_assert(offsetof(MonsterGuidePos, idMap) == 8, "");
static_assert(offsetof(TyroHelpInfo, strText) == 0x18, "");

namespace
{
    void Put32(FILE* fp, DWORD d) { fwrite(&d, 4, 1, fp); }
    void PutStr(FILE* fp, const char* s) { Put32(fp, (DWORD) strlen(s) + 1); fwrite(s, 1, strlen(s) + 1, fp); }

    void WriteBinaryTables()
    {
        FILE* fp = fopen("ini/Monster.dat", "wb");
        if (fp)
        {
            Put32(fp, 3);
            CMonsterInfo info;
            memset(&info, 0, sizeof(info));
            info.idType = 1; strcpy(info.szMonster, "Pheasant"); info.nMaxLife = 33; fwrite(&info, sizeof(info), 1, fp);
            info.idType = 900; strcpy(info.szMonster, "Guard"); info.nMaxLife = 5000; fwrite(&info, sizeof(info), 1, fp);
            info.idType = 901; strcpy(info.szMonster, "Guard"); info.nMaxLife = 6000; fwrite(&info, sizeof(info), 1, fp);
            fclose(fp);
        }
        fp = fopen("ini/UserHelpInfo.dat", "wb");
        if (fp)
        {
            char header[32] = "TqHelp"; fwrite(header, 1, 32, fp); Put32(fp, 1); Put32(fp, 2);
            int d0[10] = { 200, 0, 0, 0, 0, 0, 0, 0, 0, 0 };
            fwrite(d0, 4, 10, fp); Put32(fp, 1); PutStr(fp, "default help");
            int d1[10] = { 39, -5, 10, 1, 1000, 2, 3, 4, 5, 6 };
            fwrite(d1, 4, 10, fp); Put32(fp, 2); PutStr(fp, "line one"); PutStr(fp, "line two");
            fclose(fp);
        }
        fp = fopen("ini/pet.dat", "wb");
        if (fp)
        {
            Put32(fp, 1);
            Put32(fp, 2); Put32(fp, 3); Put32(fp, 4);
            Put32(fp, 5); Put32(fp, 6); Put32(fp, 7); Put32(fp, 8); Put32(fp, 9);
            Put32(fp, 2 * (3 + 4) + 5 + 2 * 2 + 6 + 8 * 9);
            fclose(fp);
        }
        fp = fopen("ini/Action.dat", "wb");
        if (fp)
        {
            Put32(fp, 2);
            for (DWORD i = 0; i < 2; i++)
            {
                DWORD dwIndex = 1000 + 100 * i, dwInterval = 40 + i;
                DWORD c1 = dwIndex * 2 + dwInterval + i;
                DWORD c2 = i * c1 + dwIndex * dwInterval - i;
                DWORD c3 = c1 * dwIndex + c2 * 7 + dwInterval * i;
                Put32(fp, c1); Put32(fp, dwIndex); Put32(fp, c2); Put32(fp, dwInterval); Put32(fp, c3);
            }
            fclose(fp);
        }
        fp = fopen("ini/Disdain.dat", "wb");
        if (fp)
        {
            Put32(fp, 2);
            Put32(fp, 10); Put32(fp, 1);
            Put32(fp, 20); Put32(fp, 2);
            fclose(fp);
        }
        fp = fopen("ini/play.dat", "wb");
        if (fp)
        {
            for (int i = 0; i < 7; i++)
            {
                char sz[256] = "";
                sprintf(sz, "title%d", i);
                fwrite(sz, 1, 256, fp);
            }
            Put32(fp, 1);
            PlayInfo info;
            memset(&info, 0, sizeof(info));
            info.nType = 3; info.nIndex = 4; strcpy(info.szText, "played");
            fwrite(&info, sizeof(info), 1, fp);
            fclose(fp);
        }
    }

    struct RoleDataCwd
    {
        char old[MAX_PATH];
        RoleDataCwd()
        {
            GetCurrentDirectoryA(MAX_PATH, old);
            std::string f = __FILE__;
            SetCurrentDirectoryA((f.substr(0, f.find_last_of("\\/")) + "\\fixtures").c_str());
            WriteBinaryTables();
        }
        ~RoleDataCwd() { SetCurrentDirectoryA(old); }
    };

    IRoleData* Loaded(RoleDataCwd&)
    {
        RoleDataDestroy();
        IRoleData* p = RoleDataQuery();
        p->Init();
        return p;
    }

    void* Slot(void* p, int n) { return (*(void***) p)[n]; }
}

TEST_CLASS(GameDataRoleData)
{
public:
    TEST_METHOD(TheTwoExportsAndTheObject)
    {
        HMODULE h = GetModuleHandleA("GameData.dll");
        Assert::IsNotNull(h);
        Assert::IsTrue(GetProcAddress(h, "RoleDataQuery") == (FARPROC) &RoleDataQuery);
        Assert::IsTrue(GetProcAddress(h, "RoleDataDestroy") == (FARPROC) &RoleDataDestroy);

        IRoleData* p = RoleDataQuery();
        Assert::IsNotNull(p);
        Assert::IsTrue(RoleDataQuery() == p);
        RoleDataDestroy();
        RoleDataDestroy();
        Assert::IsNotNull(RoleDataQuery());
        RoleDataDestroy();
    }

    TEST_METHOD(SlotsByNumber)
    {
        RoleDataCwd cwd;
        IRoleData* p = Loaded(cwd);
        typedef int (__fastcall *FnInt)(void*, void*);
        typedef const char* (__fastcall *FnIdx)(void*, void*, int);
        Assert::AreEqual(2, ((FnInt) Slot(p, 4))(p, 0));
        Assert::AreEqual(11, ((FnInt) Slot(p, 44))(p, 0));
        Assert::AreEqual(12, ((FnInt) Slot(p, 45))(p, 0));
        Assert::AreEqual(150, ((FnInt) Slot(p, 46))(p, 0));
        Assert::AreEqual(130, ((FnInt) Slot(p, 47))(p, 0));
        Assert::AreEqual(120, ((FnInt) Slot(p, 48))(p, 0));
        Assert::AreEqual(30000, ((FnInt) Slot(p, 49))(p, 0));
        Assert::AreEqual(20000, ((FnInt) Slot(p, 50))(p, 0));
        Assert::AreEqual(10000, ((FnInt) Slot(p, 51))(p, 0));
        Assert::AreEqual(7, ((FnInt) Slot(p, 52))(p, 0));
        Assert::AreEqual("Earl", ((FnIdx) Slot(p, 53))(p, 0, 1));
        Assert::AreEqual("Hero", ((FnIdx) Slot(p, 64))(p, 0, 0));
        Assert::AreEqual("Star", ((FnIdx) Slot(p, 65))(p, 0, 0));
        Assert::AreEqual(1, ((FnInt) Slot(p, 73))(p, 0));
        Assert::AreEqual(2, ((FnInt) Slot(p, 79))(p, 0));
        Assert::AreEqual("cry", ((FnIdx) Slot(p, 81))(p, 0, 1));
        Assert::AreEqual("title6", ((FnIdx) Slot(p, 94))(p, 0, 6));
        Assert::AreEqual("ev2", ((FnIdx) Slot(p, 102))(p, 0, 2));
        RoleDataDestroy();
    }

    TEST_METHOD(ActionTablesAndKeys)
    {
        RoleDataCwd cwd;
        IRoleData* p = Loaded(cwd);
        Assert::AreEqual((DWORD) 40, p->GetActionTimeInterval(1000));
        Assert::AreEqual((DWORD) 41, p->GetActionTimeInterval(1100));
        Assert::AreEqual((DWORD) 33, p->GetActionTimeInterval(7));
        const ActionMapEffectInfo* pEffect = p->GetActionMapEffect(1, 100, 2);
        Assert::IsNotNull(pEffect);
        Assert::AreEqual("dust", pEffect->szEffect);
        Assert::AreEqual(300, pEffect->nShowTime);
        Assert::AreEqual(1, pEffect->bRotate);
        Assert::AreEqual(3, pEffect->nType);
        Assert::IsTrue(p->CanWeaponCombin(1, 2) == FALSE);
        RoleDataDestroy();
    }

    TEST_METHOD(ActionSoundsByTerrainFirstThenWithout)
    {
        RoleDataCwd cwd;
        IRoleData* p = Loaded(cwd);
        Assert::AreEqual("sound/sword.wav", p->GetActionSound(1, 410, 200, 1));
        Assert::AreEqual("sound/plain.wav", p->GetActionSound(1, 410, 300, 5));
        Assert::AreEqual("sound/any.wav", p->GetActionSound(1, 410, 301, 5));
        Assert::IsNull(p->GetActionSound(2, 0, 100, 0));
        Assert::IsNull(p->GetActionSound(9, 9, 9, 9));
        RoleDataDestroy();
    }

    TEST_METHOD(MonstersByNameAndByType)
    {
        RoleDataCwd cwd;
        IRoleData* p = Loaded(cwd);
        Assert::AreEqual(6000, p->GetMonsterInfo("Guard")->nMaxLife);
        Assert::AreEqual(5000, p->GetMonsterInfoByType(900)->nMaxLife);
        Assert::IsNull(p->GetMonsterInfoByType(0));
        Assert::IsNull(p->GetMonsterInfoByType(2));
        Assert::IsNull(p->GetMonsterInfo("Nobody"));
        RoleDataDestroy();
    }

    TEST_METHOD(TransformsMy3DEffectsAndSimpleObjects)
    {
        RoleDataCwd cwd;
        IRoleData* p = Loaded(cwd);
        CTransformInfo* pInfo = p->GetTransformInfo(10);
        Assert::IsNotNull(pInfo);
        Assert::AreEqual(100, pInfo->nLook);
        Assert::AreEqual(3, pInfo->nAddSize);
        Assert::AreEqual(1, pInfo->bCanJump);
        Assert::AreEqual(120, pInfo->nScale);
        Assert::AreEqual(0, p->GetTransformInfo(20)->bCanJump);
        Assert::IsNull(p->GetTransformInfo(11));

        const CMy3DEffectInfo* pEffect = p->GetMy3DEffectInfo("fire");
        Assert::IsNotNull(pEffect);
        Assert::AreEqual(2, pEffect->nAmount);
        Assert::AreEqual((OBJID) 21, pEffect->idEffect[1]);
        Assert::AreEqual(4, pEffect->nADB[1]);
        Assert::AreEqual(11, pEffect->nOffsetZ);
        Assert::IsNull(p->GetMy3DEffectInfo("broken"));
        Assert::IsNull(p->GetMy3DEffectInfo(NULL));

        Assert::AreEqual((OBJID) 401, p->Get3DSimpleObjInfo(40)->idMesh[0]);
        RoleDataDestroy();
    }

    TEST_METHOD(NpcTypesWithTheReferencesKeys)
    {
        RoleDataCwd cwd;
        IRoleData* p = Loaded(cwd);
        NpcTypeInfo* pInfo = p->GetNpcTypeInfo(20);
        Assert::AreEqual("Guard", pInfo->szNpcName);
        Assert::AreEqual((OBJID) 2005, pInfo->idMotionBlaze2);
        Assert::AreEqual(80, pInfo->nZoomPercent);
        Assert::AreEqual("", pInfo->szNpcTitle);
        Assert::AreEqual(0, pInfo->bMouseSign);
        Assert::AreEqual(4, pInfo->nRight);
        pInfo = p->GetNpcTypeInfo(3);
        Assert::AreEqual(100, pInfo->nZoomPercent);
        Assert::AreEqual(1, pInfo->bMouseSign);
        Assert::AreEqual(0, pInfo->nFront);
        Assert::AreEqual("Guard", p->GetNpcTypeInfo(99)->szNpcName);
        Assert::IsNull(p->GetNpcXTypeInfo(1));
        RoleDataDestroy();
    }

    TEST_METHOD(StatusEffectsTakeASixtyFourBitFlag)
    {
        RoleDataCwd cwd;
        IRoleData* p = Loaded(cwd);
        Assert::AreEqual((DWORD) 2, p->GetStatusEffectInfoAmount());
        StatusEffectInfo* pInfo = p->GetStatusEffectInfoByIndex(0);
        Assert::IsTrue(pInfo->dwStatus == 0x100000001LL);
        Assert::AreEqual("poison2d", pInfo->sz2DEffect);
        Assert::IsTrue(pInfo->dwStatus2 == 0x2A);
        Assert::IsTrue(p->GetStatusEffectInfoByIndex(1)->dwStatus2 == 0);
        Assert::IsNull(p->GetStatusEffectInfoByIndex(2));
        RoleDataDestroy();
    }

    TEST_METHOD(UserHelpByTheReferencesCriteria)
    {
        RoleDataCwd cwd;
        IRoleData* p = Loaded(cwd);
        Assert::AreEqual(2, p->GetUserHelpInfoAmount());
        Assert::AreEqual(0, p->GetUserHelpInfoByIndex(1)->nMinLevel);
        Assert::IsNull(p->GetUserHelpInfoByIndex(2));
        Assert::AreEqual(2, p->GetUserHelpInfoLineAmount(10, 20, 1, 1000, 2, 3, 4, 5));
        Assert::AreEqual("line two", p->GetUserHelpInfoLineByIndex(10, 20, 1, 1000, 2, 3, 4, 5, 1));
        Assert::AreEqual(1, p->GetUserHelpInfoLineAmount(10, 40, 1, 1000, 2, 3, 4, 5));
        Assert::AreEqual("default help", p->GetUserHelpInfoLineByIndex(11, 20, 1, 1000, 2, 3, 4, 5, 0));
        Assert::IsNull(p->GetUserHelpInfoLineByIndex(11, 20, 1, 1000, 2, 3, 4, 5, 1));
        RoleDataDestroy();
    }

    TEST_METHOD(TextActionsPetsAndKeywords)
    {
        RoleDataCwd cwd;
        IRoleData* p = Loaded(cwd);
        Assert::AreEqual(2, p->GetTextActionAmount());
        Assert::AreEqual("greet", p->GetTextAction(1));
        Assert::AreEqual("bow", p->GetTextActionTitle(1));
        Assert::IsNull(p->GetTextAction(2));
        Assert::AreEqual(8, p->GetPetInfo(0)->nAttackRange);
        Assert::IsNull(p->GetPetInfo(1));
        Assert::AreEqual("evil", p->GetKeywordInfo("bad")->strValue.c_str());
        Assert::AreEqual("good", p->GetKeywordInfoByIndex(1)->strKey.c_str());
        Assert::IsNull(p->GetKeywordInfo("ugly"));
        Assert::IsNull(p->GetKeywordInfoByIndex(-1));
        Assert::AreEqual("e0", p->GetItemEffectInfo(100)->strEffect0.c_str());
        Assert::AreEqual("e1", p->GetItemEffectInfo(100)->strEffect1.c_str());
        Assert::IsNull(p->GetItemEffectInfo(101));
        RoleDataDestroy();
    }

    TEST_METHOD(SocialityBandsAndRanks)
    {
        RoleDataCwd cwd;
        IRoleData* p = Loaded(cwd);
        Assert::AreEqual(1, p->GetSocialityActionAmount());
        Assert::AreEqual((DWORD) 7, p->GetSocialityActionId(0));
        Assert::AreEqual((DWORD) 0, p->GetSocialityActionId(1));
        SocialityActionInfo* pAction = p->GetSocialityAction(8);
        Assert::AreEqual("hidden", pAction->strName.c_str());
        Assert::AreEqual(98, pAction->nData);
        Assert::AreEqual((int) 1, (int) pAction->wData0);
        Assert::AreEqual((int) 4, (int) pAction->ucData3);

        Assert::IsNull(p->GetDynaRankInfo(5, 1));
        Assert::AreEqual(10, p->GetDynaRankInfo(10, 1)->nMin);
        Assert::IsNull(p->GetDynaRankInfo(100, 0));
        Assert::AreEqual(2, p->GetDynaRankAmount());
        Assert::AreEqual(1, p->GetDynaRankInfoByIndex(0)->nMin);
        Assert::IsNull(p->GetDynaRankInfoByIndex(2));
        Assert::AreEqual("a", p->GetDynamicRankInfo(5)->setStr[0].c_str());
        Assert::IsNull(p->GetDynamicRankInfo(6));
        Assert::AreEqual((DWORD) 70, p->GetChangeEgg(7));
        Assert::AreEqual((DWORD) 80, p->GetChangeEgg(8));
        Assert::AreEqual((DWORD) 0, p->GetChangeEgg(9));
        Assert::AreEqual(5, (int) pAction->ucData4);
        Assert::AreEqual("high", p->GetGradeInfo(10)->szName);
        Assert::IsNull(p->GetGradeInfo(20));
        RoleDataDestroy();
    }

    TEST_METHOD(DisdainAnswersTheExtremesWithZero)
    {
        RoleDataCwd cwd;
        IRoleData* p = Loaded(cwd);
        int n = 0;
        Assert::AreEqual(1, p->GetDisdain(10, &n));
        Assert::AreEqual(1, n);
        Assert::AreEqual(0, p->GetDisdain(30, &n));
        Assert::AreEqual(2, n);
        Assert::AreEqual(0, p->GetDisdain(5, &n));
        Assert::AreEqual(1, n);
        n = 9;
        Assert::AreEqual(0, p->GetDisdain(15, &n));
        Assert::AreEqual(9, n);
        RoleDataDestroy();
    }

    TEST_METHOD(EffectIndexTrackChatKoAndGlobals)
    {
        RoleDataCwd cwd;
        IRoleData* p = Loaded(cwd);
        Assert::AreEqual("fx", p->GetEffectIndexInfo(3)->strEffect.c_str());
        Assert::IsNull(p->GetEffectIndexInfo(4));
        Assert::AreEqual(7, p->GetTrackInfo(1)->nAction);
        Assert::IsNull(p->GetTrackInfo(2));
        Assert::AreEqual("NULL", p->GetChatTip(5));
        Assert::AreEqual("ko3", p->GetKoEffect(3));
        Assert::IsNull(p->GetKoEffect(4));
        Assert::AreEqual("power", p->GetKoPowerEffect(10));
        Assert::IsNull(p->GetKoPowerEffect(20));
        Assert::AreEqual("var", p->GetGlobalVariable(5, 0)->strName.c_str());
        Assert::AreEqual("byword", p->GetGlobalVariable(0, 77)->strName.c_str());
        Assert::IsNull(p->GetGlobalVariable(6, 0));
        Assert::AreEqual("byword", p->GetGlobalVariableByData(77, 2)->strName.c_str());
        Assert::IsNull(p->GetGlobalVariableByData(77, 3));
        Assert::AreEqual(6, p->GetGlobalVariable(5, 0)->nData[5]);
        Assert::IsFalse(p->IsShadowMask(0) == false);
        RoleDataDestroy();
    }

    TEST_METHOD(PosAniStatusTipsPlayAndGuides)
    {
        unsigned int nOldControl = 0, nControl = 0;
        _controlfp_s(&nOldControl, 0, 0);
        _controlfp_s(&nControl, _PC_53, _MCW_PC);
        RoleDataCwd cwd;
        IRoleData* p = Loaded(cwd);
        _controlfp_s(&nControl, nOldControl, _MCW_PC);
        Assert::AreEqual(2, p->GetPosAniAmount("Box"));
        Assert::AreEqual(0, p->GetPosAniAmount("None"));
        char szAni[32] = "";
        int x = 0, y = 0;
        Assert::AreEqual(1, p->GetPosAniInfo("Box", 1, szAni, &x, &y));
        Assert::AreEqual("a1", szAni);
        Assert::AreEqual(3, x);
        Assert::AreEqual(4, y);
        Assert::AreEqual(0, p->GetPosAniInfo("None", 0, szAni, &x, &y));

        Assert::AreEqual(1, p->GetStatusTipsAmount());
        StatusTipsInfo* pTips = p->GetStatusTipsByIndex(0);
        Assert::AreEqual("Ti tle", pTips->strTitle.c_str());
        Assert::AreEqual("Na me", pTips->strName.c_str());
        Assert::AreEqual(5, pTips->nPriorityLevel);
        Assert::AreEqual(2, (int) pTips->setNote.size());
        Assert::AreEqual("Sec ond", pTips->setNote[1].c_str());
        Assert::IsTrue(p->GetStatusTipsByFlag(0x100000002LL) == pTips);
        Assert::IsNull(p->GetStatusTipsByFlag(2));

        Assert::AreEqual("played", p->GetPlayText(3, 4));
        Assert::AreEqual("null", p->GetPlayText(3, 5));
        Assert::AreEqual("title0", p->GetPlayTitle(0));
        Assert::AreEqual("title6", p->GetPlayTitle(40));

        Assert::AreEqual("bear", p->GetMonsterBookInfo(77)->strName.c_str());
        Assert::IsNull(p->GetMonsterBookInfo(78));

        TyroHelpInfo* pHelp = p->GetTyroHelpInfo(5);
        Assert::AreEqual("hello", pHelp->strText.c_str());
        Assert::AreEqual(1, pHelp->nDisplayType);
        Assert::AreEqual(2, pHelp->nX);
        Assert::AreEqual(3, pHelp->nY);
        Assert::AreEqual(4, pHelp->nMonsterGuide);
        Assert::AreEqual(6, pHelp->nTime);
        Assert::AreEqual(7, pHelp->nDir);
        Assert::AreEqual("next", p->GetTyroHelpInfo(6)->strText.c_str());

        MonsterGuideInfo* pGuide = p->GetMonsterGuideInfo(8);
        Assert::AreEqual(800, pGuide->idMonster);
        Assert::AreEqual("find", pGuide->strText.c_str());
        MonsterGuidePos* pPos = p->GetMonsterGuidePos(pGuide, 1001);
        Assert::AreEqual(4, pPos->nX);
        Assert::AreEqual(6, pPos->nZ);
        Assert::IsNull(p->GetMonsterGuidePos(pGuide, 1002));
        Assert::IsNull(p->GetMonsterGuidePos(NULL, 1000));
        RoleDataDestroy();
    }

    TEST_METHOD(ItemSoundsWalkTheWildcards)
    {
        RoleDataCwd cwd;
        IRoleData* p = Loaded(cwd);
        Assert::AreEqual("exact.wav", p->GetItemSound(1, 123456));
        Assert::AreEqual("nine.wav", p->GetItemSound(1, 123451));
        Assert::AreEqual("all.wav", p->GetItemSound(1, 5));
        Assert::AreEqual("use.wav", p->GetItemSound(3, 5));
        Assert::IsNull(p->GetItemSound(2, 5));
        Assert::AreEqual("ev1", p->GetSoundEvent(1));
        Assert::IsNull(p->GetSoundEvent(3));
        RoleDataDestroy();
    }

    TEST_METHOD(EffectsMapItemsAndControls)
    {
        RoleDataCwd cwd;
        IRoleData* p = Loaded(cwd);
        Assert::AreEqual("exact", p->GetRolePart3DEffect(1, 100, 2, 0, 0));
        Assert::AreEqual("variant", p->GetRolePart3DEffect(1, 100, 2, 0, 9));
        Assert::IsNull(p->GetRolePart3DEffect(1, 100, 7, 0, 9));
        Assert::AreEqual("anylook", p->GetRolePart3DEffect(999, 100, 2, 0, 0));
        Assert::AreEqual("anyvar", p->GetRolePart3DEffect(7, 500, 6, 3, 0));

        MapMagicItemInfo* pItem = p->GetMapMagicItemInfo(7);
        Assert::IsNotNull(pItem);
        Assert::AreEqual("seven", pItem->szName);
        Assert::AreEqual(12, pItem->nNameHeight);
        Assert::AreEqual((DWORD) 0xFF00FF, pItem->dwNameColor);
        Assert::AreEqual("", p->GetMapMagicItemInfo(5)->szName);

        Assert::IsNotNull(p->GetActionCtrlInfo((__int64) 1410200));
        Assert::AreEqual(1, p->GetActionCtrlInfo((__int64) 5999300)->nSection);
        RoleDataDestroy();
    }

    TEST_METHOD(ReloadAndTheTwoTrimExports)
    {
        RoleDataCwd cwd;
        IRoleData* p = Loaded(cwd);
        typedef void (__fastcall *FnVoid)(void*, void*);
        typedef DWORD (__fastcall *FnDword)(void*, void*, DWORD);
        ((FnVoid) Slot(p, 1))(p, 0);
        Assert::AreEqual(2, p->GetKeywordAmount());
        Assert::AreEqual((DWORD) 70, ((FnDword) Slot(p, 103))(p, 0, 7));
        RoleDataDestroy();

        HMODULE h = GetModuleHandleA("GameData.dll");
        Assert::IsTrue(GetProcAddress(h, "TrimLeft") == (FARPROC) &TrimLeft);
        Assert::IsTrue(GetProcAddress(h, "TrimRight") == (FARPROC) &TrimRight);
        Assert::IsFalse(TrimLeft(NULL));
        Assert::IsFalse(TrimRight(NULL));
        char sz[32] = "  ab cd  ";
        Assert::IsTrue(TrimRight(sz));
        Assert::AreEqual("  ab cd", sz);
        strcpy(sz, "ab ; note");
        TrimRight(sz);
        Assert::AreEqual("ab", sz);
        strcpy(sz, "x // y");
        TrimLeft(sz);
        Assert::AreEqual("x // y", sz);
        strcpy(sz, "  // y");
        TrimLeft(sz);
        Assert::AreEqual("  ", sz);
    }

    TEST_METHOD(AnItemIconWithoutAnId)
    {
        IRoleData* p = RoleDataQuery();
        Assert::IsNull(p->GetItemMinIcon(0, EXIGENCE_IMMEDIATE));
        typedef IAni* (__fastcall *FnIcon)(void*, void*, OBJID, int);
        Assert::IsNull(((FnIcon) Slot(p, 69))(p, 0, 0, EXIGENCE_NORMAL));
        RoleDataDestroy();
    }
};
