#include "CppUnitTest.h"
#include <cstddef>
#include "AllMsg.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MsgTaskListProbe : CMsgTaskList
{
    typedef CMsgTaskList::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgTaskListProbe, m_pInfo); }
};

static_assert(offsetof(MsgTaskListProbe::Info, usType) == 4, "");
static_assert(offsetof(MsgTaskListProbe::Info, usAmount) == 6, "");
static_assert(offsetof(MsgTaskListProbe::Info, setTask) == 8, "");
static_assert(sizeof(ST_TASK_TITLE) == 0x28, "");
static_assert(offsetof(ST_TASK_TITLE, ucReqLev) == 4 && offsetof(ST_TASK_TITLE, szTitle) == 5, "");

static_assert(offsetof(MsgTaskListProbe::Info, usType) == 4 && offsetof(MsgTaskListProbe::Info, usAmount) == 6
    && offsetof(MsgTaskListProbe::Info, setTask) == 8, "");
static_assert(sizeof(ST_TASK_TITLE) == 0x28 && offsetof(ST_TASK_TITLE, ucReqLev) == 4 && offsetof(ST_TASK_TITLE, szTitle) == 5, "");

static_assert(sizeof(CMsgSchoolMember::ST_MEMBERINFO) == 0x40, "");
static_assert(offsetof(CMsgSchoolMember::MSG_Info, ucAction) == 4 && offsetof(CMsgSchoolMember::MSG_Info, ucAmount) == 5, "");
static_assert(offsetof(CMsgSchoolMember::MSG_Info, setMember) == 8, "");
static_assert(offsetof(CMsgSchoolMember::ST_MEMBERINFO, szName) == 4 && offsetof(CMsgSchoolMember::ST_MEMBERINFO, szMate) == 0x14, "");
static_assert(offsetof(CMsgSchoolMember::ST_MEMBERINFO, ucLevel) == 0x24 && offsetof(CMsgSchoolMember::ST_MEMBERINFO, ucProfession) == 0x25
    && offsetof(CMsgSchoolMember::ST_MEMBERINFO, ucData26) == 0x26, "");
static_assert(offsetof(CMsgSchoolMember::ST_MEMBERINFO, usPkValue) == 0x28 && offsetof(CMsgSchoolMember::ST_MEMBERINFO, usData2A) == 0x2A, "");
static_assert(offsetof(CMsgSchoolMember::ST_MEMBERINFO, ucNobilityRank) == 0x2C && offsetof(CMsgSchoolMember::ST_MEMBERINFO, ucRelation) == 0x2D
    && offsetof(CMsgSchoolMember::ST_MEMBERINFO, ucStatus) == 0x2E && offsetof(CMsgSchoolMember::ST_MEMBERINFO, ucData2F) == 0x2F, "");
static_assert(offsetof(CMsgSchoolMember::ST_MEMBERINFO, dwSynID_Rank) == 0x30 && offsetof(CMsgSchoolMember::ST_MEMBERINFO, dwData34) == 0x34
    && offsetof(CMsgSchoolMember::ST_MEMBERINFO, ucData38) == 0x38, "");
static_assert(offsetof(CMsgSchoolMember::ST_MEMBERINFO, usData3A) == 0x3A && offsetof(CMsgSchoolMember::ST_MEMBERINFO, dwData3C) == 0x3C, "");
static_assert(offsetof(CMsgSchoolMember, m_pInfo) == 0x404, "");

static_assert(sizeof(ST_PLAYERTASK_ITEM) == 8, "");
static_assert(offsetof(ST_PLAYERTASK_ITEM, usDurability) == 4 && offsetof(ST_PLAYERTASK_ITEM, ucAddition) == 6
    && offsetof(ST_PLAYERTASK_ITEM, ucDegree) == 7, "");
static_assert(offsetof(::TaskInfo, dwDurability) == 4 && offsetof(::TaskInfo, ucAddition) == 8 && offsetof(::TaskInfo, dwMoney) == 0x0C
    && offsetof(::TaskInfo, ucType) == 0x10 && offsetof(::TaskInfo, ucRankReq) == 0x11 && offsetof(::TaskInfo, infoItem) == 0x14, "");
static_assert(sizeof(CMsgPlayerTask) == 0x408 + sizeof(CNetStringPacker), "");
static_assert(_WANT_PK == 0 && _WANT_ITEM == 1, "");

static_assert(offsetof(::TaskInfo, dwDurability) == 4 && offsetof(::TaskInfo, ucAddition) == 8 && offsetof(::TaskInfo, ucDegree) == 9
    && offsetof(::TaskInfo, dwMoney) == 0x0C && offsetof(::TaskInfo, ucType) == 0x10 && offsetof(::TaskInfo, ucRankReq) == 0x11
    && offsetof(::TaskInfo, infoItem) == 0x14, "");
static_assert(sizeof(CMsgPlayerTask) == 0x408 + sizeof(CNetStringPacker), "");
static_assert(_WANT_PK == 0 && _WANT_ITEM == 1, "");

TEST_CLASS(ClientMsgTaskListHeader)
{
public:
    TEST_METHOD(InfoPointerFollowsTheBuffer)
    {
        Assert::IsTrue(MsgTaskListProbe::InfoPtr() == 0x404);
    }
};
