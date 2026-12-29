#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "2DMapItem.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MapItem2DProbe : C2DMapItem
{
    static size_t World() { return offsetof(MapItem2DProbe, m_posWorld); }
    static size_t Begin() { return offsetof(MapItem2DProbe, m_dwBegin); }
    static size_t Frame() { return offsetof(MapItem2DProbe, m_dwFrame); }
    static size_t Item() { return offsetof(MapItem2DProbe, m_idItem); }
    static size_t ItemType() { return offsetof(MapItem2DProbe, m_idItemType); }
    static size_t ShowName() { return offsetof(MapItem2DProbe, m_bShowName); }
    static size_t Data40() { return offsetof(MapItem2DProbe, m_nData40); }
    static size_t Data44() { return offsetof(MapItem2DProbe, m_nData44); }
    static size_t Name() { return offsetof(MapItem2DProbe, m_szName); }
    static size_t Effect() { return offsetof(MapItem2DProbe, m_p3DEffect); }
    static size_t Disappear() { return offsetof(MapItem2DProbe, m_bDisappear); }
};

static_assert(sizeof(C2DMapItem) == 0x25C, "");
static_assert(sizeof(CEncryptString) == 0x20C, "");
static_assert(std::is_base_of<C2DMapObj, C2DMapItem>::value, "");
static_assert(std::is_same<decltype(&C2DMapItem::CreateNew), C2DMapItem* (*)(CMyPos, OBJID, OBJID, char*)>::value, "");
static_assert(std::is_same<decltype(((C2DMapItem*) 0)->GetObjType()), int>::value, "");
static_assert(MAP_2DITEM == 0x0B, "");

TEST_CLASS(Client2DMapItemHeader)
{
public:
    TEST_METHOD(MemberOffsetsMatchTheCtorAndShow)
    {
        Assert::IsTrue(MapItem2DProbe::World() == 0x14);
        Assert::IsTrue(MapItem2DProbe::Begin() == 0x2C);
        Assert::IsTrue(MapItem2DProbe::Frame() == 0x30);
        Assert::IsTrue(MapItem2DProbe::Item() == 0x34);
        Assert::IsTrue(MapItem2DProbe::ItemType() == 0x38);
        Assert::IsTrue(MapItem2DProbe::ShowName() == 0x3C);
        Assert::IsTrue(MapItem2DProbe::Data40() == 0x40);
        Assert::IsTrue(MapItem2DProbe::Data44() == 0x44);
        Assert::IsTrue(MapItem2DProbe::Name() == 0x48);
        Assert::IsTrue(MapItem2DProbe::Effect() == 0x254);
        Assert::IsTrue(MapItem2DProbe::Disappear() == 0x258);
    }
};