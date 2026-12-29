#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "GamePlayerSet.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct GamePlayerSetProbe : CGamePlayerSet
{
    static size_t Deque() { return offsetof(GamePlayerSetProbe, m_dequePlayer); }
    static size_t Focus() { return offsetof(GamePlayerSetProbe, m_pFocusPlayer); }
    static size_t Time() { return offsetof(GamePlayerSetProbe, m_dwTimeFor3DRole); }
    static size_t Syndicates() { return offsetof(GamePlayerSetProbe, m_setSyndicateInfo); }
    static size_t White() { return offsetof(GamePlayerSetProbe, m_idWhiteSyn); }
    static size_t Black() { return offsetof(GamePlayerSetProbe, m_idBlackSyn); }
    static size_t EffectWhite() { return offsetof(GamePlayerSetProbe, m_pFaceEffectWhite); }
    static size_t EffectBlack() { return offsetof(GamePlayerSetProbe, m_pFaceEffectBlack); }
    static bool HelperTakesPlayerAndMask() { return std::is_same<decltype(&GamePlayerSetProbe::SetNpcMask), void (CGamePlayerSet::*)(CPlayer*, BYTE)>::value; }
};

static_assert(sizeof(InfoSyndicate) == 0x30, "");
static_assert(offsetof(InfoSyndicate, idTopSyndicate) == 0x0, "");
static_assert(offsetof(InfoSyndicate, idSyndicate) == 0x4, "");
static_assert(offsetof(InfoSyndicate, szSyndicateName) == 0x8, "");
static_assert(offsetof(InfoSyndicate, szSyndicateLeaderName) == 0x18, "");
static_assert(offsetof(InfoSyndicate, dwData28) == 0x28, "");
static_assert(offsetof(InfoSyndicate, dwStatus) == 0x2C, "");
static_assert(sizeof(CGamePlayerSet) == 4 + sizeof(DEQUE_PLAYER) + 4 + 4 + sizeof(VECTOR_SYNDICATEINFO) + 4 + 4 + 4 + 4, "");
static_assert(std::has_virtual_destructor<CGamePlayerSet>::value, "");
static_assert(std::is_same<decltype(&CGamePlayerSet::AddPlayer), BOOL (CGamePlayerSet::*)(CPlayer*)>::value, "");
static_assert(std::is_same<decltype(&CGamePlayerSet::DelPlayer), BOOL (CGamePlayerSet::*)(OBJID, BOOL)>::value, "");
static_assert(std::is_same<decltype(&CGamePlayerSet::DelAllPlayer), void (CGamePlayerSet::*)(BOOL)>::value, "");
static_assert(std::is_same<decltype(static_cast<CPlayer* (CGamePlayerSet::*)(OBJID, BOOL) const>(&CGamePlayerSet::GetPlayer)), CPlayer* (CGamePlayerSet::*)(OBJID, BOOL) const>::value, "");
static_assert(std::is_same<decltype(static_cast<CPlayer* (CGamePlayerSet::*)(int, int, int) const>(&CGamePlayerSet::GetPlayer)), CPlayer* (CGamePlayerSet::*)(int, int, int) const>::value, "");
static_assert(std::is_same<decltype(&CGamePlayerSet::GetFocusPlayer), CPlayer* (CGamePlayerSet::*)(DWORD)>::value, "");
static_assert(std::is_same<decltype(&CGamePlayerSet::Process), void (CGamePlayerSet::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CGamePlayerSet::ProcessManager), void (CGamePlayerSet::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CGamePlayerSet::AddSyndicate), BOOL (CGamePlayerSet::*)(OBJID, OBJID, char*, char*, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CGamePlayerSet::SetSyndicateName), void (CGamePlayerSet::*)(OBJID, char*, char*)>::value, "");
static_assert(std::is_same<decltype(&CGamePlayerSet::DestroySyndicate), void (CGamePlayerSet::*)(OBJID)>::value, "");
static_assert(SYNDICATE_ALLY == 0 && SYNDICATE_SELF == 2 && SYNDICATE_NORMAL == 3 && SYNDICATE_SUB == 4, "");
static_assert(PLAYER_INCLUDESELF == 1 && PLAYER_INCLUDEDEAD == 2 && PLAYER_MONSTERPRI == 4 && PLAYER_PLAYERPRI == 8 && PLAYER_INCLUDEDEADMONSTER == 0x10 && PLAYER_DEADONLY == 0x20, "");

TEST_CLASS(ClientGamePlayerSetHeader)
{
public:
    TEST_METHOD(MembersFollowTheConstructorsOrder)
    {
        Assert::IsTrue(GamePlayerSetProbe::Deque() == 0x4);
        Assert::IsTrue(GamePlayerSetProbe::Focus() == GamePlayerSetProbe::Deque() + sizeof(DEQUE_PLAYER));
        Assert::IsTrue(GamePlayerSetProbe::Time() == GamePlayerSetProbe::Focus() + 4);
        Assert::IsTrue(GamePlayerSetProbe::Syndicates() == GamePlayerSetProbe::Time() + 4);
        Assert::IsTrue(GamePlayerSetProbe::White() == GamePlayerSetProbe::Syndicates() + sizeof(VECTOR_SYNDICATEINFO));
        Assert::IsTrue(GamePlayerSetProbe::Black() == GamePlayerSetProbe::White() + 4);
        Assert::IsTrue(GamePlayerSetProbe::EffectWhite() == GamePlayerSetProbe::Black() + 4);
        Assert::IsTrue(GamePlayerSetProbe::EffectBlack() == GamePlayerSetProbe::EffectWhite() + 4);
        Assert::IsTrue(sizeof(CGamePlayerSet) == GamePlayerSetProbe::EffectBlack() + 4);
    }
};

static_assert(std::is_same<decltype(&CGamePlayerSet::DestroySyndicateInfo), void (CGamePlayerSet::*)()>::value, "");
static_assert(std::is_same<decltype(&CGamePlayerSet::GetMaxMonsterLevel), int (CGamePlayerSet::*)()>::value, "");

TEST_CLASS(ClientGamePlayerSet)
{
public:
    TEST_METHOD(TheMaskHelperIsAMember)
    {
        Assert::IsTrue(GamePlayerSetProbe::HelperTakesPlayerAndMask());
    }
};
