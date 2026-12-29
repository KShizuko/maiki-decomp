#include "CppUnitTest.h"
#include <cstddef>
#include "MsgCombat.h"
#include "MsgAuction.h"
#include "Msg1130.h"
#include "Msg1132.h"
#include "Msg2053.h"
#include "Msg2052.h"
#include "Msg2054.h"
#include "Msg1133.h"
#include "Msg1031.h"
#include "Msg1028.h"
#include "MsgEffect.h"
#include "Msg1134.h"
#include "Msg2057.h"
#include "Msg2056.h"
#include "MsgQuiz.h"
#include "Msg2058.h"
#include "SynTotem.h"
#include <type_traits>
#include "Msg2060.h"
#include "Msg2061.h"
#include "Msg2062.h"
#include "Msg1033.h"
#include "Msg1135.h"
#include "Msg1136.h"
#include "Msg1137.h"
#include "Msg1138.h"
#include "Msg1139.h"
#include "Msg2063.h"
#include "Msg1034.h"
#include "Msg1037.h"
#include "Msg1032.h"
#include "Msg1038.h"
#include "Msg1039.h"
#include "Msg1042.h"
#include "Msg1035.h"
#include "Msg1040.h"
#include "Msg2051.h"
#include "Msg2059.h"
#include "MsgContactPerson.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgCombatProbe : CMsgCombat
{
    typedef CMsgCombat::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgCombatProbe, m_pInfo); }
};
struct MsgAuctionProbe : CMsgAuction
{
    typedef CMsgAuction::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgAuctionProbe, m_pInfo); }
    static size_t PackerOff() { return offsetof(MsgAuctionProbe, m_StrPacker); }
};
struct Msg1130Probe : CMsg1130
{
    typedef CMsg1130::MSG_Info Info;
    typedef CMsg1130::RecordInfo Record;
};
struct Msg1132Probe : CMsg1132
{
    typedef CMsg1132::MSG_Info Info;
};
struct Msg2053Probe : CMsg2053
{
    typedef CMsg2053::MSG_Info Info;
    typedef CMsg2053::INFO_Block Block;
};
struct Msg2052Probe : CMsg2052
{
    typedef CMsg2052::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(Msg2052Probe, m_pInfo); }
};
struct Msg2054Probe : CMsg2054
{
    typedef CMsg2054::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(Msg2054Probe, m_pInfo); }
};
struct Msg1133Probe : CMsg1133
{
    typedef CMsg1133::MSG_Info Info;
    typedef CMsg1133::MSG_Record Record;
    static size_t InfoPtr() { return offsetof(Msg1133Probe, m_pInfo); }
};
struct Msg1031Probe : CMsg1031
{
    typedef CMsg1031::MSG_Info Info;
    typedef CMsg1031::MSG_Record Record;
    typedef CMsg1031::MSG_Data Data;
    static size_t InfoPtr() { return offsetof(Msg1031Probe, m_pInfo); }
};
struct Msg1028Probe : CMsg1028
{
    typedef CMsg1028::MSG_Info Info;
    typedef CMsg1028::MSG_Entry Entry;
    static size_t InfoPtr() { return offsetof(Msg1028Probe, m_pInfo); }
};
struct MsgEffectProbe : CMsgEffect
{
    typedef CMsgEffect::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgEffectProbe, m_pInfo); }
    static size_t PackerOff() { return offsetof(MsgEffectProbe, m_StrPacker); }
};
struct Msg1134Probe : CMsg1134
{
    typedef CMsg1134::MSG_Info Info;
    typedef CMsg1134::MSG_Record Record;
    static size_t InfoPtr() { return offsetof(Msg1134Probe, m_pInfo); }
};
struct Msg2057Probe : CMsg2057
{
    typedef CMsg2057::MSG_Info Info;
    typedef CMsg2057::MSG_Record0 Record0;
    typedef CMsg2057::MSG_Record1 Record1;
    static size_t InfoPtr() { return offsetof(Msg2057Probe, m_pInfo); }
};
struct Msg2056Probe : CMsg2056
{
    typedef CMsg2056::MSG_Info Info;
    typedef CMsg2056::MSG_Record Record;
    static size_t InfoPtr() { return offsetof(Msg2056Probe, m_pInfo); }
};
struct MsgQuizProbe : CMsgQuiz
{
    typedef CMsgQuiz::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgQuizProbe, m_pInfo); }
    static size_t PackerOff() { return offsetof(MsgQuizProbe, m_StrPacker); }
};
struct Msg2058Probe : CMsg2058
{
    typedef CMsg2058::MSG_Info Info;
    typedef CMsg2058::MSG_Record Record;
    static size_t InfoPtr() { return offsetof(Msg2058Probe, m_pInfo); }
};
struct Msg2060Probe : CMsg2060
{
    typedef CMsg2060::MSG_Info Info;
    typedef CMsg2060::MSG_Entry Entry;
    static size_t InfoPtr() { return offsetof(Msg2060Probe, m_pInfo); }
};
struct Msg2061Probe : CMsg2061
{
    typedef CMsg2061::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(Msg2061Probe, m_pInfo); }
    static size_t PackerOff() { return offsetof(Msg2061Probe, m_StrPacker); }
};
struct Msg2062Probe : CMsg2062
{
    typedef CMsg2062::MSG_Info Info;
    typedef CMsg2062::MSG_Entry Entry;
    static size_t InfoPtr() { return offsetof(Msg2062Probe, m_pInfo); }
};
struct Msg1033Probe : CMsg1033
{
    typedef CMsg1033::MSG_Info Info;
    typedef CMsg1033::MSG_Entry Entry;
    static size_t InfoPtr() { return offsetof(Msg1033Probe, m_pInfo); }
};
struct Msg1135Probe : CMsg1135
{
    typedef CMsg1135::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(Msg1135Probe, m_pInfo); }
};
struct Msg1136Probe : CMsg1136
{
    typedef CMsg1136::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(Msg1136Probe, m_pInfo); }
};
struct Msg1137Probe : CMsg1137
{
    typedef CMsg1137::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(Msg1137Probe, m_pInfo); }
};
struct Msg1138Probe : CMsg1138
{
    typedef CMsg1138::MSG_Info Info;
    typedef CMsg1138::MSG_Entry Entry;
    static size_t InfoPtr() { return offsetof(Msg1138Probe, m_pInfo); }
};
struct Msg1139Probe : CMsg1139
{
    typedef CMsg1139::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(Msg1139Probe, m_pInfo); }
    static size_t PackerOff() { return offsetof(Msg1139Probe, m_StrPacker); }
};
struct Msg2063Probe : CMsg2063
{
    typedef CMsg2063::MSG_Info Info;
    typedef CMsg2063::MSG_Entry Entry;
    static size_t InfoPtr() { return offsetof(Msg2063Probe, m_pInfo); }
};
struct Msg1140Probe : CMsg1140
{
    typedef CMsg1140::MSG_Info Info;
    typedef CMsg1140::MSG_Entry Entry;
    static size_t InfoPtr() { return offsetof(Msg1140Probe, m_pInfo); }
};
struct Msg1034Probe : CMsg1034
{
    typedef CMsg1034::MSG_Info Info;
    typedef CMsg1034::MSG_Entry Entry;
    static size_t InfoPtr() { return offsetof(Msg1034Probe, m_pInfo); }
};
struct Msg1037Probe : CMsg1037
{
    typedef CMsg1037::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(Msg1037Probe, m_pInfo); }
};
struct Msg1032Probe : CMsg1032
{
    typedef CMsg1032::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(Msg1032Probe, m_pInfo); }
};
struct Msg1038Probe : CMsg1038
{
    typedef CMsg1038::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(Msg1038Probe, m_pInfo); }
};
struct Msg1039Probe : CMsg1039
{
    typedef CMsg1039::MSG_Info Info;
    typedef CMsg1039::MSG_Entry Entry;
    static size_t InfoPtr() { return offsetof(Msg1039Probe, m_pInfo); }
};
struct Msg1042Probe : CMsg1042
{
    typedef CMsg1042::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(Msg1042Probe, m_pInfo); }
};
struct Msg1035Probe : CMsg1035
{
    typedef CMsg1035::MSG_Info Info;
    typedef CMsg1035::MSG_Entry Entry;
    static size_t InfoPtr() { return offsetof(Msg1035Probe, m_pInfo); }
};
struct Msg1041Probe : CMsg1041
{
    typedef CMsg1041::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(Msg1041Probe, m_pInfo); }
    static size_t PackerOff() { return offsetof(Msg1041Probe, m_StrPacker); }
};
struct Msg1040Probe : CMsg1040
{
    typedef CMsg1040::MSG_Info Info;
    typedef CMsg1040::MSG_Entry Entry;
    static size_t InfoPtr() { return offsetof(Msg1040Probe, m_pInfo); }
};
struct Msg2051Probe : CMsg2051
{
    typedef CMsg2051::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(Msg2051Probe, m_pInfo); }
    static size_t PackerOff() { return offsetof(Msg2051Probe, m_StrPacker); }
};
struct Msg2059Probe : CMsg2059
{
    typedef CMsg2059::MSG_Info Info;
    typedef CMsg2059::MSG_Friend Friend;
    static size_t InfoPtr() { return offsetof(Msg2059Probe, m_pInfo); }
};
struct MsgContactPersonProbe : CMsgContactPerson
{
    typedef CMsgContactPerson::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgContactPersonProbe, m_pInfo); }
    static size_t PackerOff() { return offsetof(MsgContactPersonProbe, m_StrPacker); }
};

static_assert(sizeof(CMsgCombat) == 0x408, "");
static_assert(sizeof(MsgCombatProbe::Info) == 0x20, "");
static_assert(offsetof(MsgCombatProbe::Info, id) == 0x4 && offsetof(MsgCombatProbe::Info, dwData) == 0x8, "");
static_assert(offsetof(MsgCombatProbe::Info, usAction) == 0xC && offsetof(MsgCombatProbe::Info, rcRegion) == 0x10, "");
static_assert(_MSG_COMBAT == 0x406, "");
static_assert(sizeof(CMsgCombat) == 0x408, "");
static_assert(_MSG_COMBAT == 0x406, "");
static_assert(sizeof(MsgCombatProbe::Info) == 0x20 && offsetof(MsgCombatProbe::Info, usAction) == 0xC, "");
static_assert(offsetof(MsgCombatProbe::Info, dwData) == 0x8 && offsetof(MsgCombatProbe::Info, rcRegion) == 0x10, "");

static_assert(sizeof(MsgAuctionProbe::Info) == 0x18, "");
static_assert(offsetof(MsgAuctionProbe::Info, id) == 0x4 && offsetof(MsgAuctionProbe::Info, idItem) == 0x8, "");
static_assert(offsetof(MsgAuctionProbe::Info, nAuction) == 0xC && offsetof(MsgAuctionProbe::Info, dwValue) == 0x10, "");
static_assert(offsetof(MsgAuctionProbe::Info, name) == 0x14, "");
static_assert(_MAX_MSGSIZE - sizeof(MsgAuctionProbe::Info) + 1 == 0x3E9, "");
static_assert(_MSG_AUCTION == 0x7FB, "");
static_assert(_MSG_AUCTION == 0x7FB, "");
static_assert(sizeof(MsgAuctionProbe::Info) == 0x18 && offsetof(MsgAuctionProbe::Info, nAuction) == 0xC && offsetof(MsgAuctionProbe::Info, dwValue) == 0x10, "");
static_assert(_MAX_MSGSIZE - sizeof(MsgAuctionProbe::Info) + 1 == 0x3E9, "");

static_assert(sizeof(Msg1130Probe::Record) == 0x78 && offsetof(Msg1130Probe::Record, dwUnknown74) == 0x74, "");
static_assert(offsetof(Msg1130Probe::Record, dwData0C) == 0xC && offsetof(Msg1130Probe::Record, szText10) == 0x10, "");
static_assert(offsetof(Msg1130Probe::Record, usData20) == 0x20 && offsetof(Msg1130Probe::Record, szText24) == 0x24, "");
static_assert(offsetof(Msg1130Probe::Info, usType) == 0x4 && offsetof(Msg1130Probe::Info, dwData) == 0x8, "");
static_assert(offsetof(Msg1130Probe::Info, usPage) == 0xC && offsetof(Msg1130Probe::Info, sAmount) == 0xE, "");
static_assert(offsetof(Msg1130Probe::Info, setRecord) == 0x10, "");
static_assert(_MSG_TYPE1130 == 0x46A, "");
static_assert(sizeof(CMsg1130) == 0x408, "");

static_assert(offsetof(Msg1132Probe::Info, dwExp) == 0x8 && offsetof(Msg1132Probe::Info, usType) == 0xC && offsetof(Msg1132Probe::Info, usLevel) == 0xE, "");
static_assert(_MSG_TYPE1132 == 0x46C, "");
static_assert(offsetof(Msg1132Probe::Info, ucData10) == 0x10, "");
static_assert(sizeof(CMsg1132) == 0x408, "");

static_assert(_MSG_TYPE2053 == 0x805, "");
static_assert(sizeof(CMsg2053) == 0x408, "");
static_assert(offsetof(Msg2053Probe::Info, usAction) == 0x4 && offsetof(Msg2053Probe::Info, idPlayer) == 0x8, "");
static_assert(offsetof(Msg2053Probe::Info, dwData0C) == 0xC && offsetof(Msg2053Probe::Info, dwData30) == 0x30 && offsetof(Msg2053Probe::Info, dwData34) == 0x34, "");
static_assert(offsetof(Msg2053Probe::Info, dwData40) == 0x40 && offsetof(Msg2053Probe::Info, dwData4C) == 0x4C && offsetof(Msg2053Probe::Info, usData50) == 0x50, "");
static_assert(sizeof(Msg2053Probe::Info) == 0x58, "");
static_assert(sizeof(Msg2053Probe::Block) == 0x50 && offsetof(Msg2053Probe::Block, usData14) == 0x14, "");
static_assert(offsetof(Msg2053Probe::Block, i64Data28) == 0x28 && offsetof(Msg2053Probe::Block, dwData38) == 0x38 && offsetof(Msg2053Probe::Block, dwData44) == 0x44, "");

static_assert(_MSG_TYPE2052 == 0x804, "");
static_assert(sizeof(CMsg2052) == 0x408, "");
static_assert(sizeof(Msg2052Probe::Info) == 4, "");

static_assert(_MSG_TYPE2054 == 0x806, "");
static_assert(sizeof(CMsg2054) == 0x408, "");
static_assert(offsetof(Msg2054Probe::Info, dwData) == 0x4, "");
static_assert(sizeof(Msg2054Probe::Info) == 0x38, "");

static_assert(_MSG_TYPE1133 == 0x46D, "");
static_assert(sizeof(CMsg1133) == 0x408, "");
static_assert(offsetof(Msg1133Probe::Info, usData4) == 0x4 && offsetof(Msg1133Probe::Info, dwData8) == 0x8, "");
static_assert(offsetof(Msg1133Probe::Info, sAmount) == 0x10 && offsetof(Msg1133Probe::Info, setRecord) == 0x18, "");
static_assert(sizeof(Msg1133Probe::Record) == 0x1C, "");
static_assert(offsetof(Msg1133Probe::Record, nData8) == 0x8 && offsetof(Msg1133Probe::Record, dwDataC) == 0xC, "");
static_assert(offsetof(Msg1133Probe::Record, dwData10) == 0x10 && offsetof(Msg1133Probe::Record, dwData14) == 0x14, "");

static_assert(_MSG_TYPE1031 == 0x407, "");
static_assert(sizeof(CMsg1031) == 0x408, "");
static_assert(sizeof(Msg1031Probe::Info) == 0x24, "");
static_assert(offsetof(Msg1031Probe::Info, usAction) == 0x4 && offsetof(Msg1031Probe::Info, usData6) == 0x6, "");
static_assert(offsetof(Msg1031Probe::Info, usData8) == 0x8 && offsetof(Msg1031Probe::Info, usAmount) == 0xA, "");
static_assert(offsetof(Msg1031Probe::Info, setRecord) == 0xC && offsetof(Msg1031Probe::Info, data) == 0xC, "");
static_assert(sizeof(Msg1031Probe::Record) == 0x18 && offsetof(Msg1031Probe::Record, szName) == 0x8, "");
static_assert(offsetof(Msg1031Probe::Data, dwData8) == 0x8 && offsetof(Msg1031Probe::Data, dwDataC) == 0xC, "");

static_assert(_MSG_TYPE1028 == 0x404, "");
static_assert(sizeof(CMsg1028) == 0x408, "");
static_assert(sizeof(Msg1028Probe::Info) == 0x14, "");
static_assert(offsetof(Msg1028Probe::Info, idUser) == 0x4 && offsetof(Msg1028Probe::Info, ucAction) == 0x8, "");
static_assert(offsetof(Msg1028Probe::Info, ucAmount) == 0x9 && offsetof(Msg1028Probe::Info, usData) == 0xA, "");
static_assert(offsetof(Msg1028Probe::Info, setEntry) == 0xC, "");
static_assert(sizeof(Msg1028Probe::Entry) == 0x8 && offsetof(Msg1028Probe::Entry, dwData) == 0x4, "");

static_assert(_MSG_EFFECT == 0x3FC, "");
static_assert(sizeof(CMsgEffect) == 0x414, "");
static_assert(sizeof(MsgEffectProbe::Info) == 0x10, "");
static_assert(offsetof(MsgEffectProbe::Info, usType) == 0x4 && offsetof(MsgEffectProbe::Info, usText) == 0x6, "");
static_assert(offsetof(MsgEffectProbe::Info, idRole) == 0x8 && offsetof(MsgEffectProbe::Info, szBuf) == 0xC, "");

static_assert(_MSG_TYPE1134 == 0x46E, "");
static_assert(sizeof(CMsg1134) == 0x408, "");
static_assert(offsetof(Msg1134Probe::Info, dwData8) == 0x8 && offsetof(Msg1134Probe::Info, dwDataC) == 0xC, "");
static_assert(offsetof(Msg1134Probe::Info, sAmount) == 0x12 && offsetof(Msg1134Probe::Info, setRecord) == 0x14, "");
static_assert(sizeof(Msg1134Probe::Record) == 0x2C, "");
static_assert(offsetof(Msg1134Probe::Record, szName4) == 0x4 && offsetof(Msg1134Probe::Record, szName14) == 0x14, "");
static_assert(offsetof(Msg1134Probe::Record, dwData24) == 0x24 && offsetof(Msg1134Probe::Record, dwData28) == 0x28, "");

static_assert(_MSG_TYPE2057 == 0x809, "");
static_assert(sizeof(CMsg2057) == 0x408, "");
static_assert(offsetof(Msg2057Probe::Info, usAction) == 0x4 && offsetof(Msg2057Probe::Info, dwData8) == 0x8, "");
static_assert(offsetof(Msg2057Probe::Info, dwDataC) == 0xC && offsetof(Msg2057Probe::Info, sAmount) == 0x12, "");
static_assert(offsetof(Msg2057Probe::Info, dwData14) == 0x14 && offsetof(Msg2057Probe::Info, idSyndicate) == 0x18, "");
static_assert(offsetof(Msg2057Probe::Info, setRecord0) == 0x1C && offsetof(Msg2057Probe::Info, setRecord1) == 0x1C, "");
static_assert(sizeof(Msg2057Probe::Record0) == 0x40 && sizeof(Msg2057Probe::Record1) == 0x1C, "");
static_assert(offsetof(Msg2057Probe::Record0, dwData8) == 0x8 && offsetof(Msg2057Probe::Record0, nData18) == 0x18, "");
static_assert(offsetof(Msg2057Probe::Record0, szName20) == 0x20 && offsetof(Msg2057Probe::Record0, szName30) == 0x30, "");
static_assert(offsetof(Msg2057Probe::Record1, idKey) == 0x4 && offsetof(Msg2057Probe::Record1, dwData14) == 0x14, "");
static_assert(offsetof(Msg2057Probe::Record1, ucData18) == 0x18, "");

static_assert(_MSG_TYPE2056 == 0x808, "");
static_assert(sizeof(CMsg2056) == 0x408, "");
static_assert(offsetof(Msg2056Probe::Info, idUser) == 0x4 && offsetof(Msg2056Probe::Info, dwAmount) == 0x8, "");
static_assert(offsetof(Msg2056Probe::Info, setRecord) == 0xC && sizeof(Msg2056Probe::Record) == 0x8, "");
static_assert(offsetof(Msg2056Probe::Record, usType) == 0x0 && offsetof(Msg2056Probe::Record, dwData) == 0x4, "");

static_assert(_MSG_QUIZGAME == 0x3FD, "");
static_assert(sizeof(CMsgQuiz) == 0x414, "");
static_assert(sizeof(MsgQuizProbe::Info) == 0x14, "");
static_assert(offsetof(MsgQuizProbe::Info, dwData) == 0x4 && offsetof(MsgQuizProbe::Info, usData) == 0x8, "");
static_assert(offsetof(MsgQuizProbe::Info, usFirstLen) == 0xA && offsetof(MsgQuizProbe::Info, usSecondLen) == 0xC, "");
static_assert(offsetof(MsgQuizProbe::Info, ucAction) == 0xE && offsetof(MsgQuizProbe::Info, ucData) == 0xF, "");
static_assert(offsetof(MsgQuizProbe::Info, szBuf) == 0x10, "");

static_assert(_MSG_TYPE2058 == 0x80A, "");
static_assert(sizeof(CMsg2058) == 0x408, "");
static_assert(offsetof(Msg2058Probe::Info, usAction) == 0x4 && offsetof(Msg2058Probe::Info, info) == 0x8, "");
static_assert(sizeof(Msg2058Probe::Info) == 0x24 && offsetof(Msg2058Probe::Info, usData6) == 0x6, "");
static_assert(std::is_same<decltype(static_cast<void (CMsg2058::*)(OBJID, USHORT)>(&CMsg2058::Create)), void (CMsg2058::*)(OBJID, USHORT)>::value, "");
static_assert(sizeof(SynTotemItemInfo) == sizeof(SynPromptInfo) && offsetof(SynTotemItemInfo, nData08) == offsetof(SynPromptInfo, nData08) && offsetof(SynTotemItemInfo, ucData0D) == offsetof(SynPromptInfo, ucData0D), "");
static_assert(sizeof(Msg2058Probe::Record) == 0x1C && offsetof(Msg2058Probe::Record, idItem) == 0x0, "");

static_assert(_MSG_TYPE2060 == 0x80C, "");
static_assert(sizeof(CMsg2060) == 0x408, "");
static_assert(sizeof(Msg2060Probe::Info) == 0x3A, "");
static_assert(offsetof(Msg2060Probe::Info, usAction) == 0x4 && offsetof(Msg2060Probe::Info, dwData) == 0x6, "");
static_assert(offsetof(Msg2060Probe::Info, dwData2) == 0xA && offsetof(Msg2060Probe::Info, sAmount) == 0x10, "");
static_assert(offsetof(Msg2060Probe::Info, setEntry) == 0x12 && sizeof(Msg2060Probe::Entry) == 0x28, "");
static_assert(offsetof(Msg2060Probe::Entry, szName) == 0x4 && offsetof(Msg2060Probe::Entry, i64Data) == 0x18, "");
static_assert(offsetof(Msg2060Probe::Entry, usData20) == 0x20 && offsetof(Msg2060Probe::Entry, dwData24) == 0x24, "");

static_assert(_MSG_TYPE2061 == 0x80D, "");
static_assert(sizeof(CMsg2061) == 0x414, "");
static_assert(sizeof(Msg2061Probe::Info) == 0x20, "");
static_assert(offsetof(Msg2061Probe::Info, ucAction) == 0x4 && offsetof(Msg2061Probe::Info, dwData) == 0xC, "");
static_assert(offsetof(Msg2061Probe::Info, szBuf) == 0x1C, "");

static_assert(_MSG_TYPE2062 == 0x80E, "");
static_assert(sizeof(CMsg2062) == 0x408, "");
static_assert(offsetof(Msg2062Probe::Info, usAction) == 0x4 && offsetof(Msg2062Probe::Info, usAmount) == 0x6, "");
static_assert(offsetof(Msg2062Probe::Info, setEntry) == 0xC && sizeof(Msg2062Probe::Entry) == 0x8, "");
static_assert(offsetof(Msg2062Probe::Entry, ucFlag) == 0x4, "");

static_assert(_MSG_TYPE1033 == 0x409, "");
static_assert(sizeof(CMsg1033) == 0x408, "");
static_assert(sizeof(Msg1033Probe::Info) == 0x1C, "");
static_assert(offsetof(Msg1033Probe::Info, usAction) == 0x4 && offsetof(Msg1033Probe::Info, usAmount) == 0x6, "");
static_assert(offsetof(Msg1033Probe::Info, setEntry) == 0x8 && sizeof(Msg1033Probe::Entry) == 0x14, "");
static_assert(offsetof(Msg1033Probe::Entry, szName) == 0x4, "");

static_assert(_MSG_TYPE1135 == 0x46F, "");
static_assert(sizeof(CMsg1135) == 0x408, "");
static_assert(offsetof(Msg1135Probe::Info, dwData0) == 0x4 && offsetof(Msg1135Probe::Info, szName) == 0x8, "");
static_assert(offsetof(Msg1135Probe::Info, dwData1) == 0x18 && offsetof(Msg1135Probe::Info, ucData2) == 0x1C && offsetof(Msg1135Probe::Info, ucData3) == 0x1D, "");
static_assert(offsetof(Msg1135Probe::Info, ucState) == 0x1E && offsetof(Msg1135Probe::Info, ucData12) == 0x1F, "");
static_assert(offsetof(Msg1135Probe::Info, dwData4) == 0x20 && offsetof(Msg1135Probe::Info, ucData11) == 0x3C && offsetof(Msg1135Probe::Info, ucData13) == 0x3D, "");

static_assert(_MSG_TYPE1136 == 0x470, "");
static_assert(sizeof(CMsg1136) == 0x408, "");
static_assert(offsetof(Msg1136Probe::Info, dwData) == 0x8 && sizeof(Msg1136Probe::Info) == 0x60, "");

static_assert(_MSG_TYPE1137 == 0x471, "");
static_assert(sizeof(CMsg1137) == 0x408, "");
static_assert(offsetof(Msg1137Probe::Info, dwData) == 0x8 && offsetof(Msg1137Probe::Info, usAction) == 0xC, "");
static_assert(offsetof(Msg1137Probe::Info, usData0) == 0xE && offsetof(Msg1137Probe::Info, usData1) == 0x10 && offsetof(Msg1137Probe::Info, usData2) == 0x12, "");
static_assert(sizeof(Msg1137Probe::Info) == 0x14, "");

static_assert(_MSG_TYPE1138 == 0x472, "");
static_assert(sizeof(CMsg1138) == 0x408, "");
static_assert(offsetof(Msg1138Probe::Info, usAmount) == 0x4 && offsetof(Msg1138Probe::Info, ucIndex) == 0x6 && offsetof(Msg1138Probe::Info, ucLast) == 0x7, "");
static_assert(offsetof(Msg1138Probe::Info, setEntry) == 0x8 && sizeof(Msg1138Probe::Entry) == 0x14, "");
static_assert(offsetof(Msg1138Probe::Entry, usData0) == 0x8 && offsetof(Msg1138Probe::Entry, usData1) == 0xA && offsetof(Msg1138Probe::Entry, usData2) == 0xC, "");

static_assert(_MSG_TYPE1139 == 0x473, "");
static_assert(sizeof(CMsg1139) == 0x414, "");
static_assert(offsetof(Msg1139Probe::Info, dwData4) == 0x4 && offsetof(Msg1139Probe::Info, dwData8) == 0x8 && offsetof(Msg1139Probe::Info, dwData0C) == 0xC, "");
static_assert(offsetof(Msg1139Probe::Info, dwData10) == 0x10 && offsetof(Msg1139Probe::Info, dwData14) == 0x14 && offsetof(Msg1139Probe::Info, dwData18) == 0x18, "");
static_assert(offsetof(Msg1139Probe::Info, dwData1C) == 0x1C && offsetof(Msg1139Probe::Info, dwData20) == 0x20, "");
static_assert(offsetof(Msg1139Probe::Info, szBuf) == 0x26 && _MAX_MSGSIZE - offsetof(Msg1139Probe::Info, szBuf) == 0x3DA, "");
static_assert(_MSG_TYPE2063 == 0x80F && _MSG_TYPE1140 == 0x474, "");
static_assert(sizeof(CMsg2063) == 0x408 && sizeof(CMsg1140) == 0x408, "");
static_assert(offsetof(Msg2063Probe::Info, ucAction) == 0x4 && offsetof(Msg2063Probe::Info, sAmount) == 0x6 && offsetof(Msg2063Probe::Info, setEntry) == 0x8, "");
static_assert(sizeof(Msg2063Probe::Entry) == 0x48 && offsetof(Msg2063Probe::Entry, id) == 0x4 && offsetof(Msg2063Probe::Entry, usType) == 0xA, "");
static_assert(offsetof(Msg2063Probe::Entry, dwData0C) == 0xC && offsetof(Msg2063Probe::Entry, dwData10) == 0x10 && offsetof(Msg2063Probe::Entry, dwData14) == 0x14 && offsetof(Msg2063Probe::Entry, dwData18) == 0x18, "");
static_assert(offsetof(Msg2063Probe::Entry, dwData1C) == 0x1C && offsetof(Msg2063Probe::Entry, dwData20) == 0x20 && offsetof(Msg2063Probe::Entry, dwData24) == 0x24, "");
static_assert(offsetof(Msg2063Probe::Entry, szName) == 0x28 && offsetof(Msg2063Probe::Entry, szText) == 0x38, "");
static_assert(offsetof(Msg1140Probe::Info, ucAmount) == 0x8 && offsetof(Msg1140Probe::Info, setEntry) == 0x9, "");
static_assert(sizeof(Msg1140Probe::Entry) == 0x5 && offsetof(Msg1140Probe::Entry, dwData) == 0x1, "");
static_assert(_MSG_TYPE1034 == 0x40A, "");
static_assert(sizeof(CMsg1034) == 0x408, "");
static_assert(offsetof(Msg1034Probe::Info, usAction) == 0x4 && offsetof(Msg1034Probe::Info, usAmount) == 0x6 && offsetof(Msg1034Probe::Info, setEntry) == 0x8, "");
static_assert(sizeof(Msg1034Probe::Entry) == 0x8 && offsetof(Msg1034Probe::Entry, id) == 0x0 && offsetof(Msg1034Probe::Entry, usPosX) == 0x4 && offsetof(Msg1034Probe::Entry, usPosY) == 0x6, "");
static_assert(_MSG_TYPE1037 == 0x40D, "");
static_assert(sizeof(CMsg1037) == 0x408, "");
static_assert(offsetof(Msg1037Probe::Info, id) == 0x4 && offsetof(Msg1037Probe::Info, dwLook) == 0x8, "");
static_assert(offsetof(Msg1037Probe::Info, ucLevel) == 0xC && offsetof(Msg1037Probe::Info, ucProfession) == 0xD && offsetof(Msg1037Probe::Info, sPk) == 0xE, "");
static_assert(offsetof(Msg1037Probe::Info, idSyndicate) == 0x10 && offsetof(Msg1037Probe::Info, ucData14) == 0x14 && offsetof(Msg1037Probe::Info, ucData15) == 0x15, "");
static_assert(offsetof(Msg1037Probe::Info, usData16) == 0x16 && offsetof(Msg1037Probe::Info, szName) == 0x18, "");
static_assert(_MSG_TYPE1032 == 0x408, "");
static_assert(sizeof(CMsg1032) == 0x408, "");
static_assert(sizeof(Msg1032Probe::Info) == 0x1C, "");
static_assert(offsetof(Msg1032Probe::Info, dwTimeStamp) == 0x4 && offsetof(Msg1032Probe::Info, dwData8) == 0x8 && offsetof(Msg1032Probe::Info, idUser) == 0xC, "");
static_assert(offsetof(Msg1032Probe::Info, unPosX) == 0x10 && offsetof(Msg1032Probe::Info, unPosY) == 0x12 && offsetof(Msg1032Probe::Info, unDir) == 0x14, "");
static_assert(offsetof(Msg1032Probe::Info, usAction) == 0x16 && offsetof(Msg1032Probe::Info, dwData) == 0x18, "");
static_assert(offsetof(Msg1032Probe::Info, usData18) == 0x18 && offsetof(Msg1032Probe::Info, usData1A) == 0x1A, "");
static_assert(_MSG_TYPE1038 == 0x40E, "");
static_assert(sizeof(CMsg1038) == 0x408, "");
static_assert(offsetof(Msg1038Probe::Info, dwData4) == 0x4 && offsetof(Msg1038Probe::Info, id) == 0x8 && offsetof(Msg1038Probe::Info, szName) == 0xC, "");
static_assert(offsetof(Msg1038Probe::Info, dwData1C) == 0x1C && offsetof(Msg1038Probe::Info, nData20) == 0x20, "");
static_assert(offsetof(Msg1038Probe::Info, usData24) == 0x24 && offsetof(Msg1038Probe::Info, usData26) == 0x26, "");
static_assert(_MSG_TYPE1039 == 0x40F, "");
static_assert(sizeof(CMsg1039) == 0x408, "");
static_assert(offsetof(Msg1039Probe::Info, usAction) == 0x4 && offsetof(Msg1039Probe::Info, usAmount) == 0x6 && offsetof(Msg1039Probe::Info, setEntry) == 0x8, "");
static_assert(sizeof(Msg1039Probe::Entry) == 0x28, "");
static_assert(offsetof(Msg1039Probe::Entry, dwMode) == 0x0 && offsetof(Msg1039Probe::Entry, id) == 0x4 && offsetof(Msg1039Probe::Entry, szName) == 0x8, "");
static_assert(offsetof(Msg1039Probe::Entry, nData18) == 0x18 && offsetof(Msg1039Probe::Entry, dwData1C) == 0x1C, "");
static_assert(offsetof(Msg1039Probe::Entry, nData20) == 0x20 && offsetof(Msg1039Probe::Entry, dwData24) == 0x24, "");
static_assert(_MSG_TYPE1042 == 0x412, "");
static_assert(sizeof(CMsg1042) == 0x408, "");
static_assert(offsetof(Msg1042Probe::Info, ucAction) == 0x4 && offsetof(Msg1042Probe::Info, ucLevel) == 0x5, "");
static_assert(offsetof(Msg1042Probe::Info, idUser) == 0x8 && offsetof(Msg1042Probe::Info, idMagicType) == 0xC && offsetof(Msg1042Probe::Info, idTarget) == 0x10, "");
static_assert(_MSG_TYPE1035 == 0x40B && _MSG_TYPE1041 == 0x411, "");
static_assert(sizeof(CMsg1035) == 0x408, "");
static_assert(sizeof(Msg1035Probe::Info) == 0x14, "");
static_assert(offsetof(Msg1035Probe::Info, usAction) == 0x4 && offsetof(Msg1035Probe::Info, usAmount) == 0x6 && offsetof(Msg1035Probe::Info, setEntry) == 0x8, "");
static_assert(sizeof(Msg1035Probe::Entry) == 0xC && offsetof(Msg1035Probe::Entry, dwData4) == 0x4 && offsetof(Msg1035Probe::Entry, dwData8) == 0x8, "");
static_assert(sizeof(CMsg1041) == 0x414, "");
static_assert(sizeof(Msg1041Probe::Info) == 0x14, "");
static_assert(offsetof(Msg1041Probe::Info, dwData) == 0x8 && offsetof(Msg1041Probe::Info, ucAction) == 0xC && offsetof(Msg1041Probe::Info, usData) == 0xE, "");
static_assert(offsetof(Msg1041Probe::Info, szBuf) == 0x10, "");
static_assert(_MSG_TYPE1040 == 0x410, "");
static_assert(sizeof(CMsg1040) == 0x408, "");
static_assert(sizeof(Msg1040Probe::Info) == 0x38, "");
static_assert(offsetof(Msg1040Probe::Info, nData) == 0x4 && offsetof(Msg1040Probe::Info, usAction) == 0x8 && offsetof(Msg1040Probe::Info, usAmount) == 0xA && offsetof(Msg1040Probe::Info, setEntry) == 0xC, "");
static_assert(sizeof(Msg1040Probe::Entry) == 0x2C, "");
static_assert(offsetof(Msg1040Probe::Entry, dwData4) == 0x4 && offsetof(Msg1040Probe::Entry, dwData8) == 0x8 && offsetof(Msg1040Probe::Entry, dwData0C) == 0xC && offsetof(Msg1040Probe::Entry, dwData10) == 0x10, "");
static_assert(offsetof(Msg1040Probe::Entry, nData14) == 0x14 && offsetof(Msg1040Probe::Entry, ucData18) == 0x18 && offsetof(Msg1040Probe::Entry, ucData19) == 0x19 && offsetof(Msg1040Probe::Entry, szName) == 0x1A, "");
static_assert(_MSG_TYPE2051 == 0x803, "");
static_assert(sizeof(CMsg2051) == 0x414, "");
static_assert(sizeof(Msg2051Probe::Info) == 0x18, "");
static_assert(offsetof(Msg2051Probe::Info, usAction) == 0x4 && offsetof(Msg2051Probe::Info, dwData8) == 0x8 && offsetof(Msg2051Probe::Info, dwData0C) == 0xC, "");
static_assert(offsetof(Msg2051Probe::Info, dwData10) == 0x10 && offsetof(Msg2051Probe::Info, szBuf) == 0x14, "");
static_assert(_MSG_TYPE2059 == 0x80B, "");
static_assert(sizeof(CMsg2059) == 0x408, "");
static_assert(sizeof(Msg2059Probe::Info) == 0x28 && offsetof(Msg2059Probe::Info, usAction) == 0x4 && offsetof(Msg2059Probe::Info, info) == 0x8, "");
static_assert(sizeof(Msg2059Probe::Friend) == 0x20 && offsetof(Msg2059Probe::Friend, idFriend) == 0x0 && offsetof(Msg2059Probe::Friend, dwData04) == 0x4 && offsetof(Msg2059Probe::Friend, dwLookFace) == 0x8, "");
static_assert(offsetof(Msg2059Probe::Friend, szName) == 0xC && offsetof(Msg2059Probe::Friend, ucOnline) == 0x1C, "");
static_assert(_MSG_TYPE1036 == 0x40C, "");
static_assert(sizeof(CMsgContactPerson) == 0x414, "");
static_assert(sizeof(MsgContactPersonProbe::Info) == 0xC, "");
static_assert(offsetof(MsgContactPersonProbe::Info, idTarget) == 0x4 && offsetof(MsgContactPersonProbe::Info, usAction) == 0x8 && offsetof(MsgContactPersonProbe::Info, szBuf) == 0xA, "");

TEST_CLASS(ClientMsgCombatHeader)
{
public:
    TEST_METHOD(InfoFollowsTheBuffer)
    {
        Assert::IsTrue(MsgCombatProbe::InfoPtr() == 0x404);
        Assert::IsTrue(MsgAuctionProbe::InfoPtr() == 0x404);
        Assert::IsTrue(MsgAuctionProbe::PackerOff() == 0x408);
        Assert::IsTrue(Msg2052Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg2054Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg1133Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg1031Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg1028Probe::InfoPtr() == 0x404);
        Assert::IsTrue(MsgEffectProbe::InfoPtr() == 0x404);
        Assert::IsTrue(MsgEffectProbe::PackerOff() == 0x408);
        Assert::IsTrue(Msg1134Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg2057Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg2056Probe::InfoPtr() == 0x404);
        Assert::IsTrue(MsgQuizProbe::InfoPtr() == 0x404);
        Assert::IsTrue(MsgQuizProbe::PackerOff() == 0x408);
        Assert::IsTrue(Msg2058Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg2060Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg2061Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg2061Probe::PackerOff() == 0x408);
        Assert::IsTrue(Msg2062Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg1033Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg1032Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg1135Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg1136Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg1137Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg1138Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg1139Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg1139Probe::PackerOff() == 0x408);
        Assert::IsTrue(Msg2063Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg1140Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg1034Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg1037Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg1038Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg1039Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg1042Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg1035Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg1041Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg1041Probe::PackerOff() == 0x408);
        Assert::IsTrue(Msg1040Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg2051Probe::InfoPtr() == 0x404);
        Assert::IsTrue(Msg2051Probe::PackerOff() == 0x408);
        Assert::IsTrue(Msg2059Probe::InfoPtr() == 0x404);
        Assert::IsTrue(MsgContactPersonProbe::InfoPtr() == 0x404);
        Assert::IsTrue(MsgContactPersonProbe::PackerOff() == 0x408);
    }
};
