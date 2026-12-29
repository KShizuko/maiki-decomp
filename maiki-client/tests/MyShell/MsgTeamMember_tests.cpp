#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgTeamMember.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MsgTeamMemberProbe : CMsgTeamMember
{
    typedef CMsgTeamMember::MSG_Info Info;
    typedef CMsgTeamMember::MsgTeamMemberInfo Member;
    static size_t InfoPtr() { return offsetof(MsgTeamMemberProbe, m_pInfo); }
};

static_assert(sizeof(CMsgTeamMember) == 0x408, "");
static_assert(sizeof(MsgTeamMemberProbe::Member) == 0x3C, "");
static_assert(offsetof(MsgTeamMemberProbe::Member, szName) == 0x0, "");
static_assert(offsetof(MsgTeamMemberProbe::Member, id) == 0x10, "");
static_assert(offsetof(MsgTeamMemberProbe::Member, dwFace) == 0x14, "");
static_assert(offsetof(MsgTeamMemberProbe::Member, usMaxHp) == 0x18, "");
static_assert(offsetof(MsgTeamMemberProbe::Member, usHp) == 0x1A, "");
static_assert(sizeof(MsgTeamMemberProbe::Info) == 0x8 + 5*0x3C, "");
static_assert(offsetof(MsgTeamMemberProbe::Member, usData1C) == 0x1C && offsetof(MsgTeamMemberProbe::Member, szData20) == 0x20, "");
static_assert(offsetof(MsgTeamMemberProbe::Member, ucNobility) == 0x30 && offsetof(MsgTeamMemberProbe::Member, dwData34) == 0x34, "");
static_assert(offsetof(MsgTeamMemberProbe::Member, usData38) == 0x38 && offsetof(MsgTeamMemberProbe::Member, usData3A) == 0x3A, "");
static_assert(offsetof(MsgTeamMemberProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgTeamMemberProbe::Info, ucAction) == 0x4, "");
static_assert(offsetof(MsgTeamMemberProbe::Info, ucAmount) == 0x5, "");
static_assert(offsetof(MsgTeamMemberProbe::Info, setMember) == 0x8, "");
static_assert(_MAX_TEAMMEMBER == 5, "");
static_assert(_MSG_TEAMMEMBER_ADDMEMBER == 0 && _MSG_TEAMMEMBER_DROP_ADDMEMBER == 1, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsgTeamMember::*)(char*, DWORD)>(&CMsgTeamMember::Create)), BOOL (CMsgTeamMember::*)(char*, DWORD)>::value, "");
static_assert(_MSG_TEAMMEMBER_ACTION3 == 3, "");
static_assert(sizeof(TeamSearchMemberInfo) == 0x50, "");
static_assert(offsetof(TeamSearchMemberInfo, id) == 0x10 && offsetof(TeamSearchMemberInfo, dwFace) == 0x14 && offsetof(TeamSearchMemberInfo, dwLook) == 0x18, "");
static_assert(offsetof(TeamSearchMemberInfo, usData20) == 0x20 && offsetof(TeamSearchMemberInfo, usData22) == 0x22 && offsetof(TeamSearchMemberInfo, szData24) == 0x24, "");
static_assert(offsetof(TeamSearchMemberInfo, ucNobility) == 0x34 && offsetof(TeamSearchMemberInfo, dwData38) == 0x38 && offsetof(TeamSearchMemberInfo, szNobility) == 0x40, "");

TEST_CLASS(ClientMsgTeamMemberHeader)
{
public:
    TEST_METHOD(InfoPointerFollowsTheBuffer)
    {
        Assert::IsTrue(MsgTeamMemberProbe::InfoPtr() == 0x404);
    }
};
