#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <assert.h>
#include <stddef.h>
#include <time.h>
#include <vector>
#include <list>
#include <map>
#include <string>

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#include "AllMsg.h"
#include "MapGroup.h"
#include "MapGroupKernel.h"
#include "I_Role.h"
#undef	private
#undef	protected

vector<CMapGroup>	CMapGroup::m_setMapGroup;

static_assert(offsetof(CNetMsg, m_unMsgType) == 0x04 && offsetof(CNetMsg, m_unMsgSize) == 0x08 && offsetof(CNetMsg, m_bufMsg) == 0x0C, "");
static_assert(offsetof(CNetMsg, m_idProcess) == 0x40C && offsetof(CNetMsg, m_idSocket) == 0x410 && offsetof(CNetMsg, m_idNpc) == 0x414, "");
static_assert(offsetof(CNetMsg, m_nTransData) == 0x418 && sizeof(CNetMsg) == 0x41C && sizeof(SOCKET_ID) == 2, "");

static_assert(offsetof(CMsgAction, m_pInfo) == 0x41C && sizeof(CMsgAction) == 0x420, "");
static_assert(sizeof(CMsgTick) == 0x420 && sizeof(CMsgUserAttrib) == 0x420 && sizeof(CMsgWeather) == 0x420, "");
static_assert(sizeof(CMsgWalkEx) == 0x420 && sizeof(CMsgMapInfo) == 0x420, "");
static_assert(sizeof(CMsgTalk) == 0x42C && sizeof(CMsgUserInfo) == 0x42C && sizeof(CMsgPlayer) == 0x42C && sizeof(CMsgName) == 0x42C, "");
static_assert(offsetof(CMsgTalk, m_StrPacker) == 0x420 && offsetof(CMsgUserInfo, m_StrPacker) == 0x420 && offsetof(CMsgPlayer, m_StrPacker) == 0x420 && offsetof(CMsgName, m_StrPacker) == 0x420, "");

static_assert(sizeof(CMapGroupKernel) == 0x18, "");
static_assert(offsetof(CMapGroupKernel, m_idProcess) == 0x08 && offsetof(CMapGroupKernel, m_pDb) == 0x0C && offsetof(CMapGroupKernel, m_pMemDb) == 0x10 && offsetof(CMapGroupKernel, m_pMsgPort) == 0x14, "");
static_assert(sizeof(CMapGroup) == 0xA0, "");
static_assert(offsetof(CMapGroup, m_idProcess) == 0x1C && offsetof(CMapGroup, m_pSocket) == 0x20 && offsetof(CMapGroup, m_pMsgPort) == 0x28, "");

static_assert(offsetof(CMsgAction::MSG_Info, idUser) == 4 && offsetof(CMsgAction::MSG_Info, unPosX) == 8 && offsetof(CMsgAction::MSG_Info, unPosY) == 0x0A && offsetof(CMsgAction::MSG_Info, unDir) == 0x0C, "");
static_assert(offsetof(CMsgAction::MSG_Info, dwData) == 0x10 && offsetof(CMsgAction::MSG_Info, usTargetPosY) == 0x12 && offsetof(CMsgAction::MSG_Info, usAction) == 0x14 && sizeof(CMsgAction::MSG_Info) + 4 == 28, "");
static_assert(offsetof(CMsgWalkEx::MSG_Info, idUser) == 4 && offsetof(CMsgWalkEx::MSG_Info, usPosX) == 8 && offsetof(CMsgWalkEx::MSG_Info, usPosY) == 0x0A && offsetof(CMsgWalkEx::MSG_Info, ucDir) == 0x0C && offsetof(CMsgWalkEx::MSG_Info, ucMode) == 0x0D && sizeof(CMsgWalkEx::MSG_Info) + 4 == 20, "");
static_assert(offsetof(CMsgUserInfo::MSG_Info, dwMoney) == 0x0C && offsetof(CMsgUserInfo::MSG_Info, dwEmoney) == 0x10 && offsetof(CMsgUserInfo::MSG_Info, i64Exp) == 0x14 && offsetof(CMsgUserInfo::MSG_Info, nTutorExp) == 0x1C, "");
static_assert(offsetof(CMsgUserInfo::MSG_Info, nPotential) == 0x24 && offsetof(CMsgUserInfo::MSG_Info, usForce) == 0x28 && offsetof(CMsgUserInfo::MSG_Info, usMana) == 0x3A && offsetof(CMsgUserInfo::MSG_Info, dwSoulValue) == 0x3C && offsetof(CMsgUserInfo::MSG_Info, dwMaxSoulValue) == 0x40 && offsetof(CMsgUserInfo::MSG_Info, sPk) == 0x44, "");
static_assert(offsetof(CMsgUserInfo::MSG_Info, ucLevel) == 0x46 && offsetof(CMsgUserInfo::MSG_Info, ucNobilityRank) == 0x4D && offsetof(CMsgUserInfo::MSG_Info, usMaxEudemon) == 0x4E && offsetof(CMsgUserInfo::MSG_Info, dwExploit) == 0x50, "");
static_assert(offsetof(CMsgUserInfo::MSG_Info, dwBonusPoint) == 0x54 && offsetof(CMsgUserInfo::MSG_Info, ucEudBroodPackSize) == 0x58 && offsetof(CMsgUserInfo::MSG_Info, ucWingLev) == 0x59 && offsetof(CMsgUserInfo::MSG_Info, usReserved5A) == 0x5A && offsetof(CMsgUserInfo::MSG_Info, usDisableFlag) == 0x5C && offsetof(CMsgUserInfo::MSG_Info, i64TaskSet) == 0x60, "");
static_assert(offsetof(CMsgUserInfo::MSG_Info, dwVipLevel) == 0x88 && offsetof(CMsgUserInfo::MSG_Info, dwWood) == 0x8C && offsetof(CMsgUserInfo::MSG_Info, dwBusiness) == 0x90 && offsetof(CMsgUserInfo::MSG_Info, dwEmoney2) == 0x94 && offsetof(CMsgUserInfo::MSG_Info, szBuf) == 0x98 && sizeof(CMsgUserInfo::MSG_Info) - 1 == 0x9B, "");
static_assert(offsetof(CMsgPlayer::MSG_Info, dwStatus) == 8 && offsetof(CMsgPlayer::MSG_Info, usStatuaryFrame) == 0x0A && offsetof(CMsgPlayer::MSG_Info, dwSynID_Rank) == 0x18 && offsetof(CMsgPlayer::MSG_Info, dwArmorType) == 0x1C, "");
static_assert(offsetof(CMsgPlayer::MSG_Info, dwMantleType) == 0x24 && offsetof(CMsgPlayer::MSG_Info, dwMountType) == 0x28 && offsetof(CMsgPlayer::MSG_Info, usPosX) == 0x2C && offsetof(CMsgPlayer::MSG_Info, usHair) == 0x30, "");
static_assert(offsetof(CMsgPlayer::MSG_Info, ucDir) == 0x34 && offsetof(CMsgPlayer::MSG_Info, ucPose) == 0x35 && offsetof(CMsgPlayer::MSG_Info, ucLevel) == 0x36 && offsetof(CMsgPlayer::MSG_Info, ucProfession) == 0x37, "");
static_assert(offsetof(CMsgPlayer::MSG_Info, ucActionSpeed) == 0x38 && offsetof(CMsgPlayer::MSG_Info, idMonsterType) == 0x38 && offsetof(CMsgPlayer::MSG_Info, ucNobilityRank) == 0x3B && offsetof(CMsgPlayer::MSG_Info, ucData) == 0x3C, "");
static_assert(offsetof(CMsgPlayer::MSG_Info, ucTeamStatus) == 0x3D && offsetof(CMsgPlayer::MSG_Info, ucFlowerRank) == 0x3F && offsetof(CMsgPlayer::MSG_Info, ucSynMemberTitle) == 0x43 && offsetof(CMsgPlayer::MSG_Info, dwBusinessType) == 0x44, "");
static_assert(offsetof(CMsgPlayer::MSG_Info, idFamily) == 0x48 && offsetof(CMsgPlayer::MSG_Info, usFamilyRank) == 0x4C && offsetof(CMsgPlayer::MSG_Info, usSynRankFlag) == 0x4E && offsetof(CMsgPlayer::MSG_Info, usCoach) == 0x50, "");
static_assert(offsetof(CMsgPlayer::MSG_Info, ucWingLev) == 0x52 && offsetof(CMsgPlayer::MSG_Info, szBuf) == 0x53 && sizeof(CMsgPlayer::MSG_Info) - 1 == 0x53, "");
static_assert(offsetof(CMsgTalk::MSG_Info, unTxtAttribute) == 4 && offsetof(CMsgTalk::MSG_Info, unTxtStyle) == 6 && offsetof(CMsgTalk::MSG_Info, dwTime) == 8 && offsetof(CMsgTalk::MSG_Info, dwItem) == 0x0C && offsetof(CMsgTalk::MSG_Info, dwData) == 0x10 && offsetof(CMsgTalk::MSG_Info, szBuf) + 4 == 0x18 && sizeof(CMsgTalk::MSG_Info) - 1 + 4 == 0x1B, "");
static_assert(offsetof(CMsgUserAttrib::MSG_Info, dwAttributeNum) == 4 && offsetof(CMsgUserAttrib::MSG_Info, setUserAttrib) == 8 && sizeof(UserAttribStruct) == 8, "");
static_assert(offsetof(CMsgMapInfo::MSG_Info, idDoc) == 4 && offsetof(CMsgMapInfo::MSG_Info, dwType) == 8 && sizeof(CMsgMapInfo::MSG_Info) + 4 == 16, "");
static_assert(offsetof(CMsgWeather::MSG_Info, nIntensity) == 4 && offsetof(CMsgWeather::MSG_Info, nDir) == 8 && offsetof(CMsgWeather::MSG_Info, dwColor) == 0x0C && offsetof(CMsgWeather::MSG_Info, ucData) == 0x10 && sizeof(CMsgWeather::MSG_Info) + 4 == 24, "");
static_assert(offsetof(CMsgTick::MSG_Info, dwData) == 4 && offsetof(CMsgTick::MSG_Info, dwChkData) == 8 && sizeof(CMsgTick::MSG_Info) + 4 == 16, "");
static_assert(offsetof(CMsgTrade::MSG_Info, id) == 0 && offsetof(CMsgTrade::MSG_Info, nData) == 0 && offsetof(CMsgTrade::MSG_Info, usAction) == 4 && sizeof(CMsgTrade::MSG_Info) + 4 == 12 && sizeof(CMsgTrade) == 0x420 && offsetof(CMsgTrade, m_pInfo) == 0x41C, "");
static_assert(offsetof(CMsgName::MSG_Info, dwData) == 0 && offsetof(CMsgName::MSG_Info, usPosY) == 2 && offsetof(CMsgName::MSG_Info, usType) + 4 == 8 && offsetof(CMsgName::MSG_Info, szBuf) + 4 == 0x0A && sizeof(CMsgName::MSG_Info) - 1 + 4 == 0x0B, "");
static_assert(_MSG_ACTION == 1010 && _MSG_WALKEX == 3005 && _MSG_USERINFO == 1006 && _MSG_PLAYER == 1014 && _MSG_TALK == 1004, "");
static_assert(_MSG_USERATTRIB == 1017 && _MSG_MAPINFO == 1110 && _MSG_WEATHER == 1016 && _MSG_TICK == 1012 && _MSG_NAME == 1015, "");
#endif
