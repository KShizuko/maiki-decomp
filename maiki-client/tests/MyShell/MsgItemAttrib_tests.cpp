#include "CppUnitTest.h"
#include <cstddef>
#include "MsgItemAttrib.h"
#include "Item.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MsgItemAttribProbe : CMsgItemAttrib
{
    typedef CMsgItemAttrib::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgItemAttribProbe, m_pInfo); }
};

static_assert(sizeof(CMsgItemAttrib) == 0x408, "");
static_assert(offsetof(MsgItemAttribProbe::Info, idItem) == 0x4, "");
static_assert(offsetof(MsgItemAttribProbe::Info, dwAttributeNum) == 0x8, "");
static_assert(offsetof(MsgItemAttribProbe::Info, setItemAttrib) == 0xC, "");
static_assert(sizeof(ST_ITEMATTRIB) == 8, "");
static_assert(_ITEMATTRIB_AMOUNT == 0 && _ITEMATTRIB_AMOUNT_LIMIT == 1 && _ITEMATTRIB_WARGHOSTEXP == 2 && _ITEMATTRIB_GEMTYPE == 3, "");
static_assert(_MSG_ITEMATTRIB == 0x7FD, "");
static_assert(offsetof(ItemTypeInfo, usAmount) + 0xC == 0x242 && offsetof(ItemTypeInfo, usAmountLimit) + 0xC == 0x244, "");

TEST_CLASS(ClientMsgItemAttribHeader)
{
public:
    TEST_METHOD(InfoPointerFollowsTheBuffer)
    {
        Assert::IsTrue(MsgItemAttribProbe::InfoPtr() == 0x404);
    }
};
