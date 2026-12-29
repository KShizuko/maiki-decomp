#include <type_traits>
#include "MateInTeam.h"

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(CMateInTeam) == 0x18, "");
static_assert(!std::has_virtual_destructor<CMateInTeam>::value, "");
static_assert(std::is_same<decltype(&CMateInTeam::CheckMate), void (CMateInTeam::*)()>::value, "");
static_assert(std::is_same<decltype(&CMateInTeam::Reset), void (CMateInTeam::*)()>::value, "");
static_assert(std::is_same<decltype(&CMateInTeam::IsMateInTeam), BOOL (CMateInTeam::*)()>::value, "");
static_assert(std::is_same<decltype(&CMateInTeam::IsMateNear), BOOL (CMateInTeam::*)()>::value, "");
static_assert(std::is_same<decltype(&CMateInTeam::DelMember), BOOL (CMateInTeam::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CMateInTeam::AddMember), BOOL (CMateInTeam::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CMateInTeam::Process), void (CMateInTeam::*)()>::value, "");
static_assert(std::is_same<decltype(&CMateInTeam::SetMate), void (CMateInTeam::*)(const char*)>::value, "");
static_assert(std::is_same<decltype(&MateInTeamQuery), CMateInTeam* (*)()>::value, "");
