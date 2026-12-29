#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <type_traits>
#include "CppUnitTest.h"

#include "MapGroup.h"
#include "MsgAction.h"

static_assert(std::is_same<decltype(&CMsgAction::CreateA), BOOL (CMsgAction::*)(OBJID, DWORD, DWORD, USHORT, USHORT)>::value, "");
static_assert(std::is_same<decltype(&CMsgAction::CreateD), BOOL (CMsgAction::*)(OBJID, OBJID, DWORD, USHORT)>::value, "");
static_assert(std::is_same<decltype(((CMsgAction*)0)->CreateA(1, 0, 2, actionCallUpSpellOwner)), BOOL>::value, "");
static_assert(_MSG_ACTION == 1010, "");

static_assert(actionQueryAIPlayer == 153 && actionCheckClientBody == 160 && actionPromoteMessage == 170, "");
static_assert(actionBoothBusinessApply == 181 && actionBoothFetchDeposit == 185 && actionBoothQueryDeposit == 187, "");
static_assert(actionQueryPwdState == 111 && actionQueryCard == 112 && actionGetFamilyAttr == 307 && actionAdultAccountType == 329, "");
static_assert(actionEudemonPrize == 300 && actionDynaSortPay == 308 && actionSnoopSynApply == 322 && actionSnoopSynQuery == 323, "");
static_assert(actionTeacherRequest == 79 && actionCallUpSpellTarget == 221 && actionEudForgetTalent == 317 && actionQueryCharmSort == 108, "");
static_assert(actionBoardList == 251 && actionBoardMyList == 252 && actionBoardListAt == 253 && actionProtectPrize == 325 && actionQueryProtectState == 326, "");
