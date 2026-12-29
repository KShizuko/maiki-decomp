#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <time.h>
#include <vector>
#include <list>
#include <map>
#include <deque>
#include <string>
#include "CppUnitTest.h"

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#endif
#include "AllMsg.h"
#include "MapGroup.h"
#include "MapGroupKernel.h"
#include "I_Role.h"
#include "GameObj.h"
#include "Role.h"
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
#include "Family.h"
#include "MultiObjSet.h"
#include "SingleMap64.h"
#include "EventPack.h"
#include "GameBlock.h"
#include "Weather.h"
#include "GameMap.h"
#include "WeatherRegion.h"
#include "Syndicate.h"
#include "SynManager.h"
#include "MapManager.h"
#include "Item.h"
#include "ItemData.h"
#include "MapItem.h"
#include "Package.h"
#include "NpcStorage.h"
#include "DropRule_1.h"
#include "UserTable.h"
#include "MapTrap.h"
#include "RoleManager.h"
#include "UserManager.h"
#include "Npc.h"
#include "NpcScene.h"
#include "NpcTask.h"
#include "NpcManager.h"
#include "MagicType.h"
#include "MagicData.h"
#include "Magic.h"
#include "LeaveWord.h"
#include "GameAction.h"
#include "MercenaryTask.h"
#include "Announce.h"
#include "DropRuleMap.h"
#include "BattleSystem.h"
#include "Skill.h"
#include "Talent.h"
#include "MessagePublish.h"
#include "AdvertManager.h"
#include "Bout.h"
#include "PKGameMgr.h"
#include "FamilyFightMgr.h"
#include "DonationDynaSortMgr.h"
#include "OnlineEudemonMgr.h"
#include "RemoteBoothMgr.h"
#include "BoothMgr.h"
#include "SynWarMgr.h"
#include "TotemGroup.h"
#include "SynProfferSort.h"
#include "SynPostDistribute.h"
#include "SynHireAndDismiss.h"
#include "SuspicionMgr.h"
#include "MagicFieldMgr.h"
#include "QuizManager.h"
#include "CastleMgr.h"
#include "NewTrainMgr.h"
#include "LostItemMgr.h"
#include "TaskDetail.h"
#include "BeautyBeastManager.h"
#include "ControlCenter.h"
#include "FlowerMgr.h"
#include "PoliceWanted.h"
#include "Merge.h"
#include "EudemonOfficial.h"
#include "UserEudPackage.h"
#include "EudemonFunc.h"
#include "UserHatchBatchPackage.h"
#include "EudStorageSet.h"
#include "NpcEudEvolve.h"
#include "SquareDealSub.h"
#include "AINpc.h"
#include "Eudemon.h"
#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

#ifdef	NDEBUG
#define	REL(T, a, b)	((int)offsetof(T, a) - (int)offsetof(T, b))

static_assert(sizeof(CWeather) == 0x54 && offsetof(CWeather, m_pOwner) == 4 && offsetof(CWeather, m_nDefaultType) == 8 && offsetof(CWeather, m_nDefaultColor) == 0x14 && offsetof(CWeather, m_nDefaultSpeedSecs) == 0x18, "");
static_assert(offsetof(CWeather, m_nCurrType) == 0x1C && offsetof(CWeather, m_nCurrDir) == 0x24 && offsetof(CWeather, m_nCurrColor) == 0x28 && offsetof(CWeather, m_nCurrParticle) == 0x2C && offsetof(CWeather, m_nTargType) == 0x30, "");
static_assert(offsetof(CWeather, m_nTargColor) == 0x3C && offsetof(CWeather, m_nIncrIntensity) == 0x40 && offsetof(CWeather, m_nKeepSecs) == 0x44 && offsetof(CWeather, m_nSpeedSecs) == 0x48 && offsetof(CWeather, m_tLoop) == 0x4C, "");
static_assert(WEATHER_FINE == 1 && WEATHER_CLOUDY == 11 && WEATHER_ALL == 12 && MAX_WEATHER_INTENSITY == 1000 && MAX_WEATHER_DIR == 360 && MAX_KEEP_SECS - MIN_KEEP_SECS + 1 == 0x2BD && MIN_KEEP_SECS == 500 && WEATHER_NORMAL_SPEED == 10, "");

static_assert(TASKDATA_CLIENTACT == 14 && ACTIONDATA_PARAM == 5 && ADDPOINTDATA_SOUL == 6 && MAGICTRACKDATA_APPLY_MS == 7 && TRAPTYPEDATA_ATKMODE == 13 && REBIRTHDATA_NEW_LEVEL == 4, "");
static_assert(NPCTYPEDATA_LEVEL == 22 && NPCTYPEDATA_MAGIC_HITRATE == 40 && NPCTYPEDATA_PROFESSION == 48 && NPCTYPEDATA_EARTH_DEF == 56 && NPCTYPEDATA_WIND_DEF == 59 && DAMAGE_EARTH == 1 && DAMAGE_WIND == 4 && NPCTYPEDATA_EARTH_DEF - DAMAGE_EARTH == 0x37, "");

static_assert(sizeof(NewMapInfo) == 0x4C && offsetof(NewMapInfo, nMapDoc) == 0x10 && offsetof(NewMapInfo, nResLev) == 0x40 && offsetof(NewMapInfo, dwCopyKeyHigh) == 0x44 && offsetof(NewMapInfo, dwCopyKeyLow) == 0x48, "");
static_assert(sizeof(CDbGameMapData) == 8 && offsetof(CDbGameMapData, m_pData) == 4 && sizeof(CMemGameMapData) == 0x50 && offsetof(CMemGameMapData, m_info) == 4, "");
static_assert(GAMEMAPDATA_SORT == 5 && GAMEMAPDATA_OWNERID_ == 6 && GAMEMAPDATA_MAPGROUP == 7 && GAMEMAPDATA_PORTAL0_X == 12 && GAMEMAPDATA_RESOURCE_LEV == 16 && GAMEMAPDATA_OWNERTYPE == 17 && GAMEMAPDATA_LINKMAP == 0x12 && GAMEMAPDATA_LINK_X == 0x13 && GAMEMAPDATA_LINK_Y == 0x14, "");
static_assert(COPY_MAP_ID_FIRST == 4000000000u, "");
static_assert(offsetof(CGameMap, m_dwLightRGB) == 8 && offsetof(CGameMap, m_setBlock) == 0x0C && offsetof(CGameMap, m_setRegion) == 0x18 && offsetof(CGameMap, m_dwRegionTypeMask) == 0x1C && offsetof(CGameMap, m_setWeather) == 0x20, "");
static_assert(offsetof(CGameMap, m_pData) == 0x24 && offsetof(CGameMap, m_pMapData) == 0x28 && offsetof(CGameMap, m_pDataEx) == 0x2C && offsetof(CGameMap, m_id) == 0x34 && offsetof(CGameMap, m_idProcess) == 0x50 && offsetof(CGameMap, m_setUser) == 0x54, "");
static_assert(offsetof(CMapManager, m_setMapData) == 4 && offsetof(CMapManager, m_idLastPet) == 8 && offsetof(CMapManager, m_setPetRecycle) == 0x0C, "");
static_assert(offsetof(CWeatherRegion, m_pWeather) == 4 && offsetof(CWeatherRegion, m_pData) == 8, "");
static_assert(offsetof(CSynManager, m_setSyn) == 0x04 && offsetof(CSynManager, m_idWhiteSyn) == 0x08 && offsetof(CSynManager, m_idBlackSyn) == 0x0C && offsetof(CSynManager, m_idProcess) == 0x10, "");
static_assert(offsetof(CSynManager, m_obj) == 0x14 && offsetof(CSynManager::XSynMngModify, m_pOwner) == 4 && offsetof(CSynManager, m_tm) == 0x1C && offsetof(CSynManager, m_mapEudRegToday) == 0x24, "");
static_assert(offsetof(CUserManager, m_dwMaxUser) == 0x04, "");
static_assert(NPCDATA_TYPE == 4 && NPCDATA_DATA0 == 20 && NPCDATA_DATASTR == 24 && NPCDATA_DEFAULT_OWNER_NAME == 38 && NPCDATA_PRICE == 40 && NPCDATA_HARVEST_DATE == 46, "");
static_assert(SYNDATA_NAME == 1 && SYNDATA_MEMBERTITLE == 4 && SYNDATA_LEADERID == 5 && SYNDATA_MONEY == 7 && SYNDATA_PUBLISHTIME == 26 && SYNDATA_SYMBOL == 27 && SYNDATA_COACH_USER8 == 41 && SYNDATA_COACH_DATE == 42 && SYNDATA_EMONEY == 43, "");
static_assert(offsetof(CMagicData, m_pData) == 0x10, "");
static_assert(offsetof(CMagic, m_bTempMagic) == 4 && offsetof(CMagic, m_setTempMagic) == 8 && offsetof(CMagic, m_setData) == 0x0C, "");
static_assert(offsetof(CMagic, m_pMagic) == 0x10 && offsetof(CMagic, m_nRawDelay) == 0x28 && offsetof(CMagic, m_nDelay) == 0x2C && offsetof(CMagic, m_nMagicState) == 0x30 && offsetof(CMagic, m_tIntone) == 0x34 && offsetof(CMagic, m_tApply) == 0x3C, "");
static_assert(offsetof(CMagic, m_nApplyTimes) == 0x44 && offsetof(CMagic, m_tDelay) == 0x48 && offsetof(CMagic, m_setTargetLocked) == 0x50 && REL(CMagic, m_bTargetLocked, m_setTargetLocked) == (int)sizeof(std::vector<OBJID>) && REL(CMagic, m_setUnionPos, m_bTargetLocked) == 4, "");
static_assert(REL(CMagic, m_cheatTargetID, m_setUnionPos) == (int)sizeof(std::vector<EudemonPos_ST>) && REL(CMagic, m_cheatCount, m_cheatTargetID) == 4 && REL(CMagic, m_idProcess, m_cheatTargetID) == 8 && REL(CMagic, m_pOwner, m_cheatTargetID) == 0x0C && REL(CMagic, m_setOwnTrap, m_cheatTargetID) == 0x10, "");
static_assert(REL(CMagic, m_dwAcupointTime, m_setOwnTrap) == (int)sizeof(std::set<OBJID>) && (int)sizeof(CMagic) - (int)offsetof(CMagic, m_dwAcupointTime) == 4, "");
#define	N(m)	REL(CNpc, m, m_setIncome)
static_assert(N(m_idBoothUser) == 0x50-0x4C && N(m_pMercenaryMission) == 0x54-0x4C && N(m_pShop) == 0x58-0x4C && N(m_pAuction) == 0x5C-0x4C && N(m_pTask) == 0x60-0x4C, "");
static_assert(N(m_pTrunk) == 0x64-0x4C && N(m_pScene) == 0x68-0x4C && N(m_pLinkMap) == 0x6C-0x4C && N(m_pBet) == 0x70-0x4C && N(m_pTable) == 0x74-0x4C, "");
static_assert(N(m_pEudemonBrooder) == 0x78-0x4C && N(m_pEudemonStorage) == 0x7C-0x4C && N(m_pEudemonStorageVip) == 0x80-0x4C && N(m_pEudemonEvo) == 0x84-0x4C && N(m_pEudemonBrooderVip) == 0x88-0x4C, "");
static_assert(N(m_pEudemonTrusteeship) == 0x8C-0x4C && N(m_pEudemonBatchBrooder) == 0x90-0x4C && N(m_id) == 0x94-0x4C && N(m_pData) == 0x98-0x4C && N(m_bDynaNpc) == 0x9C-0x4C, "");
static_assert(N(m_tDie) == 0xB8-0x4C && N(m_link) == 0xCC-0x4C && N(m_nAwardRate) == 0xD8-0x4C && N(m_tPriceDecay) == 0xDC-0x4C && N(m_ucPart72) == 0xE4-0x4C && N(m_tSynWarLife) == 0xA0-0x4C && N(m_tSynEvent) == 0xA8-0x4C && N(m_tBroadcastScore) == 0xB0-0x4C && N(m_tSynWarLetter) == 0xC0-0x4C && N(m_bFeeOK) == 0xC8-0x4C && (int)sizeof(CNpc) - (int)offsetof(CNpc, m_setIncome) == 0xE8-0x4C, "");
#undef	N
static_assert(sizeof(CNpcTrunk) == 0x18 && offsetof(CNpcTrunk, m_pPackage) == 4 && offsetof(CNpcTrunk, m_nSize) == 8 && offsetof(CNpcTrunk, m_nPosition) == 0x0C && offsetof(CNpcTrunk, m_idRecordNpc) == 0x10 && offsetof(CNpcTrunk, m_idProcess) == 0x14, "");
static_assert(sizeof(CNpcEudTrunk) == 0x18 && offsetof(CNpcEudTrunk, m_pPackage) == 4 && offsetof(CNpcEudTrunk, m_nSize) == 8 && offsetof(CNpcEudTrunk, m_nPosition) == 0x0C && offsetof(CNpcEudTrunk, m_idRecordNpc) == 0x10 && offsetof(CNpcEudTrunk, m_idProcess) == 0x14, "");
static_assert(sizeof(CNpcScene) == 0x10 && offsetof(CNpcScene, m_pOwner) == 4 && offsetof(CNpcScene, m_pMap) == 8 && offsetof(CNpcScene, m_bTerrainObj) == 0x0C, "");
static_assert(sizeof(CNpcTask) == 0x14 && offsetof(CNpcTask, m_bActiveTime) == 4 && offsetof(CNpcTask, m_setTask) == 8 && offsetof(CNpcTask, m_pOwner) == 0x0C && offsetof(CNpcTask, m_idProcess) == 0x10, "");
static_assert(sizeof(CTaskDetail) == 0x10 && offsetof(CTaskDetail, m_setData) == 4, "");
static_assert(offsetof(CSyndicate, m_idSyn) == 0x0C && offsetof(CSyndicate, m_link) == 0x10 && offsetof(CSyndicate, m_setSynWarScore) == 0x1C && sizeof(CSyndicate::SynWarInfo) == 8, "");
static_assert(offsetof(CSyndicate, m_pData) == 0x28 && offsetof(CSyndicate, m_idProcess) == 0x2C && offsetof(CSyndicate, m_obj) == 0x30 && offsetof(CSyndicate, m_setMember) == 0x38, "");
static_assert(REL(CSyndicate, m_pSynPostDistribute, m_setMember) == (int)sizeof(CSynMemberSet) && REL(CSyndicate, m_pTotemGroup, m_pSynPostDistribute) == 0x68-0x64 && REL(CSyndicate, m_usLevelChange, m_pSynPostDistribute) == 0x6C-0x64 && REL(CSyndicate, m_setDailyProffer, m_pSynPostDistribute) == 0x70-0x64, "");
static_assert(REL(CSyndicate, m_pSynProfferSortMgr, m_setDailyProffer) == (int)sizeof(CSyndicate::DAILY_SET) && REL(CSyndicate, m_setPostLowest, m_pSynProfferSortMgr) == 0x80-0x7C && REL(CSyndicate, m_setHenchman, m_setPostLowest) == 0xB0-0x80 && REL(CSyndicate, m_setOfficer, m_setHenchman) == (int)sizeof(CSyndicate::HENCHMAN_SET), "");
static_assert(sizeof(SYNMEMBER_INFO) == 0x38 && offsetof(SYNMEMBER_INFO, szMate) == 0x14 && offsetof(SYNMEMBER_INFO, nRank) == 0x24 && offsetof(SYNMEMBER_INFO, idAssistant) == 0x28 && offsetof(SYNMEMBER_INFO, dwEmployTime) == 0x2C && offsetof(SYNMEMBER_INFO, idMaster) == 0x30 && offsetof(SYNMEMBER_INFO, nLevel) == 0x34, "");
static_assert(sizeof(SYNMEMBER_LOAD) == 0x40 && offsetof(SYNMEMBER_LOAD, nRank) == 0x14 && offsetof(SYNMEMBER_LOAD, nExploit) == 0x20 && offsetof(SYNMEMBER_LOAD, nMoney) == 0x24 && offsetof(SYNMEMBER_LOAD, nTrain) == 0x28 && offsetof(SYNMEMBER_LOAD, dwEmployTime) == 0x34 && offsetof(SYNMEMBER_LOAD, ucSex) == 0x38 && offsetof(SYNMEMBER_LOAD, nEmoney) == 0x3C, "");
static_assert(sizeof(HENCHMAN_INFO) == 0x18 && offsetof(HENCHMAN_INFO, nLevel) == 0x14 && sizeof(CMyArray<int, POST_PRO_LOWEST_SIZE+1>) == 0x30, "");
static_assert(offsetof(CTotemGroup, m_dwPart2) == 0x04 && offsetof(CTotemGroup, m_nOpenCount) == 0x08 && offsetof(CTotemGroup, m_dwPart76) == 0x0C && offsetof(CTotemGroup, m_i64EnableMask) == 0x10 && offsetof(CTotemGroup, m_linkSyn) == 0x18, "");
static_assert(offsetof(CTotemGroup, m_setPole) == 0x24 && offsetof(CTotemGroup, m_setBattle) == 0x324 && offsetof(CTotemGroup, m_nBattleTotal) == 0x330 && offsetof(CTotemGroup, m_setAdd) == 0x334, "");
static_assert(sizeof(TOTEM_MEMBER) == 0x34 && offsetof(TOTEM_MEMBER, nStar) == 0x0C && offsetof(TOTEM_MEMBER, dwCard) == 0x10 && offsetof(TOTEM_MEMBER, szEudName) == 0x14 && offsetof(TOTEM_MEMBER, szUserName) == 0x24, "");
static_assert(sizeof(TOTEM_BATTLE) == 0x0C && offsetof(TOTEM_BATTLE, dwStar) == 0x08 && sizeof(TOTEM_PREVIEW_INFO) == 0x1C && offsetof(TOTEM_PREVIEW_INFO, bEnable) == 0x0C && offsetof(TOTEM_PREVIEW_INFO, bRegLimit) == 0x0D && offsetof(TOTEM_PREVIEW_INFO, nLowStar) == 0x10 && offsetof(TOTEM_PREVIEW_INFO, nPost) == 0x18, "");
static_assert(sizeof(SYNPROFFERSORT_INFO) == 0x0C && offsetof(SYNPROFFERSORT_INFO, nValue) == 4 && offsetof(SYNPROFFERSORT_INFO, nExtra) == 8, "");
static_assert(offsetof(CSynProfferSort, m_setSort) == 4 && offsetof(CSynProfferSort, m_nSize) == 0x10 && sizeof(CSynProfferSort) == 0x14, "");
static_assert(offsetof(CSynProfferSortMgr, m_setSort) == 4, "");
static_assert(offsetof(CSynUserEudSortMgr, m_pUser) == 4 && offsetof(CSynUserEudSortMgr, m_setEud) == 8 && sizeof(CSynUserEudSortMgr) == 0x14, "");
static_assert(sizeof(SYNPOST_ENTRY) == 0x0C && offsetof(SYNPOST_ENTRY, nValue) == 8 && sizeof(SYNPOST_OFFICER) == 0x0C && offsetof(SYNPOST_OFFICER, dwEmployTime) == 8, "");
static_assert(offsetof(CSynPostDistribute, m_pSyn) == 4 && offsetof(CSynPostDistribute, m_setTotal) == 8 && offsetof(CSynPostDistribute, m_setMoney) == 0x14 && offsetof(CSynPostDistribute, m_setTrain) == 0x20 && offsetof(CSynPostDistribute, m_setExploit) == 0x2C && offsetof(CSynPostDistribute, m_setTotem) == 0x38, "");
static_assert(offsetof(CSynPostDistribute, m_setFlower) == 0x44 && offsetof(CSynPostDistribute, m_setFlowerW) == 0x50 && offsetof(CSynPostDistribute, m_setEmoney) == 0x5C && offsetof(CSynPostDistribute, m_setViceLeader) == 0x68 && offsetof(CSynPostDistribute, m_setAssistant) == 0x74, "");
static_assert(offsetof(CSynHireAndDismiss, m_pUser) == 4 && offsetof(CSynHireAndDismiss, m_idProcess) == 8 && offsetof(CSynHireAndDismiss, m_idOfferTarget) == 0x0C && offsetof(CSynHireAndDismiss, m_nOfferRank) == 0x10 && offsetof(CSynHireAndDismiss, m_dwPart18) == 0x14 && offsetof(CSynHireAndDismiss, m_dwPart80) == 0x18 && sizeof(CSynHireAndDismiss) == 0x1C, "");
static_assert(sizeof(TRAP_INFO) == 0x18 && offsetof(TRAP_INFO, usType) == 4 && offsetof(TRAP_INFO, usLook) == 6 && offsetof(TRAP_INFO, idOwner) == 8 && offsetof(TRAP_INFO, idMap) == 0x0C && offsetof(TRAP_INFO, usPosX) == 0x10 && offsetof(TRAP_INFO, usPosY) == 0x12 && offsetof(TRAP_INFO, dwPart4) == 0x14, "");
#define	T(m)	REL(CMapTrap, m, m_info)
static_assert(offsetof(CMapTrap, m_info) == 8 + sizeof(CRole) && T(m_tFight) == 0x64-0x4C && T(m_tLifePeriod) == 0x6C-0x4C && T(m_tPart6) == 0x74-0x4C && T(m_bDie) == 0x7C-0x4C && T(m_nTimes) == 0x80-0x4C, "");
static_assert(T(m_idUser) == 0x84-0x4C && T(m_pType) == 0x88-0x4C && T(m_pMagicType) == 0x8C-0x4C && T(m_pBattleSystem) == 0x90-0x4C && T(m_setRole) == 0x94-0x4C && T(m_pMagic) == 0xA0-0x4C, "");
static_assert(T(m_dwLifePeriod) == 0xA4-0x4C && T(m_dwPower) == 0xA8-0x4C && T(m_dwBlastRange) == 0xAC-0x4C && T(m_dwOwnerLev) == 0xB0-0x4C && (int)sizeof(CMapTrap) - (int)offsetof(CMapTrap, m_info) == 0xB4-0x4C, "");
#undef	T
static_assert(sizeof(DAMAGE_INFO) == 0x10 && offsetof(DAMAGE_INFO, ucXpSkill) == 2 && offsetof(DAMAGE_INFO, ucBiteFlag) == 3 && offsetof(DAMAGE_INFO, nDamage) == 4 && offsetof(DAMAGE_INFO, nLifeLost) == 8 && offsetof(DAMAGE_INFO, dwDmgStyle) == 0x0C, "");
static_assert(sizeof(CBattleCalcSystem) == 0x1C && offsetof(CBattleCalcSystem, _nAtk) == 4 && offsetof(CBattleCalcSystem, _nDef) == 8 && offsetof(CBattleCalcSystem, _bMinDamage) == 0x0C && offsetof(CBattleCalcSystem, _pAtker) == 0x10 && offsetof(CBattleCalcSystem, _pTarget) == 0x14 && offsetof(CBattleCalcSystem, _pInfo) == 0x18, "");
static_assert(sizeof(CSkill) == 0x34 && offsetof(CSkill, m_setSkill) == 4 && offsetof(CSkill, m_pSkill) == 8 && offsetof(CSkill, m_tPart76) == 0x0C
	&& offsetof(CSkill, m_tPart18) == 0x14 && offsetof(CSkill, m_tPart77) == 0x1C && offsetof(CSkill, m_nPart75) == 0x24 && offsetof(CSkill, m_idPart78) == 0x28
	&& offsetof(CSkill, m_idProcess) == 0x2C && offsetof(CSkill, m_pOwner) == 0x30, "");
static_assert(sizeof(TALENT_INFO) == 0x0C && offsetof(TALENT_INFO, nSort) == 4 && offsetof(TALENT_INFO, nPower) == 8, "");
static_assert(sizeof(TALENT_EFFECT) == 0x0C, "");
static_assert(offsetof(CTalent, m_pOwner) == 4 && offsetof(CTalent, m_pEudemon) == 8 && offsetof(CTalent, m_idProcess) == 0x0C
	&& offsetof(CTalent, m_mapTalentSub) == 0x10, "");
template<class C> char (&MkFindPassway5(bool (C::*)(OBJID*, int*, OBJID, int, OBJID*)))[2];
static_assert(sizeof(MkFindPassway5(&IMapManager::FindPassway)) == 2 && sizeof(MkFindPassway5(&CMapManager::FindPassway)) == 2, "");
static_assert(sizeof(CMapItem) == 0x94 && offsetof(CMapItem, m_id) == 0x0C && offsetof(CMapItem, m_Info) == 0x10 && offsetof(CMapItem, m_nPosX) == 0x74 && offsetof(CMapItem, m_nPosY) == 0x78, "");
static_assert(offsetof(CMapItem, m_tPriv) == 0x7C && offsetof(CMapItem, m_tAlive) == 0x84 && offsetof(CMapItem, m_pMap) == 0x8C && offsetof(CMapItem, m_pItem) == 0x90, "");
static_assert(sizeof(CPackage) == 0x18 && offsetof(CPackage, m_setItem) == 4 && offsetof(CPackage, m_nType) == 8 && offsetof(CPackage, m_idOwner) == 0x0C && offsetof(CPackage, m_idPlayer) == 0x10 && offsetof(CPackage, m_ucMsgType) == 0x14, "");
static_assert(sizeof(CUserStorage) == 0x0C && offsetof(CUserStorage, m_pUser) == 4 && offsetof(CUserStorage, m_pPackage) == 8, "");
static_assert(sizeof(CDropRule_1) == 0x20 && offsetof(CDropRule_1, m_pMonster) == 4 && offsetof(CDropRule_1, m_idProcess) == 0x10 && offsetof(CDropRule_1, m_setChance) == 0x14, "");
	#define	MON(m, off)	(REL(CMonster, m, m_tFootPrint) == (off) - 0x4C)
	static_assert(offsetof(CMonster, m_tFootPrint) == 8 + sizeof(CRole), "");
	static_assert(MON(m_posFootPrint, 0x50) && MON(m_pOwner, 0x58) && MON(m_link, 0x64) && MON(m_pMagicType, 0x70) && MON(m_tMagic, 0x74) && MON(m_pMagic, 0x7C), "");
	static_assert(MON(m_pData, 0x80) && MON(m_idNpc, 0x84) && MON(m_dwStatus, 0x88) && MON(m_dwPart7, 0x8C) && MON(m_nPose, 0x98) && MON(m_nCurrLife, 0x9C) && MON(m_nCurrMana, 0xA0) && MON(m_fPO, 0xA4) && MON(m_dwMaskData, 0xA8) && MON(m_idBeauty, 0xAC) && MON(m_dwBeautyInterval, 0xB0) && MON(m_tBeautyStart, 0xB4) && MON(m_pEquip, 0xB8), "");
	static_assert(MON(m_pBattleSystem, 0xD0) && MON(m_tFight, 0xD4) && MON(m_nFightPause, 0xDC) && MON(m_tSorbReflect, 0xE0) && MON(m_nTotalDamage, 0xE8) && MON(m_nKillNum, 0xEC) && MON(m_nKillNum4Potential, 0xF0) && MON(m_pType, 0xF4) && MON(m_tDie, 0xF8), "");
	static_assert(MON(m_bLeaveMap, 0x100) && MON(m_bDecRole, 0x104) && MON(m_tAddLife, 0x108) && MON(m_tIncLife, 0x110) && MON(m_idGen, 0x118) && MON(m_setLureTrap, 0x11C), "");
	static_assert(PETDATA_DATA == 11, "");
	#undef	MON
	#define	EUD(m, off)	(REL(CEudemon, m, m_nPart25) == (off) - 0x130)
	static_assert(offsetof(CEudemon, m_nPart25) == sizeof(CMonster), "");
	static_assert(EUD(m_nPart24, 0x134) && EUD(m_nPart26, 0x138) && EUD(m_nPart27, 0x13C) && EUD(m_fRebornProgress, 0x140) && EUD(m_setPart34, 0x144) && EUD(m_setPart35, 0x150) && EUD(m_nTalentBonus, 0x15C) && EUD(m_linkEud, 0x170), "");
	static_assert(EUD(m_bPart17, 0x17C) && EUD(m_pEudemonData, 0x180) && EUD(m_pBaseData, 0x184) && EUD(m_pItem, 0x188) && EUD(m_bPart12, 0x194) && EUD(m_bPart23, 0x195) && EUD(m_pTalent, 0x198) && EUD(m_tFidelity, 0x19C) && EUD(m_tIncLife, 0x1A4), "");
	static_assert(EUD(m_infoChart, 0x1AC) && EUD(m_tSaveRecord, 0x1C0) && EUD(m_tChksum, 0x1C8) && EUD(m_ucPart22, 0x1D0) && EUD(m_bPart28, 0x1D1) && EUD(m_bPart29, 0x1D2) && EUD(m_dwPart30, 0x1D4) && EUD(m_dwPart31, 0x1D8) && EUD(m_dwPart40, 0x1DC) && sizeof(CEudemon) - offsetof(CEudemon, m_nPart25) == 0x1E0 - 0x130, "");
	static_assert(sizeof(TALENTGAIN_INFO) == 0x0C && sizeof(EUD_CHART_INFO) == 0x14 && offsetof(EUD_CHART_INFO, ucBestType) == 0x11 && offsetof(EUD_CHART_INFO, ucBestRank) == 0x12 && offsetof(EUD_CHART_INFO, ucOfficialRank) == 0x13, "");
	static_assert(EUDDATA_OFFSET == 100 && EUD_NAME == 0x67 && EUD_LIFE == 0x6F && EUD_EXP == 0x7A && EUD_TALENT4 == 0x82 && EUD_METE_LEV == 0x8A && EUD_SYNDICATE_ID == 0x90 && EUD_CINNABAR == 0x94 && EUD_BASE_EXP_TYPE == 22, "");
	#undef	EUD
static_assert(sizeof(EUDOFFICIAL_INFO) == 0x30 && offsetof(EUDOFFICIAL_INFO, id) == 0 && offsetof(EUDOFFICIAL_INFO, idType) == 4 && offsetof(EUDOFFICIAL_INFO, idOwner) == 8 && offsetof(EUDOFFICIAL_INFO, dwRelationship) == 0x0C && offsetof(EUDOFFICIAL_INFO, nRebornTimes) == 0x10, "");
static_assert(offsetof(EUDOFFICIAL_INFO, nStar) == 0x14 && offsetof(EUDOFFICIAL_INFO, nPlunder) == 0x18 && offsetof(EUDOFFICIAL_INFO, ucLevel) == 0x1C && offsetof(EUDOFFICIAL_INFO, ucMeteLev) == 0x1D && offsetof(EUDOFFICIAL_INFO, szName) == 0x1E, "");
static_assert(sizeof(OFFICIALEUD_ATTR) == 0x48 && offsetof(OFFICIALEUD_ATTR, nPart43) == 4 && offsetof(OFFICIALEUD_ATTR, nPart32) == 8 && offsetof(OFFICIALEUD_ATTR, nPart21) == 0x0C && offsetof(OFFICIALEUD_ATTR, nPart3) == 0x10 && offsetof(OFFICIALEUD_ATTR, usPart4) == 0x14 && offsetof(OFFICIALEUD_ATTR, usPart44) == 0x16 && offsetof(OFFICIALEUD_ATTR, usPart15) == 0x18, "");
static_assert(offsetof(OFFICIALEUD_ATTR, nPart16) == 0x1C && offsetof(OFFICIALEUD_ATTR, nPart45) == 0x20 && offsetof(OFFICIALEUD_ATTR, nPart46) == 0x24 && offsetof(OFFICIALEUD_ATTR, nPart50) == 0x28 && offsetof(OFFICIALEUD_ATTR, nPart14) == 0x2C && offsetof(OFFICIALEUD_ATTR, nPart48) == 0x30 && offsetof(OFFICIALEUD_ATTR, nPart47) == 0x34 && offsetof(OFFICIALEUD_ATTR, nPart39) == 0x38, "");
static_assert(offsetof(OFFICIALEUD_ATTR, nPart49) == 0x3C && offsetof(OFFICIALEUD_ATTR, nPart52) == 0x40 && offsetof(OFFICIALEUD_ATTR, nPart51) == 0x44, "");
static_assert(sizeof(OFFICIALEUD_JUMPDATA) == 0x0C && offsetof(OFFICIALEUD_JUMPDATA, usData0) == 2 && offsetof(OFFICIALEUD_JUMPDATA, usBusinessMax) == 4 && offsetof(OFFICIALEUD_JUMPDATA, usRegionMax) == 6 && offsetof(OFFICIALEUD_JUMPDATA, usBusinessJumpCount) == 8 && offsetof(OFFICIALEUD_JUMPDATA, usRegionJumpCount) == 0x0A, "");
static_assert(offsetof(CEudemonOfficial, m_objAttr) == 0 && offsetof(CEudemonOfficial, m_nPart41) == 0x48 && offsetof(CEudemonOfficial, m_nPart42) == 0x4C && offsetof(CEudemonOfficial, m_objJumpData) == 0x50 && offsetof(CEudemonOfficial, m_setEud) == 0x5C, "");
static_assert(OFFICIALEUD_TYPE_EXP == 1 && OFFICIALEUD_TYPE_2 == 2 && OFFICIALEUD_TYPE_8 == 8 && OFFICIALEUD_TYPE_11 == 11 && OFFICIALEUD_TYPE_LAST == 12 && OFFICIALEUD_MASK_ALL == 0x7FF0 && OFFICIALEUD_SORT_BASE == 6000060, "");
static_assert(offsetof(CEudemonPackage, m_setEudemon) == 0 && EUDEMONPACKAGE_SIZE == 12, "");
static_assert(sizeof(EUDGROW_INFO) == 0x14 && offsetof(EUDGROW_INFO, dwType) == 4 && offsetof(EUDGROW_INFO, nOldValue) == 8 && offsetof(EUDGROW_INFO, nNewValue) == 0x0C && offsetof(EUDGROW_INFO, pEudemon) == 0x10, "");
static_assert(sizeof(EUDEMON_ATTR_INFO) == 0x3C && offsetof(EUDEMON_ATTR_INFO, nPhyAtkGrowRate) == 8 && offsetof(EUDEMON_ATTR_INFO, nMgcDefGrowRate) == 0x18 && offsetof(EUDEMON_ATTR_INFO, nInitPhyAtkMin) == 0x1C && offsetof(EUDEMON_ATTR_INFO, nInitDef) == 0x2C && offsetof(EUDEMON_ATTR_INFO, nInitLife) == 0x34 && offsetof(EUDEMON_ATTR_INFO, nLuck) == 0x38, "");
static_assert(sizeof(SCORE_INFO) == 0x54 && offsetof(SCORE_INFO, nLifeGrowRateScore) == 4 && offsetof(SCORE_INFO, nPhyDefGrowRateScore) == 0x1C && offsetof(SCORE_INFO, nDmgTypeScore) == 0x38 && offsetof(SCORE_INFO, nLuckyScore) == 0x3C && offsetof(SCORE_INFO, nRarityScore) == 0x40 && offsetof(SCORE_INFO, nTalentScore) == 0x44 && offsetof(SCORE_INFO, nRebornScore) == 0x48 && offsetof(SCORE_INFO, nCinnabarScore) == 0x4C && offsetof(SCORE_INFO, dwRbnFlag) == 0x50, "");
static_assert(sizeof(EUDPACKAGE_RECORD) == 0x60 && offsetof(EUDPACKAGE_RECORD, idType) == 4 && offsetof(EUDPACKAGE_RECORD, usPhyAtkMin) == 8 && offsetof(EUDPACKAGE_RECORD, usMgcDef) == 0x12 && offsetof(EUDPACKAGE_RECORD, usLife) == 0x14 && offsetof(EUDPACKAGE_RECORD, usMaxLife) == 0x16 && offsetof(EUDPACKAGE_RECORD, usFidelity) == 0x18 && offsetof(EUDPACKAGE_RECORD, usRebornTimes) == 0x1A, "");
static_assert(offsetof(EUDPACKAGE_RECORD, i64Exp) == 0x20 && offsetof(EUDPACKAGE_RECORD, ucExpType) == 0x28 && offsetof(EUDPACKAGE_RECORD, ucLevel) == 0x29 && offsetof(EUDPACKAGE_RECORD, ucFlag) == 0x2A && offsetof(EUDPACKAGE_RECORD, ucRebornToday) == 0x2B && offsetof(EUDPACKAGE_RECORD, usLuck) == 0x2C && offsetof(EUDPACKAGE_RECORD, ucDamageType) == 0x2E && offsetof(EUDPACKAGE_RECORD, ucTalent) == 0x2F, "");
static_assert(offsetof(EUDPACKAGE_RECORD, usInitLife) == 0x34 && offsetof(EUDPACKAGE_RECORD, usInitMagic) == 0x3A && offsetof(EUDPACKAGE_RECORD, dwCardID) == 0x3C && offsetof(EUDPACKAGE_RECORD, nStarLev) == 0x40 && offsetof(EUDPACKAGE_RECORD, nRemainSecs) == 0x44 && offsetof(EUDPACKAGE_RECORD, usRebornLimitAdd) == 0x48 && offsetof(EUDPACKAGE_RECORD, usCinnabar) == 0x4A && offsetof(EUDPACKAGE_RECORD, dwRelationship) == 0x4C && offsetof(EUDPACKAGE_RECORD, szName) == 0x50, "");
static_assert(sizeof(CUserHatchBatchPackage) == 0x14 && offsetof(CUserHatchBatchPackage, m_pOwner) == 4 && offsetof(CUserHatchBatchPackage, m_setItem) == 8 && offsetof(CUserHatchBatchPackage, m_nType) == 0x0C && offsetof(CUserHatchBatchPackage, m_ucMsgType) == 0x10 && offsetof(CUserHatchBatchPackage, m_bNotified) == 0x11 && _STORE_USERHATCHBATCHPACKAGE == 215, "");
static_assert(offsetof(CEudStorageSet, m_mapEudPackage) == 4, "");
static_assert(sizeof(EVOLVE_INFO) == 0x18 && offsetof(EVOLVE_INFO, idUser) == 4 && offsetof(EVOLVE_INFO, linkUser) == 8 && offsetof(EVOLVE_INFO, dwPart4) == 0x14 && offsetof(CNpcEudEvolve, m_queEvolve) == 4, "");

static_assert(sizeof(CSquareDealSub) == 4, "");
#endif

TEST_CLASS(MapGroupHeaderLayer)
{
public:
	TEST_METHOD(AllHeadersTogether)
	{
		Assert::AreEqual(56, (int)NPCTYPEDATA_EARTH_DEF);
		Assert::AreEqual(12, (int)WEATHER_ALL);
		Assert::AreEqual(4000000000u, (unsigned)COPY_MAP_ID_FIRST);
	}
};
