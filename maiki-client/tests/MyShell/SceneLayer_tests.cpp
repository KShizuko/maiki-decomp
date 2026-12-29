#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "SceneLayer.h"
#include "3DGameMap.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(CMapLayer) == 0xC, "");
static_assert(offsetof(CSceneLayer, m_setMapObj) == 0xC, "");
static_assert(offsetof(CSceneLayer, m_dwExData) == 0xC + sizeof(DEQUE_MAPOBJ), "");
static_assert(sizeof(((CSceneLayer*)0)->m_dwExData) == 0xC, "");
static_assert(sizeof(CSceneLayer) == 0xC + sizeof(DEQUE_MAPOBJ) + 0xC, "");
static_assert(std::is_base_of<CMapLayer, CSceneLayer>::value, "");
static_assert(std::is_polymorphic<CSceneLayer>::value, "");
static_assert(CMapLayer::LAYER_SCENE == 4, "");
static_assert(std::is_same<decltype(&CSceneLayer::LoadDataLayer), void (CSceneLayer::*)(FILE*)>::value, "");
static_assert(std::is_same<decltype(&CSceneLayer::AddObj), void (CSceneLayer::*)(CMapObj*)>::value, "");
static_assert(std::is_same<decltype(&CGameMap::GetVersion), DWORD (CGameMap::*)()>::value, "");

TEST_CLASS(ClientSceneLayerHeader)
{
public:
    TEST_METHOD(TheDequeFollowsTheBase)
    {
        Assert::IsTrue(offsetof(CSceneLayer, m_setMapObj) == 0xC);
    }
};
