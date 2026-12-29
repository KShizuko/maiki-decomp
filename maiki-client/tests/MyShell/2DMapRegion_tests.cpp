#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "2DMapRegion.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MapRegionProbe : C2DMapRegion
{
    static size_t Info() { return offsetof(MapRegionProbe, m_InfoRegion); }
};

static_assert(sizeof(RegionInfo) == 0x240, "");
static_assert(offsetof(RegionInfo, m_idMap) == 0x0, "");
static_assert(offsetof(RegionInfo, m_posCell) == 0x4, "");
static_assert(offsetof(RegionInfo, m_dwType) == 0xC, "");
static_assert(offsetof(RegionInfo, m_dwCx) == 0x10, "");
static_assert(offsetof(RegionInfo, m_dwCy) == 0x14, "");
static_assert(offsetof(RegionInfo, m_szString) == 0x18 && sizeof(RegionInfo::m_szString) == 0x200, "");
static_assert(offsetof(RegionInfo, m_nNColor) == 0x218, "");
static_assert(offsetof(RegionInfo, m_nNShowType) == 0x21C, "");
static_assert(offsetof(RegionInfo, m_nDColor) == 0x220, "");
static_assert(offsetof(RegionInfo, m_nDShowPos) == 0x224, "");
static_assert(offsetof(RegionInfo, m_nDShowType) == 0x228, "");
static_assert(offsetof(RegionInfo, m_nDAccess) == 0x22C, "");
static_assert(offsetof(RegionInfo, m_dwAccessTime) == 0x230, "");
static_assert(offsetof(RegionInfo, m_bAccess) == 0x234, "");
static_assert(offsetof(RegionInfo, m_nShowTime) == 0x238, "");
static_assert(offsetof(RegionInfo, m_nPri) == 0x23C, "");
static_assert(sizeof(C2DMapRegion) == 0x244, "");
static_assert(std::is_polymorphic<C2DMapRegion>::value, "");
static_assert(MAP_2DREGION == 16, "");
static_assert(std::is_same<decltype(&C2DMapRegion::CreateNew), C2DMapRegion* (*)(RegionInfo*)>::value, "");

TEST_CLASS(ClientMapRegionHeader)
{
public:
    TEST_METHOD(TheRecordFollowsTheVtable)
    {
        Assert::IsTrue(MapRegionProbe::Info() == 0x4);
    }
};
