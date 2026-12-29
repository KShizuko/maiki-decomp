#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "Item.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct ItemProbe : CItem
{
    static_assert(offsetof(CItem, m_idItem) == 0x4, "");
    static_assert(offsetof(CItem, m_idOwner) == 0x8, "");
    static_assert(offsetof(CItem, m_infoType) == 0xC, "");
    static_assert(offsetof(CItem, m_ucPosition) == 0x2FC, "");
    static_assert(offsetof(CItem, m_dwSellPrice) == 0x300, "");
    static_assert(offsetof(CItem, m_dwData220) == 0x304, "");
    static_assert(offsetof(CItem, m_nMaxAttackModify) == 0x308, "");
    static_assert(offsetof(CItem, m_nMagicDefenceModify) == 0x320, "");
    static_assert(offsetof(CItem, m_nFrameIndex) == 0x324, "");
    static_assert(offsetof(CItem, m_usPercent) == 0x328, "");
    static_assert(offsetof(CItem, m_usOriginalAmount) == 0x32A, "");
    static_assert(offsetof(CItem, m_usOriginalAmountLimit) == 0x32C, "");
    static_assert(offsetof(CItem, m_dwWarGhostExp) == 0x330, "");
    static_assert(offsetof(CItem, m_dwGemAtkType) == 0x334, "");
    static_assert(offsetof(CItem, m_dwAvailabeTime) == 0x338, "");
    static_assert(offsetof(CItem, m_dwGrow) == 0x33C, "");
    static_assert(offsetof(CItem, m_dwData340) == 0x340, "");
    static_assert(offsetof(CItem, m_dwData290) == 0x344, "");
    static_assert(offsetof(CItem, m_szData294) == 0x348, "");
    static_assert(offsetof(CItem, m_dwData2A4) == 0x358, "");
    static_assert(offsetof(CItem, m_dwData320) == 0x35C, "");
    static_assert(offsetof(CItem, m_dwData324) == 0x360, "");
    static_assert(offsetof(CItem, m_dwData2A8) == 0x364, "");
    static_assert(offsetof(CItem, m_szMonsterName) == 0x368, "");
    static_assert(offsetof(CItem, m_dwData280) == 0x378, "");
    static_assert(offsetof(CItem, m_pEudemonInfo) == 0x388, "");
    static_assert(offsetof(CItem, m_dwData318) == 0x38C, "");
    static_assert(offsetof(CItem, m_dwData390) == 0x390, "");
    static_assert(offsetof(CItem, m_dwShopList) == 0x394, "");

    static_assert(offsetof(EudemonInfo, m_ucData05) == 0x5, "");
    static_assert(offsetof(EudemonInfo, m_bMonsterDie) == 0x8, "");
    static_assert(offsetof(EudemonInfo, m_usData270) == 0xC, "");
    static_assert(offsetof(EudemonInfo, m_dwData274) == 0x10, "");
    static_assert(offsetof(EudemonInfo, m_dwData18) == 0x18, "");
    static_assert(offsetof(EudemonInfo, m_usData278) == 0x1C, "");
    static_assert(offsetof(EudemonInfo, m_dwData27C) == 0x20, "");
    static_assert(offsetof(EudemonInfo, m_dwData28) == 0x28, "");
    static_assert(offsetof(EudemonInfo, m_dwData34) == 0x34, "");
    static_assert(offsetof(EudemonInfo, m_dwData2AC) == 0x38, "");
    static_assert(offsetof(EudemonInfo, m_dwData2B0) == 0x3C, "");
    static_assert(offsetof(EudemonInfo, m_ucData2B4) == 0x40, "");
    static_assert(offsetof(EudemonInfo, m_ucData2B5) == 0x41, "");
    static_assert(offsetof(EudemonInfo, m_dwData2B8) == 0x44, "");
    static_assert(offsetof(EudemonInfo, m_usData2C8) == 0x54, "");
    static_assert(offsetof(EudemonInfo, m_usData2D6) == 0x62, "");
    static_assert(offsetof(EudemonInfo, m_usData2E4) == 0x70, "");
    static_assert(offsetof(EudemonInfo, m_dwData80) == 0x80, "");
    static_assert(offsetof(EudemonInfo, m_usData2F4) == 0x84, "");
    static_assert(offsetof(EudemonInfo, m_pData0A8) == 0xA8, "");
    static_assert(offsetof(EudemonInfo, m_dwData0AC) == 0xAC, "");
    static_assert(offsetof(EudemonInfo, m_dwData31C) == 0xB0, "");
    static_assert(offsetof(EudemonInfo, m_dwData0B4) == 0xB4, "");
    static_assert(sizeof(EudemonInfo) == 0xB8, "");
};

static_assert(sizeof(CItem) == 0x398, "");
static_assert(std::is_same<decltype(&CItem::SetData7EBit), void (CItem::*)(int, bool)>::value && std::is_same<decltype(&CItem::ShowControlAni), void (*)(int, int, const char*, BOOL, int, unsigned short)>::value, "");
static_assert(sizeof(ItemTypeInfo) == 0x2F0, "");
static_assert(std::has_virtual_destructor<CItem>::value, "");
static_assert(std::is_base_of<IItem, CItem>::value, "");
static_assert(std::is_same<decltype(&CItem::Create), BOOL (CItem::*)(OBJID, OBJID)>::value, "");
static_assert(std::is_same<decltype(&CItem::ItemGetSort), int (*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CItem::ItemGetSubType), int (*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CItem::IsNonsuchItem), BOOL (*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CItem::ShowMiniItem), void (CItem::*)(int, int, BOOL, int, unsigned short)>::value, "");
static_assert(std::is_same<decltype(&CItem::IsEquipmentSort), BOOL (*)(int)>::value, "");
static_assert(std::is_same<decltype(&CItem::TypeIs9899), BOOL (*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CItem::TypeIs7071), BOOL (*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CItem::TypeIs7073), BOOL (*)(OBJID)>::value, "");
static_assert(std::is_same<decltype(&CItem::GetPetLevelText), void (CItem::*)(int, char*)>::value, "");
static_assert(std::is_same<decltype(&CItem::TestData340), bool (CItem::*)(int)>::value, "");
static_assert(_MAX_EQUIPMENT == 12, "");

TEST_CLASS(ClientItemHeader)
{
public:
    TEST_METHOD(TheLayout)
    {
        Assert::IsTrue(sizeof(CItem) == 0x398);
    }
};
