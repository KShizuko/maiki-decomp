#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "2DMapCastleItem.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MapCastleItemProbe : C2DMapCastleItem
{
    static size_t AniFile() { return offsetof(MapCastleItemProbe, m_strAniFile); }
    static size_t AniTitle() { return offsetof(MapCastleItemProbe, m_strAniTitle); }
    static size_t Offset() { return offsetof(MapCastleItemProbe, m_posOffset); }
    static size_t Data3C() { return offsetof(MapCastleItemProbe, m_nData3C); }
    static size_t FrameInterval() { return offsetof(MapCastleItemProbe, m_dwFrameInterval); }
    static size_t TimeBegin() { return offsetof(MapCastleItemProbe, m_dwTimeBegin); }
    static size_t FrameIndex() { return offsetof(MapCastleItemProbe, m_nFrameIndex); }
    static size_t Base() { return offsetof(MapCastleItemProbe, m_sizeBase); }
};

#define SS sizeof(std::string)
static_assert(sizeof(C2DMapObj) == 0x14, "");
static_assert(std::is_base_of<C2DMapObj, C2DMapCastleItem>::value, "");
static_assert(sizeof(C2DMapCastleItem) == sizeof(C2DMapObj) + 2 * SS + 0x20, "");
static_assert(std::is_same<decltype(&C2DMapCastleItem::Create), BOOL (C2DMapCastleItem::*)(const char*, const char*)>::value, "");
static_assert(std::is_same<decltype(&C2DMapCastleItem::GetOffset), CMyPos (C2DMapCastleItem::*)()>::value, "");

TEST_CLASS(ClientMapCastleItemHeader)
{
public:
    TEST_METHOD(MembersFollowTheBase)
    {
        Assert::IsTrue(MapCastleItemProbe::AniFile() == sizeof(C2DMapObj));
        Assert::IsTrue(MapCastleItemProbe::AniTitle() == sizeof(C2DMapObj) + SS);
        Assert::IsTrue(MapCastleItemProbe::Offset() == sizeof(C2DMapObj) + 2 * SS);
        Assert::IsTrue(MapCastleItemProbe::Data3C() == sizeof(C2DMapObj) + 2 * SS + 0x8);
        Assert::IsTrue(MapCastleItemProbe::FrameInterval() == sizeof(C2DMapObj) + 2 * SS + 0xC);
        Assert::IsTrue(MapCastleItemProbe::TimeBegin() == sizeof(C2DMapObj) + 2 * SS + 0x10);
        Assert::IsTrue(MapCastleItemProbe::FrameIndex() == sizeof(C2DMapObj) + 2 * SS + 0x14);
        Assert::IsTrue(MapCastleItemProbe::Base() == sizeof(C2DMapObj) + 2 * SS + 0x18);
    }
};
