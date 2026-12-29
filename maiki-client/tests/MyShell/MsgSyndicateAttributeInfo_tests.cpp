#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgSyndicateAttributeInfo.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MsgSynAttrProbe : CMsgSyndicateAttributeInfo
{
    typedef CMsgSyndicateAttributeInfo::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgSynAttrProbe, m_pInfo); }
};

static_assert(sizeof(CMsgSyndicateAttributeInfo) == 0x408, "");
static_assert(sizeof(MsgSynAttrProbe::Info) == 0x38, "");
static_assert(offsetof(MsgSynAttrProbe::Info, idSyndicate) == 0x4 && offsetof(MsgSynAttrProbe::Info, nProffer) == 0x8, "");
static_assert(offsetof(MsgSynAttrProbe::Info, dwSyndicateFund) == 0xC && sizeof(((MsgSynAttrProbe::Info*)0)->dwSyndicateFund) == 8 && offsetof(MsgSynAttrProbe::Info, dwSyndicateEmoney) == 0x14, "");
static_assert(offsetof(MsgSynAttrProbe::Info, dwSyndicatePopulation) == 0x18 && offsetof(MsgSynAttrProbe::Info, dwSyndicateFamer) == 0x1C && offsetof(MsgSynAttrProbe::Info, usMantle) == 0x20, "");
static_assert(offsetof(MsgSynAttrProbe::Info, usRank) == 0x22 && offsetof(MsgSynAttrProbe::Info, ucSynRank) == 0x24, "");
static_assert(offsetof(MsgSynAttrProbe::Info, ucLevel) == 0x25 && offsetof(MsgSynAttrProbe::Info, ucData22) == 0x26 && offsetof(MsgSynAttrProbe::Info, szLeader) == 0x27, "");

TEST_CLASS(ClientMsgSyndicateAttributeInfoHeader)
{
public:
    TEST_METHOD(TheMagicStonesStandBeforeTheMembers)
    {
        char buf[64];
        memset(buf, 0, sizeof(buf));
        MsgSynAttrProbe::Info* p = (MsgSynAttrProbe::Info*)buf;
        p->dwSyndicateEmoney = 12345;
        p->dwSyndicatePopulation = 30;
        p->usRank = 1000;
        Assert::AreEqual(12345, *(int*)(buf + 0x14));
        Assert::AreEqual(30, *(int*)(buf + 0x18));
        Assert::AreEqual(1000, (int)*(WORD*)(buf + 0x22));
    }

    TEST_METHOD(InfoPointerFollowsTheBuffer)
    {
        Assert::IsTrue(MsgSynAttrProbe::InfoPtr() == 0x404);
    }
};
