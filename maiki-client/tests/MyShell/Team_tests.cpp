#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "Team.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct TeamProbe : CTeam
{
    static size_t Data04() { return offsetof(TeamProbe, m_dwData04); }
    static size_t Apply() { return offsetof(TeamProbe, m_setApply); }
    static size_t Members() { return offsetof(TeamProbe, m_setMember); }
    static size_t TimeBegin() { return offsetof(TeamProbe, m_dwTimeBegin); }
    static size_t TimeFocusBegin() { return offsetof(TeamProbe, m_dwTimeFocusBegin); }
    static size_t LastApply() { return offsetof(TeamProbe, m_idPlayerLastApply); }
    static size_t LastApplyName() { return offsetof(TeamProbe, m_szNamePlayerLastApply); }
    static size_t Closed() { return offsetof(TeamProbe, m_bClosed); }
    static size_t ExpShare() { return offsetof(TeamProbe, m_ucExpShare); }
    static size_t FocusIndex() { return offsetof(TeamProbe, m_nFocusIndex); }
    static size_t FocusIndexFrame() { return offsetof(TeamProbe, m_nFocusIndexFrame); }
    static size_t Data94() { return offsetof(TeamProbe, m_dwData94); }
    static size_t Exp() { return offsetof(TeamProbe, m_nExp); }
    static size_t ExpHigh() { return offsetof(TeamProbe, m_nExpHigh); }
    static size_t ExpDraw() { return offsetof(TeamProbe, m_ucExpDraw); }
    static size_t ExpImage() { return offsetof(TeamProbe, m_objExp); }
    static size_t Leader() { return offsetof(TeamProbe, m_posLeader); }
    static size_t DataE4() { return offsetof(TeamProbe, m_dwDataE4); }
};

static_assert(offsetof(TeamMemberInfo, id) == 0x10 && offsetof(TeamMemberInfo, dwFace) == 0x14 && offsetof(TeamMemberInfo, dwMaxHp) == 0x18 && offsetof(TeamMemberInfo, dwHp) == 0x1C, "");
static_assert(offsetof(TeamMemberInfo, bActive) == 0x20 && offsetof(TeamMemberInfo, m_dwQueryBegin) == 0x24 && offsetof(TeamMemberInfo, dwLook) == 0x2C, "");
static_assert(offsetof(TeamMemberInfo, usData30) == 0x30 && offsetof(TeamMemberInfo, usData32) == 0x32 && offsetof(TeamMemberInfo, szData34) == 0x34, "");
static_assert(offsetof(TeamMemberInfo, ucNobility) == 0x44 && offsetof(TeamMemberInfo, szNobility) == 0x45 && offsetof(TeamMemberInfo, dwData58) == 0x58, "");
static_assert(offsetof(TeamMemberInfo, usHeroMana) == 0x5C && offsetof(TeamMemberInfo, usHeroData) == 0x5E && offsetof(TeamMemberInfo, nExp) == 0x60 && sizeof(((TeamMemberInfo*)0)->nExp) == 8 && offsetof(TeamMemberInfo, objExp) == 0x68, "");
static_assert(std::has_virtual_destructor<CTeam>::value, "");
static_assert(std::is_same<decltype(&CTeam::CreateNewMemberInfo), TeamMemberInfo* (*)(char*, OBJID, DWORD, DWORD, DWORD, DWORD, USHORT, USHORT, DWORD, const char*, UCHAR)>::value, "");
static_assert(std::is_same<decltype(&CTeam::SetExp), void (CTeam::*)(__int64, BOOL)>::value, "");
static_assert(std::is_same<decltype(&CTeam::SetMemberExp), void (CTeam::*)(OBJID, __int64)>::value && std::is_same<decltype(&CTeam::GetMemberExp), __int64 (CTeam::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CTeam::GetExp), __int64 (CTeam::*)()>::value && std::is_same<decltype(&CTeam::ClearMemberExp), void (CTeam::*)()>::value, "");

TEST_CLASS(ClientTeamHeader)
{
public:
    TEST_METHOD(TheRecordRunsToItsDigitsAndPast)
    {
        const size_t i = sizeof(CImageString);
        Assert::IsTrue(offsetof(TeamMemberInfo, posCell) == 0x68 + i);
        Assert::IsTrue(offsetof(TeamMemberInfo, bHasPos) == 0x70 + i);
        Assert::IsTrue(offsetof(TeamMemberInfo, ucFlagB4) == 0x74 + i);
        Assert::IsTrue(offsetof(TeamMemberInfo, ucPadB9) == 0x75 + i);
        Assert::IsTrue(sizeof(TeamMemberInfo) == ((0x7C + i + 7) & ~(size_t)7));
    }
    TEST_METHOD(MembersFollowTheTwoDeques)
    {
        const size_t d = sizeof(DEQUE_TEAMMEMBER);
        const size_t i = sizeof(CImageString);
        Assert::IsTrue(TeamProbe::Data04() == 0x4);
        Assert::IsTrue(TeamProbe::Apply() == 0x8);
        Assert::IsTrue(TeamProbe::Members() == 0x8 + d);
        const size_t m = 0x8 + d + d;
        Assert::IsTrue(TeamProbe::TimeBegin() == m);
        Assert::IsTrue(TeamProbe::TimeFocusBegin() == m + 0x4);
        Assert::IsTrue(TeamProbe::LastApply() == m + 0x8);
        Assert::IsTrue(TeamProbe::LastApplyName() == m + 0xC);
        Assert::IsTrue(TeamProbe::Closed() == m + 0x1C);
        Assert::IsTrue(TeamProbe::ExpShare() == m + 0x20);
        Assert::IsTrue(TeamProbe::FocusIndex() == m + 0x24);
        Assert::IsTrue(TeamProbe::FocusIndexFrame() == m + 0x28);
        Assert::IsTrue(TeamProbe::Data94() == m + 0x2C);
        Assert::IsTrue(TeamProbe::Exp() == m + 0x30);
        Assert::IsTrue(TeamProbe::ExpHigh() == m + 0x34);
        Assert::IsTrue(TeamProbe::ExpDraw() == m + 0x38);
        Assert::IsTrue(TeamProbe::ExpImage() == m + 0x3C);
        Assert::IsTrue(TeamProbe::Leader() == m + 0x3C + i);
        Assert::IsTrue(TeamProbe::DataE4() == m + 0x44 + i);
        Assert::IsTrue(sizeof(CTeam) == m + 0x48 + i);
    }
};
