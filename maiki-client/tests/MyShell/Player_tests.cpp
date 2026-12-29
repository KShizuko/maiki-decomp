#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "Player.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(offsetof(CPlayerInfo, szMate) == 0 && offsetof(CPlayerInfo, dwForce) == 0x10 && offsetof(CPlayerInfo, dwDexterity) == 0x14 && offsetof(CPlayerInfo, dwSoul) == 0x24 && offsetof(CPlayerInfo, dwMaxLife) == 0x30, "");
static_assert(offsetof(CPlayerInfo, dwProfession) == 0x38 && offsetof(CPlayerInfo, dwMaxPhysicalForce) == 0x40 && offsetof(CPlayerInfo, dwAddPoint) == 0x44 && offsetof(CPlayerInfo, nPotential) == 0x4C && offsetof(CPlayerInfo, nDeed) == 0x54, "");
static_assert(offsetof(CPlayerInfo, nExp) == 0x58 && offsetof(CPlayerInfo, nPk) == 0x60 && offsetof(CPlayerInfo, idSyndicate) == 0x64 && offsetof(CPlayerInfo, ucSyndicateSynRank) == 0x68 && offsetof(CPlayerInfo, usSyndicateRank) == 0x6A && offsetof(CPlayerInfo, uiSyndicateLevel) == 0x6C, "");
static_assert(offsetof(CPlayerInfo, nSyndicateProffer) == 0x70 && offsetof(CPlayerInfo, ucDataEBC) == 0x74 && offsetof(CPlayerInfo, dwSyndicateFamer) == 0x78 && offsetof(CPlayerInfo, szSyndicateLeader) == 0x7C && offsetof(CPlayerInfo, szDataED4) == 0x8C && sizeof(((CPlayerInfo*)0)->szDataED4) == 0x10, "");
static_assert(offsetof(CPlayerInfo, i64SyndicateFund) == 0xA0 && offsetof(CPlayerInfo, dwSyndicateEmoney) == 0xA8 && offsetof(CPlayerInfo, dwSyndicatePopulation) == 0xAC && offsetof(CPlayerInfo, dwKoAmount) == 0xB0 && offsetof(CPlayerInfo, dwMercenaryLevel) == 0xBC && offsetof(CPlayerInfo, dwSelectHonorTitle) == 0xC4, "");
static_assert(offsetof(CPlayerInfo, dwExploit) == 0xCC && offsetof(CPlayerInfo, dwTutorLevel) == 0xD0 && offsetof(CPlayerInfo, dwTutorExp) == 0xD4 && offsetof(CPlayerInfo, ucF7C) == 0xD8 && offsetof(CPlayerInfo, dwSyndicateRank) == 0xDC && offsetof(CPlayerInfo, dwDataDC) == 0xE0 && offsetof(CPlayerInfo, usDataE0) == 0xE4, "");
static_assert(offsetof(CPlayerInfo, dataLev) == 0xE8 && offsetof(CPlayerInfo, dataLife) == 0x1AC && offsetof(CPlayerInfo, dataMana) == 0x270 && offsetof(CPlayerInfo, dataCurLife) == 0x334 && offsetof(CPlayerInfo, dataCurMana) == 0x3F8, "");
static_assert(offsetof(CPlayerInfo, setCmd) == 0x4BC && offsetof(CPlayerInfo, setHonorTitle) == 0x4BC + sizeof(deque<CCommand>) && offsetof(CPlayerInfo, setMedal) == offsetof(CPlayerInfo, setHonorTitle) + sizeof(vector<unsigned char>), "");
static_assert(sizeof(CPlayerInfo) == ((offsetof(CPlayerInfo, setMedal) + sizeof(vector<unsigned char>) + 7) & ~7u), "");

static_assert(sizeof(PlayerLinkRec) == 0x40 && offsetof(PlayerLinkRec, usStatus) == 4 && offsetof(PlayerLinkRec, szName) == 6 && offsetof(PlayerLinkRec, setId18) == 0x18 && offsetof(PlayerLinkRec, setId2C) == 0x2C, "");
static_assert(sizeof(PlayerDataDD8) == 0xC && offsetof(PlayerDataDD8, idLink) == 4 && offsetof(PlayerDataDD8, usData) == 8, "");
static_assert(sizeof(PlayerLevUpInfo) == 0x18 && offsetof(PlayerLevUpInfo, nPercent) == 4 && offsetof(PlayerLevUpInfo, nExp) == 8 && offsetof(PlayerLevUpInfo, ucNoExp) == 0xD && offsetof(PlayerLevUpInfo, i64Sum) == 0x10, "");

namespace
{
    struct PlayerProbe : CPlayer
    {
        static size_t CmdList() { return offsetof(PlayerProbe, m_setCmdList); }
        static size_t Info() { return offsetof(PlayerProbe, m_infoPlayer); }
        static size_t CryOut() { return offsetof(PlayerProbe, m_szCryOut); }
        static size_t KoScale() { return offsetof(PlayerProbe, m_dwKoScale); }
        static size_t ImgNumber() { return offsetof(PlayerProbe, m_objImgNumber); }
    static size_t TmCryOut() { return offsetof(CPlayer, m_tmCryOut); }
    static size_t Fd() { return offsetof(PlayerProbe, m_pFD); }
    static size_t DataDD8() { return offsetof(PlayerProbe, m_dataDD8); }
    static size_t Nobility() { return offsetof(PlayerProbe, m_dwNobilityRank); }
    static size_t MagicLock() { return offsetof(PlayerProbe, m_bMagicLock); }
    static size_t Str13F4() { return offsetof(PlayerProbe, m_strData13F4); }
    static size_t Data1414() { return offsetof(PlayerProbe, m_ucData1414); }
    };
}

static_assert(std::is_same<decltype(((CPlayer*) 0)->SetData(0, 0)), void>::value && std::is_same<decltype(((CPlayer*) 0)->GetData(0)), DWORD>::value, "");
static_assert(std::is_same<decltype(((CPlayer*) 0)->ReplaceStatus(0)), void>::value && std::is_same<decltype(((CPlayer*) 0)->ProcessStatusEffect(0)), void>::value, "");
static_assert(std::is_same<decltype(((CPlayer*) 0)->GetExpCapped()), __int64>::value, "");
static_assert(std::is_same<decltype(&CPlayer::GetDataE0), USHORT (CPlayer::*)()>::value && std::is_same<decltype(&CPlayer::GetSyndicateRank), USHORT (CPlayer::*)()>::value && std::is_same<decltype(&CPlayer::GetSyndicateFund), __int64 (CPlayer::*)()>::value, "");
static_assert(std::is_same<decltype(&CPlayer::SetNobilityRank), void (CPlayer::*)(DWORD, BOOL)>::value && std::is_same<decltype(&CPlayer::GetRankName), char* (*)(USHORT, UCHAR)>::value, "");
static_assert(USERSTATUS_XPFULL == 0x4000000000i64 && USERSTATUS_ADJUST_DROPMONEY == 0x20000000000i64, "");
static_assert(CPlayer::_PLAYER_LIFE == 1 && CPlayer::_PLAYER_CURRENTLIFE == 15 && CPlayer::_PLAYER_MANA == 9 && CPlayer::_PLAYER_CURRENTMANA == 5, "");
static_assert(USERSTATUS2_CURSE == 0x100000000i64 && USERSTATUS2_BLESS == 0x200000000i64, "");

TEST_CLASS(ClientPlayerHeader)
{
public:

    TEST_METHOD(MemberOrderMatchesTheConstructor)
    {
        Assert::IsTrue(PlayerProbe::DataDD8() == sizeof(CRole));
        Assert::IsTrue(PlayerProbe::Nobility() == PlayerProbe::DataDD8() + 0xC && PlayerProbe::CmdList() == PlayerProbe::Nobility() + 4);
        Assert::IsTrue(PlayerProbe::MagicLock() == PlayerProbe::CmdList() + sizeof(std::list<TimerCmdInfo>) + 4);
        Assert::IsTrue(PlayerProbe::Info() % 8 == 0);
        Assert::IsTrue(PlayerProbe::Info() - PlayerProbe::TmCryOut() == 0x38);
        Assert::IsTrue(PlayerProbe::CryOut() == PlayerProbe::Info() + sizeof(CPlayerInfo));
        Assert::IsTrue(PlayerProbe::KoScale() == PlayerProbe::CryOut() + 2 * sizeof(std::string));
        Assert::IsTrue(PlayerProbe::ImgNumber() == PlayerProbe::KoScale() + 4);
        Assert::IsTrue(PlayerProbe::Fd() - PlayerProbe::ImgNumber() - sizeof(CImageString) == 0x2C && 0x137C + 0x44 + 0x2C == 0x13EC);
        Assert::IsTrue(PlayerProbe::Str13F4() - PlayerProbe::Fd() == 0x10 && PlayerProbe::Data1414() == PlayerProbe::Str13F4() + 2 * sizeof(std::string));
        Assert::IsTrue(sizeof(CPlayer) == ((PlayerProbe::Data1414() + 1 + 7) & ~(size_t) 7));
        Assert::IsTrue(0xDD8 + 0xC + 4 == 0xDE8 && 0xDE8 + 0xC + 4 + 4 + 4 == 0xE00 && 0xE48 + 0x510 == 0x1358 && 0x1358 + 0x20 == 0x1378 && 0x1378 + 4 == 0x137C);
        Assert::IsTrue(0x13EC + 0x10 == 0x13FC && 0x13FC + 0x20 == 0x141C && ((0x141C + 1 + 7) & ~7) == 0x1420);
    }
};
