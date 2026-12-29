#include <type_traits>
#include "PotencyShare.h"

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(CPotencyShare) == 0x10C, "");
static_assert(!std::has_virtual_destructor<CPotencyShare>::value, "");
static_assert(std::is_same<decltype(&CPotencyShare::IsFamilyLinked), BOOL (CPotencyShare::*)()>::value, "");
static_assert(std::is_same<decltype(&CPotencyShare::IsSharing), BOOL (CPotencyShare::*)()>::value, "");
static_assert(std::is_same<decltype(&CPotencyShare::GetMemberID), OBJID (CPotencyShare::*)()>::value, "");
static_assert(std::is_same<decltype(&CPotencyShare::GetPotency), DWORD (CPotencyShare::*)()>::value, "");
static_assert(std::is_same<decltype(&CPotencyShare::GetMemberName), char* (CPotencyShare::*)()>::value, "");
static_assert(std::is_same<decltype(&CPotencyShare::SetShare), void (CPotencyShare::*)(OBJID, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CPotencyShare::Reset), void (CPotencyShare::*)()>::value, "");
static_assert(std::is_same<decltype(&PotencyShareQuery), CPotencyShare* (*)()>::value, "");
