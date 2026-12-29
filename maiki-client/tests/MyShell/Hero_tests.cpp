#include "CppUnitTest.h"
#include <cstddef>
#include <type_traits>
#include "Hero.h"
#include "MsgInteract.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");
static_assert(sizeof(HERO_RECORD1C04) == 0x30 && offsetof(HERO_RECORD1C04, dwData04) == 4 && offsetof(HERO_RECORD1C04, dwData10) == 0x10 && offsetof(HERO_RECORD1C04, bData1C) == 0x1C && offsetof(HERO_RECORD1C04, bData1D) == 0x1D && offsetof(HERO_RECORD1C04, dwData28) == 0x28, "");
static_assert(sizeof(SynMemberInfo) == 0x58, "");
static_assert(offsetof(SynMemberInfo, bOnLine) == 0x4 && offsetof(SynMemberInfo, dwData0C) == 0xC && offsetof(SynMemberInfo, nProffer) == 0x10 && offsetof(SynMemberInfo, usRank) == 0x14 && sizeof(((SynMemberInfo*)0)->usRank) == 2 && offsetof(SynMemberInfo, ucProfession) == 0x16 && offsetof(SynMemberInfo, ucNobilityRank) == 0x17, "");
static_assert(offsetof(SynMemberInfo, sPk) == 0x18 && offsetof(SynMemberInfo, dwLookFace) == 0x1C && offsetof(SynMemberInfo, szName) == 0x20 && offsetof(SynMemberInfo, szMate) == 0x30 && offsetof(SynMemberInfo, dwData4C) == 0x40, "");
static_assert(offsetof(HeroInfo63F0, setInfo0) == 0 && offsetof(HeroInfo63F0, setInfo0) < offsetof(HeroInfo63F0, dwData10) && offsetof(HeroInfo63F0, dwData10) + 0x10 == offsetof(HeroInfo63F0, dwData20), "");
static_assert(sizeof(HeroEudInfo62A0) == 0x1C && offsetof(HeroEudInfo62A0, dwData04) == 0x4 && offsetof(HeroEudInfo62A0, dwType) == 0xC && offsetof(HeroEudInfo62A0, usData10) == 0x10 && offsetof(HeroEudInfo62A0, dwData14) == 0x14 && offsetof(HeroEudInfo62A0, dwData18) == 0x18, "");
static_assert(sizeof(HeroInfo1510) == 0x50 && offsetof(HeroInfo1510, usData14) == 0x14 && offsetof(HeroInfo1510, i64Data28) == 0x28 && offsetof(HeroInfo1510, dwData38) == 0x38 && offsetof(HeroInfo1510, dwData3C) == 0x3C && offsetof(HeroInfo1510, dwData44) == 0x44, "");
static_assert(sizeof(HeroRecord14AC) == 0x1C && offsetof(HeroRecord14AC, usData04) == 4 && offsetof(HeroRecord14AC, usData06) == 6 && offsetof(HeroRecord14AC, szName) == 8 && offsetof(HeroRecord14AC, bData18) == 0x18, "");
static_assert(sizeof(HeroRecord1448) == 0x28 && offsetof(HeroRecord1448, szData10) == 0x10 && offsetof(HeroRecord1448, dwData20) == 0x20 && offsetof(HeroRecord1448, dwData24) == 0x24, "");
static_assert(sizeof(HeroRecord61E0) == 0x50 && offsetof(HeroRecord61E0, dwData40) == 0x40 && offsetof(HeroRecord61E0, dwData48) == 0x48 && offsetof(HeroRecord61E0, dwData4C) == 0x4C, "");
static_assert(sizeof(HeroRecord2780) == 0x58 && offsetof(HeroRecord2780, dwData04) == 0x04 && offsetof(HeroRecord2780, dwData10) == 0x10 && offsetof(HeroRecord2780, wData14) == 0x14 && offsetof(HeroRecord2780, bData16) == 0x16 && offsetof(HeroRecord2780, bData17) == 0x17 && offsetof(HeroRecord2780, wData18) == 0x18 && offsetof(HeroRecord2780, szName) == 0x20 && offsetof(HeroRecord2780, szText) == 0x30, "");
static_assert(sizeof(HeroRecord27B0) == 0x1C && offsetof(HeroRecord27B0, nData10) == 0x10 && offsetof(HeroRecord27B0, nData14) == 0x14 && offsetof(HeroRecord27B0, dwData18) == 0x18, "");
static_assert(sizeof(PlayerLinkRec) == 0x40 && offsetof(PlayerLinkRec, usStatus) == 4 && offsetof(PlayerLinkRec, szName) == 6 && offsetof(PlayerLinkRec, setId18) == 0x18 && offsetof(PlayerLinkRec, setId2C) == 0x2C, "");
static_assert(CHero::TF_MAX == 2, "");
static_assert(std::is_same<decltype(&CHero::GetRecord149C), PlayerLinkRec* (CHero::*)(OBJID, OBJID)>::value && std::is_same<decltype(&CHero::SetRecord61E0), void (CHero::*)(DWORD, DWORD, DWORD, DWORD, int)>::value, "");
static_assert(std::is_same<decltype(&CHero::CopyTalkWords), BOOL (CHero::*)(const char*, char*, char*, int, OBJID&)>::value && std::is_same<decltype(&CHero::SendDataArray63), void (CHero::*)(DWORD, DWORD)>::value, "");
static_assert(sizeof(CHeroData6298) == 8, "");
static_assert(offsetof(HeroInfo63F0, dwData20) + 0xC == offsetof(HeroInfo63F0, setInfo1) && offsetof(HeroInfo63F0, setInfo1) < offsetof(HeroInfo63F0, str3C) && offsetof(HeroInfo63F0, str3C) < offsetof(HeroInfo63F0, dwData4C), "");
static_assert(offsetof(HeroInfo63F0, dwData4C) < offsetof(HeroInfo63F0, str50) && offsetof(HeroInfo63F0, str50) < offsetof(HeroInfo63F0, dwData60) && offsetof(HeroInfo63F0, dwData60) + 4 == offsetof(HeroInfo63F0, ucData64), "");
static_assert(offsetof(HeroInfo63F0, ucData64) + 8 == offsetof(HeroInfo63F0, dwData6C), "");
static_assert(offsetof(HeroInfo63F0::Info0, dwData10) > offsetof(HeroInfo63F0::Info0, strName) && offsetof(HeroInfo63F0::Info0, wData14) == offsetof(HeroInfo63F0::Info0, dwData10) + 4 && offsetof(HeroInfo63F0::Info0, wData16) == offsetof(HeroInfo63F0::Info0, dwData10) + 6 && offsetof(HeroInfo63F0::Info0, dwData18) == offsetof(HeroInfo63F0::Info0, dwData10) + 8, "");
static_assert(offsetof(HeroInfo63F0::Info1, dwData0) == 0 && offsetof(HeroInfo63F0::Info1, strName) == 4 && offsetof(HeroInfo63F0::Info1, dwData18) == offsetof(HeroInfo63F0::Info1, dwData14) + 4 && offsetof(HeroInfo63F0::Info1, dwData20) == offsetof(HeroInfo63F0::Info1, dwData14) + 0xC, "");
static_assert(offsetof(SynMemberInfo, dwData44) == 0x44 && sizeof(((SynMemberInfo*)0)->dwData44) == 0x10 && offsetof(SynMemberInfo, dwData54) == 0x54, "");

static_assert(sizeof(CHero::LevelEffect) == 0xC && offsetof(CHero::LevelEffect, pEffect) == 8, "");
static_assert(sizeof(CHero::TaskHead) == 0x28 && sizeof(CHero::TaskHead2) == 0x28 && sizeof(CHero::TaskFileHead) == 0x10, "");
static_assert(offsetof(CHero::TaskHead, nAmountA) == 0x1C && offsetof(CHero::TaskHead, nAmountB) == 0x20 && offsetof(CHero::TaskHead, dwLenName) == 0x24 && offsetof(CHero::TaskHead2, dwData3C) == 4 && offsetof(CHero::TaskHead2, dwLenText) == 0x24, "");

struct HeroProbe : CHero
{
#define HERO_OFF(m) static size_t m##_off() { return offsetof(HeroProbe, m); } static size_t m##_size() { return sizeof(((HeroProbe*)0)->m); }
    HERO_OFF(m_setData1418) HERO_OFF(m_dwData1428) HERO_OFF(m_strData142C) HERO_OFF(m_dwData143C) HERO_OFF(m_dwData1440) HERO_OFF(m_dwData1444) HERO_OFF(m_rec1448) HERO_OFF(m_dwData1470) HERO_OFF(m_rec1474) HERO_OFF(m_setData149C) HERO_OFF(m_setData14AC) HERO_OFF(m_dwData14DC) HERO_OFF(m_info1510) HERO_OFF(m_pszData1560) HERO_OFF(m_bData11C0)
    HERO_OFF(m_bData11C1) HERO_OFF(m_gap1566) HERO_OFF(m_dwLevelShow) HERO_OFF(m_setLevelEffect) HERO_OFF(m_dwData11D8) HERO_OFF(m_dwData11DC) HERO_OFF(m_dwData11E0) HERO_OFF(m_dwData11E4)
    HERO_OFF(m_dwData15A0) HERO_OFF(m_idAccount) HERO_OFF(m_dwAutoManaTime) HERO_OFF(m_dwAutoManaValue) HERO_OFF(m_setListRecord) HERO_OFF(m_mapData1238) HERO_OFF(m_mapData1248)
    HERO_OFF(m_setData1600) HERO_OFF(m_setData1630) HERO_OFF(m_setData1660) HERO_OFF(m_dwLastTalk) HERO_OFF(m_dwData125C) HERO_OFF(m_dwPingDelay) HERO_OFF(m_dwPingSendTime) HERO_OFF(m_bData1268)
    HERO_OFF(m_gap16A1) HERO_OFF(m_dwData126C) HERO_OFF(m_dwData1270) HERO_OFF(m_dwData1274) HERO_OFF(m_posAlign) HERO_OFF(m_dataMoney) HERO_OFF(m_dwAutoAllot) HERO_OFF(m_dwData1288)
    HERO_OFF(m_dwLifeForeCast) HERO_OFF(m_dwLastLifeSync) HERO_OFF(m_gap178C) HERO_OFF(m_bFirstAtk) HERO_OFF(m_dwXpTimeLimit) HERO_OFF(m_dwXpFullTime) HERO_OFF(m_dwXpStartTime) HERO_OFF(m_dwXp2Time)
    HERO_OFF(m_dwXp2Start) HERO_OFF(m_dwData12B4) HERO_OFF(m_dwKoCount) HERO_OFF(m_bData12BC) HERO_OFF(m_gap17B5) HERO_OFF(m_timeDie) HERO_OFF(m_timeGhost) HERO_OFF(m_bCanSetHelpTips)
    HERO_OFF(m_gap17C1) HERO_OFF(m_dwData17C4) HERO_OFF(m_dwData12CC) HERO_OFF(m_objKoEffect) HERO_OFF(m_gap17DC) HERO_OFF(m_nLoopTime) HERO_OFF(m_bShowFlyHelp) HERO_OFF(m_gap17E5)
    HERO_OFF(m_dwLoginTime) HERO_OFF(m_dwStayTime) HERO_OFF(m_dwStartTime) HERO_OFF(m_bSetHelpTip) HERO_OFF(m_nShowIndex) HERO_OFF(m_nResetIndex) HERO_OFF(m_setHelpTip) HERO_OFF(m_setTips)
    HERO_OFF(m_dwTimeSynWarReportLastFlash) HERO_OFF(m_setSynKickDoc) HERO_OFF(m_dwData1834) HERO_OFF(m_wData1838) HERO_OFF(m_gap183A) HERO_OFF(m_dwData183C) HERO_OFF(m_wData1840) HERO_OFF(m_gap1842) HERO_OFF(m_strData1844) HERO_OFF(m_dequeSynWarReport) HERO_OFF(m_mapData1884) HERO_OFF(m_dataEmoney)
    HERO_OFF(m_dataData1958) HERO_OFF(m_dwData136C) HERO_OFF(m_pPackageNormal) HERO_OFF(m_pPackagePet) HERO_OFF(m_pPackageSoul) HERO_OFF(m_pPackageEgg) HERO_OFF(m_idData1A30) HERO_OFF(m_pEquipment)
    HERO_OFF(m_dwData13B0) HERO_OFF(m_dwData13B4) HERO_OFF(m_dwNobility) HERO_OFF(m_dwMetempsychosis) HERO_OFF(m_setFriend) HERO_OFF(m_setFriend1) HERO_OFF(m_idFriendQuery)
    HERO_OFF(m_dwFriendBeginQuery) HERO_OFF(m_bFriendQueryBusy) HERO_OFF(m_bFriendQueryReturn) HERO_OFF(m_idFriendLastApply) HERO_OFF(m_szFriendLastApplyInfo) HERO_OFF(m_szFriendLastAcceptInfo)
    HERO_OFF(m_szNameFriendLastApply) HERO_OFF(m_idFriendQuery1) HERO_OFF(m_dwFriendBeginQuery1) HERO_OFF(m_bFriendQueryBusy1) HERO_OFF(m_bFriendQueryReturn1) HERO_OFF(m_idFriendLastApply1) HERO_OFF(m_szFriendLastApplyInfo1) HERO_OFF(m_szFriendLastAcceptInfo1)
    HERO_OFF(m_szNameFriendLastApply1) HERO_OFF(m_setEnemy) HERO_OFF(m_idEnemyQuery) HERO_OFF(m_dwEnemyBeginQuery) HERO_OFF(m_bEnemyQueryBusy) HERO_OFF(m_bEnemyQueryReturn) HERO_OFF(m_setContact)
    HERO_OFF(m_idContactQuery) HERO_OFF(m_dwContactBeginQuery) HERO_OFF(m_bContactQueryBusy) HERO_OFF(m_bContactQueryReturn) HERO_OFF(m_strContactApplyName) HERO_OFF(m_dwData1BF4) HERO_OFF(m_pItem1BF8) HERO_OFF(m_pItem1BFC) HERO_OFF(m_pItem1C00) HERO_OFF(m_rec1C04) HERO_OFF(m_pAuctionItem) HERO_OFF(m_idAuctionItem) HERO_OFF(m_dwAuctionMoney) HERO_OFF(m_szAuctionName) HERO_OFF(m_szAuctionOwner)
    HERO_OFF(m_dwData1680) HERO_OFF(m_dwData1C64) HERO_OFF(m_dwData1C68) HERO_OFF(m_tmNameAlert) HERO_OFF(m_nPkMode) HERO_OFF(m_objProfessional) HERO_OFF(m_objTeam) HERO_OFF(m_dwData17C0)
    HERO_OFF(m_ucData17C4) HERO_OFF(m_gap1DB9) HERO_OFF(m_szTeamInviter) HERO_OFF(m_szTeamInviterProfession) HERO_OFF(m_dwData17E8) HERO_OFF(m_dwData17EC) HERO_OFF(m_ucData17F0) HERO_OFF(m_gap1DE5)
    HERO_OFF(m_dwData17F4) HERO_OFF(m_gap1DEC) HERO_OFF(m_dwData17F8) HERO_OFF(m_dwLastQueryTeamLeader) HERO_OFF(m_gap1DF8) HERO_OFF(m_objPackage) HERO_OFF(m_objPackage2) HERO_OFF(m_objPackage3)
    HERO_OFF(m_gap1EBC) HERO_OFF(m_objBank) HERO_OFF(m_objTaskDialog) HERO_OFF(m_setSingleHandWeaponSkill) HERO_OFF(m_setDoubleHandWeaponSkill) HERO_OFF(m_setOtherWeaponSkill) HERO_OFF(m_gap1FA0)
    HERO_OFF(m_setMagic) HERO_OFF(m_setMagic2) HERO_OFF(m_dwMagicAttackBegin) HERO_OFF(m_dwMagicAttackBusy) HERO_OFF(m_bMagicAttackBusy) HERO_OFF(m_setLevelExp) HERO_OFF(m_bAutoInvite)
    HERO_OFF(m_bAutoJoin) HERO_OFF(m_gap22FE) HERO_OFF(m_dwData1D70) HERO_OFF(m_nHeightCanJump) HERO_OFF(m_dwBeginUseTransformMagicTime) HERO_OFF(m_dwFlyBegin) HERO_OFF(m_dwFlyDuration)
    HERO_OFF(m_dwTransformBegin) HERO_OFF(m_dwTransformDuration) HERO_OFF(m_bShowAbortTransformDialog) HERO_OFF(m_idData1D90) HERO_OFF(m_bXpSkillEnable) HERO_OFF(m_bTeamSkillEnable)
    HERO_OFF(m_dwLastBump) HERO_OFF(m_idLastSyndicateApply) HERO_OFF(m_idLastSyndicate) HERO_OFF(m_szSyndicateAnnounce) HERO_OFF(m_szSyndicateAnnounceTime) HERO_OFF(m_szActionMessage)
    HERO_OFF(m_nSynListIndex) HERO_OFF(m_setSyndicateMember) HERO_OFF(m_objSynMemberInfo) HERO_OFF(m_gap2604) HERO_OFF(m_QuerySynInfo) HERO_OFF(m_setData2640)
    HERO_OFF(m_setData2650) HERO_OFF(m_dwData2660) HERO_OFF(m_idLastSynAlly) HERO_OFF(m_szLastSynAllyName) HERO_OFF(m_dwData2768) HERO_OFF(m_setData2780) HERO_OFF(m_setData27B0) HERO_OFF(m_wData27E0) HERO_OFF(m_gap27E2)
    HERO_OFF(m_objDummy) HERO_OFF(m_objPlayerDummy) HERO_OFF(m_setPetKept) HERO_OFF(m_setItem4628) HERO_OFF(m_objTrade) HERO_OFF(m_objBooth) HERO_OFF(m_objBoothManager)
    HERO_OFF(m_objBooth2) HERO_OFF(m_objBulletin) HERO_OFF(m_bMousePlayerFixed) HERO_OFF(n_bMousePlayerTerrain) HERO_OFF(m_dwData56F0) HERO_OFF(m_dwData56F4) HERO_OFF(m_idData56F8) HERO_OFF(m_dwData56FC) HERO_OFF(m_szWanted) HERO_OFF(m_szPoliceWanted)
    HERO_OFF(m_objDiceManager) HERO_OFF(m_bChargeUp) HERO_OFF(m_dwTimeChargeUp) HERO_OFF(m_dwChargeUpTotalTime) HERO_OFF(m_gap5858) HERO_OFF(m_objCheck) HERO_OFF(m_setAutoTried) HERO_OFF(m_tmAutoJoin)
    HERO_OFF(m_tmAutoInvite) HERO_OFF(m_idWhoAttackMe) HERO_OFF(m_idMyTarget) HERO_OFF(m_dwTimeWhoAttackMe) HERO_OFF(m_idSpecialTarget) HERO_OFF(m_gap58D0) HERO_OFF(m_setPetInfo)
    HERO_OFF(m_dwData4CD4) HERO_OFF(m_dwData4CD8) HERO_OFF(m_setPet) HERO_OFF(m_setPet2) HERO_OFF(m_setAnnounceList) HERO_OFF(m_infoAnnounce) HERO_OFF(m_setData59C4) HERO_OFF(m_setSchoolMember)
    HERO_OFF(m_setSecSchoolMember) HERO_OFF(m_bQuerySchoolMember) HERO_OFF(m_idLastTeacherApply) HERO_OFF(m_dwData5A3C) HERO_OFF(m_idLastStudentApply) HERO_OFF(m_dwData5A44)
    HERO_OFF(m_szLastTeacherApply) HERO_OFF(m_szLastStudentApply) HERO_OFF(m_setPlayerTask) HERO_OFF(m_setData4E80) HERO_OFF(m_dwData4E90) HERO_OFF(m_infoTask) HERO_OFF(m_dwPlayerTaskListType)
    HERO_OFF(m_setPetItem) HERO_OFF(m_dwMaxPetCall) HERO_OFF(m_gap5B90) HERO_OFF(m_setPetItem2) HERO_OFF(m_setPetItem3) HERO_OFF(m_idData5BB8) HERO_OFF(m_dwData4F30) HERO_OFF(m_wData4F44)
    HERO_OFF(m_gap5BDE) HERO_OFF(m_setMusicInfo) HERO_OFF(m_strCurrentMusic) HERO_OFF(m_strCurrentMusicPlay) HERO_OFF(m_dwLastChangeMusicTimer) HERO_OFF(m_nMusicVolume) HERO_OFF(m_dwData4F9C)
    HERO_OFF(m_gap5C2C) HERO_OFF(m_szServerName) HERO_OFF(m_gap5CB0) HERO_OFF(m_dw91Id) HERO_OFF(m_bData502C) HERO_OFF(m_gap5CB9) HERO_OFF(m_setCombieSkill) HERO_OFF(m_setTask)
    HERO_OFF(m_infoTaskFile) HERO_OFF(m_setTaskState) HERO_OFF(m_setTaskId) HERO_OFF(m_dwTaskData5080) HERO_OFF(m_dwTaskData5084) HERO_OFF(m_dwTaskData5088) HERO_OFF(m_gap5D18) HERO_OFF(m_idCurTask)
    HERO_OFF(m_gap5D20) HERO_OFF(m_dwCurTaskData) HERO_OFF(m_gap5D28) HERO_OFF(m_strCurTask) HERO_OFF(m_dwCurTaskData5D50) HERO_OFF(m_dwCurTaskData50C8) HERO_OFF(m_dwCurTaskData5D58) HERO_OFF(m_strCurTaskText) HERO_OFF(m_setCurTaskItemA) HERO_OFF(m_setCurTaskItemB) HERO_OFF(m_setSyndicatePage)
    HERO_OFF(m_nSynListPage) HERO_OFF(m_gap5DDC) HERO_OFF(m_setRadarMark) HERO_OFF(m_dwData5E10) HERO_OFF(m_dwData5E14) HERO_OFF(m_dwData5184) HERO_OFF(m_dwData5E1C) HERO_OFF(m_dwData5188) HERO_OFF(m_dwData5E24) HERO_OFF(m_dwData5E28) HERO_OFF(m_gap5E2C)
    HERO_OFF(m_dwData5190) HERO_OFF(m_dwData5194) HERO_OFF(m_ucTeamExpFlags) HERO_OFF(m_gap5E39) HERO_OFF(m_bHoldWhisper) HERO_OFF(m_gap5E3B) HERO_OFF(m_strChatFriendLast) HERO_OFF(m_setChatFriend)
    HERO_OFF(m_setChatCur) HERO_OFF(m_setChatNear) HERO_OFF(m_wData523C) HERO_OFF(m_gap5EDE) HERO_OFF(m_dwData5240) HERO_OFF(m_wData5244) HERO_OFF(m_gap5EE6) HERO_OFF(m_dwData5248)
    HERO_OFF(m_dwData524C) HERO_OFF(m_dwData5250) HERO_OFF(m_dwData5254) HERO_OFF(m_dwData5258) HERO_OFF(m_gap5EFC) HERO_OFF(m_dwTableParam) HERO_OFF(m_bTableRequested) HERO_OFF(m_dwData5280)
    HERO_OFF(m_bData5284) HERO_OFF(m_dwData5288) HERO_OFF(m_bData528C) HERO_OFF(m_nData5290) HERO_OFF(m_setPetOrder) HERO_OFF(m_dwCheckWord) HERO_OFF(m_dwData5F48) HERO_OFF(m_dwData52A8)
    HERO_OFF(m_dwCheckWordCopy) HERO_OFF(m_dwData52B0) HERO_OFF(m_dwData52B4) HERO_OFF(m_dwData52B8) HERO_OFF(m_dwData52BC) HERO_OFF(m_dwData52C0) HERO_OFF(m_dwData52C4) HERO_OFF(m_gap5F6C)
    HERO_OFF(m_dwCheckData) HERO_OFF(m_dwData52D8) HERO_OFF(m_dwData52DC) HERO_OFF(m_dwData52E0) HERO_OFF(m_dwData52F8) HERO_OFF(m_dwData52FC) HERO_OFF(m_dwData5300) HERO_OFF(m_dwData5304)
    HERO_OFF(m_dwData5308) HERO_OFF(m_dwData530C) HERO_OFF(m_wData5310) HERO_OFF(m_dwData5314) HERO_OFF(m_dwData5318) HERO_OFF(m_wData5FAC) HERO_OFF(m_gap5FAE) HERO_OFF(m_idData531C) HERO_OFF(m_dwData5FB4) HERO_OFF(m_dwData5FB8) HERO_OFF(m_str52E8)
    HERO_OFF(m_gap5FCC) HERO_OFF(m_wData5FD0) HERO_OFF(m_gap5FD2) HERO_OFF(m_strData5FD4) HERO_OFF(m_gap5FE4) HERO_OFF(m_dwData5320) HERO_OFF(m_dwData5330) HERO_OFF(m_dwData5334) HERO_OFF(m_dwData6000) HERO_OFF(m_dwData6004)
    HERO_OFF(m_dwData5338) HERO_OFF(m_dwData600C) HERO_OFF(m_szData533C) HERO_OFF(m_nMirrorLook) HERO_OFF(m_dwData537C) HERO_OFF(m_dwData5380) HERO_OFF(m_setStepTime) HERO_OFF(m_nStepCount)
    HERO_OFF(m_objLifeSkill) HERO_OFF(m_strData53DC) HERO_OFF(m_strData540C) HERO_OFF(m_setRecord543C) HERO_OFF(m_setRecord546C) HERO_OFF(m_dwData549C) HERO_OFF(m_dwData54A0) HERO_OFF(m_dwData54A4)
    HERO_OFF(m_dwData54A8) HERO_OFF(m_strData54AC) HERO_OFF(m_idData54BC) HERO_OFF(m_dwData54C0) HERO_OFF(m_strData54C4) HERO_OFF(m_dwData54D4) HERO_OFF(m_objCombatRegion) HERO_OFF(m_dwCmdKey)
    HERO_OFF(m_rec61E0) HERO_OFF(m_dwData6230) HERO_OFF(m_dwTimeQueryWeaponSkill) HERO_OFF(m_dwGainAmount) HERO_OFF(m_idGainItemType) HERO_OFF(m_idGainEudemonType) HERO_OFF(m_dwGainItemTime) HERO_OFF(m_dwGainEudemonTime) HERO_OFF(m_dwData624C) HERO_OFF(m_idData6264) HERO_OFF(m_wData6268) HERO_OFF(m_gap626A) HERO_OFF(m_dwData626C) HERO_OFF(m_dwData6270) HERO_OFF(m_dwData6274) HERO_OFF(m_setData6278) HERO_OFF(m_setData6288) HERO_OFF(m_objData6298) HERO_OFF(m_info62A0) HERO_OFF(m_dwData62BC) HERO_OFF(m_dwData62C0) HERO_OFF(m_gap62C4) HERO_OFF(m_dwData62CC) HERO_OFF(m_dwData62D0) HERO_OFF(m_dwData62D4) HERO_OFF(m_dwData62D8) HERO_OFF(m_dwData62DC) HERO_OFF(m_dwData62E0) HERO_OFF(m_dwOtherProfferEmoney) HERO_OFF(m_szData62E4) HERO_OFF(m_dwData62E8) HERO_OFF(m_dwData62EC) HERO_OFF(m_dwData62F0) HERO_OFF(m_setData62F4) HERO_OFF(m_dwData6304) HERO_OFF(m_dwData6308) HERO_OFF(m_dwData630C) HERO_OFF(m_dwData6310) HERO_OFF(m_dwData6314) HERO_OFF(m_dwData6318) HERO_OFF(m_dwData631C) HERO_OFF(m_pEffect6320) HERO_OFF(m_pEffect6324) HERO_OFF(m_objSynInfo6328) HERO_OFF(m_idData6360) HERO_OFF(m_ucData6364) HERO_OFF(m_gap6365) HERO_OFF(m_dwData6368)
    HERO_OFF(m_setData636C) HERO_OFF(m_setData637C) HERO_OFF(m_dwData638C) HERO_OFF(m_dwData6390) HERO_OFF(m_ucData6394) HERO_OFF(m_gap6395) HERO_OFF(m_dData6398) HERO_OFF(m_dwData63A0) HERO_OFF(m_dwData63A4) HERO_OFF(m_dwData63A8) HERO_OFF(m_setData63AC) HERO_OFF(m_dwData63BC) HERO_OFF(m_dwData63C0) HERO_OFF(m_ucData63C4) HERO_OFF(m_gap63C5) HERO_OFF(m_strData63C8)
    HERO_OFF(m_strData63D8) HERO_OFF(m_ucData63E8) HERO_OFF(m_gap63E9) HERO_OFF(m_dwData63EC) HERO_OFF(m_objInfo63F0)
    HERO_OFF(m_dwData6460) HERO_OFF(m_wData6464) HERO_OFF(m_gap6466) HERO_OFF(m_setData6468) HERO_OFF(m_gap6498) HERO_OFF(m_dwData649C) HERO_OFF(m_mapData64A0) HERO_OFF(m_setData64B0) HERO_OFF(m_dwData64C0) HERO_OFF(m_szData64C4) HERO_OFF(m_szData65C4) HERO_OFF(m_setData6604) HERO_OFF(m_setData6614)
    HERO_OFF(m_setData6624) HERO_OFF(m_setData6634) HERO_OFF(m_ucDayYear) HERO_OFF(m_ucDayMonth) HERO_OFF(m_ucDayDay) HERO_OFF(m_ucDayData6677) HERO_OFF(m_i64SunRise) HERO_OFF(m_i64SunSet) HERO_OFF(m_i64DayStart) HERO_OFF(m_bSceneColorDirty) HERO_OFF(m_ucData6644) HERO_OFF(m_gap6645) HERO_OFF(m_dwData6648) HERO_OFF(m_dataData664C) HERO_OFF(m_nData6710) HERO_OFF(m_pData6714) HERO_OFF(m_pData6718) HERO_OFF(m_dwData671C) HERO_OFF(m_dwData676C) HERO_OFF(m_nTerrainLast) HERO_OFF(m_nTerrainNow) HERO_OFF(m_nData6778) HERO_OFF(m_bLunarTask) HERO_OFF(m_bLunarTold)
    HERO_OFF(m_mapTable)
#undef HERO_OFF
};

static_assert(sizeof(LevelExpInfo) == 0x20 && offsetof(LevelExpInfo, i64Exp) == 8 && offsetof(LevelExpInfo, nType) == 0x10 && offsetof(LevelExpInfo, nData14) == 0x14 && offsetof(LevelExpInfo, nData18) == 0x18, "");
static_assert(sizeof(CHero::HeroMapValue) == 8, "");
static_assert(sizeof(CHero::PetOrderInfo) == 0xC && offsetof(CHero::PetOrderInfo, fValue) == 4 && offsetof(CHero::PetOrderInfo, idItem) == 8, "");
static_assert(sizeof(TableRecord) == 0xC && offsetof(TableRecord, fValue) == 4 && offsetof(TableRecord, nData) == 8, "");
static_assert(sizeof(CHero::AutoTriedInfo) == 8 && sizeof(CCommand) == 0x24C && std::is_same<MAP_TABLE::key_type, DWORD>::value && std::is_same<MAP_TABLERECORD::key_type, DWORD>::value && std::is_same<CHero::MAP_DATA128::key_type, CRoleStatus>::value && std::is_same<CHero::MAP_DATA64::key_type, __int64>::value && std::is_same<VEC_NAMERANK::value_type, NameRankInfo>::value, "");
static_assert(sizeof(LevelExpInfo) == 0x20 && std::is_trivially_copyable<LevelExpInfo>::value && sizeof(PlayerLinkRec) == 0x40 && std::is_trivially_copyable<PlayerLinkRec>::value && std::is_trivially_copyable<TableRecord>::value && std::is_same<std::map<DWORD, DWORD>::key_type, DWORD>::value, "");
static_assert(offsetof(CHero::ListRecord, wData4) == 4 && offsetof(CHero::ListRecord, wData6) == 6 && offsetof(CHero::ListRecord, dwData8) == 8 && offsetof(CHero::ListRecord, strData0C) == 0x0C && offsetof(CHero::ListRecord, strData1C) > offsetof(CHero::ListRecord, strData0C) && offsetof(HeroTalkRecord, strWords) == 0 && offsetof(HeroTalkRecord, strTarget) > 0 && offsetof(NameRankInfo, nData4) == 4 && offsetof(NameRankInfo, nData8) == 8 && offsetof(NameRankInfo, strName) == 0x0C && offsetof(HeroRecord64B0, strName) == 0 && offsetof(HeroRecord64B0, nData14) == offsetof(HeroRecord64B0, nData10) + 4 && offsetof(CHero::RangeMusicInfo, cy) == 0x0C && offsetof(CHero::RangeMusicInfo, strMusic) == 0x10 && sizeof(CHero::PetOrderInfo) == 0x0C && offsetof(CHero::PetOrderInfo, fValue) == 4 && std::is_trivially_copyable<CHero::AutoTriedInfo>::value && std::is_trivially_copyable<HeroRecord14AC>::value && std::is_trivially_copyable<CHero::PetOrderInfo>::value, "");
static_assert(INTERACT_ATTACK == 2 && INTERACT_RUSHATK == 0x14 && INTERACT_MAGICATTACK == 0x15 && INTERACT_SHOOT == 0x19 && INTERACT_MINE == 0x1C, "");
static_assert(_CMDSTATUS_ACCOMPLISH == 9 && _STATUS_NORMAL == 0x3F2 && _STATUS_WAITING == 0x3F0 && _ROLE_HERO == 0x0C, "");
static_assert(_ACTION_WALKL == 110 && _ACTION_WALKR == 111 && _ACTION_RUNL == 120 && _ACTION_RUNR == 121 && _ACTION_PICKUP == 262 && _ACTION_BUMP == 470, "");
static_assert(_ACTION_STANDBY == 100 && _ACTION_REST1 == 101 && _ACTION_REST2 == 102 && _ACTION_REST3 == 103 && _ACTION_STANDBY_I == 105 && _ACTION_FLY_STANDBY == 501 && _ACTION_FLY_ALERT == 502, "");
static_assert(_MAX_EQUIPMENT == 12, "");
static_assert(std::has_virtual_destructor<CHero>::value, "");
static_assert(std::is_same<decltype(&CHero::SetCommand), DWORD (CHero::*)(CCommand*)>::value, "");
static_assert(std::is_same<decltype(&CHero::ProcessCommand), BOOL (CHero::*)()>::value, "");
static_assert(std::is_same<decltype(&CHero::ReplaceStatus), void (CHero::*)(CRoleStatus)>::value, "");
static_assert(std::is_same<decltype(&CHero::GetAtkRange), int (CHero::*)()>::value, "");
static_assert(std::is_same<decltype(&CHero::DeleteRole), void (CHero::*)()>::value, "");
static_assert(std::is_same<decltype(&CHero::GetPetItemID), OBJID (CHero::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CHero::ReBorn), BOOL (CHero::*)(DWORD)>::value, "");
static_assert(std::is_same<decltype(&CHero::UseItem), void (CHero::*)(OBJID, OBJID)>::value, "");
static_assert(std::is_same<decltype(&CHero::RepairItem), void (CHero::*)(OBJID, DWORD, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CHero::GetPackageLimit), int (CHero::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CHero::GetItemByIndex), CItem* (CHero::*)(UINT, int)>::value, "");
static_assert(std::is_same<decltype(&CHero::GetItemAmount), int (CHero::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CHero::CreateMousePlayer), void (CHero::*)(int, BOOL)>::value, "");
static_assert(std::is_same<decltype(&CHero::FindTableRecord), TableRecord* (CHero::*)(int, int, BOOL)>::value, "");
static_assert(std::is_same<decltype(&CHero::AddTableRecord), void (CHero::*)(int, int, int, int, BOOL)>::value, "");
static_assert(std::is_same<decltype(&CHero::ActTable), void (CHero::*)(DWORD, DWORD)>::value, "");
static_assert(std::is_same<decltype(&CHero::Run), void (CHero::*)(int, int, BOOL)>::value, "");
static_assert(std::is_same<decltype(&CHero::Jump), void (CHero::*)(int, int)>::value, "");
static_assert(std::is_same<decltype(&CHero::JumpToward), BOOL (CHero::*)(int, int&, int&)>::value, "");
static_assert(std::is_same<decltype(&CHero::CanJump), BOOL (CHero::*)(int, int)>::value, "");
static_assert(REJECT_FRIEND1 == 5 && REJECT_STUDENT == 4, "");
static_assert(std::is_same<decltype(&CHero::AddListRecord), void (CHero::*)(CHero::ListRecord, int)>::value, "");
static_assert(std::is_same<decltype(&CHero::GetListRecordByIndex), CHero::ListRecord* (CHero::*)(int, int)>::value && std::is_same<decltype(&CHero::GetListRecordAmount), DWORD (CHero::*)(int)>::value, "");
static_assert(std::is_same<decltype(&CHero::ClearListRecord), void (CHero::*)(int)>::value && std::is_same<decltype(&CHero::ShowHornPage), void (CHero::*)(int, BOOL)>::value, "");
static_assert(std::is_same<decltype(&CHero::AddHornRecord), void (CHero::*)(CHero::ListRecord)>::value && std::is_same<decltype(&CHero::AddOwnHornRecord), void (CHero::*)(CHero::ListRecord)>::value, "");
static_assert(offsetof(CHero::ListRecord, wData4) == 4 && offsetof(CHero::ListRecord, wData6) == 6 && offsetof(CHero::ListRecord, dwData8) == 8 && offsetof(CHero::ListRecord, strData0C) == 0xC, "");

TEST_CLASS(ClientHeroHeader)
{
public:
    TEST_METHOD(ThePlacedMembersAreRight)
    {
#define STEP(a, binA, vc6A, b, binB) { Assert::IsTrue((size_t)(binA) + (vc6A) == (size_t)(binB)); size_t e = HeroProbe::a##_off() + HeroProbe::a##_size(); size_t r = HeroProbe::b##_off(); Assert::IsTrue(r >= e && r - e < 8); }
#define GAP(a, binA, vc6A, g, b, binB) { Assert::IsTrue(HeroProbe::g##_size() == (size_t)(binB) - (binA) - (vc6A)); Assert::IsTrue(HeroProbe::g##_off() == HeroProbe::a##_off() + HeroProbe::a##_size()); size_t e = HeroProbe::g##_off() + HeroProbe::g##_size(); size_t r = HeroProbe::b##_off(); Assert::IsTrue(r >= e && r - e < 8); }
        Assert::IsTrue(sizeof(CPlayer) >= 0x1000 && HeroProbe::m_setData1418_off() == sizeof(CPlayer));
        STEP(m_setData1418, 0x1420, 0x10, m_dwData1428, 0x1430);
        STEP(m_dwData1428, 0x1430, 0x4, m_strData142C, 0x1434);
        STEP(m_strData142C, 0x1434, 0x10, m_dwData143C, 0x1444); STEP(m_dwData143C, 0x1444, 0x4, m_dwData1440, 0x1448); STEP(m_dwData1440, 0x1448, 0x4, m_dwData1444, 0x144C); STEP(m_dwData1444, 0x144C, 0x4, m_rec1448, 0x1450); STEP(m_rec1448, 0x1450, 0x28, m_dwData1470, 0x1478); STEP(m_dwData1470, 0x1478, 0x4, m_rec1474, 0x147C); STEP(m_rec1474, 0x147C, 0x28, m_setData149C, 0x14A4);
        STEP(m_setData149C, 0x14A4, 0x10, m_setData14AC, 0x14B4);
        STEP(m_setData14AC, 0x14B4, 0x30, m_dwData14DC, 0x14E4);
        STEP(m_dwData14DC, 0x14E4, 0x34, m_info1510, 0x1518);
        STEP(m_info1510, 0x1518, 0x50, m_pszData1560, 0x1568);
        STEP(m_pszData1560, 0x1568, 0x4, m_bData11C0, 0x156C);
        STEP(m_bData11C0, 0x156C, 0x1, m_bData11C1, 0x156D);
        GAP(m_bData11C1, 0x156D, 0x1, m_gap1566, m_dwLevelShow, 0x1570);
        STEP(m_dwLevelShow, 0x1570, 0x4, m_setLevelEffect, 0x1574);
        STEP(m_setLevelEffect, 0x1574, 0x10, m_dwData11D8, 0x1584);
        STEP(m_dwData11D8, 0x1584, 0x4, m_dwData11DC, 0x1588);
        STEP(m_dwData11DC, 0x1588, 0x4, m_dwData11E0, 0x158C);
        STEP(m_dwData11E0, 0x158C, 0x4, m_dwData11E4, 0x1590);
        STEP(m_dwData11E4, 0x1590, 0x18, m_dwData15A0, 0x15A8);
        STEP(m_dwData15A0, 0x15A8, 0x4, m_idAccount, 0x15AC);
        STEP(m_idAccount, 0x15AC, 0x4, m_dwAutoManaTime, 0x15B0);
        STEP(m_dwAutoManaTime, 0x15B0, 0x4, m_dwAutoManaValue, 0x15B4);
        STEP(m_dwAutoManaValue, 0x15B4, 0x4, m_setListRecord, 0x15B8);
        STEP(m_setListRecord, 0x15B8, 0x30, m_mapData1238, 0x15E8);
        STEP(m_mapData1238, 0x15E8, 0x10, m_mapData1248, 0x15F8);
        STEP(m_mapData1248, 0x15F8, 0x10, m_setData1600, 0x1608);
        STEP(m_setData1600, 0x1608, 0x30, m_setData1630, 0x1638);
        STEP(m_setData1630, 0x1638, 0x30, m_setData1660, 0x1668);
        STEP(m_setData1660, 0x1668, 0x30, m_dwLastTalk, 0x1698);
        STEP(m_dwLastTalk, 0x1698, 0x4, m_dwData125C, 0x169C);
        STEP(m_dwData125C, 0x169C, 0x4, m_dwPingDelay, 0x16A0);
        STEP(m_dwPingDelay, 0x16A0, 0x4, m_dwPingSendTime, 0x16A4);
        STEP(m_dwPingSendTime, 0x16A4, 0x4, m_bData1268, 0x16A8);
        GAP(m_bData1268, 0x16A8, 0x1, m_gap16A1, m_dwData126C, 0x16AC);
        STEP(m_dwData126C, 0x16AC, 0x4, m_dwData1270, 0x16B0);
        STEP(m_dwData1270, 0x16B0, 0x4, m_dwData1274, 0x16B4);
        STEP(m_dwData1274, 0x16B4, 0x4, m_posAlign, 0x16B8);
        STEP(m_posAlign, 0x16B8, 0x8, m_dataMoney, 0x16C0);
        STEP(m_dataMoney, 0x16C0, 0xC4, m_dwAutoAllot, 0x1784);
        STEP(m_dwAutoAllot, 0x1784, 0x4, m_dwData1288, 0x1788);
        STEP(m_dwData1288, 0x1788, 0x4, m_dwLifeForeCast, 0x178C);
        STEP(m_dwLifeForeCast, 0x178C, 0x4, m_dwLastLifeSync, 0x1790);
        GAP(m_dwLastLifeSync, 0x1790, 0x4, m_gap178C, m_bFirstAtk, 0x179C);
        STEP(m_bFirstAtk, 0x179C, 0x4, m_dwXpTimeLimit, 0x17A0);
        STEP(m_dwXpTimeLimit, 0x17A0, 0x4, m_dwXpFullTime, 0x17A4);
        STEP(m_dwXpFullTime, 0x17A4, 0x4, m_dwXpStartTime, 0x17A8);
        STEP(m_dwXpStartTime, 0x17A8, 0x4, m_dwXp2Time, 0x17AC);
        STEP(m_dwXp2Time, 0x17AC, 0x4, m_dwXp2Start, 0x17B0);
        STEP(m_dwXp2Start, 0x17B0, 0x4, m_dwData12B4, 0x17B4);
        STEP(m_dwData12B4, 0x17B4, 0x4, m_dwKoCount, 0x17B8);
        STEP(m_dwKoCount, 0x17B8, 0x4, m_bData12BC, 0x17BC);
        GAP(m_bData12BC, 0x17BC, 0x1, m_gap17B5, m_timeDie, 0x17C0);
        STEP(m_timeDie, 0x17C0, 0x4, m_timeGhost, 0x17C4);
        STEP(m_timeGhost, 0x17C4, 0x4, m_bCanSetHelpTips, 0x17C8);
        GAP(m_bCanSetHelpTips, 0x17C8, 0x1, m_gap17C1, m_dwData17C4, 0x17CC);
        STEP(m_dwData17C4, 0x17CC, 0x4, m_dwData12CC, 0x17D0);
        STEP(m_dwData12CC, 0x17D0, 0x4, m_objKoEffect, 0x17D4);
        GAP(m_objKoEffect, 0x17D4, 0x10, m_gap17DC, m_nLoopTime, 0x17E8);
        STEP(m_nLoopTime, 0x17E8, 0x4, m_bShowFlyHelp, 0x17EC);
        GAP(m_bShowFlyHelp, 0x17EC, 0x1, m_gap17E5, m_dwLoginTime, 0x17F0);
        STEP(m_dwLoginTime, 0x17F0, 0x4, m_dwStayTime, 0x17F4);
        STEP(m_dwStayTime, 0x17F4, 0x4, m_dwStartTime, 0x17F8);
        STEP(m_dwStartTime, 0x17F8, 0x4, m_bSetHelpTip, 0x17FC);
        STEP(m_bSetHelpTip, 0x17FC, 0x4, m_nShowIndex, 0x1800);
        STEP(m_nShowIndex, 0x1800, 0x4, m_nResetIndex, 0x1804);
        STEP(m_nResetIndex, 0x1804, 0x4, m_setHelpTip, 0x1808);
        STEP(m_setHelpTip, 0x1808, 0x10, m_setTips, 0x1818);
        STEP(m_setTips, 0x1818, 0x10, m_dwTimeSynWarReportLastFlash, 0x1828);
        STEP(m_dwTimeSynWarReportLastFlash, 0x1828, 0x4, m_setSynKickDoc, 0x182C);
        STEP(m_setSynKickDoc, 0x182C, 0x10, m_dwData1834, 0x183C);
        STEP(m_dwData1834, 0x183C, 0x4, m_wData1838, 0x1840);
        GAP(m_wData1838, 0x1840, 0x2, m_gap183A, m_dwData183C, 0x1844);
        STEP(m_dwData183C, 0x1844, 0x4, m_wData1840, 0x1848);
        GAP(m_wData1840, 0x1848, 0x2, m_gap1842, m_strData1844, 0x184C);
        STEP(m_strData1844, 0x184C, 0x10, m_dequeSynWarReport, 0x185C);
        STEP(m_dequeSynWarReport, 0x185C, 0x30, m_mapData1884, 0x188C);
        STEP(m_mapData1884, 0x188C, 0x10, m_dataEmoney, 0x189C);
        STEP(m_dataEmoney, 0x189C, 0xC4, m_dataData1958, 0x1960);
        STEP(m_dataData1958, 0x1960, 0xC4, m_dwData136C, 0x1A24);
        STEP(m_dwData136C, 0x1A24, 0x4, m_pPackageNormal, 0x1A28);
        STEP(m_pPackageNormal, 0x1A28, 0x4, m_pPackagePet, 0x1A2C);
        STEP(m_pPackagePet, 0x1A2C, 0x4, m_pPackageSoul, 0x1A30);
        STEP(m_pPackageSoul, 0x1A30, 0x4, m_pPackageEgg, 0x1A34);
        STEP(m_pPackageEgg, 0x1A34, 0x4, m_idData1A30, 0x1A38);
        STEP(m_idData1A30, 0x1A38, 0xC, m_pEquipment, 0x1A44);
        STEP(m_pEquipment, 0x1A44, 0x30, m_dwData13B0, 0x1A74);
        STEP(m_dwData13B0, 0x1A74, 0x4, m_dwData13B4, 0x1A78);
        STEP(m_dwData13B4, 0x1A78, 0x4, m_dwNobility, 0x1A7C);
        STEP(m_dwNobility, 0x1A7C, 0x4, m_dwMetempsychosis, 0x1A80);
        STEP(m_dwMetempsychosis, 0x1A80, 0x4, m_setFriend, 0x1A84);
        STEP(m_setFriend, 0x1A84, 0x30, m_setFriend1, 0x1AB4);
        STEP(m_setFriend1, 0x1AB4, 0x30, m_idFriendQuery, 0x1AE4);
        STEP(m_idFriendQuery, 0x1AE4, 0x4, m_dwFriendBeginQuery, 0x1AE8);
        STEP(m_dwFriendBeginQuery, 0x1AE8, 0x4, m_bFriendQueryBusy, 0x1AEC);
        STEP(m_bFriendQueryBusy, 0x1AEC, 0x4, m_bFriendQueryReturn, 0x1AF0);
        STEP(m_bFriendQueryReturn, 0x1AF0, 0x4, m_idFriendLastApply, 0x1AF4);
        STEP(m_idFriendLastApply, 0x1AF4, 0x4, m_szFriendLastApplyInfo, 0x1AF8);
        STEP(m_szFriendLastApplyInfo, 0x1AF8, 0x10, m_szFriendLastAcceptInfo, 0x1B08);
        STEP(m_szFriendLastAcceptInfo, 0x1B08, 0x10, m_szNameFriendLastApply, 0x1B18);
        STEP(m_szNameFriendLastApply, 0x1B18, 0x10, m_idFriendQuery1, 0x1B28);
        STEP(m_idFriendQuery1, 0x1B28, 0x4, m_dwFriendBeginQuery1, 0x1B2C);
        STEP(m_dwFriendBeginQuery1, 0x1B2C, 0x4, m_bFriendQueryBusy1, 0x1B30);
        STEP(m_bFriendQueryBusy1, 0x1B30, 0x4, m_bFriendQueryReturn1, 0x1B34);
        STEP(m_bFriendQueryReturn1, 0x1B34, 0x4, m_idFriendLastApply1, 0x1B38);
        STEP(m_idFriendLastApply1, 0x1B38, 0x4, m_szFriendLastApplyInfo1, 0x1B3C);
        STEP(m_szFriendLastApplyInfo1, 0x1B3C, 0x10, m_szFriendLastAcceptInfo1, 0x1B4C);
        STEP(m_szFriendLastAcceptInfo1, 0x1B4C, 0x10, m_szNameFriendLastApply1, 0x1B5C);
        STEP(m_szNameFriendLastApply1, 0x1B5C, 0x10, m_setEnemy, 0x1B6C);
        STEP(m_setEnemy, 0x1B6C, 0x30, m_idEnemyQuery, 0x1B9C);
        STEP(m_idEnemyQuery, 0x1B9C, 0x4, m_dwEnemyBeginQuery, 0x1BA0);
        STEP(m_dwEnemyBeginQuery, 0x1BA0, 0x4, m_bEnemyQueryBusy, 0x1BA4);
        STEP(m_bEnemyQueryBusy, 0x1BA4, 0x4, m_bEnemyQueryReturn, 0x1BA8);
        STEP(m_bEnemyQueryReturn, 0x1BA8, 0x4, m_setContact, 0x1BAC);
        STEP(m_setContact, 0x1BAC, 0x30, m_idContactQuery, 0x1BDC);
        STEP(m_idContactQuery, 0x1BDC, 0x4, m_dwContactBeginQuery, 0x1BE0); STEP(m_dwContactBeginQuery, 0x1BE0, 0x4, m_bContactQueryBusy, 0x1BE4);
        STEP(m_bContactQueryBusy, 0x1BE4, 0x4, m_bContactQueryReturn, 0x1BE8); STEP(m_bContactQueryReturn, 0x1BE8, 0x4, m_strContactApplyName, 0x1BEC);
        STEP(m_strContactApplyName, 0x1BEC, 0x10, m_dwData1BF4, 0x1BFC); STEP(m_dwData1BF4, 0x1BFC, 0x4, m_pItem1BF8, 0x1C00);
        STEP(m_pItem1BF8, 0x1C00, 0x4, m_pItem1BFC, 0x1C04);
        STEP(m_pItem1BFC, 0x1C04, 0x4, m_pItem1C00, 0x1C08);
        STEP(m_pItem1C00, 0x1C08, 0x4, m_rec1C04, 0x1C0C);
        STEP(m_rec1C04, 0x1C0C, 0x30, m_pAuctionItem, 0x1C3C);
        STEP(m_pAuctionItem, 0x1C3C, 0x4, m_idAuctionItem, 0x1C40);
        STEP(m_idAuctionItem, 0x1C40, 0x4, m_dwAuctionMoney, 0x1C44);
        STEP(m_dwAuctionMoney, 0x1C44, 0x4, m_szAuctionName, 0x1C48);
        STEP(m_szAuctionName, 0x1C48, 0x10, m_szAuctionOwner, 0x1C58);
        STEP(m_szAuctionOwner, 0x1C58, 0x10, m_dwData1680, 0x1C68);
        STEP(m_dwData1680, 0x1C68, 0x4, m_dwData1C64, 0x1C6C);
        STEP(m_dwData1C64, 0x1C6C, 0x4, m_dwData1C68, 0x1C70); STEP(m_dwData1C68, 0x1C70, 0x4, m_tmNameAlert, 0x1C74);
        STEP(m_tmNameAlert, 0x1C74, 0xC, m_nPkMode, 0x1C80);
        STEP(m_nPkMode, 0x1C80, 0x4, m_objProfessional, 0x1C84);
        STEP(m_objProfessional, 0x1C84, 0x44, m_objTeam, 0x1CC8);
        STEP(m_objTeam, 0x1CC8, 0xF4, m_dwData17C0, 0x1DBC);
        STEP(m_dwData17C0, 0x1DBC, 0x4, m_ucData17C4, 0x1DC0);
        GAP(m_ucData17C4, 0x1DC0, 0x1, m_gap1DB9, m_szTeamInviter, 0x1DC4);
        STEP(m_szTeamInviter, 0x1DC4, 0x10, m_szTeamInviterProfession, 0x1DD4);
        STEP(m_szTeamInviterProfession, 0x1DD4, 0x10, m_dwData17E8, 0x1DE4);
        STEP(m_dwData17E8, 0x1DE4, 0x4, m_dwData17EC, 0x1DE8);
        STEP(m_dwData17EC, 0x1DE8, 0x4, m_ucData17F0, 0x1DEC);
        GAP(m_ucData17F0, 0x1DEC, 0x1, m_gap1DE5, m_dwData17F4, 0x1DF0);
        GAP(m_dwData17F4, 0x1DF0, 0x4, m_gap1DEC, m_dwData17F8, 0x1DF8);
        STEP(m_dwData17F8, 0x1DF8, 0x4, m_dwLastQueryTeamLeader, 0x1DFC);
        GAP(m_dwLastQueryTeamLeader, 0x1DFC, 0x4, m_gap1DF8, m_objPackage, 0x1E04);
        STEP(m_objPackage, 0x1E04, 0x40, m_objPackage2, 0x1E44);
        STEP(m_objPackage2, 0x1E44, 0x40, m_objPackage3, 0x1E84);
        GAP(m_objPackage3, 0x1E84, 0x40, m_gap1EBC, m_objBank, 0x1EC8);
        STEP(m_objBank, 0x1EC8, 0x18, m_objTaskDialog, 0x1EE0);
        STEP(m_objTaskDialog, 0x1EE0, 0x38, m_setSingleHandWeaponSkill, 0x1F18);
        STEP(m_setSingleHandWeaponSkill, 0x1F18, 0x30, m_setDoubleHandWeaponSkill, 0x1F48);
        STEP(m_setDoubleHandWeaponSkill, 0x1F48, 0x30, m_setOtherWeaponSkill, 0x1F78);
        GAP(m_setOtherWeaponSkill, 0x1F78, 0x30, m_gap1FA0, m_setMagic, 0x22C8);
        STEP(m_setMagic, 0x22C8, 0x10, m_setMagic2, 0x22D8);
        STEP(m_setMagic2, 0x22D8, 0x10, m_dwMagicAttackBegin, 0x22E8);
        STEP(m_dwMagicAttackBegin, 0x22E8, 0x4, m_dwMagicAttackBusy, 0x22EC);
        STEP(m_dwMagicAttackBusy, 0x22EC, 0x4, m_bMagicAttackBusy, 0x22F0);
        STEP(m_bMagicAttackBusy, 0x22F0, 0x4, m_setLevelExp, 0x22F4);
        STEP(m_setLevelExp, 0x22F4, 0x10, m_bAutoInvite, 0x2304);
        STEP(m_bAutoInvite, 0x2304, 0x1, m_bAutoJoin, 0x2305);
        GAP(m_bAutoJoin, 0x2305, 0x1, m_gap22FE, m_dwData1D70, 0x2308);
        STEP(m_dwData1D70, 0x2308, 0x4, m_nHeightCanJump, 0x230C);
        STEP(m_nHeightCanJump, 0x230C, 0x4, m_dwBeginUseTransformMagicTime, 0x2310);
        STEP(m_dwBeginUseTransformMagicTime, 0x2310, 0x4, m_dwFlyBegin, 0x2314);
        STEP(m_dwFlyBegin, 0x2314, 0x4, m_dwFlyDuration, 0x2318);
        STEP(m_dwFlyDuration, 0x2318, 0x4, m_dwTransformBegin, 0x231C);
        STEP(m_dwTransformBegin, 0x231C, 0x4, m_dwTransformDuration, 0x2320);
        STEP(m_dwTransformDuration, 0x2320, 0x4, m_bShowAbortTransformDialog, 0x2324);
        STEP(m_bShowAbortTransformDialog, 0x2324, 0x4, m_idData1D90, 0x2328);
        STEP(m_idData1D90, 0x2328, 0x4, m_bXpSkillEnable, 0x232C);
        STEP(m_bXpSkillEnable, 0x232C, 0x4, m_bTeamSkillEnable, 0x2330);
        STEP(m_bTeamSkillEnable, 0x2330, 0x4, m_dwLastBump, 0x2334);
        STEP(m_dwLastBump, 0x2334, 0x4, m_idLastSyndicateApply, 0x2338);
        STEP(m_idLastSyndicateApply, 0x2338, 0x4, m_idLastSyndicate, 0x233C);
        STEP(m_idLastSyndicate, 0x233C, 0x4, m_szSyndicateAnnounce, 0x2340);
        STEP(m_szSyndicateAnnounce, 0x2340, 0x100, m_szSyndicateAnnounceTime, 0x2440);
        STEP(m_szSyndicateAnnounceTime, 0x2440, 0x40, m_szActionMessage, 0x2480);
        STEP(m_szActionMessage, 0x2480, 0x100, m_nSynListIndex, 0x2580);
        STEP(m_nSynListIndex, 0x2580, 0x4, m_setSyndicateMember, 0x2584);
        STEP(m_setSyndicateMember, 0x2584, 0x30, m_objSynMemberInfo, 0x25B4);
        GAP(m_objSynMemberInfo, 0x25B4, 0x58, m_gap2604, m_QuerySynInfo, 0x2610);
        STEP(m_QuerySynInfo, 0x2610, 0x40, m_setData2640, 0x2650);
        STEP(m_setData2640, 0x2650, 0x10, m_setData2650, 0x2660);
        STEP(m_setData2650, 0x2660, 0x10, m_dwData2660, 0x2670); STEP(m_dwData2660, 0x2670, 0x4, m_idLastSynAlly, 0x2674);
        STEP(m_idLastSynAlly, 0x2674, 0x4, m_szLastSynAllyName, 0x2678);
        STEP(m_szLastSynAllyName, 0x2678, 0x100, m_dwData2768, 0x2778); STEP(m_dwData2768, 0x2778, 0x1C, m_setData2780, 0x2794);
        STEP(m_setData2780, 0x2794, 0x30, m_setData27B0, 0x27C4);
        STEP(m_setData27B0, 0x27C4, 0x30, m_wData27E0, 0x27F4);
        GAP(m_wData27E0, 0x27F4, 0x2, m_gap27E2, m_objDummy, 0x27F8);
        STEP(m_objDummy, 0x27F8, 0x1498, m_objPlayerDummy, 0x3C90);
        STEP(m_objPlayerDummy, 0x3C90, 0x1498, m_setPetKept, 0x5128);
        STEP(m_setPetKept, 0x5128, 0x10, m_setItem4628, 0x5138);
        STEP(m_setItem4628, 0x5138, 0x10, m_objTrade, 0x5148);
        STEP(m_objTrade, 0x5148, 0xA8, m_objBooth, 0x51F0);
        STEP(m_objBooth, 0x51F0, 0x58, m_objBoothManager, 0x5248);
        STEP(m_objBoothManager, 0x5248, 0x24C, m_objBooth2, 0x5494);
        STEP(m_objBooth2, 0x5494, 0x58, m_objBulletin, 0x54EC);
        STEP(m_objBulletin, 0x54EC, 0x21C, m_bMousePlayerFixed, 0x5708);
        STEP(m_bMousePlayerFixed, 0x5708, 0x4, n_bMousePlayerTerrain, 0x570C);
        STEP(n_bMousePlayerTerrain, 0x570C, 0x4, m_dwData56F0, 0x5710); STEP(m_dwData56F0, 0x5710, 0x4, m_dwData56F4, 0x5714); STEP(m_dwData56F4, 0x5714, 0x4, m_idData56F8, 0x5718); STEP(m_idData56F8, 0x5718, 0x4, m_dwData56FC, 0x571C); STEP(m_dwData56FC, 0x571C, 0x4, m_szWanted, 0x5720);
        STEP(m_szWanted, 0x5720, 0x10, m_szPoliceWanted, 0x5730);
        STEP(m_szPoliceWanted, 0x5730, 0x10, m_objDiceManager, 0x5740);
        STEP(m_objDiceManager, 0x5740, 0x12C, m_bChargeUp, 0x586C);
        STEP(m_bChargeUp, 0x586C, 0x4, m_dwTimeChargeUp, 0x5870);
        STEP(m_dwTimeChargeUp, 0x5870, 0x4, m_dwChargeUpTotalTime, 0x5874);
        GAP(m_dwChargeUpTotalTime, 0x5874, 0x4, m_gap5858, m_objCheck, 0x587C);
        STEP(m_objCheck, 0x587C, 0x2C, m_setAutoTried, 0x58A8);
        STEP(m_setAutoTried, 0x58A8, 0x30, m_tmAutoJoin, 0x58D8);
        STEP(m_tmAutoJoin, 0x58D8, 0x4, m_tmAutoInvite, 0x58DC);
        STEP(m_tmAutoInvite, 0x58DC, 0x4, m_idWhoAttackMe, 0x58E0);
        STEP(m_idWhoAttackMe, 0x58E0, 0x4, m_idMyTarget, 0x58E4);
        STEP(m_idMyTarget, 0x58E4, 0x4, m_dwTimeWhoAttackMe, 0x58E8);
        STEP(m_dwTimeWhoAttackMe, 0x58E8, 0x4, m_idSpecialTarget, 0x58EC);
        GAP(m_idSpecialTarget, 0x58EC, 0x4, m_gap58D0, m_setPetInfo, 0x58F4);
        STEP(m_setPetInfo, 0x58F4, 0x10, m_dwData4CD4, 0x5904);
        STEP(m_dwData4CD4, 0x5904, 0x4, m_dwData4CD8, 0x5908);
        STEP(m_dwData4CD8, 0x5908, 0x24, m_setPet, 0x592C);
        STEP(m_setPet, 0x592C, 0x10, m_setPet2, 0x593C);
        STEP(m_setPet2, 0x593C, 0x30, m_setAnnounceList, 0x596C);
        STEP(m_setAnnounceList, 0x596C, 0x30, m_infoAnnounce, 0x599C);
        STEP(m_infoAnnounce, 0x599C, 0x48, m_setData59C4, 0x59E4);
        STEP(m_setData59C4, 0x59E4, 0x30, m_setSchoolMember, 0x5A14);
        STEP(m_setSchoolMember, 0x5A14, 0x30, m_setSecSchoolMember, 0x5A44);
        STEP(m_setSecSchoolMember, 0x5A44, 0x10, m_bQuerySchoolMember, 0x5A54);
        STEP(m_bQuerySchoolMember, 0x5A54, 0x4, m_idLastTeacherApply, 0x5A58);
        STEP(m_idLastTeacherApply, 0x5A58, 0x4, m_dwData5A3C, 0x5A5C);
        STEP(m_dwData5A3C, 0x5A5C, 0x4, m_idLastStudentApply, 0x5A60);
        STEP(m_idLastStudentApply, 0x5A60, 0x4, m_dwData5A44, 0x5A64);
        STEP(m_dwData5A44, 0x5A64, 0x4, m_szLastTeacherApply, 0x5A68);
        STEP(m_szLastTeacherApply, 0x5A68, 0x40, m_szLastStudentApply, 0x5AA8);
        STEP(m_szLastStudentApply, 0x5AA8, 0x40, m_setPlayerTask, 0x5AE8);
        STEP(m_setPlayerTask, 0x5AE8, 0x30, m_setData4E80, 0x5B18);
        STEP(m_setData4E80, 0x5B18, 0x10, m_dwData4E90, 0x5B28);
        STEP(m_dwData4E90, 0x5B28, 0x4, m_infoTask, 0x5B2C);
        STEP(m_infoTask, 0x5B2C, 0x6C, m_dwPlayerTaskListType, 0x5B98);
        STEP(m_dwPlayerTaskListType, 0x5B98, 0x4, m_setPetItem, 0x5B9C);
        STEP(m_setPetItem, 0x5B9C, 0x10, m_dwMaxPetCall, 0x5BAC);
        GAP(m_dwMaxPetCall, 0x5BAC, 0x4, m_gap5B90, m_setPetItem2, 0x5BB8);
        STEP(m_setPetItem2, 0x5BB8, 0x10, m_setPetItem3, 0x5BC8);
        STEP(m_setPetItem3, 0x5BC8, 0x10, m_idData5BB8, 0x5BD8); STEP(m_idData5BB8, 0x5BD8, 0x4, m_dwData4F30, 0x5BDC);
        STEP(m_dwData4F30, 0x5BDC, 0x14, m_wData4F44, 0x5BF0);
        GAP(m_wData4F44, 0x5BF0, 0xE, m_gap5BDE, m_setMusicInfo, 0x5C00);
        STEP(m_setMusicInfo, 0x5C00, 0x20, m_strCurrentMusic, 0x5C20);
        STEP(m_strCurrentMusic, 0x5C20, 0x10, m_strCurrentMusicPlay, 0x5C30);
        STEP(m_strCurrentMusicPlay, 0x5C30, 0x10, m_dwLastChangeMusicTimer, 0x5C40);
        STEP(m_dwLastChangeMusicTimer, 0x5C40, 0x4, m_nMusicVolume, 0x5C44);
        STEP(m_nMusicVolume, 0x5C44, 0x4, m_dwData4F9C, 0x5C48);
        GAP(m_dwData4F9C, 0x5C48, 0x4, m_gap5C2C, m_szServerName, 0x5C50);
        GAP(m_szServerName, 0x5C50, 0x80, m_gap5CB0, m_dw91Id, 0x5CD4);
        STEP(m_dw91Id, 0x5CD4, 0x4, m_bData502C, 0x5CD8);
        GAP(m_bData502C, 0x5CD8, 0x1, m_gap5CB9, m_setCombieSkill, 0x5CDC);
        STEP(m_setCombieSkill, 0x5CDC, 0x10, m_setTask, 0x5CEC);
        STEP(m_setTask, 0x5CEC, 0x10, m_infoTaskFile, 0x5CFC);
        STEP(m_infoTaskFile, 0x5CFC, 0x10, m_setTaskState, 0x5D0C);
        STEP(m_setTaskState, 0x5D0C, 0x10, m_setTaskId, 0x5D1C);
        STEP(m_setTaskId, 0x5D1C, 0x10, m_dwTaskData5080, 0x5D2C);
        STEP(m_dwTaskData5080, 0x5D2C, 0x4, m_dwTaskData5084, 0x5D30);
        STEP(m_dwTaskData5084, 0x5D30, 0x4, m_dwTaskData5088, 0x5D34);
        GAP(m_dwTaskData5088, 0x5D34, 0x4, m_gap5D18, m_idCurTask, 0x5D3C);
        GAP(m_idCurTask, 0x5D3C, 0x4, m_gap5D20, m_dwCurTaskData, 0x5D44);
        GAP(m_dwCurTaskData, 0x5D44, 0x4, m_gap5D28, m_strCurTask, 0x5D60);
        STEP(m_strCurTask, 0x5D60, 0x10, m_dwCurTaskData5D50, 0x5D70); STEP(m_dwCurTaskData5D50, 0x5D70, 0x4, m_dwCurTaskData50C8, 0x5D74);
        STEP(m_dwCurTaskData50C8, 0x5D74, 0x4, m_dwCurTaskData5D58, 0x5D78); STEP(m_dwCurTaskData5D58, 0x5D78, 0x20, m_strCurTaskText, 0x5D98); STEP(m_strCurTaskText, 0x5D98, 0x10, m_setCurTaskItemA, 0x5DA8); STEP(m_setCurTaskItemA, 0x5DA8, 0x10, m_setCurTaskItemB, 0x5DB8); STEP(m_setCurTaskItemB, 0x5DB8, 0x10, m_setSyndicatePage, 0x5DC8);
        STEP(m_setSyndicatePage, 0x5DC8, 0x30, m_nSynListPage, 0x5DF8);
        GAP(m_nSynListPage, 0x5DF8, 0x4, m_gap5DDC, m_setRadarMark, 0x5E00);
        STEP(m_setRadarMark, 0x5E00, 0x30, m_dwData5E10, 0x5E30);
        STEP(m_dwData5E10, 0x5E30, 0x4, m_dwData5E14, 0x5E34);
        STEP(m_dwData5E14, 0x5E34, 0x4, m_dwData5184, 0x5E38);
        STEP(m_dwData5184, 0x5E38, 0x4, m_dwData5E1C, 0x5E3C);
        STEP(m_dwData5E1C, 0x5E3C, 0x4, m_dwData5188, 0x5E40);
        STEP(m_dwData5188, 0x5E40, 0x4, m_dwData5E24, 0x5E44);
        STEP(m_dwData5E24, 0x5E44, 0x4, m_dwData5E28, 0x5E48);
        GAP(m_dwData5E28, 0x5E48, 0x4, m_gap5E2C, m_dwData5190, 0x5E50);
        STEP(m_dwData5190, 0x5E50, 0x4, m_dwData5194, 0x5E54);
        STEP(m_dwData5194, 0x5E54, 0x4, m_ucTeamExpFlags, 0x5E58);
        GAP(m_ucTeamExpFlags, 0x5E58, 0x1, m_gap5E39, m_bHoldWhisper, 0x5E5A);
        GAP(m_bHoldWhisper, 0x5E5A, 0x1, m_gap5E3B, m_strChatFriendLast, 0x5E5C);
        STEP(m_strChatFriendLast, 0x5E5C, 0x10, m_setChatFriend, 0x5E6C);
        STEP(m_setChatFriend, 0x5E6C, 0x30, m_setChatCur, 0x5E9C);
        STEP(m_setChatCur, 0x5E9C, 0x30, m_setChatNear, 0x5ECC);
        STEP(m_setChatNear, 0x5ECC, 0x30, m_wData523C, 0x5EFC);
        GAP(m_wData523C, 0x5EFC, 0x2, m_gap5EDE, m_dwData5240, 0x5F00);
        STEP(m_dwData5240, 0x5F00, 0x4, m_wData5244, 0x5F04);
        GAP(m_wData5244, 0x5F04, 0x2, m_gap5EE6, m_dwData5248, 0x5F08);
        STEP(m_dwData5248, 0x5F08, 0x4, m_dwData524C, 0x5F0C);
        STEP(m_dwData524C, 0x5F0C, 0x4, m_dwData5250, 0x5F10);
        STEP(m_dwData5250, 0x5F10, 0x4, m_dwData5254, 0x5F14);
        STEP(m_dwData5254, 0x5F14, 0x4, m_dwData5258, 0x5F18);
        GAP(m_dwData5258, 0x5F18, 0x4, m_gap5EFC, m_dwTableParam, 0x5F30);
        STEP(m_dwTableParam, 0x5F30, 0xC, m_bTableRequested, 0x5F3C);
        STEP(m_bTableRequested, 0x5F3C, 0x4, m_dwData5280, 0x5F40);
        STEP(m_dwData5280, 0x5F40, 0x4, m_bData5284, 0x5F44);
        STEP(m_bData5284, 0x5F44, 0x4, m_dwData5288, 0x5F48);
        STEP(m_dwData5288, 0x5F48, 0x4, m_bData528C, 0x5F4C);
        STEP(m_bData528C, 0x5F4C, 0x4, m_nData5290, 0x5F50);
        STEP(m_nData5290, 0x5F50, 0x4, m_setPetOrder, 0x5F54);
        STEP(m_setPetOrder, 0x5F54, 0x10, m_dwCheckWord, 0x5F64);
        STEP(m_dwCheckWord, 0x5F64, 0x4, m_dwData5F48, 0x5F68);
        STEP(m_dwData5F48, 0x5F68, 0x4, m_dwData52A8, 0x5F6C);
        STEP(m_dwData52A8, 0x5F6C, 0x4, m_dwCheckWordCopy, 0x5F70);
        STEP(m_dwCheckWordCopy, 0x5F70, 0x4, m_dwData52B0, 0x5F74);
        STEP(m_dwData52B0, 0x5F74, 0x4, m_dwData52B4, 0x5F78);
        STEP(m_dwData52B4, 0x5F78, 0x4, m_dwData52B8, 0x5F7C);
        STEP(m_dwData52B8, 0x5F7C, 0x4, m_dwData52BC, 0x5F80);
        STEP(m_dwData52BC, 0x5F80, 0x4, m_dwData52C0, 0x5F84);
        STEP(m_dwData52C0, 0x5F84, 0x4, m_dwData52C4, 0x5F88);
        GAP(m_dwData52C4, 0x5F88, 0x4, m_gap5F6C, m_dwCheckData, 0x5F90);
        STEP(m_dwCheckData, 0x5F90, 0xC, m_dwData52D8, 0x5F9C);
        STEP(m_dwData52D8, 0x5F9C, 0x4, m_dwData52DC, 0x5FA0);
        STEP(m_dwData52DC, 0x5FA0, 0x4, m_dwData52E0, 0x5FA4);
        STEP(m_dwData52E0, 0x5FA4, 0x4, m_dwData52F8, 0x5FA8);
        STEP(m_dwData52F8, 0x5FA8, 0x4, m_dwData52FC, 0x5FAC);
        STEP(m_dwData52FC, 0x5FAC, 0x4, m_dwData5300, 0x5FB0);
        STEP(m_dwData5300, 0x5FB0, 0x4, m_dwData5304, 0x5FB4);
        STEP(m_dwData5304, 0x5FB4, 0x4, m_dwData5308, 0x5FB8);
        STEP(m_dwData5308, 0x5FB8, 0x4, m_dwData530C, 0x5FBC);
        STEP(m_dwData530C, 0x5FBC, 0x4, m_wData5310, 0x5FC0);
        STEP(m_wData5310, 0x5FC0, 0x4, m_dwData5314, 0x5FC4);
        STEP(m_dwData5314, 0x5FC4, 0x4, m_dwData5318, 0x5FC8);
        STEP(m_dwData5318, 0x5FC8, 0x4, m_wData5FAC, 0x5FCC);
        GAP(m_wData5FAC, 0x5FCC, 0x2, m_gap5FAE, m_idData531C, 0x5FD0);
        STEP(m_idData531C, 0x5FD0, 0x4, m_dwData5FB4, 0x5FD4);
        STEP(m_dwData5FB4, 0x5FD4, 0x4, m_dwData5FB8, 0x5FD8);
        STEP(m_dwData5FB8, 0x5FD8, 0x4, m_str52E8, 0x5FDC);
        GAP(m_str52E8, 0x5FDC, 0x10, m_gap5FCC, m_wData5FD0, 0x5FF0);
        GAP(m_wData5FD0, 0x5FF0, 0x2, m_gap5FD2, m_strData5FD4, 0x5FF4);
        GAP(m_strData5FD4, 0x5FF4, 0x10, m_gap5FE4, m_dwData5320, 0x6008);
        STEP(m_dwData5320, 0x6008, 0x10, m_dwData5330, 0x6018);
        STEP(m_dwData5330, 0x6018, 0x4, m_dwData5334, 0x601C);
        STEP(m_dwData5334, 0x601C, 0x4, m_dwData6000, 0x6020);
        STEP(m_dwData6000, 0x6020, 0x4, m_dwData6004, 0x6024);
        STEP(m_dwData6004, 0x6024, 0x4, m_dwData5338, 0x6028);
        STEP(m_dwData5338, 0x6028, 0x4, m_dwData600C, 0x602C);
        STEP(m_dwData600C, 0x602C, 0x4, m_szData533C, 0x6030);
        STEP(m_szData533C, 0x6030, 0x3C, m_nMirrorLook, 0x606C);
        STEP(m_nMirrorLook, 0x606C, 0x4, m_dwData537C, 0x6070);
        STEP(m_dwData537C, 0x6070, 0x4, m_dwData5380, 0x6074);
        STEP(m_dwData5380, 0x6074, 0x4, m_setStepTime, 0x6078);
        STEP(m_setStepTime, 0x6078, 0x30, m_nStepCount, 0x60A8);
        STEP(m_nStepCount, 0x60A8, 0x4, m_objLifeSkill, 0x60AC);
        STEP(m_objLifeSkill, 0x60AC, 0x24, m_strData53DC, 0x60D0);
        STEP(m_strData53DC, 0x60D0, 0x30, m_strData540C, 0x6100);
        STEP(m_strData540C, 0x6100, 0x30, m_setRecord543C, 0x6130);
        STEP(m_setRecord543C, 0x6130, 0x30, m_setRecord546C, 0x6160);
        STEP(m_setRecord546C, 0x6160, 0x30, m_dwData549C, 0x6190);
        STEP(m_dwData549C, 0x6190, 0x4, m_dwData54A0, 0x6194);
        STEP(m_dwData54A0, 0x6194, 0x4, m_dwData54A4, 0x6198);
        STEP(m_dwData54A4, 0x6198, 0x4, m_dwData54A8, 0x619C);
        STEP(m_dwData54A8, 0x619C, 0x4, m_strData54AC, 0x61A0);
        STEP(m_strData54AC, 0x61A0, 0x10, m_idData54BC, 0x61B0);
        STEP(m_idData54BC, 0x61B0, 0x4, m_dwData54C0, 0x61B4);
        STEP(m_dwData54C0, 0x61B4, 0x4, m_strData54C4, 0x61B8);
        STEP(m_strData54C4, 0x61B8, 0x10, m_dwData54D4, 0x61C8);
        STEP(m_dwData54D4, 0x61C8, 0x4, m_objCombatRegion, 0x61CC);
        STEP(m_objCombatRegion, 0x61CC, 0x20, m_dwCmdKey, 0x61EC);
        STEP(m_dwCmdKey, 0x61EC, 0x14, m_rec61E0, 0x6200); STEP(m_rec61E0, 0x6200, 0x50, m_dwData6230, 0x6250);
        STEP(m_dwData6230, 0x6250, 0x4, m_dwTimeQueryWeaponSkill, 0x6254);
        STEP(m_dwTimeQueryWeaponSkill, 0x6254, 0x4, m_dwGainAmount, 0x6258); STEP(m_dwGainAmount, 0x6258, 0x4, m_idGainItemType, 0x625C); STEP(m_idGainItemType, 0x625C, 0x4, m_idGainEudemonType, 0x6260); STEP(m_idGainEudemonType, 0x6260, 0x4, m_dwGainItemTime, 0x6264); STEP(m_dwGainItemTime, 0x6264, 0x4, m_dwGainEudemonTime, 0x6268); STEP(m_dwGainEudemonTime, 0x6268, 0x4, m_dwData624C, 0x626C); STEP(m_dwData624C, 0x626C, 0x18, m_idData6264, 0x6284);
        STEP(m_idData6264, 0x6284, 0x4, m_wData6268, 0x6288); GAP(m_wData6268, 0x6288, 0x2, m_gap626A, m_dwData626C, 0x628C); STEP(m_dwData626C, 0x628C, 0x4, m_dwData6270, 0x6290); STEP(m_dwData6270, 0x6290, 0x4, m_dwData6274, 0x6294); STEP(m_dwData6274, 0x6294, 0x4, m_setData6278, 0x6298);
        STEP(m_setData6278, 0x6298, 0x10, m_setData6288, 0x62A8);
        STEP(m_setData6288, 0x62A8, 0x10, m_objData6298, 0x62B8);
        STEP(m_objData6298, 0x62B8, 0x8, m_info62A0, 0x62C0);
        STEP(m_info62A0, 0x62C0, 0x1C, m_dwData62BC, 0x62DC);
        STEP(m_dwData62BC, 0x62DC, 0x4, m_dwData62C0, 0x62E0);
        GAP(m_dwData62C0, 0x62E0, 0x4, m_gap62C4, m_dwData62CC, 0x62EC);
        STEP(m_dwData62CC, 0x62EC, 0x4, m_dwData62D0, 0x62F0); STEP(m_dwData62D0, 0x62F0, 0x4, m_dwData62D4, 0x62F4);
        STEP(m_dwData62D4, 0x62F4, 0x4, m_dwData62D8, 0x62F8);
        STEP(m_dwData62D8, 0x62F8, 0x4, m_dwData62DC, 0x62FC);
        STEP(m_dwData62DC, 0x62FC, 0x4, m_dwData62E0, 0x6300);
        STEP(m_dwData62E0, 0x6300, 0x4, m_dwOtherProfferEmoney, 0x6304); STEP(m_dwOtherProfferEmoney, 0x6304, 0x4, m_szData62E4, 0x6308);
        STEP(m_szData62E4, 0x6308, 0x4, m_dwData62E8, 0x630C);
        STEP(m_dwData62E8, 0x630C, 0x4, m_dwData62EC, 0x6310);
        STEP(m_dwData62EC, 0x6310, 0x4, m_dwData62F0, 0x6314);
        STEP(m_dwData62F0, 0x6314, 0x4, m_setData62F4, 0x6318);
        STEP(m_setData62F4, 0x6318, 0x10, m_dwData6304, 0x6328);
        STEP(m_dwData6304, 0x6328, 0x4, m_dwData6308, 0x632C);
        STEP(m_dwData6308, 0x632C, 0x4, m_dwData630C, 0x6330);
        STEP(m_dwData630C, 0x6330, 0x4, m_dwData6310, 0x6334); STEP(m_dwData6310, 0x6334, 0x4, m_dwData6314, 0x6338);
        STEP(m_dwData6314, 0x6338, 0x4, m_dwData6318, 0x633C); STEP(m_dwData6318, 0x633C, 0x4, m_dwData631C, 0x6340);
        STEP(m_dwData631C, 0x6340, 0x4, m_pEffect6320, 0x6344); STEP(m_pEffect6320, 0x6344, 0x4, m_pEffect6324, 0x6348); STEP(m_pEffect6324, 0x6348, 0x4 + 0x4, m_objSynInfo6328, 0x6350);
        Assert::IsTrue(HeroProbe::m_objSynInfo6328_off() % 8 == 0 && HeroProbe::m_QuerySynInfo_off() % 8 == 0);
        STEP(m_objSynInfo6328, 0x6350, 0x40, m_idData6360, 0x6390);
        STEP(m_idData6360, 0x6390, 0x4, m_ucData6364, 0x6394);
        GAP(m_ucData6364, 0x6394, 0x1, m_gap6365, m_dwData6368, 0x6398);
        STEP(m_dwData6368, 0x6398, 0x4, m_setData636C, 0x639C);
        STEP(m_setData636C, 0x639C, 0x10, m_setData637C, 0x63AC);
        STEP(m_setData637C, 0x63AC, 0x10, m_dwData638C, 0x63BC);
        STEP(m_dwData638C, 0x63BC, 0x4, m_dwData6390, 0x63C0); STEP(m_dwData6390, 0x63C0, 0x4, m_ucData6394, 0x63C4);
        GAP(m_ucData6394, 0x63C4, 0x1, m_gap6395, m_dData6398, 0x63C8);
        STEP(m_dData6398, 0x63C8, 0x8, m_dwData63A0, 0x63D0);
        STEP(m_dwData63A0, 0x63D0, 0x4, m_dwData63A4, 0x63D4);
        STEP(m_dwData63A4, 0x63D4, 0x4, m_dwData63A8, 0x63D8);
        STEP(m_dwData63A8, 0x63D8, 0x4, m_setData63AC, 0x63DC);
        STEP(m_setData63AC, 0x63DC, 0x10, m_dwData63BC, 0x63EC);
        STEP(m_dwData63BC, 0x63EC, 0x4, m_dwData63C0, 0x63F0);
        STEP(m_dwData63C0, 0x63F0, 0x4, m_ucData63C4, 0x63F4); GAP(m_ucData63C4, 0x63F4, 0x1, m_gap63C5, m_strData63C8, 0x63F8);
        STEP(m_strData63C8, 0x63F8, 0x10, m_strData63D8, 0x6408);
        STEP(m_strData63D8, 0x6408, 0x10, m_ucData63E8, 0x6418);
        GAP(m_ucData63E8, 0x6418, 0x1, m_gap63E9, m_dwData63EC, 0x641C); STEP(m_dwData63EC, 0x641C, 0x4, m_objInfo63F0, 0x6420);
        STEP(m_objInfo63F0, 0x6420, 0x70, m_dwData6460, 0x6490);
        STEP(m_dwData6460, 0x6490, 0x4, m_wData6464, 0x6494);
        GAP(m_wData6464, 0x6494, 0x2, m_gap6466, m_setData6468, 0x6498);
        GAP(m_setData6468, 0x6498, 0x30, m_gap6498, m_dwData649C, 0x64CC);
        STEP(m_dwData649C, 0x64CC, 0x4, m_mapData64A0, 0x64D0);
        STEP(m_mapData64A0, 0x64D0, 0x10, m_setData64B0, 0x64E0);
        STEP(m_setData64B0, 0x64E0, 0x10, m_dwData64C0, 0x64F0);
        STEP(m_dwData64C0, 0x64F0, 0x4, m_szData64C4, 0x64F4);
        STEP(m_szData64C4, 0x64F4, 0x100, m_szData65C4, 0x65F4);
        STEP(m_szData65C4, 0x65F4, 0x40, m_setData6604, 0x6634);
        STEP(m_setData6604, 0x6634, 0x10, m_setData6614, 0x6644);
        STEP(m_setData6614, 0x6644, 0x10, m_setData6624, 0x6654);
        STEP(m_setData6624, 0x6654, 0x10, m_setData6634, 0x6664);
        STEP(m_setData6634, 0x6664, 0x10, m_ucDayYear, 0x6674); STEP(m_ucDayYear, 0x6674, 0x1, m_ucDayMonth, 0x6675); STEP(m_ucDayMonth, 0x6675, 0x1, m_ucDayDay, 0x6676); STEP(m_ucDayDay, 0x6676, 0x1, m_ucDayData6677, 0x6677);
        STEP(m_ucDayData6677, 0x6677, 0x1, m_i64SunRise, 0x6678); STEP(m_i64SunRise, 0x6678, 0x8, m_i64SunSet, 0x6680); STEP(m_i64SunSet, 0x6680, 0x8, m_i64DayStart, 0x6688); STEP(m_i64DayStart, 0x6688, 0x8, m_bSceneColorDirty, 0x6690);
        STEP(m_bSceneColorDirty, 0x6690, 0x1, m_ucData6644, 0x6691);
        GAP(m_ucData6644, 0x6691, 0x1, m_gap6645, m_dwData6648, 0x6694);
        STEP(m_dwData6648, 0x6694, 0x4, m_dataData664C, 0x6698);
        STEP(m_dataData664C, 0x6698, 0xC4, m_nData6710, 0x675C); STEP(m_nData6710, 0x675C, 0x4, m_pData6714, 0x6760); STEP(m_pData6714, 0x6760, 0x4, m_pData6718, 0x6764); STEP(m_pData6718, 0x6764, 0x4, m_dwData671C, 0x6768);
        STEP(m_dwData671C, 0x6768, 0x4, m_dwData676C, 0x676C); STEP(m_dwData676C, 0x676C, 0x4, m_nTerrainLast, 0x6770); STEP(m_nTerrainLast, 0x6770, 0x4, m_nTerrainNow, 0x6774); STEP(m_nTerrainNow, 0x6774, 0x4, m_nData6778, 0x6778);
        STEP(m_nData6778, 0x6778, 0x4, m_bLunarTask, 0x677C); STEP(m_bLunarTask, 0x677C, 0x1, m_bLunarTold, 0x677D);
#undef GAP
#undef STEP
    }
    TEST_METHOD(TheMembersPastTheChainAreRight)
    {
        Assert::IsTrue(HeroProbe::m_mapTable_off() > HeroProbe::m_pData6714_off());
        Assert::IsTrue(sizeof(CHero) >= HeroProbe::m_mapTable_off() + HeroProbe::m_mapTable_size() && sizeof(CHero) < HeroProbe::m_mapTable_off() + HeroProbe::m_mapTable_size() + 8);
        Assert::IsTrue(HeroProbe::m_dwTableParam_size() == 12);
    }
    TEST_METHOD(TheProfferSumIsOf64Bits)
    {
        const DWORD dwPlain[7] = {1, 20, 300, 4000, 50000, 600000, 7000000};
        Assert::IsTrue(CHero::SumProffer(dwPlain) == 54321);
        const DWORD dwMax[7] = {0x7FFFFFFF, 0, 0, 0, 0, 0, 0};
        Assert::IsTrue(CHero::SumProffer(dwMax) == 0x7FFFFFFF);
        const DWORD dwAbove[7] = {0x7FFFFFFF, 0, 0, 0, 1, 0, 0};
        Assert::IsTrue(CHero::SumProffer(dwAbove) == 0x7FFFFFFF);
        const DWORD dwNegative[7] = {0xFFFFFFFF, 0x80000000, 0x80000000, 0, 0, 0, 0};
        Assert::IsTrue(CHero::SumProffer(dwNegative) == -4294967297i64);
    }
    TEST_METHOD(TheListRecordStartsEmpty)
    {
        CHero::ListRecord info;
        Assert::IsTrue(info.dwID == 0 && info.wData4 == 0 && info.wData6 == 0 && info.dwData8 == 0);
        Assert::IsTrue(info.strData0C.empty() && info.strData1C.empty());
    }
    TEST_METHOD(TheStatusKeyComparesLowThenHighSigned)
    {
        CRoleStatus a, b;
        a.i64Low = 1; b.i64Low = 2; a.i64High = 5; b.i64High = 0;
        Assert::IsTrue(a < b && !(b < a));
        a.i64Low = b.i64Low = 3; a.i64High = -1; b.i64High = 1;
        Assert::IsTrue(a < b && !(b < a));
        a.i64Low = -1; b.i64Low = 0; a.i64High = b.i64High = 0;
        Assert::IsTrue(a < b);
        Assert::IsTrue(!(b < b));
    }
    TEST_METHOD(TheMapValueTakesTwoDwords)
    {
        CHero::HeroMapValue v(7), w(8, 9), z;
        Assert::IsTrue(v.dwData0 == 7 && v.dwData4 == 0 && w.dwData0 == 8 && w.dwData4 == 9 && z.dwData0 == 0 && z.dwData4 == 0);
    }
};
