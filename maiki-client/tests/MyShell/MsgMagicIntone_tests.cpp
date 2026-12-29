#include "CppUnitTest.h"
#include <cstddef>
#include "MsgMagicIntone.h"
#include "MsgSyndicateInfo.h"
#include "Hero.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MsgMagicIntoneProbe : CMsgMagicIntone
{
    typedef CMsgMagicIntone::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgMagicIntoneProbe, m_pInfo); }
};
struct MsgSyndicateInfoProbe : CMsgSyndicateInfo
{
    typedef CMsgSyndicateInfo::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgSyndicateInfoProbe, m_pInfo); }
};

static_assert(offsetof(MsgMagicIntoneProbe::Info, idUser) == 0x4, "");
static_assert(offsetof(MsgMagicIntoneProbe::Info, usMagicType) == 0xC && offsetof(MsgMagicIntoneProbe::Info, usMagicLevel) == 0xE, "");
static_assert(offsetof(MsgMagicIntoneProbe::Info, ucIntoneType) == 0x10 && offsetof(MsgMagicIntoneProbe::Info, ucDir) == 0x11, "");
static_assert(offsetof(MsgMagicIntoneProbe::Info, ucEudemonNum) == 0x12, "");
static_assert(offsetof(MsgMagicIntoneProbe::Info, setEudemonPos) == 0x14 && sizeof(EudemonPos_ST) == 8, "");
static_assert(offsetof(MagicTypeInfo, dwIntoneDuration) == 0x38 && offsetof(MagicTypeInfo, dwMagicBreak) == 0x8C && offsetof(MagicTypeInfo, dwDelay) == 0x578, "");

static_assert(offsetof(MsgMagicIntoneProbe::Info, usMagicType) == 0xC && offsetof(MsgMagicIntoneProbe::Info, usMagicLevel) == 0xE, "");
static_assert(offsetof(MsgMagicIntoneProbe::Info, ucIntoneType) == 0x10 && offsetof(MsgMagicIntoneProbe::Info, ucDir) == 0x11 && offsetof(MsgMagicIntoneProbe::Info, ucEudemonNum) == 0x12, "");
static_assert(offsetof(MsgMagicIntoneProbe::Info, setEudemonPos) == 0x14 && sizeof(EudemonPos_ST) == 8, "");
static_assert(offsetof(MagicTypeInfo, dwIntoneDuration) == 0x38 && offsetof(MagicTypeInfo, dwMagicBreak) == 0x8C && offsetof(MagicTypeInfo, dwDelay) == 0x578, "");

static_assert(offsetof(MsgSyndicateInfoProbe::Info, usAction) == 0x4 && offsetof(MsgSyndicateInfoProbe::Info, idSyn) == 0x8 && offsetof(MsgSyndicateInfoProbe::Info, idFealty) == 0xC, "");
static_assert(offsetof(MsgSyndicateInfoProbe::Info, dwSyndicateFund) == 0x10 && offsetof(MsgSyndicateInfoProbe::Info, dwSyndicateEmoney) == 0x18 && offsetof(MsgSyndicateInfoProbe::Info, dwSyndicatePopulation) == 0x1C, "");
static_assert(offsetof(MsgSyndicateInfoProbe::Info, ucRank) == 0x20 && offsetof(MsgSyndicateInfoProbe::Info, ucSaint) == 0x21 && offsetof(MsgSyndicateInfoProbe::Info, ucData1E) == 0x22, "");
static_assert(offsetof(MsgSyndicateInfoProbe::Info, szName) == 0x23 && offsetof(MsgSyndicateInfoProbe::Info, szLeader) == 0x33 && sizeof(MsgSyndicateInfoProbe::Info) == 0x44, "");
static_assert(sizeof(SyndicateInfo) == 0x40 && __alignof(SyndicateInfo) == 8 && offsetof(SyndicateInfo, i64SyndicateFund) == 0x8 && offsetof(SyndicateInfo, dwSyndicateEmoney) == 0x10 && offsetof(SyndicateInfo, dwSyndicatePopulation) == 0x14, "");
static_assert(offsetof(SyndicateInfo, usRank) == 0x18 && offsetof(SyndicateInfo, ucSaint) == 0x1A && offsetof(SyndicateInfo, szName) == 0x1B && offsetof(SyndicateInfo, szLeader) == 0x2B && offsetof(SyndicateInfo, ucData37) == 0x3B, "");

TEST_CLASS(ClientMsgMagicIntoneHeader)
{
public:
    TEST_METHOD(InfoFollowsTheBuffer)
    {
        Assert::IsTrue(MsgMagicIntoneProbe::InfoPtr() == 0x404);
        Assert::IsTrue(MsgSyndicateInfoProbe::InfoPtr() == 0x404);
    }
};
