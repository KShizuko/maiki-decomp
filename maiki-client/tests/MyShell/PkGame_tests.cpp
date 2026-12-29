#include <type_traits>
#include <stddef.h>
#include "PkGame.h"

static_assert(sizeof(void*) == 4, "");

static_assert(offsetof(PKGAME_RANK, dwData) == 0, "");

static_assert(std::is_abstract<IPkGame>::value, "");
static_assert(!std::has_virtual_destructor<IPkGame>::value, "");
static_assert(!std::has_virtual_destructor<CPkGame>::value, "");

static_assert(std::is_same<decltype(&CPkGame::IsActive), bool (CPkGame::*)()>::value, "");
static_assert(std::is_same<decltype(&CPkGame::Show), void (CPkGame::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CPkGame::SetRank), void (CPkGame::*)(int, const char*, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CPkGame::SetResult), void (CPkGame::*)(const DWORD*, const __int64*)>::value, "");
static_assert(std::is_same<decltype(&CPkGame::GetResult), void (CPkGame::*)(int*, DWORD*, __int64*)>::value, "");
static_assert(std::is_same<decltype(&CPkGame::SetSurvival), void (CPkGame::*)(const DWORD*, const DWORD*)>::value, "");
static_assert(std::is_same<decltype(&CPkGame::ShowLeaveMsg), void (CPkGame::*)(const char*, int)>::value, "");
static_assert(std::is_same<decltype(&CPkGame::CanJoin), BOOL (CPkGame::*)()>::value, "");
static_assert(std::is_same<decltype(&PkGameQuery), IPkGame* (*)()>::value, "");
