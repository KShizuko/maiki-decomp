#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include <vector>
#include "LifeSkill.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(LifeSkillInfo) == 0x504, "");
static_assert(offsetof(LifeSkillInfo, dwActionSort) == 4 && offsetof(LifeSkillInfo, szName) == 8 && offsetof(LifeSkillInfo, dwData18) == 0x18 && offsetof(LifeSkillInfo, dwTarget) == 0x1C && offsetof(LifeSkillInfo, dwLevel) == 0x20, "");
static_assert(offsetof(LifeSkillInfo, dwData30) == 0x30 && offsetof(LifeSkillInfo, dwData34) == 0x34 && offsetof(LifeSkillInfo, dwData44) == 0x44 && offsetof(LifeSkillInfo, dwData5C) == 0x5C && offsetof(LifeSkillInfo, dwData60) == 0x60, "");
static_assert(offsetof(LifeSkillInfo, szDisc) == 0x64 && offsetof(LifeSkillInfo, szIntoneEffect) == 0xA4 && offsetof(LifeSkillInfo, szIntoneSound) == 0xE4 && offsetof(LifeSkillInfo, szSenderEffect) == 0x1E8 && offsetof(LifeSkillInfo, szSenderSound) == 0x228, "");
static_assert(offsetof(LifeSkillInfo, dwTargetDelay) == 0x32C && offsetof(LifeSkillInfo, szTargetEffect) == 0x330 && offsetof(LifeSkillInfo, szTargetSound) == 0x370 && offsetof(LifeSkillInfo, szGroundEffect) == 0x474 && offsetof(LifeSkillInfo, szTraceEffect) == 0x4B4, "");
static_assert(offsetof(LifeSkillInfo, dwData4F4) == 0x4F4 && offsetof(LifeSkillInfo, dwData4FC) == 0x4FC && offsetof(LifeSkillInfo, dwDelay) == 0x500, "");

static_assert(sizeof(CLifeSkill) == 0x520, "");
static_assert(offsetof(CLifeSkill, m_idType) == 4 && offsetof(CLifeSkill, m_dwExp) == 0x14 && offsetof(CLifeSkill, m_infoLifeSkill) == 0x1C, "");
static_assert(!std::has_virtual_destructor<CLifeSkill>::value, "");
static_assert(std::is_same<decltype(CLifeSkill::CreateNew(0, 0, 0)), CLifeSkill*>::value, "");
static_assert(std::is_same<decltype(CLifeSkillData::GetLifeSkillInfo(0, 0, *(LifeSkillInfo*)0)), BOOL>::value, "");

static_assert(sizeof(CLifeSkillSet) - sizeof(std::vector<CLifeSkill*>) + 0x10 == 0x24, "");

static_assert(sizeof(LifeSkillInfo) == 0x504 && sizeof(CLifeSkill) == 0x520, "");
static_assert(offsetof(CLifeSkill, m_idType) == 4 && offsetof(CLifeSkill, m_dwExp) == 0x14 && offsetof(CLifeSkill, m_infoLifeSkill) == 0x1C, "");
static_assert(sizeof(CLifeSkillSet) - sizeof(std::vector<CLifeSkill*>) + 0x10 == 0x24 && 0x60A0 - 0x608C == 0x14, "");
