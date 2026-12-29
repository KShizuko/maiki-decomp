#include "CppUnitTest.h"
#include <cstddef>
#include <cstring>
#include "AllMsg.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgTeamPosProbe : CMsgTeamPos
{
    typedef CMsgTeamPos::MSG_Info Info;
    typedef CMsgTeamPos::MemberPos Pos;
};

static_assert(sizeof(CMsgTeamPos) == 0x408, "");
static_assert(sizeof(MsgTeamPosProbe::Pos) == 8, "");
static_assert(offsetof(MsgTeamPosProbe::Info, usAmount) == 4, "");
static_assert(offsetof(MsgTeamPosProbe::Info, setPos) == 8, "");
static_assert(_MSG_TEAMPOS == 0x465, "");
