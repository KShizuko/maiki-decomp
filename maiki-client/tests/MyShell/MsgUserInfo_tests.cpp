#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgUserInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MsgUserInfoProbe : CMsgUserInfo
{
    typedef CMsgUserInfo::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgUserInfoProbe, m_pInfo); }
    static size_t PackerPtr() { return offsetof(MsgUserInfoProbe, m_StrPacker); }
};

static_assert(sizeof(CMsgUserInfo) == 0x414, "");
static_assert(sizeof(MsgUserInfoProbe::Info) == 0xA0, "");
static_assert(offsetof(MsgUserInfoProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgUserInfoProbe::Info, id) == 0x4 && offsetof(MsgUserInfoProbe::Info, dwLookFace) == 0x8 && offsetof(MsgUserInfoProbe::Info, usHair) == 0xC, "");
static_assert(offsetof(MsgUserInfoProbe::Info, dwMoney) == 0x10 && offsetof(MsgUserInfoProbe::Info, dwEmoney) == 0x14 && offsetof(MsgUserInfoProbe::Info, dwExp) == 0x18, "");
static_assert(offsetof(MsgUserInfoProbe::Info, dwTutorExp) == 0x20 && offsetof(MsgUserInfoProbe::Info, dwMercenaryExp) == 0x24 && offsetof(MsgUserInfoProbe::Info, nPotential) == 0x28, "");
static_assert(offsetof(MsgUserInfoProbe::Info, usForce) == 0x2C && offsetof(MsgUserInfoProbe::Info, usDexterity) == 0x30 && offsetof(MsgUserInfoProbe::Info, usSoul) == 0x36 && offsetof(MsgUserInfoProbe::Info, usAdditionalPoint) == 0x38, "");
static_assert(offsetof(MsgUserInfoProbe::Info, usLife) == 0x3A && offsetof(MsgUserInfoProbe::Info, usMaxLife) == 0x3C && offsetof(MsgUserInfoProbe::Info, usMana) == 0x3E, "");
static_assert(offsetof(MsgUserInfoProbe::Info, dwData40) == 0x40 && offsetof(MsgUserInfoProbe::Info, dwData44) == 0x44 && offsetof(MsgUserInfoProbe::Info, sPk) == 0x48, "");
static_assert(offsetof(MsgUserInfoProbe::Info, ucLevel) == 0x4A && offsetof(MsgUserInfoProbe::Info, ucAutoAllot) == 0x4E && offsetof(MsgUserInfoProbe::Info, ucMercenaryLevel) == 0x50 && offsetof(MsgUserInfoProbe::Info, ucNobilityRank) == 0x51 && offsetof(MsgUserInfoProbe::Info, usMaxEudemon) == 0x52, "");
static_assert(offsetof(MsgUserInfoProbe::Info, dwExploit) == 0x54 && offsetof(MsgUserInfoProbe::Info, dwData50) == 0x58 && offsetof(MsgUserInfoProbe::Info, ucData54) == 0x5C && offsetof(MsgUserInfoProbe::Info, ucData5D) == 0x5D && offsetof(MsgUserInfoProbe::Info, usData60) == 0x60, "");
static_assert(offsetof(MsgUserInfoProbe::Info, dwMask) == 0x64 && offsetof(MsgUserInfoProbe::Info, dwData8C) == 0x8C && offsetof(MsgUserInfoProbe::Info, dwData90) == 0x90 && offsetof(MsgUserInfoProbe::Info, dwData94) == 0x94 && offsetof(MsgUserInfoProbe::Info, dwData98) == 0x98 && offsetof(MsgUserInfoProbe::Info, szBuf) == 0x9C, "");
static_assert(std::is_same<decltype(&CMsgUserInfo::Create), BOOL (CMsgUserInfo::*)(char*, DWORD)>::value, "");

TEST_CLASS(ClientMsgUserInfoHeader)
{
public:
    TEST_METHOD(InfoPointerFollowsTheBuffer)
    {
        Assert::IsTrue(MsgUserInfoProbe::InfoPtr() == 0x404);
    }
    TEST_METHOD(PackerFollowsThePointer)
    {
        Assert::IsTrue(MsgUserInfoProbe::PackerPtr() == 0x408);
    }
};
