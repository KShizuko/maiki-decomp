#include "CppUnitTest.h"
#include <cstddef>
#include "MsgPath.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgPathProbe : CMsgPath
{
    typedef CMsgPath::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgPathProbe, m_pInfo); }
};

static_assert(sizeof(CMsgPath) == 0x408, "");
static_assert(offsetof(MsgPathProbe::Info, idUser) == 0x4 && offsetof(MsgPathProbe::Info, usPosX) == 0x8 && offsetof(MsgPathProbe::Info, usPosY) == 0xA, "");
static_assert(offsetof(MsgPathProbe::Info, usAmount) == 0xC && offsetof(MsgPathProbe::Info, ucMode) == 0xE, "");
static_assert(offsetof(MsgPathProbe::Info, usAlignX) == 0x10 && offsetof(MsgPathProbe::Info, usAlignY) == 0x12, "");
static_assert(offsetof(MsgPathProbe::Info, cStep) == 0x14, "");
static_assert(_MSG_PATH == 0xBBF, "");
static_assert(sizeof(CMsgPath) == 0x408 && offsetof(MsgPathProbe::Info, ucMode) == 0xE && offsetof(MsgPathProbe::Info, cStep) == 0x14, "");
static_assert(_MSG_PATH == 0xBBF, "");

TEST_CLASS(ClientMsgPathHeader)
{
public:
    TEST_METHOD(InfoFollowsTheBuffer)
    {
        Assert::IsTrue(MsgPathProbe::InfoPtr() == 0x404);
    }
};
