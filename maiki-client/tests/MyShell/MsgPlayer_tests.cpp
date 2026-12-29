#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgPlayer.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MsgPlayerProbe : CMsgPlayer
{
    typedef CMsgPlayer::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgPlayerProbe, m_pInfo); }
    static size_t PackerPtr() { return offsetof(MsgPlayerProbe, m_StrPacker); }
};

static_assert(sizeof(CMsgPlayer) == 0x414, "");
static_assert(sizeof(MsgPlayerProbe::Info) == 0x58, "");
static_assert(offsetof(MsgPlayerProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgPlayerProbe::Info, id) == 0x4 && offsetof(MsgPlayerProbe::Info, dwLookFace) == 0x8, "");
static_assert(offsetof(MsgPlayerProbe::Info, dwStatus) == 0xC && sizeof(((MsgPlayerProbe::Info*)0)->dwStatus) == 0x10 && offsetof(MsgPlayerProbe::Info, usStatuaryLife) == 0xC && offsetof(MsgPlayerProbe::Info, usStatuaryFrame) == 0xE, "");
static_assert(offsetof(MsgPlayerProbe::Info, dwSynID_Rank) == 0x1C && offsetof(MsgPlayerProbe::Info, idOwner) == 0x1C && offsetof(MsgPlayerProbe::Info, dwArmorType) == 0x20 && offsetof(MsgPlayerProbe::Info, dwWeaponRType) == 0x24, "");
static_assert(offsetof(MsgPlayerProbe::Info, dwMonsterLife) == 0x28 && offsetof(MsgPlayerProbe::Info, dwMountType) == 0x2C && offsetof(MsgPlayerProbe::Info, dwMonsterLevel) == 0x2C, "");
static_assert(offsetof(MsgPlayerProbe::Info, usPosX) == 0x30 && offsetof(MsgPlayerProbe::Info, usPosY) == 0x32 && offsetof(MsgPlayerProbe::Info, usHair) == 0x34, "");
static_assert(offsetof(MsgPlayerProbe::Info, ucDir) == 0x38 && offsetof(MsgPlayerProbe::Info, ucPose) == 0x39 && offsetof(MsgPlayerProbe::Info, ucLevel) == 0x3A && offsetof(MsgPlayerProbe::Info, ucProfession) == 0x3B, "");
static_assert(offsetof(MsgPlayerProbe::Info, ucActionSpeed) == 0x3C && offsetof(MsgPlayerProbe::Info, dwMonsterType) == 0x3C && offsetof(MsgPlayerProbe::Info, ucTutorLevel) == 0x3D && offsetof(MsgPlayerProbe::Info, ucMercenaryLevel) == 0x3E && offsetof(MsgPlayerProbe::Info, ucNobilityRank) == 0x3F, "");
static_assert(offsetof(MsgPlayerProbe::Info, ucData40) == 0x40 && offsetof(MsgPlayerProbe::Info, ucData41) == 0x41 && offsetof(MsgPlayerProbe::Info, ucData42) == 0x42 && offsetof(MsgPlayerProbe::Info, ucData43) == 0x43 && offsetof(MsgPlayerProbe::Info, ucData46) == 0x46 && offsetof(MsgPlayerProbe::Info, ucData47) == 0x47, "");
static_assert(offsetof(MsgPlayerProbe::Info, dwMirrorLook) == 0x48 && offsetof(MsgPlayerProbe::Info, dwData4C) == 0x4C && offsetof(MsgPlayerProbe::Info, usData50) == 0x50 && offsetof(MsgPlayerProbe::Info, usSynRank) == 0x52 && offsetof(MsgPlayerProbe::Info, usData54) == 0x54 && offsetof(MsgPlayerProbe::Info, ucData56) == 0x56 && offsetof(MsgPlayerProbe::Info, szBuf) == 0x57, "");
static_assert(std::is_same<decltype(&CMsgPlayer::Create), BOOL (CMsgPlayer::*)(char*, DWORD)>::value, "");

TEST_CLASS(ClientMsgPlayerHeader)
{
public:
    TEST_METHOD(InfoPointerFollowsTheBuffer)
    {
        Assert::IsTrue(MsgPlayerProbe::InfoPtr() == 0x404);
    }
    TEST_METHOD(PackerFollowsThePointer)
    {
        Assert::IsTrue(MsgPlayerProbe::PackerPtr() == 0x408);
    }
};
