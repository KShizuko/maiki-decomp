#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "Friend.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct FriendProbe : CFriend
{
    static size_t Data04() { return offsetof(FriendProbe, m_dwData04); }
    static size_t Data08() { return offsetof(FriendProbe, m_nData08); }
    static size_t Id() { return offsetof(FriendProbe, m_idFriend); }
    static size_t Name() { return offsetof(FriendProbe, m_szName); }
    static size_t Online() { return offsetof(FriendProbe, m_bFlagOnline); }
    static size_t NewMsg() { return offsetof(FriendProbe, m_bFlagNewMsg); }
    static size_t Face() { return offsetof(FriendProbe, m_dwFace); }
    static size_t Level() { return offsetof(FriendProbe, m_dwLevel); }
    static size_t Professional() { return offsetof(FriendProbe, m_dwProfessional); }
    static size_t PK() { return offsetof(FriendProbe, m_nPK); }
    static size_t Syndicate() { return offsetof(FriendProbe, m_IDSyndicate); }
    static size_t Rank() { return offsetof(FriendProbe, m_usRank); }
    static size_t Mate() { return offsetof(FriendProbe, m_szMate); }
    static size_t Look() { return offsetof(FriendProbe, m_dwLook); }
    static size_t Race() { return offsetof(FriendProbe, m_dwRace); }
    static size_t Nobility() { return offsetof(FriendProbe, m_ucNobilityRank); }
    static size_t Extra() { return offsetof(FriendProbe, m_dwExtra); }
    static size_t Data60() { return offsetof(FriendProbe, m_ucData60); }
    static size_t Data64() { return offsetof(FriendProbe, m_dwData64); }
    static size_t Data68() { return offsetof(FriendProbe, m_dwData68); }
    static size_t Data6C() { return offsetof(FriendProbe, m_dwData6C); }
};

static_assert(sizeof(CFriend) == 0x70, "");
static_assert(std::has_virtual_destructor<CFriend>::value, "");
static_assert(std::is_same<decltype(&CFriend::CreateNew), CFriend* (*)(OBJID, char*, DWORD, BOOL)>::value, "");
static_assert(std::is_same<decltype(((CFriend*)0)->GetRank()), USHORT>::value, "");
static_assert(std::is_same<decltype(((CFriend*)0)->GetData08()), int>::value, "");

TEST_CLASS(ClientFriendHeader)
{
public:
    TEST_METHOD(MemberOffsetsMatchTheMessageWrites)
    {
        Assert::IsTrue(FriendProbe::Data04() == 0x4);
        Assert::IsTrue(FriendProbe::Data08() == 0x8);
        Assert::IsTrue(FriendProbe::Id() == 0xC);
        Assert::IsTrue(FriendProbe::Name() == 0x10);
        Assert::IsTrue(FriendProbe::Online() == 0x20);
        Assert::IsTrue(FriendProbe::NewMsg() == 0x24);
        Assert::IsTrue(FriendProbe::Face() == 0x28);
        Assert::IsTrue(FriendProbe::Level() == 0x2C);
        Assert::IsTrue(FriendProbe::Professional() == 0x30);
        Assert::IsTrue(FriendProbe::PK() == 0x34);
        Assert::IsTrue(FriendProbe::Syndicate() == 0x38);
        Assert::IsTrue(FriendProbe::Rank() == 0x3C);
        Assert::IsTrue(FriendProbe::Mate() == 0x3E);
        Assert::IsTrue(FriendProbe::Look() == 0x50);
        Assert::IsTrue(FriendProbe::Race() == 0x54);
        Assert::IsTrue(FriendProbe::Nobility() == 0x58);
        Assert::IsTrue(FriendProbe::Extra() == 0x5C);
        Assert::IsTrue(FriendProbe::Data60() == 0x60);
        Assert::IsTrue(FriendProbe::Data64() == 0x64);
        Assert::IsTrue(FriendProbe::Data68() == 0x68);
        Assert::IsTrue(FriendProbe::Data6C() == 0x6C);
    }
};
