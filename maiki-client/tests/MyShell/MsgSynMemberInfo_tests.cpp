#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgSynMemberInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MsgSynMemberInfoProbe : CMsgSynMemberInfo
{
    typedef CMsgSynMemberInfo::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgSynMemberInfoProbe, m_pInfo); }
};

static_assert(sizeof(CMsgSynMemberInfo) == 0x408, "");
static_assert(sizeof(MsgSynMemberInfoProbe::Info) == 0x38, "");
static_assert(offsetof(MsgSynMemberInfoProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgSynMemberInfoProbe::Info, usRank) == 0x4 && sizeof(((MsgSynMemberInfoProbe::Info*)0)->usRank) == 2, "");
static_assert(offsetof(MsgSynMemberInfoProbe::Info, ucProfession) == 0x6 && offsetof(MsgSynMemberInfoProbe::Info, ucNobilityRank) == 0x7 && offsetof(MsgSynMemberInfoProbe::Info, ucLevel) == 0x8, "");
static_assert(offsetof(MsgSynMemberInfoProbe::Info, sPk) == 0xA && offsetof(MsgSynMemberInfoProbe::Info, dwLookFace) == 0xC, "");
static_assert(offsetof(MsgSynMemberInfoProbe::Info, szName) == 0x10 && offsetof(MsgSynMemberInfoProbe::Info, szMate) == 0x20 && offsetof(MsgSynMemberInfoProbe::Info, dwData34) == 0x30, "");
static_assert(offsetof(MsgSynMemberInfoProbe::Info, ucData34) == 0x34 && offsetof(MsgSynMemberInfoProbe::Info, ucData35) == 0x35, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsgSynMemberInfo::*)(char*)>(&CMsgSynMemberInfo::Create)), BOOL (CMsgSynMemberInfo::*)(char*)>::value, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsgSynMemberInfo::*)(char*, DWORD)>(&CMsgSynMemberInfo::Create)), BOOL (CMsgSynMemberInfo::*)(char*, DWORD)>::value, "");

TEST_CLASS(ClientMsgSynMemberInfoHeader)
{
public:
    TEST_METHOD(InfoPointerFollowsTheBuffer)
    {
        Assert::IsTrue(MsgSynMemberInfoProbe::InfoPtr() == 0x404);
    }
};
