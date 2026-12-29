#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgSyndicate.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MsgSyndicateProbe : CMsgSyndicate
{
    typedef CMsgSyndicate::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgSyndicateProbe, m_pInfo); }
    static size_t PackerOff() { return offsetof(MsgSyndicateProbe, m_sName); }
};

static_assert(sizeof(CMsgSyndicate) == 0x414, "");
static_assert(sizeof(MsgSyndicateProbe::Info) == 0x14, "");
static_assert(offsetof(MsgSyndicateProbe::Info, usAction) == 0x4 && offsetof(MsgSyndicateProbe::Info, idTarget) == 0x8, "");
static_assert(offsetof(MsgSyndicateProbe::Info, idFealty) == 0xC, "");
static_assert(offsetof(MsgSyndicateProbe::Info, szBuf) == 0x11, "");
static_assert(_MAX_MSGSIZE - sizeof(MsgSyndicateProbe::Info) + 1 == 0x3ED, "");
static_assert(sizeof(MsgSyndicateProbe::Info) - 1 == 0x13, "");
static_assert(_MSG_SYNDICATE == 0x453, "");
static_assert(APPLY_JOIN == 1 && INVITE_JOIN == 2 && ALLY_APPLY == 7 && CLEAR_ALLY == 8 && ANTAGONIZE == 9 && CLEAR_ANTAGONIZE == 10, "");
static_assert(SET_SYN == 14 && SET_WHITE_SYN == 17 && SET_BLACK_SYN == 18 && DESTROY_SYN == 19 && SET_MANTLE == 20 && APPLY_ALLY == 21, "");
static_assert(KICKOUT_MEMBER_INFO_QUERY == 110 && SYN_SET_PUBLISHTIME == 119, "");
static_assert(KICKOUT_MEMBER == 4 && _SET_ANTAGONIZE == 0x17, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsgSyndicate::*)(unsigned short, char*)>(&CMsgSyndicate::Create)), BOOL (CMsgSyndicate::*)(unsigned short, char*)>::value, "");

static_assert(std::is_same<decltype(static_cast<BOOL (CMsgSyndicate::*)(unsigned short, OBJID, OBJID)>(&CMsgSyndicate::Create)), BOOL (CMsgSyndicate::*)(unsigned short, OBJID, OBJID)>::value, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsgSyndicate::*)(unsigned short, char*, OBJID)>(&CMsgSyndicate::Create)), BOOL (CMsgSyndicate::*)(unsigned short, char*, OBJID)>::value, "");
static_assert(KICKOUT_MEMBER == 4 && CLEAR_ALLY == 8 && CLEAR_ANTAGONIZE == 10 && SET_SYN == 14 && APPLY_ALLY == 21, "");
static_assert(KICKOUT_MEMBER_INFO_QUERY == 110 && SYN_SET_PUBLISHTIME == 119, "");
static_assert(SYN_ACTION_120 == 120 && SYN_ACTION_121 == 121 && SYN_ACTION_125 == 125 && SYN_ACTION_137 == 137 && SYN_ACTION_138 == 138 && SYN_ACTION_140 == 140 && SYN_ACTION_141 == 141, "");

TEST_CLASS(ClientMsgSyndicateHeader)
{
public:
    TEST_METHOD(PackerThenInfoPointer)
    {
        Assert::IsTrue(MsgSyndicateProbe::PackerOff() == 0x404);
        Assert::IsTrue(MsgSyndicateProbe::InfoPtr() == 0x410);
    }
};
