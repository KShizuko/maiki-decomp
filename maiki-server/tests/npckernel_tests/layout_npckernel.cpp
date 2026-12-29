#include <windows.h>
#include <stddef.h>
#include <map>
#include <vector>
#include "define.h"
#include "basefunc.h"

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#include "GameObj.h"
#include "NetMsg.h"
#include "ItemType.h"
#include "Item.h"
#include "ItemPack.h"
#include "Team.h"
#include "Body.h"
#include "Sense.h"
#include "RoleFight.h"
#include "RoleMove.h"
#include "NpcGenerator.h"
#include "DynaNpcGen.h"
#include "AgentData.h"
#include "eng_rc.h"
#include "GameLogicFunc.h"
#include "MsgWalk.h"
#include "Npc.h"
#include "User.h"
#include "Agent.h"
#include "NpcManager.h"
#include "UserManager.h"
#include "SynManager.h"
#include "GameBlock.h"
#include "GameMap.h"
#include "MapManager.h"
#include "MagicType.h"
#include "Global.h"
#include "NpcWorld.h"
#include "AllMsg.h"
#undef	private
#undef	protected

static_assert(offsetof(CGameObj, m_nObjType) == 0x04, "");
static_assert(sizeof(CGameObj) == 0x08, "");
static_assert(offsetof(CNetMsg, m_unMsgType) == 0x04, "");
static_assert(offsetof(CNetMsg, m_unMsgSize) == 0x08, "");
static_assert(offsetof(CNetMsg, m_bufMsg) == 0x0C, "");
static_assert(offsetof(CNetMsg, m_idNpc) == 0x40C, "");
static_assert(sizeof(CNetMsg) == 0x410, "");
static_assert(offsetof(EFFECT_SET, setBit) == 0x00, "");
static_assert(sizeof(EFFECT_SET) == 0x10, "");
static_assert(offsetof(CItemType, m_setType) == 0x04, "");
static_assert(sizeof(CItemType) == 0x08, "");
static_assert(offsetof(CItemTypeData, m_pRecord) == 0x04, "");
static_assert(offsetof(CItemTypeData, m_idKey) == 0x08, "");
static_assert(sizeof(CItemTypeData) == 0x0C, "");
static_assert(offsetof(CItem, m_info) == 0x08, "");
static_assert(offsetof(CItem, m_pType) == 0x4C, "");
static_assert(sizeof(CItem) == 0x50, "");
static_assert(offsetof(CItemPack, m_setEquip) == 0x04, "");
static_assert(offsetof(CItemPack, m_setItem) == 0x10, "");
static_assert(sizeof(CItemPack) == 0x14, "");
static_assert(offsetof(CTeam, m_setMember) == 0x04, "");
static_assert(offsetof(CTeam, m_pOwner) == 0x10, "");
static_assert(offsetof(CTeam, m_fClosed) == 0x14, "");
static_assert(sizeof(CTeam) == 0x18, "");
static_assert(offsetof(TeamMemberInfo, id) == 0x10, "");
static_assert(offsetof(TeamMemberInfo, usHp) == 0x1A, "");
static_assert(sizeof(TeamMemberInfo) == 0x1C, "");
static_assert(offsetof(CBody, m_pOwner) == 0x04, "");
static_assert(sizeof(CBody) == 0x08, "");
static_assert(offsetof(CSense, m_pOwner) == 0x04, "");
static_assert(offsetof(CSense, m_tLook) == 0x08, "");
static_assert(sizeof(CSense) == 0x10, "");
static_assert(offsetof(CRoleFight, m_pOwner) == 0x04, "");
static_assert(offsetof(CRoleFight, m_idAttackMe) == 0x08, "");
static_assert(offsetof(CRoleFight, m_pTarget) == 0x0C, "");
static_assert(offsetof(CRoleFight, m_tAttackDelay) == 0x18, "");
static_assert(offsetof(CRoleFight, m_tFight) == 0x20, "");
static_assert(sizeof(CRoleFight) == 0x28, "");
static_assert(offsetof(CRoleMove, m_pOwner) == 0x04, "");
static_assert(offsetof(CRoleMove, m_pMap) == 0x08, "");
static_assert(offsetof(CRoleMove, m_pos) == 0x0C, "");
static_assert(offsetof(CRoleMove, m_posTarget) == 0x14, "");
static_assert(offsetof(CRoleMove, m_setPath) == 0x1C, "");
static_assert(offsetof(CNpcGenerator, m_nAmount) == 0x0C, "");
static_assert(offsetof(CNpcGenerator, m_timeoutRest) == 0x18, "");
static_assert(offsetof(CNpcGenerator, m_idxLastGen) == 0x20, "");
static_assert(offsetof(CNpcGenerator, m_nMaxNpc) == 0x24, "");
static_assert(offsetof(CNpcGenerator, m_nGrid) == 0x28, "");
static_assert(offsetof(CNpcGenerator, m_pMap) == 0x2C, "");
static_assert(offsetof(CNpcGenerator, m_pData) == 0x30, "");
static_assert(sizeof(CNpcGenerator) == 0x34, "");
static_assert(NPCGENDATA_MAXAMOUNT == 14, "");
static_assert(offsetof(CDynaNpcGen, m_pGen) == 0x04, "");
static_assert(offsetof(CDynaNpcGen, m_idMap) == 0x08, "");
static_assert(offsetof(CDynaNpcGen, m_pos) == 0x0C, "");
static_assert(sizeof(CDynaNpcGen) == 0x14, "");
static_assert(offsetof(CNpc, m_bLocked) == 0x0C, "");
static_assert(offsetof(CNpc, m_id) == 0x10, "");
static_assert(offsetof(CNpc, m_pType) == 0x14, "");
static_assert(offsetof(CNpc, m_nCurrLife) == 0x18, "");
static_assert(offsetof(CNpc, m_lnkThis) == 0x20, "");
static_assert(offsetof(CNpc, m_nActMode) == 0x2C, "");
static_assert(offsetof(CNpc, m_idActTarget) == 0x34, "");
static_assert(offsetof(CNpc, m_tAction) == 0x38, "");
static_assert(offsetof(CNpc, m_tUnknown40) == 0x40, "");
static_assert(offsetof(CNpc, m_setEffect) == 0x48, "");
static_assert(offsetof(CNpc, m_nDir) == 0x58, "");
static_assert(offsetof(CNpc, m_nPose) == 0x5C, "");
static_assert(offsetof(CNpc, m_tDormancy) == 0x60, "");
static_assert(offsetof(CNpc, m_tMove) == 0x68, "");
static_assert(offsetof(CNpc, m_idAtkMe) == 0x70, "");
static_assert(offsetof(CNpc, m_bAttackFlag) == 0x75, "");
static_assert(offsetof(CNpc, m_nOwnerType) == 0x78, "");
static_assert(offsetof(CNpc, m_idOwner) == 0x7C, "");
static_assert(offsetof(CNpc, m_pGenerator) == 0x80, "");
static_assert(offsetof(CNpc, m_bDie) == 0x84, "");
static_assert(offsetof(CNpc, m_posTarget) == 0x88, "");
static_assert(offsetof(CNpc, m_nPathLen) == 0x94, "");
static_assert(offsetof(CNpc, m_bufPath) == 0x98, "");
static_assert(offsetof(CNpc, m_pAiScript) == 0xD8, "");
static_assert(offsetof(CNpc, m_pMove) == 0xDC, "");
static_assert(offsetof(CNpc, m_tMagic) == 0xE0, "");
static_assert(offsetof(CNpc, m_setMagic) == 0xE8, "");
static_assert(offsetof(CNpc, m_idSearchTarget) == 0xF4 && offsetof(CNpc, m_dwTrapKillTime) == 0xF8 && offsetof(CNpc, m_idTrapKill) == 0xFC && offsetof(CNpc, m_nMaxLife) == 0x100, "");
static_assert(NPCTYPEDATA_PROFESSION == 48 && NPCTYPEDATA_MAGIC1 == 0x31 && NPCTYPEDATA_MAGIC_FREQUENCY == 0x34, "");
static_assert(sizeof(CNpc) == 0x104, "");
static_assert(offsetof(CUser, m_bInvalidPos) == 0x0C, "");
static_assert(offsetof(CUser, m_pMap) == 0x10, "");
static_assert(offsetof(CUser, m_Info) == 0x14, "");
static_assert(offsetof(CUser, m_tActive) == 0x6C, "");
static_assert(offsetof(CUser, m_lnkThis) == 0x74, "");
static_assert(sizeof(CUser) == 0x80, "");
static_assert(offsetof(ST_USERINFO, szName) == 0x04, "");
static_assert(offsetof(ST_USERINFO, dwLookFace) == 0x14, "");
static_assert(offsetof(ST_USERINFO, setEffect) == 0x1C, "");
static_assert(offsetof(ST_USERINFO, dwHelmetType) == 0x2C, "");
static_assert(offsetof(ST_USERINFO, dwWeaponLType) == 0x38, "");
static_assert(offsetof(ST_USERINFO, idSyn) == 0x48, "");
static_assert(offsetof(ST_USERINFO, usPosX) == 0x4E, "");
static_assert(offsetof(ST_USERINFO, ucDir) == 0x52, "");
static_assert(offsetof(ST_USERINFO, ucSizeAdd) == 0x54, "");
static_assert(sizeof(ST_USERINFO) == 0x58, "");
static_assert(offsetof(CAgent, m_bLocked) == 0x08, "");
static_assert(offsetof(CAgent, m_info) == 0x10, "");
static_assert(offsetof(CAgent, m_nDir) == 0x98, "");
static_assert(offsetof(CAgent, m_nTimeOfLife) == 0x9C, "");
static_assert(offsetof(CAgent, m_lnkThis) == 0xA0, "");
static_assert(offsetof(CAgent, m_nSizeAdd) == 0xAC, "");
static_assert(offsetof(CAgent, m_pAiCenter) == 0xB0, "");
static_assert(offsetof(CAgent, m_pSense) == 0xB8, "");
static_assert(offsetof(CAgent, m_pItemPack) == 0xC0, "");
static_assert(offsetof(CAgent, m_pFight) == 0xC8, "");
static_assert(offsetof(CAgent, m_nStep) == 0xCC, "");
static_assert(offsetof(CAgent, m_tAction) == 0xD0, "");
static_assert(sizeof(CAgent) == 0xD8, "");
static_assert(offsetof(UserInfoStruct, szName) == 0x04, "");
static_assert(offsetof(UserInfoStruct, usLife) == 0x4C, "");
static_assert(offsetof(UserInfoStruct, usMaxLife) == 0x4E, "");
static_assert(offsetof(UserInfoStruct, usMana) == 0x50, "");
static_assert(offsetof(UserInfoStruct, i64Effect) == 0x70, "");
static_assert(sizeof(UserInfoStruct) == 0x88, "");
static_assert(offsetof(CNpcManager, m_pNpcSet) == 0x04, "");
static_assert(offsetof(CNpcManager, m_setAgentGen) == 0x08, "");
static_assert(offsetof(CGenManager, m_idxCurrGen) == 0x00, "");
static_assert(offsetof(CGenManager, m_nStep) == 0x04, "");
static_assert(sizeof(CGenManager) == 0x08, "");
static_assert(offsetof(CUserManager, m_pUserSet) == 0x04, "");
static_assert(sizeof(CUserManager) == 0x08, "");
static_assert(offsetof(CSynManager, m_setSyn) == 0x04, "");
static_assert(sizeof(CSynManager) == 0x08, "");
static_assert(offsetof(CSyndicate, m_idFealty) == 0x04, "");
static_assert(offsetof(CSyndicate, m_setAlly) == 0x08, "");
static_assert(offsetof(CSyndicate, m_setEnemy) == 0x14, "");
static_assert(sizeof(CSyndicate) == 0x20, "");
static_assert(offsetof(CMapManager, m_pMapSet) == 0x04, "");
static_assert(sizeof(CMapManager) == 0x08, "");
static_assert(offsetof(CGameMap, m_pMapData) == 0x08, "");
static_assert(offsetof(CGameMap, m_setBlock) == 0x0C, "");
static_assert(offsetof(CGameMap, m_pData) == 0x18, "");
static_assert(offsetof(CGameMap, m_nStatus) == 0x1C, "");
static_assert(sizeof(CGameMap) == 0x20, "");
static_assert(offsetof(CGameBlock, m_pUserSet) == 0x04, "");
static_assert(offsetof(CGameBlock, m_pNpcSet) == 0x08, "");
static_assert(offsetof(CGameBlock, m_bDormancy) == 0x0C, "");
static_assert(sizeof(CGameBlock) == 0x10, "");
static_assert(offsetof(CMagicTypeData, m_pData) == 0x04, "");
static_assert(offsetof(CMagicTypeData, m_setTrackS) == 0x08, "");
static_assert(offsetof(CMagicTypeData, m_setTrackT) == 0x14, "");
static_assert(sizeof(CMagicTypeData) == 0x20, "");
static_assert(offsetof(ST_TRACK, ucStep) == 0x01, "");
static_assert(offsetof(ST_TRACK, ucAlt) == 0x02, "");
static_assert(offsetof(ST_TRACK, idAction) == 0x04, "");
static_assert(offsetof(ST_TRACK, nPower) == 0x08, "");
static_assert(offsetof(ST_TRACK, nApplyMS) == 0x0C, "");
static_assert(sizeof(ST_TRACK) == 0x10, "");
static_assert(sizeof(CGlobal) == 0x04, "");
static_assert(offsetof(CNpcWorld, m_nLoginState) == 0x04, "");
static_assert(offsetof(CNpcWorld, m_timeoutLogin) == 0x08, "");
static_assert(offsetof(CNpcWorld, m_tUpdateStateWin) == 0x10, "");
static_assert(offsetof(CNpcWorld, m_pShell) == 0x18, "");
static_assert(offsetof(CNpcWorld, m_pMapManager) == 0x1C, "");
static_assert(offsetof(CNpcWorld, m_pUserManager) == 0x20, "");
static_assert(offsetof(CNpcWorld, m_pNpcManager) == 0x24, "");
static_assert(offsetof(CNpcWorld, m_pSynManager) == 0x28, "");
static_assert(offsetof(CNpcWorld, m_pGenManager) == 0x2C, "");
static_assert(offsetof(CNpcWorld, m_pItemType) == 0x30, "");
static_assert(offsetof(CNpcWorld, m_pDatabase) == 0x34, "");
static_assert(offsetof(CNpcWorld, m_Global) == 0x38, "");
static_assert(offsetof(CNpcWorld, m_nMonsterActiveLimit) == 0x3C, "");
static_assert(sizeof(CNpcWorld) == 0x40, "");
static_assert(offsetof(CMsgPlayer, m_pInfo) == 0x410 && offsetof(CMsgPlayer, m_StrPacker) == 0x414 && sizeof(CMsgPlayer) == 0x420, "");
static_assert(offsetof(CMsgPlayer::MSG_Info, setEffect) == 0x08 && offsetof(CMsgPlayer::MSG_Info, dwSynID_Rank) == 0x18, "");
static_assert(offsetof(CMsgPlayer::MSG_Info, dwArmorType) == 0x1C && offsetof(CMsgPlayer::MSG_Info, dwMantleType) == 0x24 && offsetof(CMsgPlayer::MSG_Info, dwMountType) == 0x28, "");
static_assert(offsetof(CMsgPlayer::MSG_Info, usPosX) == 0x2C && offsetof(CMsgPlayer::MSG_Info, usHair) == 0x30 && offsetof(CMsgPlayer::MSG_Info, ucDir) == 0x34 && offsetof(CMsgPlayer::MSG_Info, ucPose) == 0x35, "");
static_assert(offsetof(CMsgPlayer::MSG_Info, usRank) == 0x4E && offsetof(CMsgPlayer::MSG_Info, szBuf) == 0x50 && sizeof(CMsgPlayer::MSG_Info) == 0x54, "");
static_assert(offsetof(CMsgTalk, m_StrPacker) == 0x414 && sizeof(CMsgTalk) == 0x420, "");
static_assert(offsetof(CMsgTalk::MSG_Info, unTxtAttribute) == 0x04 && offsetof(CMsgTalk::MSG_Info, dwTime) == 0x08 && offsetof(CMsgTalk::MSG_Info, dwUnknown0C) == 0x0C && offsetof(CMsgTalk::MSG_Info, dwUnknown10) == 0x10 && offsetof(CMsgTalk::MSG_Info, szBuf) == 0x14 && sizeof(CMsgTalk::MSG_Info) == 0x18, "");
static_assert(sizeof(CMsgNpc) == 0x414, "");
static_assert(sizeof(CMsgAiNpcInfo) == 0x414, "");
static_assert(offsetof(CMsgAiNpcInfo::MSG_Info, idMap) == 0x04 && offsetof(CMsgAiNpcInfo::MSG_Info, idGen) == 0x08 && offsetof(CMsgAiNpcInfo::MSG_Info, idOwner) == 0x0C && offsetof(CMsgAiNpcInfo::MSG_Info, nData) == 0x10, "");
static_assert(offsetof(CMsgAiNpcInfo::MSG_Info, usPosX) == 0x14 && offsetof(CMsgAiNpcInfo::MSG_Info, usAction) == 0x18 && offsetof(CMsgAiNpcInfo::MSG_Info, usType) == 0x1A && offsetof(CMsgAiNpcInfo::MSG_Info, ucOwnerType) == 0x1C, "");
static_assert(offsetof(CMsgAiNpcInfo::MSG_Info, ucUnknown1E) == 0x1E && offsetof(CMsgAiNpcInfo::MSG_Info, ucAiType) == 0x1F && offsetof(CMsgAiNpcInfo::MSG_Info, setInfo) == 0x20 && sizeof(CMsgAiNpcInfo::MSG_Info) == 0x28, "");
static_assert(offsetof(GEN_INFO, usPosX) == 0x04 && offsetof(GEN_INFO, usPosY) == 0x06 && sizeof(GEN_INFO) == 0x08 && MAX_GENMORE * sizeof(GEN_INFO) == 0x320, "");
static_assert(sizeof(CMsgLogin) == 0x414 && offsetof(CMsgLogin::MSG_Info, szPassword) == 0x10 && sizeof(CMsgLogin::MSG_Info) == 0x20, "");
static_assert(sizeof(CMsgAction) == 0x414 && offsetof(CMsgAction::MSG_Info, idUser) == 0x04 && offsetof(CMsgAction::MSG_Info, unPosX) == 0x08 && offsetof(CMsgAction::MSG_Info, unDir) == 0x0C, "");
static_assert(offsetof(CMsgAction::MSG_Info, idTarget) == 0x10 && offsetof(CMsgAction::MSG_Info, usTargetPosY) == 0x12 && offsetof(CMsgAction::MSG_Info, usAction) == 0x14 && sizeof(CMsgAction::MSG_Info) == 0x18, "");
static_assert(sizeof(CMsgInteract) == 0x414 && offsetof(CMsgInteract::MSG_Info, idSender) == 0x04 && offsetof(CMsgInteract::MSG_Info, unPosX) == 0x0C && offsetof(CMsgInteract::MSG_Info, unType) == 0x10, "");
static_assert(offsetof(CMsgInteract::MSG_Info, dwData) == 0x14 && offsetof(CMsgInteract::MSG_Info, dwUnknown18) == 0x18 && sizeof(CMsgInteract::MSG_Info) == 0x1C, "");
static_assert(sizeof(CMsgWalk) == 0x414 && offsetof(CMsgWalk::MSG_Info, ucDir) == 0x04 && offsetof(CMsgWalk::MSG_Info, ucMode) == 0x05 && sizeof(CMsgWalk::MSG_Info) == 0x08, "");
static_assert(sizeof(CMsgWalkEx) == 0x414 && offsetof(CMsgWalkEx::MSG_Info, idUser) == 0x04 && offsetof(CMsgWalkEx::MSG_Info, usPosX) == 0x08 && offsetof(CMsgWalkEx::MSG_Info, usPosY) == 0x0A, "");
static_assert(offsetof(CMsgWalkEx::MSG_Info, ucDir) == 0x0C && offsetof(CMsgWalkEx::MSG_Info, ucMode) == 0x0D && sizeof(CMsgWalkEx::MSG_Info) == 0x10, "");
static_assert(sizeof(CMsgUserAttrib) == 0x414 && offsetof(CMsgUserAttrib::MSG_Info, dwAttributeNum) == 0x04 && offsetof(CMsgUserAttrib::MSG_Info, setUserAttrib) == 0x08 && sizeof(UserAttribStruct) == 0x08, "");
static_assert(sizeof(CMsgMagicEffect) == 0x414 && offsetof(CMsgMagicEffect::MSG_Info, idTarget) == 0x04 && offsetof(CMsgMagicEffect::MSG_Info, usType) == 0x08 && offsetof(CMsgMagicEffect::MSG_Info, usLevel) == 0x0A, "");
static_assert(offsetof(CMsgMagicEffect::MSG_Info, ucUnknown0C) == 0x0C && offsetof(CMsgMagicEffect::MSG_Info, ucEffectNum) == 0x0D && offsetof(CMsgMagicEffect::MSG_Info, setEffectRole) == 0x10 && sizeof(EffectRoleStruct) == 0x08, "");
static_assert(offsetof(CMsgSyndicate, m_StrPacker) == 0x414 && sizeof(CMsgSyndicate) == 0x420 && offsetof(CMsgSyndicate::MSG_Info, idTarget) == 0x04, "");
static_assert(offsetof(CMsgUserInfo, m_StrPacker) == 0x414 && sizeof(CMsgUserInfo) == 0x420, "");
static_assert(offsetof(CMsgUserInfo::MSG_Info, usHair) == 0x08 && offsetof(CMsgUserInfo::MSG_Info, dwMoney) == 0x0C && offsetof(CMsgUserInfo::MSG_Info, nPotential) == 0x1C && offsetof(CMsgUserInfo::MSG_Info, usForce) == 0x20, "");
static_assert(offsetof(CMsgUserInfo::MSG_Info, sPk) == 0x34 && offsetof(CMsgUserInfo::MSG_Info, ucLevel) == 0x36 && offsetof(CMsgUserInfo::MSG_Info, ucAutoAllot) == 0x3A && offsetof(CMsgUserInfo::MSG_Info, szBuf) == 0x44 && sizeof(CMsgUserInfo::MSG_Info) == 0x48, "");
static_assert(sizeof(CMsgItem) == 0x414 && offsetof(CMsgItem::MSG_Info, dwData) == 0x04 && offsetof(CMsgItem::MSG_Info, usAction) == 0x08 && offsetof(CMsgItem::MSG_Info, dwUnknown0C) == 0x0C && sizeof(CMsgItem::MSG_Info) == 0x10, "");
static_assert(offsetof(CMsgItemInfo, m_StrPacker) == 0x414 && sizeof(CMsgItemInfo) == 0x420, "");
static_assert(offsetof(CMsgItemInfo::MSG_Info, id) == 0x04 && offsetof(CMsgItemInfo::MSG_Info, dwType) == 0x08 && offsetof(CMsgItemInfo::MSG_Info, usAmount) == 0x0C && offsetof(CMsgItemInfo::MSG_Info, usAmountLimit) == 0x0E, "");
static_assert(offsetof(CMsgItemInfo::MSG_Info, ucAction) == 0x10 && offsetof(CMsgItemInfo::MSG_Info, ucIdent) == 0x11 && offsetof(CMsgItemInfo::MSG_Info, ucPosition) == 0x12 && offsetof(CMsgItemInfo::MSG_Info, ucMagic3) == 0x17, "");
static_assert(offsetof(CMsgItemInfo::MSG_Info, nData) == 0x18 && offsetof(CMsgItemInfo::MSG_Info, dwWarGhostExp) == 0x1C && offsetof(CMsgItemInfo::MSG_Info, dwAvailabeTime) == 0x24 && offsetof(CMsgItemInfo::MSG_Info, szBuf) == 0x2D && sizeof(CMsgItemInfo::MSG_Info) == 0x30, "");
static_assert(sizeof(CMsgTeam) == 0x414 && offsetof(CMsgTeam::MSG_Info, idPlayer) == 0x04 && sizeof(CMsgTeam::MSG_Info) == 0x08, "");
static_assert(sizeof(CMsgTeamMember) == 0x414 && offsetof(CMsgTeamMember::MSG_Info, ucAmount) == 0x01 && offsetof(CMsgTeamMember::MSG_Info, setMember) == 0x04 && sizeof(TeamMemberInfo) == 0x1C, "");
static_assert(offsetof(CMsgEudemonInfo, m_StrPacker) == 0x414 && sizeof(CMsgEudemonInfo) == 0x420, "");
static_assert(offsetof(CMsgEudemonInfo::MSG_Info, setEffect) == 0x08 && offsetof(CMsgEudemonInfo::MSG_Info, usPosX) == 0x20 && offsetof(CMsgEudemonInfo::MSG_Info, usPosY) == 0x22, "");
static_assert(offsetof(CMsgEudemonInfo::MSG_Info, ucDir) == 0x24 && offsetof(CMsgEudemonInfo::MSG_Info, ucPose) == 0x25 && offsetof(CMsgEudemonInfo::MSG_Info, szBuf) == 0x38 && sizeof(CMsgEudemonInfo::MSG_Info) == 0x3C, "");
static_assert(sizeof(CMsgTrapKill) == 0x414 && offsetof(CMsgTrapKill::MSG_Info, usAction) == 0x04 && offsetof(CMsgTrapKill::MSG_Info, idTarget) == 0x08, "");
static_assert(offsetof(CMsgTrapKill::MSG_Info, usPosX) == 0x0C && offsetof(CMsgTrapKill::MSG_Info, usPosY) == 0x0E && sizeof(CMsgTrapKill::MSG_Info) == 0x10, "");
static_assert(sizeof(CMsgBeauty) == 0x414 && offsetof(CMsgBeauty::MSG_Info, idMap) == 0x04 && offsetof(CMsgBeauty::MSG_Info, usPosX) == 0x08 && offsetof(CMsgBeauty::MSG_Info, usPosY) == 0x0A, "");
static_assert(offsetof(CMsgBeauty::MSG_Info, dwType) == 0x0C && offsetof(CMsgBeauty::MSG_Info, nAmount) == 0x10 && offsetof(CMsgBeauty::MSG_Info, setInfo) == 0x14 && sizeof(CMsgBeauty::BEAUTY_INFO) == 0x08, "");
static_assert(offsetof(CMsgAI_Player, m_StrPacker) == 0x414 && sizeof(CMsgAI_Player) == 0x420, "");
static_assert(offsetof(CMsgAI_Player::MSG_Info, idOwner) == 0x04 && offsetof(CMsgAI_Player::MSG_Info, setEffect) == 0x08 && offsetof(CMsgAI_Player::MSG_Info, dwLookFace) == 0x18 && offsetof(CMsgAI_Player::MSG_Info, usPosX) == 0x1C, "");
static_assert(offsetof(CMsgAI_Player::MSG_Info, usPosY) == 0x1E && offsetof(CMsgAI_Player::MSG_Info, ucDir) == 0x20 && offsetof(CMsgAI_Player::MSG_Info, ucPose) == 0x21 && offsetof(CMsgAI_Player::MSG_Info, idMap) == 0x24, "");
static_assert(offsetof(CMsgAI_Player::MSG_Info, szBuf) == 0x28 && sizeof(CMsgAI_Player::MSG_Info) == 0x2C, "");
#endif
