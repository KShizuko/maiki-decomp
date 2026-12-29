#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "SceneEffect.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(std::is_polymorphic<CSceneEffect>::value, "");
static_assert(std::is_same<decltype(&CSceneEffect::IsEmpty), BOOL (CSceneEffect::*)()>::value, "");
static_assert(std::is_same<decltype(&CSceneEffect::AddFlag), void (CSceneEffect::*)(DWORD)>::value, "");
static_assert(std::is_same<decltype(&CSceneEffect::DelFlag), void (CSceneEffect::*)(DWORD)>::value, "");

struct SceneEffectProbe
{
    static size_t Effect() { return offsetof(CSceneEffect, m_pEffect); }
    static size_t Flags() { return offsetof(CSceneEffect, m_dwFlags); }
    static size_t Tile() { return offsetof(CSceneEffect, m_posTile); }
};

TEST_CLASS(ClientSceneEffectHeader)
{
public:
    TEST_METHOD(TheLayout)
    {
        Assert::IsTrue(SceneEffectProbe::Effect() == 0x4);
        Assert::IsTrue(SceneEffectProbe::Flags() == 0x8);
        Assert::IsTrue(SceneEffectProbe::Tile() == 0xC);
        Assert::IsTrue(sizeof(CSceneEffect) == 0x2C);
    }
};
