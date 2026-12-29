#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgItemInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MsgItemInfoProbe : CMsgItemInfo
{
    typedef CMsgItemInfo::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgItemInfoProbe, m_pInfo); }
};

static_assert(sizeof(CMsgItemInfo) == 0x414, "");
static_assert(sizeof(MsgItemInfoProbe::Info) == 0x38, "");
static_assert(offsetof(MsgItemInfoProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgItemInfoProbe::Info, idOwner) == 0x4, "");
static_assert(offsetof(MsgItemInfoProbe::Info, id) == 0x8 && offsetof(MsgItemInfoProbe::Info, dwType) == 0xC, "");
static_assert(offsetof(MsgItemInfoProbe::Info, usAmount) == 0x10 && offsetof(MsgItemInfoProbe::Info, usAmountLimit) == 0x12, "");
static_assert(offsetof(MsgItemInfoProbe::Info, ucAction) == 0x14 && offsetof(MsgItemInfoProbe::Info, ucStatus) == 0x15, "");
static_assert(offsetof(MsgItemInfoProbe::Info, ucPosition) == 0x16 && offsetof(MsgItemInfoProbe::Info, ucGem1) == 0x17, "");
static_assert(offsetof(MsgItemInfoProbe::Info, ucMagic3) == 0x1B && offsetof(MsgItemInfoProbe::Info, nData) == 0x1C, "");
static_assert(offsetof(MsgItemInfoProbe::Info, dwData20) == 0x20, "");
static_assert(offsetof(MsgItemInfoProbe::Info, dwWarGhostExp) == 0x24 && offsetof(MsgItemInfoProbe::Info, dwGemAtkType) == 0x28, "");
static_assert(offsetof(MsgItemInfoProbe::Info, dwAvailabeTime) == 0x2C && offsetof(MsgItemInfoProbe::Info, ucData2C) == 0x30, "");
static_assert(offsetof(MsgItemInfoProbe::Info, ucData35) == 0x35 && offsetof(MsgItemInfoProbe::Info, ucData36) == 0x36, "");
static_assert(offsetof(MsgItemInfoProbe::Info, szBuf) == 0x37, "");
static_assert(ITEMINFO_ADDITEM == 1 && ITEMINFO_TRADE == 2 && ITEMINFO_UPDATE == 3 && ITEMINFO_OTHERPLAYER_EQUIPMENT == 4, "");
static_assert(ITEMINFO_AUCTION == 5 && ITEMINFO_UPDATE2 == 6 && ITEMINFO_PLAYERDUMMY_PET == 7, "");
static_assert(ITEMINFO_HERO1C00 == 8 && ITEMINFO_HERO6714 == 9 && ITEMINFO_ADDITEM2 == 10, "");
static_assert(std::is_same<decltype(&CMsgItemInfo::Create), BOOL (CMsgItemInfo::*)(char*, DWORD)>::value, "");

TEST_CLASS(ClientMsgItemInfoHeader)
{
public:
    TEST_METHOD(InfoPointerFollowsTheBuffer)
    {
        Assert::IsTrue(MsgItemInfoProbe::InfoPtr() == 0x404);
    }
};
