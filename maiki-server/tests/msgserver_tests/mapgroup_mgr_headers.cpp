#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <stddef.h>
#include <time.h>
#include <vector>
#include <type_traits>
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
#include "I_Role.h"
#include "LeaveWord.h"
#include "GameAction.h"
#include "MercenaryTask.h"
#include "Announce.h"
#include "DropRuleMap.h"
#include "BattleSystem.h"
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
#include "SuspicionMgr.h"
#include "MagicFieldMgr.h"
#include "QuizManager.h"
#include "CastleMgr.h"
#include "NewTrainMgr.h"
#include "LostItemMgr.h"
#include "BeautyBeastManager.h"
#include "ControlCenter.h"
#include "FlowerMgr.h"
#include "PoliceWanted.h"
#include "Merge.h"
#ifdef	NDEBUG
#undef	private
#undef	protected
#endif

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

static_assert(sizeof(void*) == 4, "");

#ifdef	NDEBUG
#define	OFS(T, a)		((int)offsetof(T, a))
#define	REL(T, a, b)	((int)offsetof(T, a) - (int)offsetof(T, b))
typedef	std::map<OBJID, OBJID>	MK_ANY_MAP;
static_assert(sizeof(std::map<int, CRemoteBooth>) == sizeof(MK_ANY_MAP) && sizeof(std::map<OBJID, DWORD>) == sizeof(MK_ANY_MAP), "");
static_assert(sizeof(CTimeOut) == 8 && sizeof(CTimeOutMS) == 8 && sizeof(CAutoLink<CUser>) == 0x0C && sizeof(std::vector<DWORD>) == 0x0C, "");

static_assert(sizeof(CLeaveWord) == 0x14 && OFS(CLeaveWord, m_idLastMsg) == 0x04 && OFS(CLeaveWord, m_tAutoFlush) == 0x08 && OFS(CLeaveWord, m_idProcess) == 0x10, "");
static_assert(LEAVEWORDDATA_LOOKFACE == 5 && SYSLEAVEWORDDATA_TYPE == 1 && SYSLEAVEWORDDATA_SENDER == 4 && SYSLEAVEWORDDATA_TIME == 5 && SYSLEAVEWORDDATA_WORDS == 6 && SYSLEAVEWORDDATA_ITEMID == 7, "");
static_assert(SYSLEAVEWORD_TYPE_GETBACK == 3 && PLAYER_WORDS_PER_TIME == 1 && NEW_WORDS_PER_MINUTE == 5 && DELETE_LEAVEWORD_DAYS == 31 && SECS_PER_AUTOFLUSH == 60, "");
static_assert(sizeof(CGameAction) == 0x24 && OFS(CGameAction, m_pGameActionUserAttribProc) == 0x04 && OFS(CGameAction, m_pUser) == 0x08 && OFS(CGameAction, m_pRole) == 0x0C, "");
static_assert(OFS(CGameAction, m_pItem) == 0x10 && OFS(CGameAction, m_infoTrigger) == 0x14 && sizeof(MK_ACTION_TRIGGER) == 0x0C && OFS(CGameAction, m_idProcess) == 0x20, "");
static_assert(sizeof(CMercenaryTask) == 0x1C && OFS(CMercenaryTask, m_setData) == 0x04 && OFS(CMercenaryTask, m_tCheckInterval) == 0x10 && OFS(CMercenaryTask, m_idProcess) == 0x18, "");
static_assert(OFS(CAnnounce, m_setData) == 0x04 && REL(CAnnounce, m_idProcess, m_setData) == (int)sizeof(std::deque<CAnnounceData*>) && sizeof(CAnnounce) - offsetof(CAnnounce, m_idProcess) == 4, "");
static_assert(OFS(CDropRuleMap, m_map) == 0x04 && sizeof(CDropRuleMap) == 4 + sizeof(MK_ANY_MAP), "");
static_assert(sizeof(CBattleSystem) == 0x10 && OFS(CBattleSystem, m_idTarget) == 0x04 && OFS(CBattleSystem, m_pOwner) == 0x08 && OFS(CBattleSystem, m_idProcess) == 0x0C, "");
static_assert(OFS(CPoliceWanted, m_setWanted) == 0x04 && sizeof(CPoliceWanted) == 4 + sizeof(std::deque<PoliceWantedStruct>), "");
static_assert(OFS(PoliceWantedStruct, idUser) == 0 && OFS(PoliceWantedStruct, strName) == 4 && REL(PoliceWantedStruct, strSynName, strName) == (int)sizeof(std::string), "");
static_assert(REL(PoliceWantedStruct, nPk, strSynName) == (int)sizeof(std::string) && REL(PoliceWantedStruct, nLev, nPk) == 4 && sizeof(PoliceWantedStruct) - offsetof(PoliceWantedStruct, nLev) == 4 && PKVALUE_BADGUY == 1000, "");

static_assert(OFS(CMessagePublish, m_setMessage) == 0x04 && REL(CMessagePublish, m_tBroadcast, m_setMessage) == (int)sizeof(std::list<CMessageData*>), "");
static_assert(REL(CMessagePublish, m_tPart3, m_tBroadcast) == 0x10 - 0x08 && REL(CMessagePublish, m_idProcess, m_tBroadcast) == 0x18 - 0x08 && sizeof(CMessagePublish) - offsetof(CMessagePublish, m_tBroadcast) == 0x1C - 0x08, "");
template<class C> char (&MkBoolNoArg(bool (C::*)()))[2];
static_assert(sizeof(MkBoolNoArg(&CMessagePublish::OnTimer)) == 2, "");
static_assert(MESSAGE_UserName == 3 && MESSAGE_Words == 6, "");
static_assert(OFS(CAdvertManager, m_setAdvert) == 0x04 && REL(CAdvertManager, m_tm, m_setAdvert) == 3 * (int)sizeof(std::list<CAdvertData*>), "");
static_assert(REL(CAdvertManager, m_idProcess, m_tm) == 0x28 - 0x10 && REL(CAdvertManager, m_advert, m_tm) == 0x2C - 0x10 && REL(CAdvertManager, m_idLastAdvert, m_tm) == 0x194 - 0x10 && sizeof(CAdvertManager) - offsetof(CAdvertManager, m_tm) == 0x198 - 0x10, "");
static_assert(sizeof(MK_ADVERT_SHOW) == 0x78 && OFS(MK_ADVERT_SHOW, idUser) == 0x0C && ADVERT_NextId == 2, "");
static_assert(OFS(MK_ADVERT_SHOW, nType) == 0x04 && OFS(MK_ADVERT_SHOW, dwIndex) == 0x08 && OFS(MK_ADVERT_SHOW, szName) == 0x10 && OFS(MK_ADVERT_SHOW, dwAddition) == 0x20 && OFS(MK_ADVERT_SHOW, szWords) == 0x24 && _MAX_ADVERT_SIZE == 0x51 && _TXTATR_MARKET_ADVERT == 2018, "");
static_assert(OFS(CBout, m_idProcess) == 0x04 && OFS(CBout, m_setUserState) == 0x08 && REL(CBout, m_setBout, m_setUserState) == (int)sizeof(CBout::USER_STATE_SET) && sizeof(CBout) - offsetof(CBout, m_setBout) == sizeof(CBout::BOUT_SET), "");
static_assert(OFS(CPKGameMgr, m_dwPart43) == 0x04 && OFS(CPKGameMgr, m_nMonthDay) == 0x08 && OFS(CPKGameMgr, m_nMonthMin) == 0x10 && OFS(CPKGameMgr, m_nWeekDay) == 0x14 && OFS(CPKGameMgr, m_nWeekMin) == 0x1C && OFS(CPKGameMgr, m_tmEnter) == 0x20, "");
static_assert(OFS(CPKGameMgr, m_tmGame) == 0x28 && OFS(CPKGameMgr, m_nState) == 0x30 && OFS(CPKGameMgr, m_nType) == 0x34 && OFS(CPKGameMgr, m_setScore) == 0x38 && REL(CPKGameMgr, m_setTopGroup, m_setScore) == (int)sizeof(CPKGameMgr::SCORE_SET) && REL(CPKGameMgr, m_bTopFiveLogged, m_setTopGroup) == (int)sizeof(CPKGameMgr::TOPGROUP_SET), "");
static_assert(sizeof(CFightMap) == 0x28 && OFS(CFightMap, m_setChallenger) == 0x04 && OFS(CFightMap, m_idOwnerFamily) == 0x10 && OFS(CFightMap, m_idVictor) == 0x14, "");
static_assert(OFS(CFightMap, m_idNpc) == 0x18 && OFS(CFightMap, m_idMap) == 0x1C && OFS(CFightMap, m_nMapLev) == 0x20 && OFS(CFightMap, m_idProcess) == 0x24, "");
static_assert(sizeof(CFamilyFightMgr) == 0x20 && OFS(CFamilyFightMgr, m_setFightMap) == 0x04 && OFS(CFamilyFightMgr, m_nPhase) == 0x10 && OFS(CFamilyFightMgr, m_tPhase) == 0x14 && OFS(CFamilyFightMgr, m_idProcess) == 0x1C, "");
static_assert(sizeof(CDonationDynaSortMgr) == 0x14 && OFS(CDonationDynaSortMgr, m_setData) == 0x04 && OFS(CDonationDynaSortMgr, m_idProcess) == 0x10 && DONATIONDATA_UserId == 2 && MK_DONATION_SORT_LIMIT == 60, "");
static_assert(OFS(COnlineEudemonMgr, m_mapEudByCard) == 0x04 && REL(COnlineEudemonMgr, m_mapEudByItem, m_mapEudByCard) == (int)sizeof(MK_ANY_MAP) && REL(COnlineEudemonMgr, m_mapItemByCard, m_mapEudByItem) == (int)sizeof(MK_ANY_MAP), "");
static_assert(REL(COnlineEudemonMgr, m_idProcess, m_mapItemByCard) == (int)sizeof(MK_ANY_MAP) && sizeof(COnlineEudemonMgr) - offsetof(COnlineEudemonMgr, m_idProcess) == 4, "");
static_assert(sizeof(CRemoteBooth) == 0x1C && OFS(CRemoteBooth, m_nRegHour) == 0x00 && OFS(CRemoteBooth, m_dwPart43) == 0x04 && OFS(CRemoteBooth, m_pOwner) == 0x08 && OFS(CRemoteBooth, m_tHour) == 0x14, "");
static_assert(OFS(CRemoteBoothMgr, m_setBooth) == 0x04 && sizeof(CRemoteBoothMgr) == 4 + sizeof(MK_ANY_MAP), "");
static_assert(std::is_same<decltype(&CRemoteBoothMgr::BuyRemote), bool (CRemoteBoothMgr::*)(CUser*, OBJID, int, bool, int)>::value && std::is_same<decltype(&CRemoteBoothMgr::Register), bool (CRemoteBoothMgr::*)(CUser*, int)>::value && std::is_same<decltype(&CRemoteBooth::SendGoods), bool (CRemoteBooth::*)(CUser*, int)>::value, "");
static_assert(sizeof(CBoothOwnerInfo) == 0x18 && OFS(CBoothOwnerInfo, m_idOwner) == 0x04 && OFS(CBoothOwnerInfo, m_btOwnerType) == 0x08 && OFS(CBoothOwnerInfo, m_setEntry) == 0x0C && sizeof(MK_BOOTH_ENTRY) == 8, "");
static_assert(OFS(CBoothMgr, m_setUser) == 0x04 && REL(CBoothMgr, m_setSyn, m_setUser) == (int)sizeof(MK_ANY_MAP) && sizeof(CBoothMgr) - offsetof(CBoothMgr, m_setSyn) == sizeof(MK_ANY_MAP), "");
static_assert(OFS(CSynWarMgr, m_tmWar) == 0x04 && OFS(CSynWarMgr, m_tmScore) == 0x0C && OFS(CSynWarMgr, m_tmKillSort) == 0x14 && OFS(CSynWarMgr, m_tmBattleLev) == 0x1C && OFS(CSynWarMgr, m_tmUserPos) == 0x24 && OFS(CSynWarMgr, m_tmCount) == 0x2C && sizeof(CTimeOut) == 8, "");
static_assert(OFS(CSynWarMgr, m_dwPart47) == 0x34 && OFS(CSynWarMgr, m_dwEndTime) == 0x38 && OFS(CSynWarMgr, m_dwStartTime) == 0x3C && OFS(CSynWarMgr, m_nStatus) == 0x40, "");
template<class C, class T> char (&MkUnsignedTag(T C::*))[1 + ((T)-1 > (T)0)];
static_assert(sizeof(MkUnsignedTag(&CSynWarMgr::m_dwEndTime)) == 2 && sizeof(MkUnsignedTag(&CSynWarMgr::m_dwStartTime)) == 2 && sizeof(MkUnsignedTag(&CSynWarMgr::m_nStatus)) == 1, "");
static_assert(OFS(CSynWarMgr, m_bStarted) == 0x44 && OFS(CSynWarMgr, m_dwWarSecs) == 0x48 && OFS(CSynWarMgr, m_idOwnerSyn) == 0x4C && OFS(CSynWarMgr, m_idFlagNpc) == 0x50 && OFS(CSynWarMgr, m_idBroodNpc) == 0x54 && OFS(CSynWarMgr, m_idWarMap) == 0x58, "");
static_assert(OFS(CSynWarMgr, m_nOwnerRect) == 0x5C && OFS(CSynWarMgr, m_nEntryRect) == 0x6C && OFS(CSynWarMgr, m_idReadyMap) == 0x8C && OFS(CSynWarMgr, m_nPart81) == 0x90 && OFS(CSynWarMgr, m_nPart82) == 0x94, "");
static_assert(OFS(CSynWarMgr, m_btPart83) == 0x98 && OFS(CSynWarMgr, m_btPart84) == 0x99 && OFS(CSynWarMgr, m_idProcess) == 0x9C && OFS(CSynWarMgr, m_vecSort) == 0xA0 && OFS(CSynWarMgr, m_setSortSent) == 0xAC, "");
static_assert(OFS(CSynWarMgr, m_nOtherAmount) == 0xB8 && OFS(CSynWarMgr, m_nOwnerAmount) == 0xBC && OFS(CSynWarMgr, m_setPart85) == 0xC0 && OFS(CSynWarMgr, m_setWarSyn) == 0xCC && OFS(CSynWarMgr, m_mapAward) == 0xD8, "");
static_assert(REL(CSynWarMgr, m_vecBattleLev, m_mapAward) == (int)sizeof(MK_ANY_MAP) && sizeof(CSynWarMgr) - offsetof(CSynWarMgr, m_vecBattleLev) == 0xF0 - 0xE4, "");
static_assert(sizeof(MK_SYNWAR_BATTLELEV) == 0x0C && sizeof(MK_SYNWAR_SORT) == 0x18 && sizeof(MK_SYNWAR_ELEM14) == 0x14 && sizeof(MK_SYNWAR_SYN) == 0x14, "");
static_assert(OFS(CSuspicionMgr, m_mapGmCheck) == 0x04 && REL(CSuspicionMgr, m_mapSuspectIP, m_mapGmCheck) == (int)sizeof(MK_ANY_MAP) && REL(CSuspicionMgr, m_setKickOut, m_mapSuspectIP) == (int)sizeof(MK_ANY_MAP) && REL(CSuspicionMgr, m_nKickInterval, m_setKickOut) == (int)sizeof(std::vector<OBJID>) && REL(CSuspicionMgr, m_nKickStamp, m_nKickInterval) == 4 && sizeof(CSuspicionMgr) - offsetof(CSuspicionMgr, m_nKickInterval) == 0x30 - 0x28, "");
static_assert(OFS(CMagicFieldMgr, m_mapMapField) == 0x04 && REL(CMagicFieldMgr, m_mapRegionField, m_mapMapField) == (int)sizeof(MK_ANY_MAP) && REL(CMagicFieldMgr, m_tTimer, m_mapRegionField) == (int)sizeof(MK_ANY_MAP), "");
static_assert(REL(CMagicFieldMgr, m_idNextField, m_tTimer) == 0x24 - 0x1C && sizeof(CMagicFieldMgr) - offsetof(CMagicFieldMgr, m_tTimer) == 0x28 - 0x1C, "");
static_assert(OFS(CQuizManager, m_nState) == 0x04 && OFS(CQuizManager, m_nQuestionAmount) == 0x08 && OFS(CQuizManager, m_nQuestionCount) == 0x0C && OFS(CQuizManager, m_nPointPerAnswer) == 0x10 && OFS(CQuizManager, m_nRightAnswer) == 0x14 && OFS(CQuizManager, m_idQuestion) == 0x18, "");
static_assert(OFS(CQuizManager, m_tQuestion) == 0x1C && OFS(CQuizManager, m_mapUserInfo) == 0x20, "");
static_assert(sizeof(MkUnsignedTag(&CQuizManager::m_nQuestionAmount)) == 1 && sizeof(MkUnsignedTag(&CQuizManager::m_nQuestionCount)) == 1 && sizeof(MkUnsignedTag(&CQuizManager::m_tQuestion)) == 2, "");
static_assert(REL(CQuizManager, m_setAnswered, m_mapUserInfo) == (int)sizeof(MK_ANY_MAP) && REL(CQuizManager, m_setSort, m_setAnswered) == (int)sizeof(std::vector<QUIZ_INFO>) && REL(CQuizManager, m_mapExclude, m_setSort) == (int)sizeof(std::vector<QUIZ_INFO>) && REL(CQuizManager, m_usQuestionNo, m_mapExclude) == (int)sizeof(MK_ANY_MAP) && REL(CQuizManager, m_tAdvert, m_usQuestionNo) == 4 && REL(CQuizManager, m_nAdvertSec, m_tAdvert) == 4 && REL(CQuizManager, m_infoTopRecord, m_nAdvertSec) == 4 && sizeof(CQuizManager) - offsetof(CQuizManager, m_infoTopRecord) == 0x20, "");
static_assert(sizeof(QUIZ_INFO) == 0x20 && OFS(QUIZ_INFO, idUser) == 0x00 && OFS(QUIZ_INFO, szName) == 0x60 - 0x5C && OFS(QUIZ_INFO, nPoint) == 0x70 - 0x5C && OFS(QUIZ_INFO, nSec) == 0x74 - 0x5C, "");
static_assert(sizeof(((QUIZ_INFO*)0)->nSec) == 4 && OFS(QUIZ_INFO, usRight) == 0x1C && OFS(QUIZ_INFO, usError) == 0x1E && sizeof(ANSWER) == 8 && OFS(ANSWER, bRight) == 4, "");
static_assert(OFS(CCastleMgr, m_mapCastle) == 0x04 && REL(CCastleMgr, m_mapPart3, m_mapCastle) == (int)sizeof(MK_ANY_MAP) && sizeof(CCastleMgr) - offsetof(CCastleMgr, m_mapPart3) == sizeof(MK_ANY_MAP), "");
static_assert(sizeof(CNewTrainMgr) == 0x18 && OFS(CNewTrainMgr, m_setTrain) == 0x04 && OFS(CNewTrainMgr, m_tSort) == 0x10, "");
static_assert(sizeof(MK_NEWTRAIN_INFO) == 0x1C && OFS(MK_NEWTRAIN_INFO, nLevTotal) == 0x04 && OFS(MK_NEWTRAIN_INFO, szName) == 0x08 && OFS(MK_NEWTRAIN_INFO, dwLookFace) == 0x18, "");
static_assert(OFS(CLostItemMgr, m_mapGmPw) == 0x00 && REL(CLostItemMgr, m_mapOperate, m_mapGmPw) == (int)sizeof(MK_ANY_MAP) && REL(CLostItemMgr, m_mapPwdCheck, m_mapOperate) == (int)sizeof(MK_ANY_MAP) && REL(CLostItemMgr, m_tTimer, m_mapPwdCheck) == (int)sizeof(MK_ANY_MAP), "");
static_assert(REL(CLostItemMgr, m_mkSet2C, m_tTimer) == 0x2C - 0x24 && sizeof(CLostItemMgr) - offsetof(CLostItemMgr, m_tTimer) == 0x38 - 0x24, "");
static_assert(sizeof(CBeautyBeast) == 0x1C && OFS(CBeautyBeast, m_idLeader) == 0x04 && OFS(CBeautyBeast, m_setMonster) == 0x08 && OFS(CBeautyBeast, m_pInfo) == 0x14 && OFS(CBeautyBeast, m_bGenOK) == 0x18, "");
static_assert(OFS(CBeautyBeastManager, m_idMkNext) == 0x04 && OFS(CBeautyBeastManager, m_setBeauty) == 0x08 && sizeof(CBeautyBeastManager) == 8 + sizeof(MK_ANY_MAP), "");
static_assert(OFS(BEAUTY_INFO, idMap) == 0x04 && OFS(BEAUTY_INFO, usPosX) == 0x08 && OFS(BEAUTY_INFO, usPosY) == 0x0A && OFS(BEAUTY_INFO, idAction) == 0x0C && OFS(BEAUTY_INFO, dwInterval) == 0x10 && OFS(BEAUTY_INFO, nLeaderType) == 0x14 && OFS(BEAUTY_INFO, nTypeAmount) == 0x18 && OFS(BEAUTY_INFO, setType) == 0x1C && sizeof(BEAUTY_INFO) == 0x1C + 8, "");
static_assert(sizeof(CControlCenter) == 0x0C && OFS(CControlCenter, m_pControlCenterDataSet) == 0x04 && OFS(CControlCenter, m_pOwner) == 0x08, "");
static_assert(sizeof(CFlowerMgr) == 0x14 && OFS(CFlowerMgr, m_pOwner) == 0x04 && OFS(CFlowerMgr, m_idProcess) == 0x10, "");
static_assert(sizeof(CMerge) == 1 && OFS(CMerge, m_bMerge) == 0, "");
#endif

TEST_CLASS(MapGroupMgrHeaders)
{
public:
	TEST_METHOD(MoreConstants)
	{
		Assert::AreEqual(5, (int)LEAVEWORDDATA_LOOKFACE);
		Assert::AreEqual(3, SYSLEAVEWORD_TYPE_GETBACK);
		Assert::AreEqual(1000, PKVALUE_BADGUY);
		Assert::AreEqual(3, MK_ADVERT_TYPE_AMOUNT);
		Assert::AreEqual(60, MK_DONATION_SORT_LIMIT);
		Assert::AreEqual(6, (int)MESSAGE_Words);
	}
};
