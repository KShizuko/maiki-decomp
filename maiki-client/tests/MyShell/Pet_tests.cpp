#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "Pet.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct PetProbe : CPet
{
    static size_t CoolDown() { return offsetof(PetProbe, m_mapCoolDown); }
    static size_t RankEffectTime() { return offsetof(PetProbe, m_dwRankEffectTime); }
    static size_t Key() { return offsetof(PetProbe, m_setKey); }
    static size_t Record145C() { return offsetof(PetProbe, m_pRecord145C); }
    static size_t Rank() { return offsetof(PetProbe, m_infoRank); }
    static size_t Item() { return offsetof(PetProbe, m_idItem); }
    static size_t AtkTime() { return offsetof(PetProbe, m_nAtkTime); }
    static size_t Flag1224() { return offsetof(PetProbe, m_bFlag1224); }
    static size_t Magic() { return offsetof(PetProbe, m_setMagic); }
    static size_t Busy() { return offsetof(PetProbe, m_bMagicAttackBusy); }
    static size_t Sociality() { return offsetof(PetProbe, m_idActionSociality); }
    static size_t StatusKnown() { return offsetof(PetProbe, m_bStatusKnown); }
    static size_t Behavior() { return offsetof(PetProbe, m_nBehaviorType); }
    static size_t Target() { return offsetof(PetProbe, m_idTarget); }
    static size_t AIInfo() { return offsetof(PetProbe, m_AIInfo); }
    static size_t HeroTarget() { return offsetof(PetProbe, m_idHeroTarget); }
    static size_t Revenge() { return offsetof(PetProbe, m_bRevengeID); }
    static size_t All() { return offsetof(PetProbe, m_nAll); }
    static size_t FirstAtk() { return offsetof(PetProbe, m_bFirstAtk); }
    static size_t Star() { return offsetof(PetProbe, m_dwStar); }
    static size_t Data14FC() { return offsetof(PetProbe, m_dwData14FC); }
    static size_t Data1500() { return offsetof(PetProbe, m_dwData1500); }
};

static_assert(sizeof(PetRankInfo) == 6, "");
static_assert(sizeof(PetRecord145C) == 0x54, "");
static_assert(sizeof(PetCoolDownPost) == 8, "");
static_assert(std::is_same<decltype(&CPet::CreateNewPet), CPet* (*)(OBJID, int, OBJID)>::value, "");
static_assert(std::is_same<decltype(((CPet*) 0)->SetCommand(0)), DWORD>::value && std::is_same<decltype(((CPet*) 0)->ProcessCommand()), BOOL>::value, "");
static_assert(std::is_same<decltype(((CPet*) 0)->GetAtkRange()), int>::value, "");
static_assert(std::has_virtual_destructor<CPet>::value, "");
static_assert(CPet::_PET_IDLE == 0 && CPet::_PET_BEHAVIOR_READY == 1 && CPet::_PET_BEHAVIOR_FIND_HOST == 2 && CPet::_PET_ATTACK == 3 && CPet::_PET_MAGICATTACK == 4, "");
static_assert(NUM_SCALE == 4, "");

TEST_CLASS(ClientPetHeader)
{
public:
    TEST_METHOD(MemberOrderMatchesTheConstructor)
    {
        Assert::IsTrue(PetProbe::CoolDown() == sizeof(CPlayer));
        Assert::IsTrue(PetProbe::RankEffectTime() > PetProbe::CoolDown() && PetProbe::Key() > PetProbe::RankEffectTime() && PetProbe::Rank() > PetProbe::Key());
        Assert::IsTrue(PetProbe::Item() == PetProbe::Rank() + 8);
        Assert::IsTrue(PetProbe::AtkTime() == PetProbe::Item() + 0xC);
        Assert::IsTrue(PetProbe::Flag1224() == PetProbe::Item() + 0x18);
        Assert::IsTrue(PetProbe::Magic() == PetProbe::Item() + 0x20);
        Assert::IsTrue(PetProbe::Sociality() == PetProbe::Busy() + 4);
        Assert::IsTrue(PetProbe::StatusKnown() == PetProbe::Busy() + 8);
        Assert::IsTrue(PetProbe::Behavior() == PetProbe::Busy() + 0xC);
        Assert::IsTrue(PetProbe::Target() == PetProbe::Behavior() + 8);
        Assert::IsTrue(PetProbe::AIInfo() == PetProbe::Behavior() + 0xC);
        Assert::IsTrue(PetProbe::HeroTarget() == PetProbe::AIInfo() + sizeof(PetInfo));
        Assert::IsTrue(PetProbe::Revenge() == PetProbe::HeroTarget() + 4);
        Assert::IsTrue(PetProbe::All() == PetProbe::HeroTarget() + 8);
        Assert::IsTrue(PetProbe::FirstAtk() == PetProbe::All() + 0x10);
        Assert::IsTrue(PetProbe::Star() == PetProbe::FirstAtk() + 4);
        Assert::IsTrue(PetProbe::Record145C() > PetProbe::Key() && PetProbe::Rank() == PetProbe::Record145C() + 4);
        Assert::IsTrue(PetProbe::Data14FC() == PetProbe::Star() + 4);
        Assert::IsTrue(PetProbe::Data1500() == PetProbe::Star() + 8);
    }
};