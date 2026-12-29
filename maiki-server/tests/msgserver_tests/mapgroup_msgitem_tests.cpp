#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <type_traits>
#include "CppUnitTest.h"

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif
#include "MapGroup.h"
#include "AllMsg.h"
#include "MsgItemInfo.h"
#include "MsgItemInfoEx.h"
#include "MsgDataArray.h"
#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

static_assert(sizeof(void*) == 4, "");
static_assert(_MSG_ITEMINFO == 1008 && _MSG_ITEMINFOEX == 1108 && _MSG_DATAARRAY == 2036, "");

static_assert(ITEMINFO_ADDITEM == 1 && ITEMINFO_TRADE == 2 && ITEMINFO_UPDATE == 3 && ITEMINFO_OTHERPLAYER_EQUIPMENT == 4 && ITEMINFO_AUCTION == 5, "");
static_assert(ITEMINFO_FORGE_UPDATE == 6 && ITEMINFO_QUERY_OTHER == 7 && ITEMINFO_QUERY_IDCARD == 8 && ITEMINFO_QUERY_NULOCK_ITEM == 10, "");
static_assert(ITEMINFOEX_BOOTH == 1 && ITEMINFOEX_EQUIPMENT == 2 && ITEMINFOEX_BOOTH_EMONEY == 3 && ITEMINFOEX_BOOTH_REMOTE == 4 && ITEMINFOEX_BOOTH_REMOTE_EMONEY == 5, "");
static_assert(_DATAARRAY_ACTION_UPGRADE_QUALITY == 2 && _DATAARRAY_ACTION_UPGRADE_SUPERADDITION == 3 && _DATAARRAY_ACTION_UPGRADE_EQUIPLEVEL == 4
		&& _DATAARRAY_ACTION_EMBEDGEM == 5 && _DATAARRAY_ACTION_UPGRADE_ADVANCEDADDITION == 6 && _DATAARRAY_ACTION_EMBEDGEM2 == 76
		&& _DATAARRAY_ACTION_BACKOUTGEM == 77 && _DATAARRAY_BEGTRADE_POST == 96 && _DATAARRAY_BEGTRADE_SELL == 98, "");
static_assert(_DATAARRAY_HUNGGAME_BALANCE == 0x4B && _DATAARRAY_SENDFLOWER_INFO == 0x6A && _DATAARRAY_RECEIVEFLOWER_INFO == 0x6B && _DATAARRAY_QUERY_FLOWER_SORT == 0x6C
		&& _DATAARRAY_FLOWER_SORT == 0x6D && _DATAARRAY_TUTOR_SHARE_BATTLE == 0xC7 && _DATAARRAY_TEAM_XP_SHARE_DEF == 0xC8 && _DATAARRAY_TEAM_FAMILY_SHARE_BATTLE == 0xCA
		&& _DATAARRAY_TOTEM_REG_EUDEMON == 0xCB && _DATAARRAY_TOTEM_BATTLE_SYNCHRO == 0xCD && _DATAARRAY_REMOVE_EUDGHOSTCONTRACT == 0xCE
		&& _DATAARRAY_FAMILY_MAPID_SYNCHRO == 0xCF && _DATAARRAY_USER_MOUNT == 0xD1 && _DATAARRAY_NOBILITY_RANK_DONATION == 0xD3 && _DATAARRAY_SYN_TOTEM_INFO == 0xD4
		&& _DATAARRAY_DONATION_MARKET == 0xD7 && _DATAARRAY_GAIN_BITE_PRIZE == 0xD8 && _DATAARRAY_QUERY_FRIEND_SHARE_EXP == 0xD9 && _DATAARRAY_QUERY_OTHER_TEAM_INFO == 0xDA
		&& _DATAARRAY_SUPERIOR_SORT == 0xDC && _DATAARRAY_SUPERIOR_SORT_BROADCHAST == 0xDD && _DATAARRAY_USER_LOGIN_TIME_IP == 0xDF && _DATAARRAY_PortalControlData == 0xE2
		&& _DATAARRAY_EUDEMON_TALENT == 0xE3 && _DATAARRAY_EQUIPMENT_UNLOCK_END == 0xE4 && _DATAARRAY_GiveBackResult == 0xE8 && _DATAARRAY_SUB_USER_ONLINE_STATUS == 0xEB
		&& _DATAARRAY_SUB_USER_LEVEL == 0xEC, "");

static_assert(std::is_same<decltype(((CMsgItemInfo*)0)->Create((CItem*)0, 0, (OBJID)0, 0)), BOOL>::value, "");
static_assert(std::is_same<decltype(((CMsgItemInfoEx*)0)->Create((CItem*)0, (OBJID)0, 0, 0)), BOOL>::value, "");
static_assert(std::is_same<decltype(((CMsgDataArray*)0)->Create(0, 0, (long*)0)), BOOL>::value, "");
static_assert(std::is_same<decltype(((CMsgDataArray*)0)->Create(0, 0, (unsigned long*)0)), bool>::value, "");
static_assert(std::is_same<decltype(((CMsgDataArray*)0)->Create(0, 0, (unsigned short*)0)), BOOL>::value, "");
static_assert(std::is_same<decltype(((CMsgDataArray*)0)->Create(0, 0, (unsigned __int64*)0)), BOOL>::value, "");
static_assert(std::is_same<decltype(((CMsgDataArray*)0)->CreateHead(0)), BOOL>::value && std::is_same<decltype(((CMsgDataArray*)0)->AppendData(0, (long*)0)), bool>::value, "");

#ifdef	NDEBUG
typedef CMsgItemInfo::MSG_Info ITEMINFO_INFO;
typedef CMsgItemInfoEx::MSG_Info ITEMINFOEX_INFO;
typedef CMsgDataArray::MSG_Info DATAARRAY_INFO;
static_assert(offsetof(ITEMINFO_INFO, idUser) + 4 == 0x04 && offsetof(ITEMINFO_INFO, id) + 4 == 0x08 && offsetof(ITEMINFO_INFO, dwType) + 4 == 0x0C
		&& offsetof(ITEMINFO_INFO, usAmount) + 4 == 0x10 && offsetof(ITEMINFO_INFO, usAmountLimit) + 4 == 0x12, "");
static_assert(offsetof(ITEMINFO_INFO, ucAction) + 4 == 0x14 && offsetof(ITEMINFO_INFO, ucIdent) + 4 == 0x15 && offsetof(ITEMINFO_INFO, ucPosition) + 4 == 0x16
		&& offsetof(ITEMINFO_INFO, ucGem1) + 4 == 0x17 && offsetof(ITEMINFO_INFO, ucMagic3) + 4 == 0x1B && offsetof(ITEMINFO_INFO, nData) + 4 == 0x1C, "");
static_assert(offsetof(ITEMINFO_INFO, dwLocked) + 4 == 0x20 && offsetof(ITEMINFO_INFO, dwWarGhostExp) + 4 == 0x24 && offsetof(ITEMINFO_INFO, dwGemAtkType) + 4 == 0x28 && offsetof(ITEMINFO_INFO, dwAvailabeTime) + 4 == 0x2C
		&& offsetof(ITEMINFO_INFO, ucEudemonAttack1) + 4 == 0x30 && offsetof(ITEMINFO_INFO, ucSpecialEffect) + 4 == 0x34 && offsetof(ITEMINFO_INFO, ucMonopoly) + 4 == 0x35 && offsetof(ITEMINFO_INFO, ucFlag) + 4 == 0x36 && offsetof(ITEMINFO_INFO, szBuf) + 4 == 0x37
		&& sizeof(ITEMINFO_INFO) == 0x34 && 0x400 - sizeof(ITEMINFO_INFO) + 1 == 0x3CD, "");
static_assert(offsetof(ITEMINFOEX_INFO, id) + 4 == 0x04 && offsetof(ITEMINFOEX_INFO, idOwner) + 4 == 0x08 && offsetof(ITEMINFOEX_INFO, dwPrice) + 4 == 0x0C
		&& offsetof(ITEMINFOEX_INFO, dwType) + 4 == 0x10 && offsetof(ITEMINFOEX_INFO, usAmount) + 4 == 0x14 && offsetof(ITEMINFOEX_INFO, ucAction) + 4 == 0x18, "");
static_assert(offsetof(ITEMINFOEX_INFO, ucPosition) + 4 == 0x1A && offsetof(ITEMINFOEX_INFO, ucMagic3) + 4 == 0x1F && offsetof(ITEMINFOEX_INFO, nData) + 4 == 0x20
		&& offsetof(ITEMINFOEX_INFO, dwLocked) + 4 == 0x24 && offsetof(ITEMINFOEX_INFO, dwWarGhostExp) + 4 == 0x28 && offsetof(ITEMINFOEX_INFO, dwAvailabeTime) + 4 == 0x30, "");
static_assert(offsetof(ITEMINFOEX_INFO, ucEudemonAttack1) + 4 == 0x34 && offsetof(ITEMINFOEX_INFO, ucSpecialEffect) + 4 == 0x38 && offsetof(ITEMINFOEX_INFO, ucMonopoly) + 4 == 0x39
		&& offsetof(ITEMINFOEX_INFO, szBuf) + 4 == 0x3A && sizeof(ITEMINFOEX_INFO) - 1 == 0x37 && MAX_PACKETSIZE - sizeof(ITEMINFOEX_INFO) + 1 == 0x3C9, "");
static_assert(offsetof(DATAARRAY_INFO, ucAction) + 4 == 0x04 && offsetof(DATAARRAY_INFO, ucAmount) + 4 == 0x05 && offsetof(DATAARRAY_INFO, ucChar) + 4 == 0x08
		&& offsetof(DATAARRAY_INFO, dwLong) + 4 == 0x08 && sizeof(DATAARRAY_INFO) == 8, "");
static_assert(offsetof(CMsgItemInfo, m_pInfo) == 0x41C && offsetof(CMsgItemInfo, m_StrPacker) == 0x420 && sizeof(CMsgItemInfo) == 0x42C, "");
static_assert(offsetof(CMsgItemInfoEx, m_pInfo) == 0x41C && offsetof(CMsgItemInfoEx, m_StrPacker) == 0x420 && sizeof(CMsgItemInfoEx) == 0x42C, "");
static_assert(offsetof(CMsgDataArray, m_pInfo) == 0x41C && sizeof(CMsgDataArray) == 0x420, "");
#endif
