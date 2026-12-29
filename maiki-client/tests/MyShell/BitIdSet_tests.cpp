#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "BitIdSet.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(TrainSkillInfo) == 0x10, "");
static_assert(offsetof(TrainSkillInfo, idType) == 0x0, "");
static_assert(offsetof(TrainSkillInfo, dwLevel) == 0x4, "");
static_assert(offsetof(TrainSkillInfo, dwExp) == 0x8, "");
static_assert(offsetof(TrainSkillInfo, ucFlag) == 0xC, "");

static_assert(std::is_same<decltype(&CBitIdSet::SetTrainSkill), void (CBitIdSet::*)(DWORD, DWORD, DWORD, UCHAR)>::value, "");
static_assert(std::is_same<decltype(&CBitIdSet::SetTrainSkillExp), void (CBitIdSet::*)(DWORD, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CBitIdSet::GetTrainSkillByData), TrainSkillInfo* (CBitIdSet::*)(DWORD)>::value, "");
static_assert(std::is_same<decltype(&CBitIdSet::GetTrainSkill), TrainSkillInfo* (CBitIdSet::*)(DWORD)>::value, "");
static_assert(std::is_same<decltype(&CBitIdSet::GetEudBookExpData), int (*)(int)>::value, "");

TEST_CLASS(ClientBitIdSet)
{
public:
    TEST_METHOD(TheTrainSkillRecordIs10h)
    {
        Assert::AreEqual((size_t)0x10, sizeof(TrainSkillInfo));
        Assert::AreEqual((size_t)0xC, offsetof(TrainSkillInfo, ucFlag));
    }
};
