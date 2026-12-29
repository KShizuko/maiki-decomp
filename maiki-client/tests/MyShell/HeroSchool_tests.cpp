#include "CppUnitTest.h"
#include <cstddef>
#include "MsgAnnounceList.h"
#include "MsgAnnounceInfo.h"
#include "SchoolMember.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct SchoolMemberProbe
{
    static size_t Id()       { return offsetof(CSchoolMember, m_idMember); }
    static size_t Status()   { return offsetof(CSchoolMember, m_ucStatus); }
    static size_t Relation() { return offsetof(CSchoolMember, m_dwRelation); }
    static size_t Name()     { return offsetof(CSchoolMember, m_szName); }
    static size_t Mate()     { return offsetof(CSchoolMember, m_szMate); }
    static size_t Level()    { return offsetof(CSchoolMember, m_ucLevel); }
    static size_t Prof()     { return offsetof(CSchoolMember, m_ucProfession); }
    static size_t Pk()       { return offsetof(CSchoolMember, m_usPkValue); }
    static size_t Nobility() { return offsetof(CSchoolMember, m_ucNobilityRank); }
    static size_t SynRank()  { return offsetof(CSchoolMember, m_dwSynID_Rank); }
    static size_t Data3C()   { return offsetof(CSchoolMember, m_usData3C); }
    static size_t Data40()   { return offsetof(CSchoolMember, m_dwData40); }
    static size_t Data44()   { return offsetof(CSchoolMember, m_dwData44); }
    static size_t Data48()   { return offsetof(CSchoolMember, m_ucData48); }
    static size_t Data49()   { return offsetof(CSchoolMember, m_ucData49); }
    static size_t Data4A()   { return offsetof(CSchoolMember, m_ucData4A); }
    static size_t Data4C()   { return offsetof(CSchoolMember, m_dwData4C); }
    static size_t Data50()   { return offsetof(CSchoolMember, m_dwData50); }
    static size_t Data54()   { return offsetof(CSchoolMember, m_dwData54); }
    static size_t Data58()   { return offsetof(CSchoolMember, m_usData58); }
    static size_t Data5C()   { return offsetof(CSchoolMember, m_fData5C); }
    static size_t Data60()   { return offsetof(CSchoolMember, m_dwData60); }
    static size_t Data64()   { return offsetof(CSchoolMember, m_fData64); }
    static size_t Data68()   { return offsetof(CSchoolMember, m_dwData68); }
};
struct MsgAnnounceProbe
{
    typedef CMsgAnnounceList::MSG_Info ListInfo;
    typedef CMsgAnnounceInfo::MSG_Info Info;
    static size_t Packer() { return offsetof(CMsgAnnounceInfo, m_StrPacker); }
};

static_assert(sizeof(CSchoolMember) == 0x6C, "");
static_assert(sizeof(ST_ANNOUNCE_TITLE) == 0x24, "");
static_assert(sizeof(MsgAnnounceProbe::ListInfo) == 0x30, "");
static_assert(offsetof(MsgAnnounceProbe::ListInfo, usType) == 0x4 && offsetof(MsgAnnounceProbe::ListInfo, nIndex) == 0x8 && offsetof(MsgAnnounceProbe::ListInfo, setAnnounce) == 0xC, "");
static_assert(sizeof(MsgAnnounceProbe::Info) == 0x20, "");
static_assert(offsetof(MsgAnnounceProbe::Info, usType) == 0x4 && offsetof(MsgAnnounceProbe::Info, idAnnounce) == 0x8 && offsetof(MsgAnnounceProbe::Info, user_id) == 0xC && offsetof(MsgAnnounceProbe::Info, profession) == 0x18 && offsetof(MsgAnnounceProbe::Info, szBuf) == 0x1C, "");
static_assert(_MSG_ANNOUNCE_LIST == 0x7F9 && _MSG_ANNOUNCE_INFO == 0x7FA, "");
static_assert(offsetof(AnnounceInfo, profession) == 0x14 && offsetof(AnnounceInfo, szName) == 0x18, "");

static_assert(sizeof(MsgAnnounceProbe::Info) == 0x20 && offsetof(MsgAnnounceProbe::Info, szBuf) == 0x1C, "");
static_assert(offsetof(MsgAnnounceProbe::Info, usType) == 0x4 && offsetof(MsgAnnounceProbe::Info, idAnnounce) == 0x8 && offsetof(MsgAnnounceProbe::Info, user_id) == 0xC
    && offsetof(MsgAnnounceProbe::Info, level) == 0x10 && offsetof(MsgAnnounceProbe::Info, teacher_level) == 0x14 && offsetof(MsgAnnounceProbe::Info, profession) == 0x18, "");
static_assert(offsetof(AnnounceInfo, usType) == 0 && offsetof(AnnounceInfo, profession) == 0x14 && offsetof(AnnounceInfo, szName) == 0x18, "");

static_assert(sizeof(MsgAnnounceProbe::ListInfo) == 0x30 && offsetof(MsgAnnounceProbe::ListInfo, usType) == 0x4 && offsetof(MsgAnnounceProbe::ListInfo, nIndex) == 0x8, "");
static_assert(offsetof(MsgAnnounceProbe::ListInfo, setAnnounce) == 0xC && sizeof(ST_ANNOUNCE_TITLE) == 0x24 && offsetof(ST_ANNOUNCE_TITLE, szTitle) == 0x4, "");

static_assert(sizeof(ST_ANNOUNCE_TITLE) == 0x24 && offsetof(ST_ANNOUNCE_TITLE, idAnnounce) == 0 && offsetof(ST_ANNOUNCE_TITLE, szTitle) == 0x4, "");
static_assert(sizeof(DEQUE_SCHOOLMEMBER::value_type) == 4, "");

TEST_CLASS(ClientHeroSchoolHeader)
{
public:
    TEST_METHOD(SchoolMemberLayout)
    {
        Assert::IsTrue(SchoolMemberProbe::Id() == 0x4 && SchoolMemberProbe::Status() == 0x8 && SchoolMemberProbe::Relation() == 0xC);
        Assert::IsTrue(SchoolMemberProbe::Name() == 0x10 && SchoolMemberProbe::Mate() == 0x20);
        Assert::IsTrue(SchoolMemberProbe::Level() == 0x30 && SchoolMemberProbe::Prof() == 0x31 && SchoolMemberProbe::Pk() == 0x32);
        Assert::IsTrue(SchoolMemberProbe::Nobility() == 0x34 && SchoolMemberProbe::SynRank() == 0x38 && SchoolMemberProbe::Data3C() == 0x3C);
        Assert::IsTrue(SchoolMemberProbe::Data40() == 0x40 && SchoolMemberProbe::Data44() == 0x44 && SchoolMemberProbe::Data48() == 0x48);
        Assert::IsTrue(SchoolMemberProbe::Data49() == 0x49 && SchoolMemberProbe::Data4A() == 0x4A && SchoolMemberProbe::Data54() == 0x54 && SchoolMemberProbe::Data58() == 0x58);
        Assert::IsTrue(SchoolMemberProbe::Data4C() == 0x4C && SchoolMemberProbe::Data50() == 0x50 && SchoolMemberProbe::Data68() == 0x68);
        Assert::IsTrue(SchoolMemberProbe::Data5C() == 0x5C && SchoolMemberProbe::Data60() == 0x60 && SchoolMemberProbe::Data64() == 0x64);
    }
    TEST_METHOD(AnnounceInfoPacker)
    {
        Assert::IsTrue(MsgAnnounceProbe::Packer() == 0x408);
    }
};
