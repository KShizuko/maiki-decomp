#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "ItemData.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

static_assert(sizeof(ItemTypeInfo) == 0x2F0, "");
static_assert(offsetof(ItemTypeInfo, szName) == 0x04, "");
static_assert(sizeof(CEncryptString) == 0x20C, "");
static_assert(offsetof(ItemTypeInfo, ucRequiredProfession) == 0x210, "");
static_assert(offsetof(ItemTypeInfo, ucRequiredLevel) == 0x212, "");
static_assert(offsetof(ItemTypeInfo, ucMonopoly) == 0x21C, "");
static_assert(offsetof(ItemTypeInfo, usWeight) == 0x21E, "");
static_assert(offsetof(ItemTypeInfo, uPrice) == 0x220, "");
static_assert(offsetof(ItemTypeInfo, uLuck) == 0x224, "");
static_assert(offsetof(ItemTypeInfo, usMaxAttack) == 0x228, "");
static_assert(offsetof(ItemTypeInfo, usAmount) == 0x236, "");
static_assert(offsetof(ItemTypeInfo, usAmountLimit) == 0x238, "");
static_assert(offsetof(ItemTypeInfo, ucStatus) == 0x23A, "");
static_assert(offsetof(ItemTypeInfo, ucGem1) == 0x23B, "");
static_assert(offsetof(ItemTypeInfo, ucMagic3) == 0x23F, "");
static_assert(offsetof(ItemTypeInfo, usMagicAttack) == 0x240, "");
static_assert(offsetof(ItemTypeInfo, usMagicDefence) == 0x242, "");
static_assert(offsetof(ItemTypeInfo, usRange) == 0x244, "");
static_assert(offsetof(ItemTypeInfo, usAttackSpeed) == 0x246, "");
static_assert(offsetof(ItemTypeInfo, nHitarte) == 0x248, "");
static_assert(offsetof(ItemTypeInfo, usTarget) == 0x24C, "");
static_assert(offsetof(ItemTypeInfo, dwData188) == 0x250, "");
static_assert(offsetof(ItemTypeInfo, usData254) == 0x254, "");
static_assert(offsetof(ItemTypeInfo, dwData26C) == 0x26C, "");
static_assert(offsetof(ItemTypeInfo, szDesc) == 0x270, "");

static_assert(sizeof(ItemTypeFile) == 0xF4, "");
static_assert(offsetof(ItemTypeFile, szName) == 0x04, "");
static_assert(offsetof(ItemTypeFile, ucRequiredProfession) == 0x14, "");
static_assert(offsetof(ItemTypeFile, usAttackSpeed) == 0x4A, "");
static_assert(offsetof(ItemTypeFile, nHitarte) == 0x4C, "");
static_assert(offsetof(ItemTypeFile, usTarget) == 0x50, "");
static_assert(offsetof(ItemTypeFile, dwData188) == 0x54, "");
static_assert(offsetof(ItemTypeFile, usData254) == 0x58, "");
static_assert(offsetof(ItemTypeFile, dwData26C) == 0x70, "");
static_assert(offsetof(ItemTypeFile, szDesc) == 0x74, "");

static_assert(sizeof(ItemAdditionInfo) == 0x24, "");
static_assert(offsetof(ItemAdditionInfo, nDodge) == 0x20, "");

struct ItemDataProbe : CItemData
{
    static size_t Amount() { return offsetof(ItemDataProbe, m_dwRecordAmount); }
    static size_t Index() { return offsetof(ItemDataProbe, m_pIDIndex); }
    static size_t File() { return offsetof(ItemDataProbe, m_fp); }
    static size_t Additions() { return offsetof(ItemDataProbe, m_mapItemAdditional); }
    static size_t Names() { return offsetof(ItemDataProbe, m_setItemName); }
};

static_assert(std::has_virtual_destructor<CItemData>::value, "");
static_assert(std::is_same<decltype(&CItemData::GetItemTypeInfo), BOOL (CItemData::*)(OBJID, ItemTypeInfo&)>::value, "");
static_assert(std::is_same<decltype(&CItemData::GetItemAdditionInfo), BOOL (CItemData::*)(OBJID, int, ItemAdditionInfo&)>::value, "");
static_assert(std::is_same<decltype(&CItemData::CheckItem), BOOL (CItemData::*)(const char*)>::value, "");
static_assert(std::is_same<decltype(&CItemData::GetItemTypeData), DWORD (CItemData::*)(OBJID, int)>::value, "");

TEST_CLASS(ClientItemDataHeader)
{
public:
    TEST_METHOD(AFullDescriptionWritesNothingBehindIt)
    {
        struct { char szText[128]; char szBehind[8]; } from, to;
        memset(&from, 'x', sizeof(from));
        memset(&to, '#', sizeof(to));
        CopyItemDesc(to.szText, from.szText);
        Assert::AreEqual(0, memcmp(to.szText, from.szText, 128));
        Assert::AreEqual(0, memcmp(to.szBehind, "########", 8));
        from.szText[127] = 0;
        CopyItemDesc(to.szText, from.szText);
        Assert::AreEqual((size_t)127, strlen(to.szText));
        strcpy(from.szText, "short");
        CopyItemDesc(to.szText, from.szText);
        Assert::AreEqual("short", to.szText);
    }

    TEST_METHOD(TheMembersFollowTheCtor)
    {
        Assert::IsTrue(ItemDataProbe::Amount() == 0x4);
        Assert::IsTrue(ItemDataProbe::Index() == 0x8);
        Assert::IsTrue(ItemDataProbe::File() == 0xC);
        Assert::IsTrue(ItemDataProbe::Additions() == 0x10);
        Assert::IsTrue(ItemDataProbe::Names() == 0x10 + sizeof(MAP_ITEMADDITIONINFO));
    }
};
