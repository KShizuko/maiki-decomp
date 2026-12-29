#include "CppUnitTest.h"
#include <cstddef>
#include "MsgEudemonInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgEudemonInfoProbe : CMsgEudemonInfo
{
    typedef CMsgEudemonInfo::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgEudemonInfoProbe, m_pInfo); }
};

static_assert(_MSG_EUDEMONINFO == 0x45C, "");
static_assert(offsetof(MsgEudemonInfoProbe::Info, id) == 0x4 && offsetof(MsgEudemonInfoProbe::Info, dwLookFace) == 0x8 && offsetof(MsgEudemonInfoProbe::Info, dwStatus) == 0xC && sizeof(((MsgEudemonInfoProbe::Info*)0)->dwStatus) == 0x10, "");
static_assert(offsetof(MsgEudemonInfoProbe::Info, idOwner) == 0x1C && offsetof(MsgEudemonInfoProbe::Info, usMaxLife) == 0x20 && offsetof(MsgEudemonInfoProbe::Info, usCurLife) == 0x22, "");
static_assert(offsetof(MsgEudemonInfoProbe::Info, usPosX) == 0x24 && offsetof(MsgEudemonInfoProbe::Info, usPosY) == 0x26 && offsetof(MsgEudemonInfoProbe::Info, ucDir) == 0x28 && offsetof(MsgEudemonInfoProbe::Info, ucPose) == 0x29, "");
static_assert(offsetof(MsgEudemonInfoProbe::Info, ucData2A) == 0x2A && offsetof(MsgEudemonInfoProbe::Info, idMonsterType) == 0x2C && offsetof(MsgEudemonInfoProbe::Info, ucKey) == 0x30 && offsetof(MsgEudemonInfoProbe::Info, ucRankType) == 0x35, "");
static_assert(offsetof(MsgEudemonInfoProbe::Info, ucRankLevel) == 0x36 && offsetof(MsgEudemonInfoProbe::Info, ucHeroKeeps) == 0x37 && offsetof(MsgEudemonInfoProbe::Info, dwStar) == 0x38 && offsetof(MsgEudemonInfoProbe::Info, usData3C) == 0x3C, "");
static_assert(offsetof(MsgEudemonInfoProbe::Info, szBuf) == 0x3E && sizeof(MsgEudemonInfoProbe::Info) == 0x40, "");

TEST_CLASS(ClientMsgEudemonInfoHeader)
{
public:
    TEST_METHOD(InfoFollowsTheBuffer)
    {
        Assert::IsTrue(MsgEudemonInfoProbe::InfoPtr() == 0x404);
    }
};
