#include <type_traits>
#include <stddef.h>
#include "MonsterFace.h"

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(FACE_NUM) == 0x0C, "");
static_assert(offsetof(FACE_NUM, nPosX) == 0, "");
static_assert(offsetof(FACE_NUM, nPosY) == 4, "");
static_assert(offsetof(FACE_NUM, pEffect) == 8, "");

static_assert(sizeof(MONSTERFACE_KILL) == 8, "");
static_assert(offsetof(MONSTERFACE_KILL, dwCount) == 4, "");

static_assert(std::is_abstract<IMonsterFace>::value, "");
static_assert(std::has_virtual_destructor<CMonsterFace>::value, "");

static_assert(std::is_same<decltype(&CMonsterFace::AddKill), void (CMonsterFace::*)(OBJID, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CMonsterFace::ClearKill), void (CMonsterFace::*)()>::value, "");
static_assert(std::is_same<decltype(&CMonsterFace::Empty2), void (CMonsterFace::*)()>::value, "");
static_assert(std::is_same<decltype(&CMonsterFace::ShowKill), void (CMonsterFace::*)()>::value, "");
static_assert(std::is_same<decltype(&CMonsterFace::SetKillTime), void (CMonsterFace::*)(DWORD)>::value, "");
static_assert(std::is_same<decltype(&CMonsterFace::IsFaceExist), BOOL (CMonsterFace::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CMonsterFace::AddFace), void (CMonsterFace::*)(OBJID, DWORD, bool)>::value, "");
static_assert(std::is_same<decltype(&CMonsterFace::HideFace), void (CMonsterFace::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CMonsterFace::HideAllFace), void (CMonsterFace::*)()>::value, "");
static_assert(std::is_same<decltype(&CMonsterFace::Process), void (CMonsterFace::*)()>::value, "");
static_assert(std::is_same<decltype(&CMonsterFace::Show), void (CMonsterFace::*)()>::value, "");
static_assert(std::is_same<decltype(&CMonsterFace::GetCount), int (CMonsterFace::*)(OBJID, BOOL)>::value, "");
static_assert(std::is_same<decltype(&CMonsterFace::SetCount), void (CMonsterFace::*)(OBJID, int)>::value, "");
static_assert(std::is_same<decltype(&CMonsterFace::GetCountByIndex), int (CMonsterFace::*)(int, OBJID*)>::value, "");
static_assert(std::is_same<decltype(&CMonsterFace::ClearCount), void (CMonsterFace::*)()>::value, "");
static_assert(std::is_same<decltype(&CMonsterFace::GetCountAmount), int (CMonsterFace::*)()>::value, "");
static_assert(std::is_same<decltype(&CMonsterFace::GetSpecialCount), USHORT* (CMonsterFace::*)()>::value, "");
static_assert(std::is_same<decltype(&CMonsterFace::SetSpecialCount), void (CMonsterFace::*)(const USHORT*, USHORT)>::value, "");
static_assert(std::is_same<decltype(&CMonsterFace::QuerySpecial), void (CMonsterFace::*)(bool, USHORT)>::value, "");
static_assert(std::is_same<decltype(&CMonsterFace::Reset), void (CMonsterFace::*)()>::value, "");
static_assert(std::is_same<decltype(&MonsterFaceQuery), IMonsterFace* (*)()>::value, "");
