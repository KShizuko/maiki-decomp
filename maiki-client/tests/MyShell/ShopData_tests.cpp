#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "ShopData.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct ShopDataProbe : CShopData
{
    static size_t Shops() { return offsetof(ShopDataProbe, m_setShopData); }
    static size_t Recommends() { return offsetof(ShopDataProbe, m_setRecommend); }
};

static_assert(sizeof(ShopRecommendInfo) == 0x1C4, "");
static_assert(offsetof(ShopRecommendInfo, idType) == 0x0 && offsetof(ShopRecommendInfo, szType) == 0x4, "");
static_assert(ID_SHOP_RECOMMEND == 0x4B7, "");
static_assert(std::is_same<decltype(&CShopData::GetRecommendInfo), ShopRecommendInfo* (CShopData::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CShopData::GetRecommendAmount), int (CShopData::*)(int)>::value, "");

static_assert(sizeof(ShopDataInfo) == 0x20, "");
static_assert(_MAX_NAMESIZE == 16, "");
static_assert(offsetof(ShopDataInfo, nType) == 0x4 && offsetof(ShopDataInfo, szName) == 0x8 && offsetof(ShopDataInfo, dwItemAmount) == 0x18 && offsetof(ShopDataInfo, pidItem) == 0x1C, "");
static_assert(_MAX_ITEMTYPE_AMOUNT_OF_SHOP == 256, "");
static_assert(sizeof(CShopData) == 0x4 + sizeof(DEQUE_SHOPDATA) + sizeof(VECTOR_SHOPRECOMMEND), "");
static_assert(std::is_polymorphic<CShopData>::value, "");
static_assert(std::is_same<decltype(&CShopData::GetItemList), BOOL (CShopData::*)(OBJID, DEQUE_ITEM&, char*, int&)>::value, "");

TEST_CLASS(ClientShopDataHeader)
{
public:
    TEST_METHOD(TheDequeFollowsTheVtable)
    {
        Assert::IsTrue(ShopDataProbe::Shops() == 0x4);
    }
    TEST_METHOD(TheRecommendVectorFollowsTheDeque)
    {
        Assert::IsTrue(ShopDataProbe::Recommends() == 0x4 + sizeof(DEQUE_SHOPDATA));
    }
};
