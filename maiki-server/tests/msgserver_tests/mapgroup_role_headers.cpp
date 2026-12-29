#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <string.h>
#include <time.h>
#include <vector>
#include <list>
#include <map>
#include <string>
#include "CppUnitTest.h"

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif
#include "AllMsg.h"
#include "MapGroup.h"
#include "I_Role.h"
#include "Role.h"
#include "GameObj.h"
#include "UserData.h"
#include "User.h"
#include "Friend.h"
#include "FriendData.h"
#include "Enemy.h"
#include "Team.h"
#include "TeamShape.h"
#include "Booth.h"
#include "SquareDeal.h"
#include "UserWeaponSkill.h"
#include "SynAttr.h"
#include "Tutor.h"
#include "TutorData.h"
#include "TutorDataSet.h"
#include "BizPartner.h"
#include "ContactPerson.h"
#include "Family.h"
#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

#ifdef	NDEBUG
#define	REL(T, a, b)	((int)offsetof(T, a) - (int)offsetof(T, b))

static_assert(sizeof(CGameObj) == 8 && offsetof(CGameObj, m_nObjType) == 4, "");

static_assert(offsetof(CRole, m_setStatus) == 0x08 && offsetof(CRole, m_idProcess) == 0x0C && offsetof(CRole, m_pMap) == 0x10, "");
static_assert(offsetof(CRole, m_nPosX) == 0x14 && offsetof(CRole, m_nPosY) == 0x18 && offsetof(CRole, m_nDir) == 0x1C && offsetof(CRole, m_setBCRole) == 0x20, "");
static_assert(REL(CRole, m_dwEffect, m_setOwnTrap) == 0x34 - 0x28 && sizeof(CRole) - offsetof(CRole, m_setOwnTrap) == 0x44 - 0x28, "");
static_assert(sizeof(CRole::OWN_SET) == 0x0C && OWN_SET_MAX == 1, "");

static_assert(sizeof(UserInfoStruct) == 0x260, "");
static_assert(offsetof(UserInfoStruct, id) == 0x000 && offsetof(UserInfoStruct, szName) == 0x004 && offsetof(UserInfoStruct, szMate) == 0x014 && offsetof(UserInfoStruct, dwLookface) == 0x024, "");
static_assert(offsetof(UserInfoStruct, dwHair) == 0x028 && offsetof(UserInfoStruct, cLength) == 0x02C && offsetof(UserInfoStruct, cFat) == 0x02D && offsetof(UserInfoStruct, dwMoney) == 0x030, "");
static_assert(offsetof(UserInfoStruct, i64Money_saved) == 0x038 && offsetof(UserInfoStruct, ucLevel) == 0x040 && offsetof(UserInfoStruct, i64Exp) == 0x048 && offsetof(UserInfoStruct, usForce) == 0x050, "");
static_assert(offsetof(UserInfoStruct, usConstitution) == 0x052 && offsetof(UserInfoStruct, usDexterity) == 0x054 && offsetof(UserInfoStruct, usHealth) == 0x056 && offsetof(UserInfoStruct, usSoul) == 0x058, "");
static_assert(offsetof(UserInfoStruct, usSpeed) == 0x05A && offsetof(UserInfoStruct, usAdditional_point) == 0x05C && offsetof(UserInfoStruct, ucAuto_allot) == 0x05E && offsetof(UserInfoStruct, usLife) == 0x060, "");
static_assert(offsetof(UserInfoStruct, usMana) == 0x062 && offsetof(UserInfoStruct, ucProfession) == 0x064 && offsetof(UserInfoStruct, nPotential) == 0x068 && offsetof(UserInfoStruct, sPk) == 0x06C, "");
static_assert(offsetof(UserInfoStruct, ucNobility) == 0x06E && offsetof(UserInfoStruct, setMedal) == 0x06F && offsetof(UserInfoStruct, dwMedal_select) == 0x0B0 && offsetof(UserInfoStruct, setTitle) == 0x0B4, "");
static_assert(offsetof(UserInfoStruct, dwTitle_select) == 0x0F8 && offsetof(UserInfoStruct, ucMetempsychosis) == 0x0FC && offsetof(UserInfoStruct, idSyndicate) == 0x100 && offsetof(UserInfoStruct, idRecordmap) == 0x104, "");
static_assert(offsetof(UserInfoStruct, usRecordX) == 0x108 && offsetof(UserInfoStruct, usRecordY) == 0x10A && offsetof(UserInfoStruct, idAccount) == 0x10C && offsetof(UserInfoStruct, dwLast_login) == 0x110, "");
static_assert(offsetof(UserInfoStruct, dwTaskMask) == 0x114 && offsetof(UserInfoStruct, idHome) == 0x118 && offsetof(UserInfoStruct, nTutorExp) == 0x11C && offsetof(UserInfoStruct, ucTutorLevel) == 0x120, "");
static_assert(offsetof(UserInfoStruct, dwMaxlifePercent) == 0x124 && offsetof(UserInfoStruct, ucMercenaryRank) == 0x128 && offsetof(UserInfoStruct, dwMercenaryExp) == 0x12C && offsetof(UserInfoStruct, ucNobilityRank) == 0x130, "");
static_assert(offsetof(UserInfoStruct, dwExploit) == 0x134 && offsetof(UserInfoStruct, ucEud_pack_size) == 0x138 && offsetof(UserInfoStruct, usDisableFlag) == 0x174 && offsetof(UserInfoStruct, dwSoul_value) == 0x178, "");
static_assert(offsetof(UserInfoStruct, ucSoul_value_lev) == 0x17C && offsetof(UserInfoStruct, dwExpBallUsage) == 0x180 && offsetof(UserInfoStruct, dwExpCrystalUsage) == 0x184 && offsetof(UserInfoStruct, dwBrood_times) == 0x188, "");
static_assert(offsetof(UserInfoStruct, dwEmoney) == 0x18C && offsetof(UserInfoStruct, dwChk_sum) == 0x190 && offsetof(UserInfoStruct, szElock) == 0x194 && offsetof(UserInfoStruct, dwCheat_time) == 0x1A4, "");
static_assert(offsetof(UserInfoStruct, dwOnline_time) == 0x1A8 && offsetof(UserInfoStruct, dwAuto_exercise) == 0x1AC && offsetof(UserInfoStruct, dwHung_last_logout) == 0x1B0 && offsetof(UserInfoStruct, dwGod_status) == 0x1B4, "");
static_assert(offsetof(UserInfoStruct, usBig_prize_fails) == 0x1B8 && offsetof(UserInfoStruct, usSmall_prize_fails) == 0x1BA && offsetof(UserInfoStruct, dwBonus_points) == 0x1BC && offsetof(UserInfoStruct, dwFlower) == 0x1C0, "");
static_assert(offsetof(UserInfoStruct, dwFlower_w) == 0x1C4 && offsetof(UserInfoStruct, i64Income) == 0x1C8 && offsetof(UserInfoStruct, i64Illu_ButterFly) == 0x1D0 && offsetof(UserInfoStruct, i64Illu_Ore) == 0x1F0, "");
static_assert(offsetof(UserInfoStruct, dwPassword_id) == 0x1F8 && offsetof(UserInfoStruct, dwQuiz_point) == 0x1FC && offsetof(UserInfoStruct, ucProtect_state) == 0x200 && offsetof(UserInfoStruct, i64Donation) == 0x208, "");
static_assert(offsetof(UserInfoStruct, dwLast_logout) == 0x210 && offsetof(UserInfoStruct, dwAccu_online_time) == 0x214 && offsetof(UserInfoStruct, dwAccu_offline_time) == 0x218 && offsetof(UserInfoStruct, dwWood) == 0x21C, "");
static_assert(offsetof(UserInfoStruct, dwStone) == 0x220 && offsetof(UserInfoStruct, dwPrompt_ver) == 0x224 && offsetof(UserInfoStruct, dwTodo_list_mask1) == 0x228 && offsetof(UserInfoStruct, dwTodo_list_hex1) == 0x230, "");
static_assert(offsetof(UserInfoStruct, usCoach) == 0x234 && offsetof(UserInfoStruct, usCoach_date) == 0x23A && offsetof(UserInfoStruct, ucExtra_hatch_size) == 0x23C && offsetof(UserInfoStruct, dwReg_time) == 0x240, "");
static_assert(offsetof(UserInfoStruct, i64Shadiness_money) == 0x248 && offsetof(UserInfoStruct, dwShadiness_emoney) == 0x250 && offsetof(UserInfoStruct, dwBusiness) == 0x254 && offsetof(UserInfoStruct, dwEmoney2) == 0x258 && offsetof(UserInfoStruct, ucType) == 0x25C, "");
static_assert(sizeof(CUserData) == 0x270 && offsetof(CUserData, m_Info) == 0x08 && offsetof(CUserData, m_pRes) == 0x268 && offsetof(CUserData, m_tLoadTime) == 0x26C, "");

#define	U(m)	REL(CUser, m, m_pStatistic)
static_assert(U(m_pHungGame) == 0x58-0x54 && U(m_pFlowerMgr) == 0x5C-0x54 && U(m_pBusiness) == 0x60-0x54 && U(m_pSynHireAndDismiss) == 0x64-0x54, "");
static_assert(U(m_tSynchro) == 0x100-0x54, "");
static_assert(U(m_tStand) == 0x118-0x54 && U(m_bStand) == 0x120-0x54 && U(m_pStorage) == 0x138-0x54 && U(m_pUserStorage) == 0x13C-0x54, "");
static_assert(U(m_pTeam) == 0x19C-0x54 && U(m_pMagic) == 0x274-0x54 && U(m_pFreeUnionMagicSet) == 0x284-0x54 && U(m_pSkill) == 0x28C-0x54, "");
static_assert(U(m_idTaskItemAction) == 0x264-0x54 && U(m_idTaskItem) == 0x268-0x54, "");
static_assert(U(m_setTaskID) == 0x248-0x54 && U(m_setIterID) == 0x254-0x54 && U(m_idTaskNpc) == 0x260-0x54 && U(m_nSynWarMoney) == 0x940-0x54, "");
static_assert(U(m_infoDefence) == 0x1A8-0x54 && sizeof(MK_DEFENCE_INFO) == 0x20 && offsetof(MK_DEFENCE_INFO, nDefence) == 4 && offsetof(MK_DEFENCE_INFO, nMagicDefence) == 8 && offsetof(MK_DEFENCE_INFO, dwPhysicalSwitch) == 0x0C && offsetof(MK_DEFENCE_INFO, dwMagicSwitch) == 0x10, "");
static_assert(U(m_pFamilyAttr) == 0x304-0x54, "");
static_assert(offsetof(MK_DEFENCE_INFO, bXpWait) == 1 && offsetof(MK_DEFENCE_INFO, bXpFull) == 2 && offsetof(MK_DEFENCE_INFO, bBurstEnd) == 3 && offsetof(MK_DEFENCE_INFO, nOfferBattle) == 0x14 && offsetof(MK_DEFENCE_INFO, idBattleSource) == 0x18 && offsetof(MK_DEFENCE_INFO, nBattle) == 0x1C && sizeof(EXPOFFER_INFO) == 0x10, "");
static_assert(U(m_i64XpShareExp) == 0xE0-0x54 && U(m_pEnemy) == 0x398-0x54 && U(m_dwXP) == 0x748-0x54 && U(m_data) + offsetof(CUserData, m_Info) + offsetof(UserInfoStruct, usSpeed) == 0x532-0x54, "");
static_assert(U(m_nTeamXP) == 0x808-0x54 && U(m_ucTeamStatus) == 0x80C-0x54 && U(m_ucTeamMemberAmount) == 0x80D-0x54 && U(m_dwJoinTeamTime) == 0x810-0x54 && U(m_dwTeamShareExp) == 0x814-0x54, "");
static_assert(U(m_pTransformation) == 0x290-0x54 && U(m_pEudBroodPack) == 0x2B4-0x54 && U(m_pEudemonPackage) == 0x2B8-0x54 && U(m_pHatchBatchPackage) == 0x2BC-0x54, "");
static_assert(U(m_pSyn) == 0x2F0-0x54 && U(m_ifaceSquareDeal) == 0x3D0-0x54 && U(m_setFriend) == 0x3D8-0x54 && U(m_setStudent) == 0x3E4-0x54, "");
static_assert(U(m_pPackage) == 0x3F4-0x54 && U(m_pLostItemStorage) == 0x3F8-0x54 && U(m_pHelmet) == 0x3FC-0x54 && U(m_pNecklace) == 0x400-0x54, "");
static_assert(U(m_pWeaponR) == 0x408-0x54 && U(m_pWeaponL) == 0x40C-0x54 && U(m_pRingR) == 0x410-0x54 && U(m_pRingL) == 0x414-0x54 && U(m_pShoes) == 0x418-0x54, "");
static_assert(U(m_pMount) == 0x41C-0x54 && U(m_pMantle) == 0x424-0x54 && U(m_pArmor) == 0x404-0x54 && U(m_pSprite) == 0x420-0x54 && U(m_pCoat) == 0x428-0x54 && U(m_data) == 0x4D0-0x54, "");
static_assert(U(m_nPose) == 0x740-0x54 && U(m_nEmotin) == 0x744-0x54 && U(m_dwPart101) == 0x774-0x54 && U(m_pUserWeaponSkillSet) == 0x784-0x54, "");
static_assert(U(m_pBattleSystem) == 0x788-0x54 && U(m_nFightPause) == 0x7D8-0x54 && U(m_link) == 0x7DC-0x54 && U(m_bDelThis) == 0x7E8-0x54, "");
static_assert(U(m_idSocket) == 0x7EA-0x54 && U(m_dwJoinTeamTime) == 0x810-0x54, "");
static_assert(U(m_setDataByte) == 0x8C8-0x54 && U(m_pBizPartner) == 0x8F8-0x54 && U(m_pContactPerson) == 0x960-0x54 && U(m_pEudemonOfficial) == 0x974-0x54, "");
static_assert(U(m_pEudStorageSet) == 0x984-0x54 && U(m_dwPart109) == 0x9C8-0x54 && (int)sizeof(CUser) - (int)offsetof(CUser, m_pStatistic) == 0xA10-0x54, "");
static_assert(U(m_bHaveLeaveWord) == 0x12C-0x54 && U(m_tLeaveWord) == 0x130-0x54 && U(m_pControlCenter) == 0x980-0x54 && U(m_bNewTrain) == 0x9C1-0x54 && U(m_dwNewTrainStamp) == 0x9C4-0x54, "");
static_assert(U(m_bNewTraining) == 0x9AC-0x54 && U(m_idNewTrainMagicType) == 0x9B0-0x54 && U(m_idNewTrainNpc) == 0x9B4-0x54, "");
static_assert(sizeof(CUser::XUserSquareDeal) == 0x0C && offsetof(CUser::XUserSquareDeal, m_pSquareDeal) == 4 && offsetof(CUser::XUserSquareDeal, m_pParent) == 8, "");
static_assert(U(m_dwIPAddress) == 0x6C-0x54 && U(m_pIpLog) == 0x998-0x54 && U(m_pSuspicion) == 0x99C-0x54, "");
static_assert(U(m_nPkGameKill) == 0x880-0x54 && U(m_nPkGameLev) == 0x884-0x54 && U(m_i64PkGameExp) == 0x888-0x54 && U(m_nPkGameGroup) == 0x890-0x54 && U(m_dwPkGameDieTime) == 0x894-0x54 && U(m_ucQuizAnswered) == 0x95C-0x54, "");
static_assert(U(m_idPart102) == 0x140-0x54 && U(m_ucMainCastleLev) == 0x8F4-0x54, "");
static_assert(U(m_ucRedFlowerRank) == 0x85C-0x54 && U(m_ucRedFlowerRank2) == 0x85D-0x54 && U(m_ucWhiteFlowerRank) == 0x85E-0x54 && U(m_ucWhiteFlowerRank2) == 0x85F-0x54 && U(m_idBoutMap) == 0x860-0x54, "");
static_assert(U(m_dwBusinessStartTime) == 0x898-0x54, "");
static_assert(U(m_ucWingLev) == 0x988-0x54 && U(m_fSoulValueRest) == 0x98C-0x54 && U(m_dwEvocatorDelay) == 0x994-0x54 && U(m_pIpLog) == 0x998-0x54, "");
static_assert(U(m_pStatistic) == 0x54-0x54 && U(m_pHungGame) == 0x58-0x54 && U(m_pFlowerMgr) == 0x5C-0x54 && U(m_pBusiness) == 0x60-0x54, "");
static_assert(U(m_pSynHireAndDismiss) == 0x64-0x54 && U(m_dwVipLevel) == 0x68-0x54 && U(m_dwIPAddress) == 0x6C-0x54 && U(m_tBlessLight) == 0x70-0x54, "");
static_assert(U(m_dwElockFailCount) == 0x78-0x54 && U(m_bElockLocked) == 0x7C-0x54 && U(m_dwPart99) == 0x80-0x54 && U(m_i64ExpOfferPart96) == 0x88-0x54, "");
static_assert(U(m_i64ExpOfferPart95) == 0x90-0x54 && U(m_setPart113) == 0x98-0x54 && U(m_i64KillExpPart87) == 0xB8-0x54 && U(m_tDailyEudemon) == 0xD0-0x54, "");
static_assert(U(m_pLevExpData) == 0xD8-0x54 && U(m_i64XpShareExp) == 0xE0-0x54 && U(m_dwXpSharePoint) == 0xE8-0x54 && U(m_nMineCount) == 0xF0-0x54, "");
static_assert(U(m_tMine) == 0xF4-0x54 && U(m_pMineTarget) == 0xFC-0x54 && U(m_tSynchro) == 0x100-0x54 && U(m_tFootPrint) == 0x108-0x54, "");
static_assert(U(m_posFootPrint) == 0x10C-0x54 && U(m_bRun) == 0x114-0x54 && U(m_tStand) == 0x118-0x54 && U(m_bStand) == 0x120-0x54, "");
static_assert(U(m_tAutoReborn) == 0x124-0x54 && U(m_bHaveLeaveWord) == 0x12C-0x54 && U(m_tLeaveWord) == 0x130-0x54 && U(m_pStorage) == 0x138-0x54, "");
static_assert(U(m_pUserStorage) == 0x13C-0x54 && U(m_idPart102) == 0x140-0x54 && U(m_tMount) == 0x144-0x54 && U(m_tSprite) == 0x14C-0x54, "");
static_assert(U(m_dwLastJump) == 0x154-0x54 && U(m_dwMsgCount) == 0x158-0x54 && U(m_nCheatLevel) == 0x15C-0x54 && U(m_nCheatCount) == 0x160-0x54, "");
static_assert(U(m_maskCheat) == 0x164-0x54 && U(m_setActionTime) == 0x168-0x54 && U(m_dwLastTimeStamp) == 0x190-0x54 && U(m_nApply) == 0x194-0x54, "");
static_assert(U(m_idApplyTarget) == 0x198-0x54 && U(m_pTeam) == 0x19C-0x54 && U(m_tTeam) == 0x1A0-0x54 && U(m_infoDefence) == 0x1A8-0x54, "");
static_assert(U(m_bGhost) == 0x1C8-0x54 && U(m_bUpdateWeight) == 0x1C9-0x54 && U(m_nAllWeight) == 0x1CC-0x54 && U(m_idxLastArrow) == 0x1D0-0x54, "");
static_assert(U(m_tCheckEquipDurability) == 0x1D4-0x54 && U(m_tPickCheat) == 0x1DC-0x54 && U(m_nPickCheatCount) == 0x1E4-0x54 && U(m_dwPart89) == 0x1E8-0x54, "");
static_assert(U(m_tRevivePart110) == 0x1F8-0x54 && U(m_tRevivePart111) == 0x200-0x54 && U(m_tRevivePart112) == 0x208-0x54 && U(m_nSmallCodeCount) == 0x210-0x54, "");
static_assert(U(m_tClientCheck) == 0x214-0x54 && U(m_tProbeReply) == 0x21C-0x54 && U(m_ucAuthCheck) == 0x224-0x54 && U(m_nAuthCodeIndex) == 0x228-0x54, "");
static_assert(U(m_tAuthCheck) == 0x22C-0x54 && U(m_tAuthAnswer) == 0x234-0x54 && U(m_dwLoginStampPart130) == 0x23C-0x54 && U(m_tKick) == 0x240-0x54, "");
static_assert(U(m_setTaskID) == 0x248-0x54 && U(m_setIterID) == 0x254-0x54 && U(m_idTaskNpc) == 0x260-0x54 && U(m_idTaskItemAction) == 0x264-0x54, "");
static_assert(U(m_idTaskItem) == 0x268-0x54 && U(m_bDebugAction) == 0x26C-0x54 && U(m_nTaskIterator) == 0x270-0x54 && U(m_pMagic) == 0x274-0x54, "");
static_assert(U(m_nCurrSupermanKills) == 0x278-0x54 && U(m_nTopSupermanKills) == 0x27C-0x54 && U(m_nSupermanOrder) == 0x280-0x54 && U(m_pFreeUnionMagicSet) == 0x284-0x54, "");
static_assert(U(m_bUnionMagic) == 0x288-0x54 && U(m_pSkill) == 0x28C-0x54 && U(m_pTransformation) == 0x290-0x54 && U(m_tTransformation) == 0x294-0x54, "");
static_assert(U(m_pCallPet) == 0x29C-0x54 && U(m_tCallPet) == 0x2A8-0x54 && U(m_pTaskDetail) == 0x2B0-0x54 && U(m_pEudBroodPack) == 0x2B4-0x54, "");
static_assert(U(m_pEudemonPackage) == 0x2B8-0x54 && U(m_pHatchBatchPackage) == 0x2BC-0x54 && U(m_pCombineRole) == 0x2C0-0x54 && U(m_setFriendRecordPart121) == 0x2C4-0x54, "");
static_assert(U(m_dwPart90) == 0x2D0-0x54 && U(m_nDiscountPart91) == 0x2DC-0x54 && U(m_dwPart92) == 0x2E0-0x54 && U(m_pSyn) == 0x2F0-0x54, "");
static_assert(U(m_tIncRepute) == 0x2F4-0x54 && U(m_tIncPotential) == 0x2FC-0x54 && U(m_pFamilyAttr) == 0x304-0x54 && U(m_dwTutorLev) == 0x308-0x54, "");
static_assert(U(m_tTutorPart115) == 0x30C-0x54 && U(m_tTutorPart117) == 0x314-0x54 && U(m_infoTutorSharePart93) == 0x320-0x54 && U(m_pTutorContriData) == 0x358-0x54, "");
static_assert(U(m_pGrandTutorContri) == 0x35C-0x54 && U(m_idGrandTutor) == 0x360-0x54 && U(m_setTutorContri) == 0x364-0x54 && U(m_mapStudentContri) == 0x370-0x54, "");
static_assert(U(m_setFellowStudent) == 0x37C-0x54 && U(m_setTutorExpRecord) == 0x388-0x54 && U(m_fTutorExpPool) == 0x394-0x54 && U(m_pEnemy) == 0x398-0x54, "");
static_assert(U(m_pTicker) == 0x39C-0x54 && U(m_idWeather) == 0x3A0-0x54 && U(m_tEnergy) == 0x3A4-0x54 && U(m_pBooth) == 0x3AC-0x54, "");
static_assert(U(m_tBooth) == 0x3B0-0x54 && U(m_tStatusPart118) == 0x3B8-0x54 && U(m_tLogout) == 0x3C0-0x54 && U(m_bLogoutPart97) == 0x3C8-0x54, "");
static_assert(U(m_nLogoutMode) == 0x3CC-0x54 && U(m_ifaceSquareDeal) == 0x3D0-0x54 && U(m_nStep) == 0x3D4-0x54 && U(m_setFriend) == 0x3D8-0x54, "");
static_assert(U(m_setStudent) == 0x3E4-0x54 && U(m_pTutor) == 0x3F0-0x54 && U(m_pPackage) == 0x3F4-0x54 && U(m_pLostItemStorage) == 0x3F8-0x54, "");
static_assert(U(m_pHelmet) == 0x3FC-0x54 && U(m_pNecklace) == 0x400-0x54 && U(m_pArmor) == 0x404-0x54 && U(m_pWeaponR) == 0x408-0x54, "");
static_assert(U(m_pWeaponL) == 0x40C-0x54 && U(m_pRingR) == 0x410-0x54 && U(m_pRingL) == 0x414-0x54 && U(m_pShoes) == 0x418-0x54, "");
static_assert(U(m_pMount) == 0x41C-0x54 && U(m_pSprite) == 0x420-0x54 && U(m_pMantle) == 0x424-0x54 && U(m_pCoat) == 0x428-0x54, "");
static_assert(U(m_arrTimeOutForEquipExp) == 0x42C-0x54 && U(m_arrEquipIncExp) == 0x48C-0x54 && U(m_tEquipWarGhostExp) == 0x4BC-0x54 && U(m_bIsEnableWarGhostExp) == 0x4C4-0x54, "");
static_assert(U(m_tTimeOnline) == 0x4C8-0x54 && U(m_data) == 0x4D0-0x54 && U(m_nPose) == 0x740-0x54 && U(m_nEmotin) == 0x744-0x54, "");
static_assert(U(m_dwXP) == 0x748-0x54 && U(m_nSynDressArmorType) == 0x74C-0x54 && U(m_setSlowHealUp2Life) == 0x750-0x54 && U(m_setSlowHealUp2Mana) == 0x75C-0x54, "");
static_assert(U(m_setSlowHealUp2Soul) == 0x768-0x54 && U(m_dwPart101) == 0x774-0x54 && U(m_tPart116) == 0x778-0x54 && U(m_dwLastCoolShow) == 0x780-0x54, "");
static_assert(U(m_pUserWeaponSkillSet) == 0x784-0x54 && U(m_pBattleSystem) == 0x788-0x54 && U(m_tFight) == 0x78C-0x54 && U(m_tXp) == 0x794-0x54, "");
static_assert(U(m_tPK) == 0x79C-0x54 && U(m_tSlowHealLife) == 0x7A4-0x54 && U(m_tSlowHealMana) == 0x7AC-0x54 && U(m_tSlowHealSoul) == 0x7B4-0x54, "");
static_assert(U(m_tAutoHealLife) == 0x7BC-0x54 && U(m_tEquipmentDurability) == 0x7C4-0x54 && U(m_tAutoHealMaxLife) == 0x7CC-0x54 && U(m_nFightRate) == 0x7D4-0x54, "");
static_assert(U(m_nFightPause) == 0x7D8-0x54 && U(m_link) == 0x7DC-0x54 && U(m_bDelThis) == 0x7E8-0x54 && U(m_idSocket) == 0x7EA-0x54, "");
static_assert(U(m_tSecondGate) == 0x7EC-0x54 && U(m_tMinuteGate) == 0x7F4-0x54 && U(m_mapEquipmentsUsed) == 0x7FC-0x54 && U(m_nTeamXP) == 0x808-0x54, "");
static_assert(U(m_ucTeamStatus) == 0x80C-0x54 && U(m_ucTeamMemberAmount) == 0x80D-0x54 && U(m_dwJoinTeamTime) == 0x810-0x54 && U(m_dwTeamShareExp) == 0x814-0x54, "");
static_assert(U(m_idStatus125Target) == 0x818-0x54 && U(m_infoForgeTest) == 0x81C-0x54 && U(m_bXpExtension) == 0x820-0x54 && U(m_tPractise) == 0x824-0x54, "");
static_assert(U(m_nPractisePoint) == 0x82C-0x54 && U(m_infoExtraExpPart98) == 0x830-0x54 && U(m_tExtraExp) == 0x83C-0x54 && U(m_setVarData) == 0x844-0x54, "");
static_assert(U(m_setPart94) == 0x850-0x54 && U(m_ucRedFlowerRank) == 0x85C-0x54 && U(m_ucRedFlowerRank2) == 0x85D-0x54 && U(m_ucWhiteFlowerRank) == 0x85E-0x54, "");
static_assert(U(m_ucWhiteFlowerRank2) == 0x85F-0x54 && U(m_idBoutMap) == 0x860-0x54 && U(m_posBout00) == 0x864-0x54 && U(m_posBout11) == 0x86C-0x54, "");
static_assert(U(m_idBoutTarget) == 0x874-0x54 && U(m_bBoutInviter) == 0x878-0x54 && U(m_nPart100) == 0x87C-0x54 && U(m_nPkGameKill) == 0x880-0x54, "");
static_assert(U(m_nPkGameLev) == 0x884-0x54 && U(m_i64PkGameExp) == 0x888-0x54 && U(m_nPkGameGroup) == 0x890-0x54 && U(m_dwPkGameDieTime) == 0x894-0x54, "");
static_assert(U(m_dwBusinessStartTime) == 0x898-0x54 && U(m_nBatchBrooderSize) == 0x89C-0x54 && U(m_ucSpendEmoneyStatus) == 0x8A0-0x54 && U(m_nPart64) == 0x8A4-0x54, "");
static_assert(U(m_ApplyFriendidArray) == 0x8A8-0x54 && U(m_nApplyFriendAmount) == 0x8B4-0x54 && U(m_idMountedEudemon) == 0x8B8-0x54 && U(m_dwMountPart103) == 0x8BC-0x54, "");
static_assert(U(m_ucMountPart104) == 0x8C0-0x54 && U(m_ucMounted) == 0x8C1-0x54 && U(m_dwPasswordCardId) == 0x8C4-0x54 && U(m_setDataByte) == 0x8C8-0x54, "");
static_assert(U(m_ucPwdCheckPos) == 0x8E2-0x54 && U(m_ucPwdCancelPos) == 0x8E5-0x54 && U(m_nPwdCheckType) == 0x8E8-0x54 && U(m_nXpMagicType) == 0x8EC-0x54, "");
static_assert(U(m_nBattleLevXpBonus) == 0x8F0-0x54 && U(m_ucMainCastleLev) == 0x8F4-0x54 && U(m_pBizPartner) == 0x8F8-0x54 && U(m_tBitten) == 0x8FC-0x54, "");
static_assert(U(m_bVipLocalReborn) == 0x904-0x54 && U(m_idWarRecordMap) == 0x908-0x54 && U(m_nWarRecordX) == 0x90C-0x54 && U(m_nWarRecordY) == 0x910-0x54, "");
static_assert(U(m_cAgeType) == 0x914-0x54 && U(m_dwFatigueStart) == 0x918-0x54 && U(m_nFatigueOfflineAdd) == 0x91C-0x54 && U(m_nFatigueOnlineSecs) == 0x920-0x54, "");
static_assert(U(m_nFatigueOfflineSecs) == 0x924-0x54 && U(m_tPart114) == 0x928-0x54 && U(m_tPart107) == 0x930-0x54 && U(m_nSynWarBeKilled) == 0x938-0x54, "");
static_assert(U(m_nSynWarKill) == 0x93C-0x54 && U(m_nSynWarMoney) == 0x940-0x54 && U(m_bQuizShowAward) == 0x944-0x54 && U(m_nUplevtimeInQuiz) == 0x948-0x54, "");
static_assert(U(m_nQuizType) == 0x94C-0x54 && U(m_nQuizTotalScore) == 0x950-0x54 && U(m_nQuizPart105) == 0x954-0x54 && U(m_nQuizPart106) == 0x958-0x54, "");
static_assert(U(m_ucQuizAnswered) == 0x95C-0x54 && U(m_pContactPerson) == 0x960-0x54 && U(m_idGodTranslateMap) == 0x964-0x54 && U(m_nGodTranslateX) == 0x968-0x54, "");
static_assert(U(m_nGodTranslateY) == 0x96C-0x54 && U(m_pShortcutKeyData) == 0x970-0x54 && U(m_pEudemonOfficial) == 0x974-0x54 && U(m_tEudemonOfficial) == 0x978-0x54, "");
static_assert(sizeof(MK_GODTRANSLATE_POS) == 0xC && offsetof(MK_GODTRANSLATE_POS, idMap) == 0 && offsetof(MK_GODTRANSLATE_POS, nPosX) == 4 && offsetof(MK_GODTRANSLATE_POS, nPosY) == 8 && U(m_nGodTranslateX) == U(m_idGodTranslateMap) + 4 && U(m_nGodTranslateY) == U(m_idGodTranslateMap) + 8, "");
static_assert(sizeof(static_cast<void (CUser::*)(OBJID)>(&CUser::BuySkillUplevTime)) > 0 && sizeof(static_cast<void (CUser::*)(int, const char*, bool)>(&CUser::SetShortcutKey)) > 0 && sizeof(static_cast<void (CUser::*)()>(&CUser::SendShortcutKey)) > 0, "");
static_assert(sizeof(static_cast<void (CUser::*)(int)>(&CUser::SendPasswordCardQuestion)) > 0 && sizeof(static_cast<bool (CUser::*)(int, const BYTE*, int)>(&CUser::CheckPasswordCard)) > 0 && sizeof(static_cast<bool (CUser::*)(const BYTE*, const int*, int)>(&CUser::CompareCard)) > 0 && sizeof(static_cast<void (CUser::*)(DWORD)>(&CUser::EraseCard3)) > 0 && sizeof(static_cast<void (CUser::*)(int)>(&CUser::UseBiteMagic)) > 0 && sizeof(static_cast<void (CUser::*)()>(&CUser::ProcessNobilityAction)) > 0 && sizeof(static_cast<bool (CUser::*)(int)>(&CUser::AddGodTimePart120)) > 0, "");
static_assert(sizeof(static_cast<bool (CUser::*)(int*, int*, int*)>(&CUser::CanGodTranslate)) > 0 && sizeof(static_cast<void (CUser::*)(int)>(&CUser::UseGodTranslate)) > 0 && sizeof(static_cast<void (CUser::*)(MK_GODTRANSLATE_POS)>(&CUser::SetGodTranslatePos)) > 0, "");
static_assert(U(m_pControlCenter) == 0x980-0x54 && U(m_pEudStorageSet) == 0x984-0x54 && U(m_ucWingLev) == 0x988-0x54 && U(m_fSoulValueRest) == 0x98C-0x54, "");
static_assert(U(m_dwPart5) == 0x990-0x54 && U(m_dwEvocatorDelay) == 0x994-0x54 && U(m_pIpLog) == 0x998-0x54 && U(m_pSuspicion) == 0x99C-0x54, "");
static_assert(U(m_idNewTrainBackMap) == 0x9A0-0x54 && U(m_nNewTrainBackX) == 0x9A4-0x54 && U(m_nNewTrainBackY) == 0x9A8-0x54 && U(m_bNewTraining) == 0x9AC-0x54, "");
static_assert(U(m_idNewTrainMagicType) == 0x9B0-0x54 && U(m_idNewTrainNpc) == 0x9B4-0x54 && U(m_tNewTrain) == 0x9B8-0x54 && U(m_ucPart108) == 0x9C0-0x54, "");
static_assert(U(m_bNewTrain) == 0x9C1-0x54 && U(m_dwNewTrainStamp) == 0x9C4-0x54 && U(m_dwPart109) == 0x9C8-0x54 && U(m_setSubUser) == 0x9CC-0x54, "");
static_assert(U(m_setDelSubUser) == 0x9D8-0x54 && U(m_infoMainUser) == 0x9E4-0x54 && U(m_bAllQuit) == 0xA08-0x54, "");
static_assert(sizeof(MK_USER_TUTOR_SHARE) == 0x38 && offsetof(MK_USER_TUTOR_SHARE, fShare) == 0x18 && offsetof(MK_USER_TUTOR_SHARE, fPart48) == 0x30 && sizeof(EXPSHARE_INFO) == 0x10 && sizeof(SUBUSER_INFO) == 0x24 && sizeof(MK_ONTIMER_INFO) == 0x0C, "");
static_assert(sizeof(TUTORCONTRI_INFO) == 0x24 && sizeof(FELLOWSTUDENT_INFO) == 0x14 && sizeof(TUTORCONTRI_SET) == 0x0C && U(m_mapStudentContri) == 0x370-0x54 && U(m_setFellowStudent) == 0x37C-0x54, "");
static_assert(sizeof(CMyArray<__int64, 4>) == 0x20 && sizeof(CMyArray<OBJID, 3>) == 0x0C && sizeof(Array<int>) == 0x0C && sizeof(CAutoLink<CMonster>) == 0x0C && sizeof(CTimeOut) == 8 && sizeof(CTimeOutMS) == 8 && sizeof(MK_DEFENCE_INFO) == 0x20, "");
static_assert(offsetof(UserInfoStruct, dwStatus) == 0x13C && offsetof(UserInfoStruct, ucPkMode) == 0x140 && offsetof(UserInfoStruct, usEnergy) == 0x142 && offsetof(UserInfoStruct, dwMonsterType) == 0x14C && offsetof(UserInfoStruct, dwMonsterSecs) == 0x150 && offsetof(UserInfoStruct, usDisableFlag) == 0x174, "");
#undef	U

static_assert(offsetof(CMapGroup, m_tmEvent) == 0x0C && offsetof(CMapGroup, m_tmHourly) == 0x14 && offsetof(CMapGroup, m_pDb) == 0x24, "");
static_assert(offsetof(CMapGroup, m_pRoleManager) == 0x2C && offsetof(CMapGroup, m_pUserManager) == 0x30 && offsetof(CMapGroup, m_pNpcManager) == 0x34 && offsetof(CMapGroup, m_pSynManager) == 0x38, "");
static_assert(offsetof(CMapGroup, m_pLeaveWord) == 0x3C && offsetof(CMapGroup, m_pGameAction) == 0x40 && offsetof(CMapGroup, m_pMercenaryTask) == 0x44 && offsetof(CMapGroup, m_pAnnounce) == 0x48, "");
static_assert(offsetof(CMapGroup, m_pMessagePublish) == 0x4C && offsetof(CMapGroup, m_pAdvertManager) == 0x50 && offsetof(CMapGroup, m_pBout) == 0x54 && offsetof(CMapGroup, m_pPKGameMgr) == 0x58, "");
static_assert(offsetof(CMapGroup, m_pFamilyFightMgr) == 0x5C && offsetof(CMapGroup, m_pDonationSortMgr) == 0x60 && offsetof(CMapGroup, m_pOnlineEudemonMgr) == 0x64 && offsetof(CMapGroup, m_pRemoteBoothMgr) == 0x68, "");
static_assert(offsetof(CMapGroup, m_pBoothMgr) == 0x6C && offsetof(CMapGroup, m_pSynWarMgr) == 0x70 && offsetof(CMapGroup, m_pMagicDataDefault) == 0x74 && offsetof(CMapGroup, m_pEudemonDataDefault) == 0x9C, "");
static_assert(sizeof(CMapGroup) == 0xA0, "");

static_assert(offsetof(CTeam, m_setMember) == 0x04 && sizeof(CAutoLinkSet<CUser>) == 0x14 && offsetof(CTeam, m_tPart80) == 0x18 && offsetof(CTeam, m_tSendTeamPos) == 0x20 && offsetof(CTeam, m_bNearLeader) == 0x28 && offsetof(CTeam, m_tXpShare) == 0x2C && offsetof(CTeam, m_i64XpShareExpTotal) == 0x38, "");
static_assert(offsetof(CTeam, m_nTeamXPUseCount) == 0x74 && offsetof(CTeam, m_nTeamXPLevel) == 0x78 && offsetof(CTeam, m_nTeamXPNewLevel) == 0x7C && offsetof(CTeam, m_nTeamXPPercent) == 0x84 && offsetof(CTeam, m_tTeamXPStep) == 0x88 && offsetof(CTeam, m_tTeamXPHold) == 0x90, "");
static_assert(offsetof(CTeam, m_nChangMapCounts) == 0x98 && offsetof(CTeam, m_nTeamXPKillMonsterAmount) == 0x9C && offsetof(CTeam, m_nMsgTeamXpStampTimes) == 0xA0 && offsetof(CTeam, m_tCreate) == 0xA4 && sizeof(TeamInfoStruct) == 0x24 && offsetof(TeamInfoStruct, bCloseMoney) == 0x1C && offsetof(TeamInfoStruct, bCloseAutoInvite) == 0x20, "");
static_assert(offsetof(CTeam, m_setIdUser) == 0x40 && offsetof(CTeam, m_TeamShapeSetIdUser) == 0x4C && offsetof(CTeam, m_id) == 0x58, "");
static_assert(offsetof(CTeam, m_idLeader) == 0x5C && offsetof(CTeam, m_idProcess) == 0x60 && offsetof(CTeam, m_fClosed) == 0x64 && offsetof(CTeam, m_bCloseGemAccess) == 0x67, "");
static_assert(offsetof(CTeam, m_bCloseEudemonAccess) == 0x68 && offsetof(CTeam, m_bCloseAutoInvite) == 0x6A && offsetof(CTeam, m_tGuidingTime) == 0x6C && offsetof(CTeam, m_nTeamXPUseLevel) == 0x80, "");
static_assert(sizeof(CTeam) == 0xA8 && MIN_TEAM_XP_LEVEL == 0 && MAX_TEAM_XP_LEVEL == 3, "");

static_assert(sizeof(CFriendData) == 0x24 && offsetof(CFriendData, m_Info) == 0x08 && sizeof(CFriend) == 0x34 && offsetof(CFriend, m_tLeaveWord) == 0x24, "");
static_assert(sizeof(CEnemy) == 0x18 && offsetof(CEnemy, m_pOwner) == 0x10 && offsetof(CEnemy, m_idProcess) == 0x14, "");
static_assert(offsetof(CBooth, m_pUser) == 0x10 && offsetof(CBooth, m_id) == 0x14 && offsetof(CBooth, m_szCryOut) == 0x28 && offsetof(CBooth, m_bPart9) == 0x128, "");
static_assert(offsetof(CBooth, m_dwPart10) == 0x12C && offsetof(CBooth, m_idProcess) == 0x130 && offsetof(CBooth, m_bEnterMap) == 0x134 && sizeof(CBooth) == 0x138, "");
static_assert(sizeof(CBooth::GOODS_ST) == 0x10 && offsetof(CBooth::GOODS_ST, nMoney) == 0x08 && offsetof(CBooth::GOODS_ST, nEmoney) == 0x0C, "");
static_assert(offsetof(CBooth, m_setGoods) == 0x04 && offsetof(CBooth, m_nPosX) == 0x1C && offsetof(CBooth, m_nDir) == 0x24, "");
static_assert(offsetof(CSquareDeal, m_iface1) == 0x04 && offsetof(CSquareDeal, m_iface2) == 0x0C && offsetof(CSquareDeal, m_pUser1) == 0x14 && offsetof(CSquareDeal, m_setItem1) == 0x1C, "");
static_assert(offsetof(CSquareDeal, m_nMoney1) == 0x3C && offsetof(CSquareDeal, m_nEmoney1) == 0x44 && offsetof(CSquareDeal, m_nEmoney2) == 0x48 && offsetof(CSquareDeal, m_bClickOK1) == 0x4C, "");
static_assert(offsetof(CSquareDeal, m_bTradeSuccess) == 0x4E && offsetof(CSquareDeal, m_nPlunderWarn) == 0x50 && sizeof(CSquareDeal) == 0x54, "");
static_assert(sizeof(CUserWeaponSkill) == 0x20 && offsetof(CUserWeaponSkill, m_pRes) == 0x1C, "");
static_assert(offsetof(CSynAttr, m_pData) == 0x14 && offsetof(CSynAttr, m_nProfferInc) == 0x18 && offsetof(CSynAttr, m_idProcess) == 0x1C && offsetof(CSynAttr, m_pUser) == 0x20, "");
static_assert(offsetof(CSynAttr, m_linkSyn) == 0x2C && offsetof(CSynAttr, m_pSynUserEudSortMgr) == 0x38 && sizeof(CSynAttr) == 0x3C && SYNATTRDATA_EMPLOYTIME == 13, "");
static_assert(sizeof(SynAttrInfoStruct) == 0x20 && offsetof(SynAttrInfoStruct, usMantle) == 8 && offsetof(SynAttrInfoStruct, usRankShow) == 0x0A && offsetof(SynAttrInfoStruct, usRank) == 0x0C && offsetof(SynAttrInfoStruct, nProffer) == 0x10 && offsetof(SynAttrInfoStruct, nProfferInc) == 0x14 && offsetof(SynAttrInfoStruct, nTitle) == 0x18 && offsetof(SynAttrInfoStruct, ucLevel) == 0x1C, "");
static_assert(offsetof(CFamily, m_pData) == 0x08 && offsetof(CFamily, m_mapMember) == 0x0C && FAMILYDATA_family_name == 1 && FAMILYDATA_MONEY == 6 && FAMILYDATA_STAR_TOWER == 0x16, "");
static_assert(offsetof(CPartner, m_pData) == 0x08 && offsetof(CPartner, m_tLeaveWord) == 0x0C && offsetof(CPartner, m_idProcess) == 0x14 && sizeof(CPartner) == 0x18, "");
static_assert(offsetof(CBizPartner, m_pOwner) == 0x04 && offsetof(CBizPartner, m_pPartnerSet) == 0x10 && offsetof(CBizPartner, m_tCheck) == 0x14 && offsetof(CBizPartner, m_idProcess) == 0x1C && sizeof(CBizPartner) == 0x20, "");
static_assert(sizeof(PARTNERINFO) == 0x20 && offsetof(PARTNERINFO, nHoursLeft) == 0x04 && offsetof(PARTNERINFO, dwLookFace) == 0x08 && offsetof(PARTNERINFO, szName) == 0x0C && offsetof(PARTNERINFO, bOnline) == 0x1C && MAX_PARTNER_AMOUNT == 20 && PARTNER_PROBATION_HOURS == 72, "");
static_assert(sizeof(CONTACTINFO) == 0x1C && offsetof(CONTACTINFO, szName) == 0x04 && offsetof(CONTACTINFO, dwPart18) == 0x14 && offsetof(CONTACTINFO, nLeaveWordTime) == 0x18, "");
static_assert(offsetof(CContactPerson, m_setContact) == 0x04, "");
static_assert(sizeof(CTeamShape) == 0x40 && MAX_DIR == 8, "");
static_assert(offsetof(CTeamShapeSet, m_usMaxAmount) == 0x04 && offsetof(CTeamShapeSet, m_setShape) == 0x08 && sizeof(CTeamShapeSet) == 0x14, "");
#undef	REL
#endif

TEST_CLASS(MapGroupRoleHeadersTests)
{
public:
	TEST_METHOD(UserBases)
	{
		CUser* p = (CUser*)0x10000;
		Assert::AreEqual(0, (int)((char*)static_cast<CGameObj*>(p) - (char*)p));
		Assert::AreEqual(8, (int)((char*)static_cast<CRole*>(p) - (char*)p));
		Assert::AreEqual(8, (int)((char*)static_cast<IRole*>(p) - (char*)p));
		Assert::AreEqual(0x0C, (int)((char*)static_cast<IMapThing*>(p) - (char*)p));
		Assert::AreEqual((int)(8 + sizeof(CRole)), (int)((char*)(IUserStorage*)p - (char*)p));
		Assert::AreEqual((int)(8 + sizeof(CRole) + 4), (int)((char*)(IChangeTeam*)p - (char*)p));
	}

#ifdef	NDEBUG
	template<class F> static int Slot(F f)
	{
		struct { unsigned char* p; int nAdjust; } pmf = { 0, -1 };
		static_assert(sizeof(F) == 8, "");
		memcpy(&pmf, &f, sizeof(f));
		if (pmf.nAdjust != 0)
			return -1000 - pmf.nAdjust;
		unsigned char* p = pmf.p;
		while (p[0] == 0xE9)
			p += 5 + *(int*)(p + 1);
		if (p[0] == 0x8B && p[1] == 0x01 && p[2] == 0xFF && p[3] == 0x60)
			return p[4] / 4;
		if (p[0] == 0x8B && p[1] == 0x01 && p[2] == 0xFF && p[3] == 0xA0)
			return *(int*)(p + 4) / 4;
		if (p[0] == 0x8B && p[1] == 0x01 && p[2] == 0xFF && p[3] == 0x20)
			return 0;
		if (p[0] == 0x8B && p[1] == 0x44 && p[2] == 0x24 && p[3] == 0x04 && p[4] == 0x8B && p[5] == 0x00 && p[6] == 0xFF && p[7] == 0x60)
			return p[8] / 4;
		if (p[0] == 0x8B && p[1] == 0x44 && p[2] == 0x24 && p[3] == 0x04 && p[4] == 0x8B && p[5] == 0x00 && p[6] == 0xFF && p[7] == 0xA0)
			return *(int*)(p + 8) / 4;
		return -1 - 0x100 * p[0] - 0x10000 * p[1];
	}

	TEST_METHOD(UserPrimarySlots)
	{
		Assert::AreEqual(4, Slot(&CUser::FindAroundObj));
		Assert::AreEqual(5, Slot(&CUser::FindAroundUser));
		Assert::AreEqual(6, Slot(&CUser::QueryWeapenSkill));
		Assert::AreEqual(7, Slot(&CUser::GetMate));
		Assert::AreEqual(8, Slot(&CUser::GetSex));
		Assert::AreEqual(9, Slot(&CUser::SetEmotion));
		Assert::AreEqual(10, Slot(&CUser::GetMoney));
		Assert::AreEqual(11, Slot(&CUser::GetMoneySaved));
		Assert::AreEqual(12, Slot(&CUser::GetMateID));
		Assert::AreEqual(13, Slot(&CUser::GetMagicAttack));
		Assert::AreEqual(14, Slot(&CUser::GetDefence2));
		Assert::AreEqual(15, Slot(&CUser::SpendEMoney));
		Assert::AreEqual(16, Slot(&CUser::GetEnergyCostRate));
		Assert::AreEqual(17, Slot(&CUser::GetEnergyRate2));
		Assert::AreEqual(18, Slot(&CUser::SpendEnergyTimes));
		Assert::AreEqual(19, Slot(&CUser::IsEnergyEnough));
		Assert::AreEqual(20, Slot(&CUser::RecoverEnergy));
		Assert::AreEqual(21, Slot(&CUser::SetPart99));
		Assert::AreEqual(22, Slot(&CUser::GetPart99));
		Assert::AreEqual(23, Slot(&CUser::GetStatus));
		Assert::AreEqual(24, Slot(&CUser::ClearAllStatus));
		Assert::AreEqual(25, Slot(&CUser::IncLev));
		Assert::AreEqual(26, Slot(&CUser::AllotPoint));
		Assert::AreEqual(27, Slot(&CUser::GetAttackTargetID));
		Assert::AreEqual(28, Slot(&CUser::BroadcastTeamLife));
		Assert::AreEqual(29, Slot(&CUser::BroadcastTeamMana));
		Assert::AreEqual(30, Slot(&CUser::BroadcastTeamPos));
		Assert::AreEqual(31, Slot(&CUser::BroadcastTeamLev));
		Assert::AreEqual(32, Slot(&CUser::ProcessPk));
		Assert::AreEqual(33, Slot(&CUser::GetLevTotalEx));
		Assert::AreEqual(34, Slot(&CUser::GetNecklaceTypeID));
		Assert::AreEqual(35, Slot(&CUser::GetRingRTypeID));
		Assert::AreEqual(36, Slot(&CUser::GetRingLTypeID));
		Assert::AreEqual(37, Slot(&CUser::GetShoesTypeID));
		Assert::AreEqual(38, Slot(&CUser::GetMedal));
		Assert::AreEqual(39, Slot(&CUser::GetMedalSelect));
		Assert::AreEqual(40, Slot(&CUser::SetMedalSelect));
		Assert::AreEqual(41, Slot(&CUser::GetTitle));
		Assert::AreEqual(42, Slot(&CUser::GetMetempsychosis));
		Assert::AreEqual(43, Slot(&CUser::GetMaxLifePercent));
		Assert::AreEqual(44, Slot(&CUser::SetDelThis));
		Assert::AreEqual(45, Slot(&CUser::IsAutoAllot));
		Assert::AreEqual(46, Slot(&CUser::IsNewbie));
		Assert::AreEqual(47, Slot(static_cast<void (CUser::*)(USHORT, LPCTSTR, bool)>(&CUser::BroadcastMapMsg)));
		Assert::AreEqual(48, Slot(static_cast<void (CUser::*)(LPCTSTR, bool)>(&CUser::BroadcastMapMsg)));
		Assert::AreEqual(49, Slot(static_cast<void (CUser::*)(CNetMsg*, bool)>(&CUser::BroadcastMapMsg)));
		Assert::AreEqual(50, Slot(static_cast<bool (CUser::*)(int, const char*, ...)>(&CUser::SendSysMsg)));
		Assert::AreEqual(51, Slot(&CUser::SendMessageBox));
		Assert::AreEqual(52, Slot(&CUser::SendDataArray));
		Assert::AreEqual(53, Slot(&CUser::GetMasterSynID));
		Assert::AreEqual(54, Slot(&CUser::GetMemberTitle));
		Assert::AreEqual(55, Slot(&CUser::SetNobilityRank));
		Assert::AreEqual(56, Slot(&CUser::IsAgent));
		Assert::AreEqual(57, Slot(&CUser::QueryAgent));
		Assert::AreEqual(58, Slot(&CUser::GetWeightLimit));
		Assert::AreEqual(59, Slot(&CUser::SpendMoney));
		Assert::AreEqual(60, Slot(&CUser::GainMoney));
		Assert::AreEqual(61, Slot(&CUser::GainEmoney));
		Assert::IsTrue(Slot(static_cast<bool (CUser::*)(const char*, ...)>(&CUser::SendSysMsg)) <= -1000);
	}
#endif
};
