#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MapItemManager.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MapItemManagerProbe : CMapItemManager
{
    static size_t Infos() { return offsetof(MapItemManagerProbe, m_setItemInfo); }
    static size_t FlagBegin() { return offsetof(MapItemManagerProbe, m_dwFlagBegin); }
    static size_t LastDisappear() { return offsetof(MapItemManagerProbe, m_dwLastDisappear); }
};

static_assert(sizeof(MapItemInfo) == 0x18, "");
static_assert(offsetof(MapItemInfo, idMapItem) == 0x0, "");
static_assert(offsetof(MapItemInfo, idItemType) == 0x4, "");
static_assert(offsetof(MapItemInfo, usFlag) == 0x8 && sizeof(((MapItemInfo*)0)->usFlag) == 2, "");
static_assert(offsetof(MapItemInfo, posCell) == 0xC, "");
static_assert(offsetof(MapItemInfo, pMapItem) == 0x14, "");
static_assert(sizeof(CMapItemManager) == 0x4 + sizeof(VECTOR_MAPITEMINFO) + 0x8, "");
static_assert(std::is_same<decltype(&CMapItemManager::GetFlagItemAmount), short (CMapItemManager::*)()>::value, "");
static_assert(std::is_polymorphic<CMapItemManager>::value, "");
static_assert(std::is_same<decltype(&CMapItemManager::AddMapItem), void (CMapItemManager::*)(OBJID, OBJID, USHORT, CMyPos)>::value, "");
static_assert(std::is_same<decltype(&CMapItemManager::DelMapItem), void (CMapItemManager::*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CMapItemManager::GetFocusItem), MapItemInfo* (CMapItemManager::*)(CMyPos&)>::value, "");

TEST_CLASS(ClientMapItemManagerHeader)
{
public:
    TEST_METHOD(TheVectorFollowsTheVtable)
    {
        Assert::IsTrue(MapItemManagerProbe::Infos() == 0x4);
        Assert::IsTrue(MapItemManagerProbe::FlagBegin() == MapItemManagerProbe::Infos() + sizeof(VECTOR_MAPITEMINFO) && MapItemManagerProbe::LastDisappear() == MapItemManagerProbe::FlagBegin() + 4);
    }
};
