#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "MsgItem.h"
#include "ItemData.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

struct MsgItemProbe : CMsgItem
{
    typedef CMsgItem::MSG_Info Info;
    static size_t InfoPtr() { return offsetof(MsgItemProbe, m_pInfo); }
};

static_assert(sizeof(CMsgItem) == 0x408, "");
static_assert(sizeof(MsgItemProbe::Info) == 0x14, "");
static_assert(offsetof(MsgItemProbe::Info, unMsgType) == 0x2, "");
static_assert(offsetof(MsgItemProbe::Info, id) == 0x4, "");
static_assert(offsetof(MsgItemProbe::Info, dwData) == 0x8, "");
static_assert(offsetof(MsgItemProbe::Info, usPosY) == 0x8 && offsetof(MsgItemProbe::Info, usPosX) == 0xA, "");
static_assert(offsetof(MsgItemProbe::Info, usAction) == 0xC, "");
static_assert(offsetof(MsgItemProbe::Info, dwData2) == 0x10, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsgItem::*)(OBJID, DWORD, int)>(&CMsgItem::Create)), BOOL (CMsgItem::*)(OBJID, DWORD, int)>::value, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsgItem::*)(OBJID, USHORT, USHORT, int)>(&CMsgItem::Create)), BOOL (CMsgItem::*)(OBJID, USHORT, USHORT, int)>::value, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsgItem::*)(char*, DWORD)>(&CMsgItem::Create)), BOOL (CMsgItem::*)(char*, DWORD)>::value, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsgItem::*)(OBJID, int)>(&CMsgItem::Create)), BOOL (CMsgItem::*)(OBJID, int)>::value, "");
static_assert(std::is_same<decltype(&CMsgItem::CreateEx), BOOL (CMsgItem::*)(OBJID, DWORD, USHORT, DWORD)>::value, "");
static_assert(ITEMACT_BUY == 1 && ITEMACT_SELL == 2 && ITEMACT_DROP == 3 && ITEMACT_USE == 4 && ITEMACT_UNEQUIP == 6 && ITEMACT_COMBINEITEM == 8, "");
static_assert(ITEMACT_QUERYMONEYSAVED == 9 && ITEMACT_SAVEMONEY == 10 && ITEMACT_DRAWMONEY == 11 && ITEMACT_DROPMONEY == 12 && ITEMACT_REPAIR == 14, "");
static_assert(ITEMACT_IMPROVE == 19 && ITEMACT_UPLEV == 20 && ITEMACT_BOOTH_QUERY == 21 && ITEMACT_BOOTH_ADD == 22 && ITEMACT_BOOTH_DEL == 23 && ITEMACT_BOOTH_BUY == 24, "");
static_assert(ITEMACT_EQUIP == 5 && ITEMACT_DURABILITY == 17 && ITEMACT_DROPEQUIPMENT == 18 && ITEMACT_SYNCHRO_AMOUNT == 25, "");
static_assert(ITEMACT_EUDEMON_EVOLVE == 28 && ITEMACT_CALL_EUDEMON == 31 && ITEMACT_KILL_EUDEMON == 32 && ITEMACT_EUDEMON_EVOLVE2 == 33 && ITEMACT_ATTACH_EUDEMON == 35 && ITEMACT_DETACH_EUDEMON == 36, "");
static_assert(ITEMACT_MOTION_QUERY == 38 && ITEMACT_TALENT_GAIN == 44 && ITEMACT_DATA_50 == 50 && ITEMACT_DATA1268 == 57 && ITEMACT_SUPERBALL == 58 && ITEMACT_DATA_62 == 62, "");
static_assert(offsetof(ItemTypeInfo, ucRequiredProfession) + 0xC == 0x21C && offsetof(ItemTypeInfo, ucRequiredLevel) + 0xC == 0x21E && offsetof(ItemTypeInfo, usAmount) + 0xC == 0x242, "");
static_assert(ITEMACT_BOOTH_ADD_EMONEY == 52, "");
static_assert(offsetof(MsgItemProbe::Info, usData10) == 0x10 && offsetof(MsgItemProbe::Info, ucData12) == 0x12 && offsetof(MsgItemProbe::Info, ucData13) == 0x13, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsgItem::*)(OBJID, DWORD, USHORT, USHORT, UCHAR)>(&CMsgItem::Create)), BOOL (CMsgItem::*)(OBJID, DWORD, USHORT, USHORT, UCHAR)>::value, "");
static_assert(std::is_same<decltype(static_cast<BOOL (CMsgItem::*)(OBJID, DWORD, USHORT, USHORT, UCHAR, UCHAR)>(&CMsgItem::Create)), BOOL (CMsgItem::*)(OBJID, DWORD, USHORT, USHORT, UCHAR, UCHAR)>::value, "");
static_assert(std::is_same<decltype(&CMsgItem::CreatePos), BOOL (CMsgItem::*)(OBJID, DWORD, USHORT, USHORT, USHORT)>::value, "");
static_assert(ITEMACT_104 == 104 && ITEMACT_107 == 107 && ITEMACT_111 == 111 && ITEMACT_112 == 112 && ITEMACT_113 == 113 && ITEMACT_116 == 116 && ITEMACT_117 == 117, "");

TEST_CLASS(ClientMsgItemHeader)
{
public:
    TEST_METHOD(InfoPointerFollowsTheBuffer)
    {
        Assert::IsTrue(MsgItemProbe::InfoPtr() == 0x404);
    }
};
