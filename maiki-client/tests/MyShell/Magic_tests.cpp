#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include <vector>
#include "Magic.h"
#include "MsgInteract.h"
#include <direct.h>
#include <stdio.h>
#include <string>

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(MagicTypeInfo) == 0x590 + sizeof(std::vector<int>) - 0x10 + 0x1C, "");
static_assert(offsetof(MagicTypeInfo, dwData5A4) == offsetof(MagicTypeInfo, dwFlags) + 4 && offsetof(MagicTypeInfo, dwData5A8) == offsetof(MagicTypeInfo, dwFlags) + 8, "");
static_assert(offsetof(MagicTypeInfo, szName) == 8 && offsetof(MagicTypeInfo, dwTarget) == 0x24 && offsetof(MagicTypeInfo, dwLevel) == 0x28, "");
static_assert(offsetof(MagicTypeInfo, dwIntoneDuration) == 0x38 && offsetof(MagicTypeInfo, dwExpRequired) == 0x54 && offsetof(MagicTypeInfo, dwXp) == 0x5C && offsetof(MagicTypeInfo, dwWeaponSubType) == 0x60 && offsetof(MagicTypeInfo, dwMagicBreak) == 0x8C, "");
static_assert(offsetof(MagicTypeInfo, idNextMagic) == 0x88 && offsetof(MagicTypeInfo, dwClientRepresent) == 0x90 && offsetof(MagicTypeInfo, dwSenderAction) == 0x94 && offsetof(MagicTypeInfo, szSenderEffect) == 0x220 && offsetof(MagicTypeInfo, szSenderSound) == 0x260 && offsetof(MagicTypeInfo, dwTargetDelay) == 0x364 && offsetof(MagicTypeInfo, szTargetEffect) == 0x368 && offsetof(MagicTypeInfo, szTargetSound) == 0x3A8, "");
static_assert(offsetof(MagicTypeInfo, szDisc) == 0x9C && offsetof(MagicTypeInfo, szExtra) == 0x52C && offsetof(MagicTypeInfo, bTrack) == 0x57C, "");
static_assert(offsetof(MagicTypeInfo, setAction) == 0x580 && offsetof(MagicTypeInfo, dwExtra) == 0x580 + sizeof(std::vector<int>) && offsetof(MagicTypeInfo, dwFlags) == offsetof(MagicTypeInfo, dwExtra) + 0x10, "");

static_assert(sizeof(CMagicData) == 4 + sizeof(VECTOR_MAGICTYPE), "");

static_assert(offsetof(CMagic, m_dwExp) == 0x14 && offsetof(CMagic, m_idOwner) == 0x18 && offsetof(CMagic, m_infoMagicType) == 0x1C, "");
static_assert(offsetof(CMagic, m_dwTimeBegin) == 0x1C + sizeof(MagicTypeInfo) && sizeof(CMagic) == offsetof(CMagic, m_dwTimeBegin) + 0x0C, "");
static_assert(sizeof(CMagic) - sizeof(std::vector<int>) + 0x10 == 0x5D4, "");
static_assert(std::has_virtual_destructor<CMagic>::value, "");
static_assert(std::is_same<decltype(CMagic::CreateNew(0, 0, 0)), CMagic*>::value, "");
static_assert(MAGICSORT_TRANSFORM == 19, "");
static_assert(TYPE_XPSKILL == 1, "");

TEST_CLASS(ClientMagicHeaders)
{
public:
    static DWORD Rotl(DWORD n, int b) { return (n << b) | (n >> (32 - b)); }
    static USHORT Word(DWORD w, DWORD key, DWORD id, int b) { w &= 0xFFFF; return (USHORT)(((w >> b) | (w << (16 - b))) ^ id ^ key); }

    TEST_METHOD(EncodeMagicAttackIsRight)
    {
        const OBJID idUser = 0x12345678;
        USHORT usType = 6101;
        OBJID idTarget = 0xABCDEF01;
        int nX = 321, nY = 654;
        const OBJID idOriginal = idTarget;
        ENCODE_MAGICATTACK(idUser, usType, idTarget, nX, nY)
        Assert::AreEqual((int)Word(6101 - 0x14BE, 0x915D, idUser, 3), (int)usType);
        Assert::AreEqual(Rotl((idOriginal + 0x746F4AE6) ^ idUser ^ 0x5F2D2463, 13), (DWORD)idTarget);
        Assert::AreEqual((int)Word(321 + 0xFFFF22EE, 0x2ED6, idUser, 1), (int)(USHORT)nX);
        Assert::AreEqual((int)Word(654 + 0xFFFF8922, 0xB99B, idUser, 5), (int)(USHORT)nY);
    }

    TEST_METHOD(EncodeMagicAttackNoTargetFoldsTheKey)
    {
        const OBJID idUser = 0x0BADF00D;
        USHORT usType = 1000;
        OBJID idTarget = 0;
        int nX = 1, nY = 2;
        ENCODE_MAGICATTACK(idUser, usType, idTarget, nX, nY)
        Assert::AreEqual(Rotl(idUser ^ 0x2B426E85, 13), (DWORD)idTarget);
    }

    TEST_METHOD(AnOverlongDescriptionRunsIntoTheTraceEffect)
    {
        char szOld[MAX_PATH], szTemp[MAX_PATH];
        ::GetCurrentDirectoryA(MAX_PATH, szOld);
        ::GetTempPathA(MAX_PATH, szTemp);
        std::string strDir = std::string(szTemp) + "mk-magicdata-test";
        _mkdir(strDir.c_str());
        _mkdir((strDir + "/ini").c_str());
        FILE* fp = fopen((strDir + "/ini/MagicType.ini").c_str(), "w");
        Assert::IsNotNull(fp);
        fputs("2019 76 Falter 1 0 0 0 0 0 0 10 0 100 120 0 10 183 0 900 68 0 0 0 0 0 0 0 0 0 0 0 0 45 1 350 68 "
            "The~target~will~have~to~use~more~SP~or~MP~when~it~casts~spells.~(Lancealot~required) "
            "skill386 NULL NULL NULL 0 skill387 NULL NULL NULL 0 0 0 0 0 NULL 0 0 0 0 16 500 9000\n", fp);
        fclose(fp);
        ::SetCurrentDirectoryA(strDir.c_str());
        MagicTypeInfo info;
        BOOL bFound;
        {
            CMagicData data;
            bFound = data.GetMagicTypeInfo(76, 0, info) || data.GetMagicTypeInfo(2019, 0, info);
        }
        ::SetCurrentDirectoryA(szOld);
        remove((strDir + "/ini/MagicType.ini").c_str());
        _rmdir((strDir + "/ini").c_str());
        _rmdir(strDir.c_str());
        Assert::IsTrue(bFound != 0);
        Assert::AreEqual("Falter", info.szName);
        Assert::AreEqual("The~target~will~have~to~use~more~SP~or~MP~when~it~casts~spells.~NULL", info.szDisc);
        Assert::AreEqual("NULL", info.szIntoneEffect);
        Assert::AreEqual("NULL", info.szTraceEffect);
        Assert::AreEqual("skill387", info.szTargetEffect);
    }

    TEST_METHOD(MagicDataSizeWithVc6Vector)
    {
        Assert::IsTrue(sizeof(CMagicData) - sizeof(VECTOR_MAGICTYPE) + 0x10 == 0x14);
        Assert::IsTrue(sizeof(MagicTypeInfo) - sizeof(std::vector<int>) + 0x10 == 0x5AC);
    }
};
