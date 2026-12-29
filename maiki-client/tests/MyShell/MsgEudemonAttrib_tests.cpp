#include "CppUnitTest.h"
#include <cstddef>
#include "MsgEudemonAttrib.h"
#include "Item.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

struct MsgEudemonAttribProbe : CMsgEudemonAttrib
{
    typedef CMsgEudemonAttrib::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgEudemonAttribProbe, m_pInfo); }
};

static_assert(_MSG_EUDEMONATTRIB == 0x7F5, "");
static_assert(sizeof(CMsgEudemonAttrib) == 0x408, "");
static_assert(offsetof(MsgEudemonAttribProbe::Info, dwAction) == 0x4 && offsetof(MsgEudemonAttribProbe::Info, idItem) == 0x8, "");
static_assert(offsetof(MsgEudemonAttribProbe::Info, dwAttributeNum) == 0xC, "");
static_assert(offsetof(MsgEudemonAttribProbe::Info, setEudemonAttrib) == 0x10 && sizeof(EudemonAttribInfo) == 8, "");

TEST_CLASS(ClientMsgEudemonAttribHeader)
{
public:
    TEST_METHOD(InfoFollowsTheBuffer)
    {
        Assert::IsTrue(MsgEudemonAttribProbe::InfoPtr() == 0x404);
    }
};

static_assert(offsetof(ItemTypeInfo, usMaxAttack) + 0xC == 0x234 && offsetof(ItemTypeInfo, usMinAttack) + 0xC == 0x236, "");
static_assert(offsetof(ItemTypeInfo, usMagicAttack) + 0xC == 0x24C && offsetof(ItemTypeInfo, usMagicDefence) + 0xC == 0x24E, "");
static_assert(offsetof(ItemTypeInfo, usDefense) + 0xC == 0x238 && offsetof(ItemTypeInfo, usAmount) + 0xC == 0x242, "");
static_assert(offsetof(ItemTypeInfo, usAmountLimit) + 0xC == 0x244 && offsetof(ItemTypeInfo, ucGem1) + 0xC == 0x247, "");
static_assert(offsetof(ItemTypeInfo, uLuck) + 0xC == 0x230 && offsetof(ItemTypeInfo, ucMagic1) + 0xC == 0x249, "");
static_assert(offsetof(CItem::EudemonInfo, m_usData270) == 0x0C && offsetof(CItem::EudemonInfo, m_dwData274) == 0x10, "");
static_assert(offsetof(CItem::EudemonInfo, m_dwData14) == 0x14 && offsetof(CItem::EudemonInfo, m_dwData18) == 0x18, "");
static_assert(offsetof(CItem::EudemonInfo, m_dwData28) == 0x28 && offsetof(CItem::EudemonInfo, m_dwData2C) == 0x2C, "");
static_assert(offsetof(CItem::EudemonInfo, m_dwData30) == 0x30 && offsetof(CItem::EudemonInfo, m_dwData34) == 0x34, "");
static_assert(offsetof(CItem::EudemonInfo, m_dwData2AC) == 0x38 && offsetof(CItem::EudemonInfo, m_dwData2B0) == 0x3C, "");
static_assert(offsetof(CItem::EudemonInfo, m_ucData2B4) == 0x40 && offsetof(CItem::EudemonInfo, m_dwData2B8) == 0x44, "");
static_assert(offsetof(CItem::EudemonInfo, m_usData2C8) == 0x54 && offsetof(CItem::EudemonInfo, m_usData2D6) == 0x62, "");
static_assert(offsetof(CItem::EudemonInfo, m_usData2E4) == 0x70 && offsetof(CItem::EudemonInfo, m_dwData80) == 0x80, "");
static_assert(offsetof(CItem::EudemonInfo, m_dwData0AC) == 0xAC && offsetof(CItem::EudemonInfo, m_dwData31C) == 0xB0 && offsetof(CItem::EudemonInfo, m_dwData0B4) == 0xB4, "");
