#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgItemInfoEx.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MsgItemInfoExProbe : CMsgItemInfoEx
{
    typedef CMsgItemInfoEx::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgItemInfoExProbe, m_pInfo); }
};

static_assert(sizeof(CMsgItemInfoEx) == 0x414, "");
static_assert(sizeof(MsgItemInfoExProbe::Info) == 0x3C, "");
static_assert(offsetof(MsgItemInfoExProbe::Info, id) == 0x4 && offsetof(MsgItemInfoExProbe::Info, idOwner) == 0x8, "");
static_assert(offsetof(MsgItemInfoExProbe::Info, dwPrice) == 0xC && offsetof(MsgItemInfoExProbe::Info, dwType) == 0x10, "");
static_assert(offsetof(MsgItemInfoExProbe::Info, usAmount) == 0x14 && offsetof(MsgItemInfoExProbe::Info, usAmountLimit) == 0x16, "");
static_assert(offsetof(MsgItemInfoExProbe::Info, ucAction) == 0x18 && offsetof(MsgItemInfoExProbe::Info, ucPosition) == 0x1A, "");
static_assert(offsetof(MsgItemInfoExProbe::Info, ucGem1) == 0x1B && offsetof(MsgItemInfoExProbe::Info, ucMagic3) == 0x1F, "");
static_assert(offsetof(MsgItemInfoExProbe::Info, nData) == 0x20 && offsetof(MsgItemInfoExProbe::Info, dwData24) == 0x24, "");
static_assert(offsetof(MsgItemInfoExProbe::Info, dwWarGhostExp) == 0x28 && offsetof(MsgItemInfoExProbe::Info, dwGemAtkType) == 0x2C && offsetof(MsgItemInfoExProbe::Info, dwAvailabeTime) == 0x30, "");
static_assert(offsetof(MsgItemInfoExProbe::Info, ucData30) == 0x34 && offsetof(MsgItemInfoExProbe::Info, ucData39) == 0x39 && offsetof(MsgItemInfoExProbe::Info, szBuf) == 0x3A, "");
static_assert(ITEMINFOEX_BOOTH_EMONEY == 3 && ITEMINFOEX_BOOTH2 == 4 && ITEMINFOEX_BOOTH2_EMONEY == 5, "");

TEST_CLASS(ClientMsgItemInfoExHeader)
{
public:
    TEST_METHOD(InfoPointerFollowsTheBuffer)
    {
        Assert::IsTrue(MsgItemInfoExProbe::InfoPtr() == 0x404);
    }
};
