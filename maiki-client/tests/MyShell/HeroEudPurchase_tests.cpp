#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "Hero.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(HeroEudPurchase) == 0x18, "");
static_assert(offsetof(HeroEudPurchase, idData) == 0x0 && offsetof(HeroEudPurchase, nData4) == 0x4 && offsetof(HeroEudPurchase, nData8) == 0x8, "");
static_assert(offsetof(HeroEudPurchase, dwData0C) == 0xC && offsetof(HeroEudPurchase, dwData10) == 0x10 && offsetof(HeroEudPurchase, dwData14) == 0x14, "");
static_assert(std::is_signed<decltype(((HeroEudPurchase*)0)->nData4)>::value && std::is_signed<decltype(((HeroEudPurchase*)0)->nData8)>::value, "");
static_assert(std::is_same<decltype(&CHero::AddEudPurchase), void (CHero::*)(const HeroEudPurchase&)>::value, "");
static_assert(std::is_same<decltype(&CHero::GetEudPurchaseByIndex), HeroEudPurchase* (CHero::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CHero::QueryEudPurchase), void (CHero::*)(int, DWORD, int)>::value, "");
static_assert(std::is_same<decltype(&CHero::ChangeEudPurchase), void (CHero::*)(int, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CHero::CancelEudPurchase), void (CHero::*)(int)>::value, "");

TEST_CLASS(ClientHeroEudPurchaseHeader)
{
public:
    TEST_METHOD(RecordIs18hAsTheInsertMovesIt)
    {
        HeroEudPurchase info = { 1, 2, 3, 4, 5, 6 };
        Assert::IsTrue(sizeof(info) == 0x18 && info.nData8 + info.nData4 * 100 == 203);
    }
};
