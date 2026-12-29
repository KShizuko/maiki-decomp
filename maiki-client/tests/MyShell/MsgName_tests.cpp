#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include <algorithm>
#include "MsgName.h"
#include "Hero.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MsgNameProbe : CMsgName
{
    typedef CMsgName::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgNameProbe, m_pInfo); }
    static size_t Packer() { return offsetof(MsgNameProbe, m_StrPacker); }
};

static_assert(sizeof(CMsgName) == 0x414, "");
static_assert(sizeof(MsgNameProbe::Info) == 0xC, "");
static_assert(offsetof(MsgNameProbe::Info, dwData) == 0x4 && offsetof(MsgNameProbe::Info, idTarget) == 0x4, "");
static_assert(offsetof(MsgNameProbe::Info, usPosX) == 0x4 && offsetof(MsgNameProbe::Info, usPosY) == 0x6, "");
static_assert(offsetof(MsgNameProbe::Info, usType) == 0x8 && sizeof(((MsgNameProbe::Info*)0)->usType) == 2, "");
static_assert(offsetof(MsgNameProbe::Info, szBuf) == 0xA, "");
static_assert(NAMEACT_253 == 253 && NAMEACT_255 == 255 && NAMEACT_262 == 262 && NAMEACT_263 == 263 && NAMEACT_266 == 266, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsgName::*)(int, const char*, DWORD)>(&CMsgName::Create)), BOOL (CMsgName::*)(int, const char*, DWORD)>::value, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsgName::*)(char*, DWORD)>(&CMsgName::Create)), BOOL (CMsgName::*)(char*, DWORD)>::value, "");
static_assert(NAMEACT_MEMBERLIST == 11 && NAMEACT_QUERY_WANTED == 13 && NAMEACT_QUERY_POLICEWANTED == 14 && NAMEACT_QUERY_MATE == 16, "");
static_assert(NAMEACT_ADDDICE_PLAYER == 17 && NAMEACT_DELDICE_PLAYER == 18, "");
static_assert(NAMEACT_FIREWORKS == 1 && NAMEACT_CHANGE_SYN == 3 && NAMEACT_MATE == 6 && NAMEACT_WANTED == 8 && NAMEACT_MAPEFFECT == 9 && NAMEACT_ROLEEFFECT == 10 && NAMEACT_POLICEWANTED == 15, "");
static_assert(NAMEACT_DICE_BONUS == 19 && NAMEACT_PLAYER_WAVE == 20 && NAMEACT_MEMBERLIST_SPECIFYSYN == 21, "");
static_assert(NAMEACT_PROCESSPROBE == 25 && NAMEACT_MEMBERLIST_PAGE == 26, "");

TEST_CLASS(ClientMsgNameHeader)
{
public:
    TEST_METHOD(MembersFollowTheBuffer)
    {
        Assert::IsTrue(MsgNameProbe::InfoPtr() == 0x404);
        Assert::IsTrue(MsgNameProbe::Packer() == 0x408);
    }
};

static_assert(std::is_same<decltype(static_cast<BOOL (CMsgName::*)(int, const char*, USHORT, USHORT)>(&CMsgName::Create)), BOOL (CMsgName::*)(int, const char*, USHORT, USHORT)>::value, "");
static_assert(std::is_same<decltype(&CMsgName::CreatePos), BOOL (CMsgName::*)(int, USHORT, USHORT)>::value, "");
static_assert(NAMEACT_CHANGE_EUDEMON_NAME == 24 && NAMEACT_30 == 30 && NAMEACT_100 == 100 && NAMEACT_130 == 130 && NAMEACT_131 == 131, "");
static_assert(NAMEACT_123 == 123 && NAMEACT_231 == 231 && NAMEACT_242 == 242 && NAMEACT_252 == 252, "");

TEST_CLASS(ClientMsgNameActions)
{
public:
    TEST_METHOD(TheActionIsAWordAndTheStringsBeginAtTen)
    {
        char buf[1024];
        memset(buf, 0, sizeof(buf));
        MsgNameProbe::Info* p = (MsgNameProbe::Info*)buf;
        CNetStringPacker packer;
        packer.SetBuf(p->szBuf, 1024 - sizeof(MsgNameProbe::Info) + 1);
        p->unMsgType = _MSG_NAME;
        p->dwData = 9;
        p->usType = NAMEACT_266;
        packer.AddString("abc");
        p->unMsgSize = (USHORT)(sizeof(MsgNameProbe::Info) - 1 + packer.GetSize());
        Assert::AreEqual(0xB + 5, (int)*(WORD*)buf);
        Assert::AreEqual(9, *(int*)(buf + 4));
        Assert::AreEqual(266, (int)*(WORD*)(buf + 8));
        Assert::AreEqual(1, (int)buf[0xA]);
        Assert::AreEqual(3, (int)buf[0xB]);
        Assert::AreEqual("abc", (const char*)buf + 0xC);
        char sz[16] = "";
        Assert::IsTrue(packer.GetString(0, sz, sizeof(sz)) != FALSE);
        Assert::AreEqual("abc", sz);
    }
};

TEST_CLASS(ClientMsgName)
{
public:
    TEST_METHOD(Action130SortsTheLargerFirst)
    {
        NameRankInfo a, b;
        a.nData0 = 5; b.nData0 = -3;
        NameRankInfoGreater pred;
        Assert::IsTrue(pred(a, b));
        Assert::IsFalse(pred(b, a));
        Assert::IsFalse(pred(a, a));
        VEC_NAMERANK set;
        int v[4] = { 1, 30, -2, 7 };
        for (int i = 0; i < 4; i++) { NameRankInfo r; r.nData0 = v[i]; set.push_back(r); }
        std::sort(set.begin(), set.end(), NameRankInfoGreater());
        Assert::IsTrue(set[0].nData0 == 30 && set[1].nData0 == 7 && set[2].nData0 == 1 && set[3].nData0 == -2);
    }
};
