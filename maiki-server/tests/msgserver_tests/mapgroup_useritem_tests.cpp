#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "User.h"
#include "Item.h"
#include "ItemData.h"
#include "Package.h"
#include "BroodPackage.h"
#include "UserHatchBatchPackage.h"
#include "MsgName.h"
#include "MsgItem.h"
#include "MsgItemInfo.h"
#include "MsgUserAttrib.h"
#include "MsgInterAct.h"
#include "MsgContactPerson.h"
#include "Family.h"
#include "BaseFunc.h"
#include "Eudemon.h"
#include "EudemonFunc.h"
#include "MapItem.h"
#include "Npc.h"
#include "MsgTrade.h"
#include "MsgMapItem.h"
#include "MsgDataArray.h"
#include "SquareDeal.h"
#include "MsgAction.h"
#include "MsgEffect.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(_STORE_USERLOSTITEM_STORAGE == 216, "");
static_assert(_STORE_USERHATCHBATCHPACKAGE == 215, "");
static_assert(_STORE_EUD_BROOD_PACKAGE == 209, "");
static_assert(ITEMPOSITION_PACK_BEGIN == 50 && ITEMPOSITION_PACK_END == 55, "");
static_assert(ITEMPOSITION_BACKPACK == 50 && ITEMPOSITION_GHOSTGEM_PACK == 51, "");
static_assert(ITEMPOSITION_EQUIPBEGIN == 1 && ITEMPOSITION_EQUIPEND == 13, "");
static_assert(ITEMPOSITION_HELMET == 1 && ITEMPOSITION_NECKLACE == 2 && ITEMPOSITION_ARMOR == 3 && ITEMPOSITION_WEAPONR == 4 && ITEMPOSITION_WEAPONL == 5
		&& ITEMPOSITION_RINGR == 6 && ITEMPOSITION_RINGL == 7 && ITEMPOSITION_SHOES == 8 && ITEMPOSITION_MOUNT == 9 && ITEMPOSITION_SPRITE == 10
		&& ITEMPOSITION_MANTLE == 11, "");

static_assert(ITEMDATA_TYPE == 1 && ITEMDATA_OWNERID == 2 && ITEMDATA_PLAYERID == 3 && ITEMDATA_AMOUNT == 4 && ITEMDATA_IDENT == 6 && ITEMDATA_POSITION == 7
		&& ITEMDATA_DATA == 13, "");
static_assert(ITEMDATA_NAME == 101 && ITEMDATA_REQ_PROF == 102 && ITEMDATA_REQ_LEVEL == 104 && ITEMDATA_REQ_SEX == 105 && ITEMDATA_REQ_FORCE == 106
		&& ITEMDATA_REQ_DEX == 107 && ITEMDATA_REQ_HEALTH == 108 && ITEMDATA_REQ_SOUL == 109, "");
static_assert(ITEMDATA_ACTION == 113 && ITEMDATA_LIFE == 119 && ITEMDATA_MANA == 120 && ITEMDATA_ATKSPEED == 132 && ITEMDATA_TARGET == 135, "");
static_assert(ITEMDATA_SOUL_VALUE == 150, "");
static_assert(ITEMTYPEDATA_MANA == 20, "");
static_assert(EUDEMONDATA_STAR_LEV == 0x0C && EUDEMONDATA_REBORN_TIMES == 0x1C && EUDEMONDATA_ITEM_TYPE == 0x28, "");

static_assert(ITEMTYPE_weapon1 == 2 && ITEMTYPE_weapon2 == 3 && ITEMTYPE_mount == 4 && ITEMTYPE_shield == 5 && ITEMTYPE_arrowSort == 7 && ITEMTYPE_arrow == 8
		&& ITEMTYPE_dart == 9 && ITEMTYPE_bow == 11 && ITEMTYPE_crossBow == 12, "");
static_assert(ITEMTYPE_helmet == 15 && ITEMTYPE_necklace == 16 && ITEMTYPE_armor == 17 && ITEMTYPE_ring == 18 && ITEMTYPE_bangle == 19 && ITEMTYPE_shoes == 20
		&& ITEMTYPE_mantle == 31 && ITEMTYPE_kind40 == 40 && ITEMTYPE_kind47 == 47, "");
static_assert(ITEMTYPE_equipment == 21 && ITEMTYPE_actionItem == 23 && ITEMTYPE_taskItem == 24 && ITEMTYPE_medicine == 27 && ITEMTYPE_ghostGem == 28
		&& ITEMTYPE_gameCard == 33 && ITEMTYPE_countable == 34 && ITEMTYPE_eudemon == 35 && ITEMTYPE_eudemonEgg == 36 && ITEMTYPE_kind45 == 45
		&& ITEMTYPE_kind53 == 53, "");
static_assert(ITEMSORT_EXPEND == 10 && ITEMTYPE_EUDEMON == 70000 && ITEMTYPE_EUDEMON_EGG == 80000 && ITEMTYPE_SPRITE == 50000, "");
static_assert(_ITEM_STATUS_NOT_IDENT == 1, "");
static_assert(TARGET_NONE == 0 && TARGET_MONSTER == 2 && TARGET_EUDEMON == 4 && TARGET_SELF == 0x10 && TARGET_OTHERS == 0x20 && TARGET_BODY == 0x40
		&& TARGET_FORBIDDEN == 0x200, "");
static_assert(MAX_LEVEL_WARLEVEL - 1 == 8 && EQUIPMENT_EXP_ADD_SECS_AFTER9 == 900 && EQUIPMENT_EXP_ADD_SECS == 600, "");

static_assert(ITEMINFO_ADDITEM == 1 && ITEMINFO_OTHERPLAYER_EQUIPMENT == 4, "");
static_assert(ITEMACT_DROP == 3 && ITEMACT_EQUIP == 5 && ITEMACT_UNEQUIP == 6 && ITEMACT_DROPEQUIPMENT == 18, "");
static_assert(NAMEACT_MAIN_USER_NAME == 256 && NAMEACT_USE_SOUL_VALUE_ITEM_OK == 252 && NAMEACT_USE_ITEM_WITH_TEXT == 174, "");
static_assert(_USERATTRIB_LIFE == 0 && _USERATTRIB_MANA == 2 && _USERATTRIB_SPEED == 17 && _USERATTRIB_EUDBROODPACKSIZE == 41 && _USERATTRIB_SOUL_VALUE == 44, "");
static_assert(CUser::_TYPE_WS == 1 && CUser::_TYPE_FY == 2 && CUser::_TYPE_USE_LIFE == 3 && CUser::_TYPE_USE_MANA == 4 && CUser::_TYPE_USE_SOUL == 5, "");

static_assert(ITEMACT_GHOSTEXCHGEXP_BUYGHOSTGEM == 112, "");
static_assert(ITEMTYPE_GHOSTGEM_FORQUALITY == 1037160, "");
static_assert(sizeof(CUser::BUY_INFO) == 0x24 && offsetof(CUser::BUY_INFO, dwPart21) == 0x0C && offsetof(CUser::BUY_INFO, dwData1C) == 0x1C && offsetof(CUser::BUY_INFO, dwData20) == 0x20, "");
static_assert(sizeof(CUser::PAY_INFO) == 0x2C && offsetof(CUser::PAY_INFO, nPart15) == 0x18 && offsetof(CUser::PAY_INFO, idEudType) == 0x20 && offsetof(CUser::PAY_INFO, dwPart50) == 0x28, "");
static_assert(ITEMDATA_ACTION == 113 && ITEMDATA_MONOPOLY == 110, "");
static_assert(ITEMACT_DROPEQUIPMENT == 18, "");
static_assert(ITEMACT_SYNCHRO_AMOUNT == 25, "");
static_assert(ITEMPOSITION_PACK_BEGIN == 50 && ITEMPOSITION_PACK_END == 55, "");
static_assert(ITEMPOSITION_WEAPONL == 5, "");
static_assert(ITEMPOSITION_EQUIPBEGIN == 1 && ITEMPOSITION_EQUIPEND == 13, "");
static_assert(ITEMDATA_MONOPOLY == 110 && ITEMDATA_POSITION == 7 && ITEMDATA_IDENT == 6 && ITEMDATA_NAME == 101, "");
static_assert(EUDEMONDATA_RELATIONSHIP == 4, "");
static_assert(EUD_ORI_OWNER_NAME == 102, "");
static_assert(EUD_LIFE_GROW_RATE == 107 && EUD_PHYATK_GROW_RATE == 105 && EUD_PHYATK_GROW_RATE_MAX == 108 && EUD_MAGICATK_GROW_RATE == 106 && EUD_MAGICATK_GROW_RATE_MAX == 109 && EUD_PHYDEF_GROW_RATE == 136 && EUD_MAGICDEF_GROW_RATE == 137, "");
static_assert(ITEMTYPE_gameCard == 33 && ITEMTYPE_countable == 34 && ITEMTYPE_notDirectUse == 44 && ITEMTYPE_equipment == 21 && ITEMTYPE_weapon == 1 && ITEMTYPE_expend == 14 && ITEMTYPE_arrowSort == 7, "");
static_assert(OBJ_EUDEMON == 0x100020, "");
static_assert(IDENT_FEE == 100 && DEC_WARGHOSTEXP_FORREPAIR == 3, "");
static_assert(_ITEM_STATUS_NOT_IDENT == 1 && _ITEM_STATUS_CANNOT_REPAIR == 2, "");
static_assert(ITEMACT_FIREWORKS == 26 && ITEMPOSITION_NONE == 255, "");
static_assert(ITEMACT_DURABILITY == 17, "");
static_assert(NAMEACT_MATE == 6, "");
static_assert(INTERACT_COURT == 8, "");
static_assert(CUser::APPLY_MARRY == 2, "");
static_assert(MSGCONTACTPERSON_ADDSUCC == 3, "");
static_assert(_TXTATR_GM == 2011 && _TXTATR_MESSAGEBOX == 2112, "");
static_assert(ARROW_PILE_WEIGHT == 100 && ITEMDATA_WEIGHT_ == 111, "");
static_assert(_ITEM_STATUS_NEVER_DAMAGE == 4, "");
static_assert(ITEMTYPE_expend == 14 && ITEMTYPE_mount == 4 && ITEMTYPE_arrowSort == 7, "");
static_assert(FAMILYDATA_family_name == 1, "");
static_assert(TIME_DAY == 3, "");
static_assert(_MAX_NAMESIZE == 16, "");
static_assert(ITEMDATA_AMOUNT == 4 && ITEMDATA_NAME == 101, "");

static_assert(_MAX_MONEYLIMIT == 4000000000u, "");
static_assert(PICK_MORE_MONEY == 1000, "");
static_assert(PICKMAPITEMDIST_LIMIT == 0, "");
static_assert(ITEMTYPEMONEY_MIN == 1090000 && ITEMTYPEMONEY_MAX == 1091020, "");
static_assert(TYPE_DRAGONBALL == 1088000 && TYPE_SHOOTINGSTAR == 1088001, "");
static_assert(ITEMTYPE_ghostGem == 28 && ITEMTYPE_eudemon == 35 && ITEMTYPE_eudemonEgg == 36 && ITEMTYPE_equipment == 21, "");
static_assert(ITEMSORT_EXPEND == 10 && ITEMTYPE_EUDEMON_EGG == 80000 && ITEMTYPE_EUDEMON == 70000, "");
static_assert(ITEMPOSITION_MOUNT == 9, "");
static_assert(actionGetMoney == 53, "");
static_assert(MSGMAPITEM_PICK == 3 && EXCLUDE_SELF == false, "");
static_assert(ITEMDATA_OWNERID == 2 && ITEMDATA_PLAYERID == 3 && ITEMDATA_POSITION == 7 && ITEMDATA_AMOUNTLIMIT == 5 && ITEMDATA_IDENT == 6, "");
static_assert(CELLS_PER_VIEW == 18, "");
static_assert(_TRADE_OPEN == 3 && _TRADE_MONEYALL == 8 && _TRADE_OK == 10 && _TRADE_EMONEYALL == 12, "");
static_assert(ITEMINFO_TRADE == 2, "");
static_assert(ITEMPOSITION_STORAGE == 201 && ITEMPOSITION_AUCTION_STORAGE == 207, "");
static_assert(AUCTION_CHIP == 720000 && PACKAGE_AUCTION_LIMIT == 5, "");
static_assert(EUDEMONDATA_ORI_OWNER_NAME == 2 && _MAX_NAMESIZE == 16, "");
static_assert(TYPE_SHOOTINGSTAR == 1088001 && TYPE_DIVOICEITEM == 1088002, "");
static_assert(CHANCE_MAKEHOLE == 300, "");
static_assert(GEM_HOLE == 255, "");
static_assert(ITEMDATA_REQ_LEVEL == 104, "");
static_assert(ITEMTYPE_equipment == 21 && ITEMTYPE_shield == 5 && ITEMTYPE_armor == 17 && ITEMTYPE_helmet == 15, "");
static_assert(ITEMTYPE_kind30 == 30, "");
static_assert(OBJ_NPC == 0x100040, "");
static_assert(STATUS_HIDDEN == 14, "");
static_assert(_ROLE_MINE_NPC == 31, "");
static_assert(NPCDATA_TYPE == 4 && NPCDATA_DATA0 == 20, "");
static_assert(INTERACT_MINE == 28, "");
static_assert(ITEMINFO_ADDITEM == 1 && ITEMINFO_UPDATE == 3, "");
static_assert(CARD_FEE_POINT == 0xBE6E0 && CARD_FEE_POINT2 == 0xBE6E1, "");
static_assert(NAMEACT_USER_LOSTITEM_AMOUNT == 226, "");
static_assert(_DATAARRAY_EQUIPMENT_UNLOCK_END == 228, "");
static_assert(ITEMINFO_UPDATE == 3 && ITEMINFO_QUERY_NULOCK_ITEM == 10, "");
static_assert(_USERATTRIB_EMONEY == 46 && _USERATTRIB_TOKEN_EMONEY == 64 && _USERATTRIB_MAXMANA == 3, "");
static_assert(ITEMTYPE_weapon == 1 && ITEMTYPE_equipment == 21 && ITEMTYPE_kind47 == 47, "");
static_assert(ELOCKSTATUS_NONE == 0 && ELOCKSTATUS_UNLOCKING == 2, "");
static_assert(CELLS_PER_VIEW == 18 && OBJ_USER == 0x100001 && OBJ_MONSTER == 0x100002, "");

static_assert(ITEMDATA_TYPE == 1 && ITEMDATA_AMOUNT == 4 && ITEMDATA_AMOUNTLIMIT == 5 && ITEMDATA_IDENT == 6 && ITEMDATA_GEM1 == 8
		&& ITEMDATA_ADDITION == 12, "");
static_assert(ITEMDATA_EUDEMON_ATTACK1 == 17 && ITEMDATA_EUDEMON_ATTACK2 == 18 && ITEMDATA_EUDEMON_ATTACK3 == 19
		&& ITEMDATA_EUDEMON_ATTACK4 == 20, "");
static_assert(ITEMTYPEDATA_REQ_LEVEL == 4 && ITEMTYPEDATA_AMOUNT_LIMIT == 22, "");
static_assert(ITEMTYPE_finery == 0 && ITEMTYPE_weapon == 1 && ITEMTYPE_shield == 5 && ITEMTYPE_helmet == 15 && ITEMTYPE_necklace == 16
		&& ITEMTYPE_armor == 17 && ITEMTYPE_bangle == 19 && ITEMTYPE_shoes == 20 && ITEMTYPE_equipment == 21 && ITEMTYPE_kind47 == 47, "");
static_assert(ITEMINFO_UPDATE == 3 && ITEMINFO_FORGE_UPDATE == 6, "");
static_assert(_TXTATR_GM == 2011 && _TXT_NORMAL == 0, "");
static_assert(GEM_NONE == 0 && GEM_HOLE == 255, "");
static_assert(TIME_MINUTE == 2, "");
static_assert(EFFECT_EquipAddition12 == 2 && EFFECT_EquipAddition1 == 3 && EFFECT_EquipAddition9 == 1, "");

TEST_CLASS(MapGroupUserItemTests)
{
public:
	TEST_METHOD(TwelvePositionsBeforeTheEnd)
	{
		Assert::AreEqual(12, ITEMPOSITION_EQUIPEND - ITEMPOSITION_EQUIPBEGIN);
		Assert::AreEqual(ITEMPOSITION_MANTLE + 1, ITEMPOSITION_EQUIPEND - 1);
	}
};
