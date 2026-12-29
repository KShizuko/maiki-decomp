#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "FloorLayer.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct FloorLayerProbe
{
    static size_t Rose() { return offsetof(CFloorLayer, m_ObjRose); }
    static size_t Pattern() { return offsetof(CFloorLayer, m_ObjPatternRose); }
    static size_t Objs() { return offsetof(CFloorLayer, m_dequeMapObj); }
};

static_assert(sizeof(CFloorLayer) == sizeof(CMapLayer) + sizeof(CRoseSys) + sizeof(CPatternRoseSys) + sizeof(DEQUE_MAPOBJ), "");
static_assert(std::is_base_of<CMapLayer, CFloorLayer>::value, "");
static_assert(CMapLayer::LAYER_FLOOR == 2, "");
static_assert(std::is_same<decltype(&CFloorLayer::CreateNew), CFloorLayer* (*)()>::value, "");
static_assert(CMapLayer::LAYER_FLOOR == 2, "");

TEST_CLASS(ClientFloorLayerHeader)
{
public:
    TEST_METHOD(MembersFollowTheLayer)
    {
        Assert::IsTrue(FloorLayerProbe::Rose() == sizeof(CMapLayer));
        Assert::IsTrue(FloorLayerProbe::Pattern() == FloorLayerProbe::Rose() + sizeof(CRoseSys));
        Assert::IsTrue(FloorLayerProbe::Objs() == FloorLayerProbe::Pattern() + sizeof(CPatternRoseSys));
    }
};
