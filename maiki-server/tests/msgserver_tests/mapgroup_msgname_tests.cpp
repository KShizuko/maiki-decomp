#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include "CppUnitTest.h"

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif
#include "MapGroup.h"
#include "AllMsg.h"
#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

static_assert(sizeof(void*) == 4, "");
static_assert(_MSG_NAME == 1015, "");

static_assert(NAMEACT_MEMBERLIST == 11 && NAMEACT_QUERY_WANTED == 13 && NAMEACT_QUERY_POLICEWANTED == 14 && NAMEACT_QUERY_MATE == 16, "");
static_assert(NAMEACT_ADDDICE_PLAYER == 17 && NAMEACT_DELDICE_PLAYER == 18 && NAMEACT_CHANGE_EUDEMON_NAME == 24, "");
static_assert(NAMEACT_MAGIC_PIGEON == 28 && NAMEACT_BILLBOARD == 29, "");
static_assert(NAMEACT_FIREWORKS == 1 && NAMEACT_QUERY_NPC == 7 && NAMEACT_MEMBERLIST_SPECIFYSYN == 21, "");
static_assert(NAMEACT_QUERY_PLAYER_INFO_EX == 30 && NAMEACT_OPEN_ELOCK == 31 && NAMEACT_QUERY_SYN_PROFFER_SORT == 106, "");
static_assert(NAMEACT_SYN_QUERYMAXRANKMEMBER == 108 && NAMEACT_QUERY_SYNMEMBER_EMPLOYTIME == 109 && NAMEACT_SYN_SNOOP_BY_NAME == 110 && NAMEACT_SYN_SNOOP_BY_ID == 111, "");
static_assert(NAMEACT_QUERY_HENCHMAN_LIMIT == 114 && NAMEACT_QUERYHENCHMANINFO == 115 && NAMEACT_SYN_RANK_INFO == 118 && NAMEACT_QUERY_SYN_OFFICER_LIST == 129, "");
static_assert(NAMEACT_QUERY_SYN_RELATION == 132 && NAMEACT_QUERY_SYN_ANNOUNCE == 133 && NAMEACT_QUERY_SYN_TENET == 134, "");
static_assert(NAMEACT_CASTLE_RENAME == 143 && NAMEACT_CASTLE_BUILD == 146 && NAMEACT_GET_INTERVAL_SEC_TO_ZERO == 149, "");
static_assert(NAMEACT_COACH == 150 && NAMEACT_SYN_COACH == 151 && NAMEACT_QUERY_SYN_COACH_MEMBERLIST == 152, "");
static_assert(NAMEACT_COACH_SUCC_TOSELF == 156 && NAMEACT_COACH_SUCC_TOTARGET == 157 && NAMEACT_COACH_SUCC == 158, "");
static_assert(NAMEACT_QUERY_NOBILITY == 163 && NAMEACT_QUERY_DONATION_MARKET == 165 && NAMEACT_CHECKOUT_ALL_CARD == 169, "");
static_assert(NAMEACT_REMOTE_BOOTH_NONE == 123 && NAMEACT_REMOTE_BOOTH_REMAIN_TIME == 124 && NAMEACT_REMOTE_BOOTH_OWNER_NAME == 125 && NAMEACT_REMOTE_BOOTH_REG_SUCC == 126, "");
static_assert(NAMEACT_SYNWAR_ALLY_SYNNAME == 170 && NAMEACT_SYNWAR_ENEMY_SYNNAME == 171 && NAMEACT_QUERY_SYNLEADER_BATTLELEV == 177 && NAMEACT_DETACH_BITE_STATUS == 178, "");
static_assert(NAMEACT_SYNWAR_NPC_BROOD == 200 && NAMEACT_GODTRANSLATE_STATUS == 216 && NAMEACT_DISABLE_FLAG_2 == 219 && NAMEACT_QUERYSYN_RANK_NUMBER == 230 && NAMEACT_QUERY_SYN_OFFICER_LIST2 == 231, "");
static_assert(NAMEACT_APPLY_BUSINESS_FIRST_LOGIN == 238 && NAMEACT_CANCEL_BUSINESS == 239 && NAMEACT_BUSINESS_BIND_SUCC == 240 && NAMEACT_CHANGE_EUDEMON_NAME_REFUSE == 241, "");
static_assert(NAMEACT_NEWTRAIN_USER_LIST == 242 && NAMEACT_NEWTRAIN_RESET_POS == 243 && NAMEACT_NEWTRAIN_PASS_TO == 244 && NAMEACT_NEWTRAIN_PROC_TRAIN == 245, "");
static_assert(NAMEACT_NEWTRAIN_ENTER == 246 && NAMEACT_NEWTRAIN_LEAVE == 247 && NAMEACT_NEWTRAIN_STOP_TRAIN == 250 && NAMEACT_NEWTRAIN_CANCEL_ENTER == 251, "");
static_assert(NAMEACT_GODTRANSLATE_FLYTO == 211 && NAMEACT_GODTRANSLATE_FLYBACK == 212 && NAMEACT_GODTRANSLATE_CANCEL == 213, "");
static_assert(NAMEACT_QUERY_SHORTCUT_KET == 214 && NAMEACT_SET_SHORTCUT_KEY == 215 && NAMEACT_BUY_SKILL_UPLEVTIME == 248, "");
static_assert(NAMEACT_PASSWORD_CARD == 51 && NAMEACT_PASSWORD_CARD_QUERY == 53 && NAMEACT_USE_BITE_MAGIC == 136 && NAMEACT_NOBILITY_ACTION == 166, "");
static_assert(_USERATTRIB_COACH == 56 && _USERATTRIB_COACH_TIME == 57 && _USERATTRIB_COACH_DEED == 58, "");

static_assert(sizeof(static_cast<BOOL (CMsgName::*)(int, const char*, DWORD)>(&CMsgName::Create)) > 0, "");
static_assert(sizeof(static_cast<BOOL (CMsgName::*)(int, const char*, USHORT, USHORT)>(&CMsgName::Create)) > 0, "");
static_assert(sizeof(static_cast<BOOL (CMsgName::*)(int, DWORD)>(&CMsgName::CreateHead)) > 0, "");
static_assert(sizeof(static_cast<bool (CMsgName::*)(int, USHORT, USHORT)>(&CMsgName::CreateHead)) > 0, "");
static_assert(sizeof(static_cast<BOOL (CMsgName::*)(const char*)>(&CMsgName::AppendStr)) > 0, "");
static_assert(sizeof(static_cast<BOOL (CMsgName::*)(const char*, DWORD)>(&CMsgName::AppendStr)) > 0, "");
static_assert(sizeof(static_cast<BOOL (CMsgName::*)(const char*, USHORT)>(&CMsgName::AppendStrWord)) > 0, "");
static_assert(sizeof(static_cast<bool (CMsgName::*)(int, OBJID)>(&CMsgName::CreateForSynInfo)) > 0, "");
static_assert(sizeof(static_cast<bool (CMsgName::*)(int, std::vector<OBJID>&)>(&CMsgName::CreateForSynInfoList)) > 0, "");
static_assert(sizeof(static_cast<void (CMsgName::*)()>(&CMsgName::ProcessChangeEudemonName)) > 0, "");

#ifdef	NDEBUG
static_assert(offsetof(CMsgName::MSG_Info, dwData) == 0 && offsetof(CMsgName::MSG_Info, usPosX) == 0 && offsetof(CMsgName::MSG_Info, usPosY) == 2
	&& offsetof(CMsgName::MSG_Info, usType) == 4 && sizeof(((CMsgName::MSG_Info*)0)->usType) == 2 && offsetof(CMsgName::MSG_Info, szBuf) == 6 && sizeof(CMsgName::MSG_Info) - 1 == 7, "");
static_assert(sizeof(CMsgName) == 0x42C && offsetof(CMsgName, m_StrPacker) == 0x420, "");
#endif
