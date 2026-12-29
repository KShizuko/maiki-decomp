#include "CppUnitTest.h"
#include <cstddef>
#include "Msg1124.h"
#include "MsgTeamMemberInfo.h"
#include "MsgTeam.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct Msg1124Probe : CMsg1124
{
    typedef CMsg1124::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(Msg1124Probe, m_pInfo); }
};
struct MsgTeamMemberInfoProbe : CMsgTeamMemberInfo
{
    typedef CMsgTeamMemberInfo::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgTeamMemberInfoProbe, m_pInfo); }
};

static_assert(sizeof(CMsg1124) == 0x408 && sizeof(CMsgTeamMemberInfo) == 0x408, "");
static_assert(_MSG_TYPE1124 == 0x464 && _MSG_TEAMMEMBERINFO == 0x462, "");
static_assert(offsetof(Msg1124Probe::Info, usAction) == 0x4 && offsetof(Msg1124Probe::Info, idPlayer) == 0x8 && offsetof(Msg1124Probe::Info, dwData0C) == 0xC
              && offsetof(Msg1124Probe::Info, dwData10) == 0x10, "");
static_assert(offsetof(Msg1124Probe::Info, ucData14) == 0x14 && offsetof(Msg1124Probe::Info, ucData15) == 0x15 && offsetof(Msg1124Probe::Info, ucData16) == 0x16
              && offsetof(Msg1124Probe::Info, sData18) == 0x18 && offsetof(Msg1124Probe::Info, szName) == 0x1A, "");
static_assert(offsetof(MsgTeamMemberInfoProbe::Info, usAction) == 0x4 && offsetof(MsgTeamMemberInfoProbe::Info, idMember) == 0x8
              && offsetof(MsgTeamMemberInfoProbe::Info, dwData) == 0xC && offsetof(MsgTeamMemberInfoProbe::Info, ucData) == 0x10, "");
static_assert(_MSGTEAM_ACTION21 == 0x15 && _MSGTEAM_AUTOJOINOFF == 0x18 && _MSGTEAM_AUTOJOINON == 0x19 && _MSGTEAM_AUTOACCEPTOFF == 0x1C && _MSGTEAM_AUTOACCEPTON == 0x1D, "");
static_assert(_MSGTEAM_CLOSEACCESS17 == 0x11 && _MSGTEAM_OPENACCESS18 == 0x12 && _MSGTEAM_CLOSEACCESS19 == 0x13 && _MSGTEAM_OPENACCESS20 == 0x14
              && _MSGTEAM_CLOSEGEMACCESS == 0xF && _MSGTEAM_OPENGEMACCESS == 0x10, "");

TEST_CLASS(ClientMsgTeamMemberInfoHeader)
{
public:
    TEST_METHOD(InfoFollowsTheBuffer)
    {
        Assert::IsTrue(Msg1124Probe::InfoPtr() == 0x404);
        Assert::IsTrue(MsgTeamMemberInfoProbe::InfoPtr() == 0x404);
    }
};
