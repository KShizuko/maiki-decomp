#include <math.h>
#include "AllMsg.h"
#include "MsgDataArray.h"
#include "Package.h"
#include "User.h"
#include "MapGroup.h"
#include "netmsg.h"
#include "ItemType.h"
#include "team.h"
#include "StatusOnce.h"
#include "AINpc.h"
#include "Transformation.h"
#include "WantedList.h"
#include "PoliceWanted.h"
#include "MapTrap.h"
#include "I_MessagePort.h"
#include "DeadLoop.h"
#include "AutoPtr.h"
#include "I_Shell.h"
#include "MercenaryTaskData.h"
#include "MercenaryTask.h"
#include "math.h"
#include "TaskDetail.h"
#include "UserPackage.h"
#include "UserData.h"
#include "Statistic.h"
#include "HungGame.h"
#include "FlowerMgr.h"
#include "Business.h"
#include "SynHireAndDismiss.h"
#include "BizPartner.h"
#include "ContactPerson.h"
#include "EudemonOfficial.h"
#include "ControlCenter.h"
#include "EudStorageSet.h"
#include "IpLog.h"
#include "Suspicion.h"
#include "GameTick.h"
#include "CombineRole.h"
#include "GameMap.h"
#include "VariableSet.h"
#include "SquareDealSub.h"
#include "NewTrainMgr.h"
#include "PKGameMgr.h"
#include "SynWarMgr.h"
#include "Bout.h"
#include "Announce.h"
#include "MagicFieldMgr.h"
#include "DonationDynaSortMgr.h"
#include "FreeUnionMagic.h"
#include "DataInterim.h"
#include "BroodPackage.h"
#include "UserHatchBatchPackage.h"
#include "Skill.h"
#include "FamilyAttr.h"
#include "UserManager.h"
#include "RoleManager.h"
#include "MyCriticalSection.h"
#include "SoulValueLevSet.h"
#include "UserEudPackage.h"
#include "Eudemon.h"
#include "Talent.h"
#include "Syndicate.h"
#include "SynAttr.h"
#include "TotemGroup.h"
#include "CounterMgr.h"
#include "TutorexpManager.h"
#include "BattleSystem.h"
#include "Magic.h"
#include "T_StlSort.h"
#include "MsgAI_Player.h"
#include "LevExp.h"
#include "EmoneyTrace.h"
#include "Npc.h"
#include "GameConfig.h"
#include "Enemy.h"
#include "PKItemData.h"
#include "MsgInteract.h"
#include "MsgMagicEffect.h"
#include "MsgItem.h"
#include "MsgMapItem.h"
#include "MsgItemInfo.h"
#include "MsgPlayerTask.h"
#include "Analyst.h"
#include "I_MDatabase.h"
#include "Merge.h"
#include "CastleMgr.h"
#include "SuspicionMgr.h"
#include "UserWeaponSkill.h"
#include "Tutor.h"
#include "MapManager.h"
#include "Item.h"
#include <map>
extern IIntraMsg*	g_pMapGroupMsg;
extern I_MemDb*	g_pMemDb;
#define Announce()          (::MapGroup(PID)->GetAnnounce())
#include "MsgPKGame.h"
long	g_sKickoutCheat = 0;
const int	ADD_ENERGY_STAND_SECS			= 5;
const int	ADD_ENERGY_STAND				= 50;
const int	DEL_ENERGY_PELT_SECS			= 3;
const int	DEL_ENERGY_PELT					= 2;
const int	KEEP_STAND_MS					= 1500;
const int	CRUSH_ENERGY_NEED				= 100;
const int	CRUSH_ENERGY_EXPEND				= 100;
const int	SYNWAR_PROFFER_PERCENT			= 1;
const int	SYNWAR_MONEY_PERCENT			= 2;
const int	MIN_SUPERMAP_KILLS				= 25;
const int	VETERAN_DIFF_LEVEL				= 20;
const int	HIGHEST_WATER_WIZARD_PROF		= 135;
const int	MOUNT_ADD_INTIMACY_SECS			= 3600;
const int	INTIMACY_DEAD_DEC				= 20;
const int	SLOWHEALLIFE_MS					= 1000;
const int	AUTOHEALLIFE_TIME				= 10;
const int	AUTOHEALLIFE_EACHPERIOD			= 6;
const int	AUTOHEAL_MAXLIFE_TIME			= 60;
const int	AUTOHEAL_MAXLIFE_FLESH_WOUND	= 16;
const int	AUTOHEAL_MAXLIFE_GBH			= 4;
const int	TICK_SECS						= 10;
const int	MAX_PKLIMIT						= 10000;
const int	PILEMONEY_CHANGE				= 100000;
const int	_ADDITIONALPOINT_NUM			= 3;
const int	PK_DEC_TIME						= 60;
const int   PKVALUE_DEC_ONCE                = 1;
const int	PKVALUE_DEC_ONCE_IN_PRISON		= 3;
const int	PKVALUE_DEC_PERDEATH			= 10;
const int	TIME_TEAMPRC					= 5;
const int	DURABILITY_DEC_TIME				= 12;
const int	USER_ATTACK_SPEED				= 800;
const int	POISONDAMAGE_INTERVAL			= 2;
const int	WARGHOST_CHECK_INTERVAL			= 10;
const int	AUTO_REBORN_SECS				= 30;
const int	INC_POTENTIAL_SECS				= 6*60;
const int	INC_POTENTIAL_NUM				= 1;
const int	ADD_POTENTIAL_RELATIONSHIP		= 6;

const int	SPRITE_ADD_EXP_SECS				= 60;
const int	SPRITE_ADD_EXP					= 1;

const int	EUDEMON_ADD_FIDELITY_SECS		= 60*6;
const int	EUDEMON_ADD_FIDELITY			= 1;
const int	MAX_EUDEMON_FIDELITY			= 1000;
const int	MAX_RETURN_BORN_POS_LEV			= 4;
static CMyCriticalSection			s_xUserOnlineTimeLock;
static std::map<OBJID, int>			s_mapUserOnlineTime;

int* QueryUserOnlineTime(OBJID idUser)
{
	std::map<OBJID, int>::iterator iter = s_mapUserOnlineTime.find(idUser);
	if(iter != s_mapUserOnlineTime.end())
		return &iter->second;
	return NULL;
}

void AddUserOnlineTime(OBJID idUser, int* pSecs)
{
	s_xUserOnlineTimeLock.Lock();
	s_mapUserOnlineTime[idUser] = *pSecs;
	s_xUserOnlineTimeLock.Unlock();
}

MYHEAP_IMPLEMENTATION(CUser,s_heap)
char	szActionTable[]			= _TBL_ACTION;
char	szTaskTable[]			= _TBL_TASK;
char	szTrackTable[]			= _TBL_TRACK;
char	szBonusTable[]			= _TBL_BONUS;
char	szAddPointTable[]		= _TBL_POINTALLOT;
char	szTrapTypeTable[]		= _TBL_TRAPTYPE;
char	szMonsterTypeTable[]	= _TBL_MONSTERTYPE;
char	szRebirthTable[]		= _TBL_REBIRTH;
char	szShortcutKeyTable[]	= "cq_shortcut_key";

CUser::CUser()
{
	m_i64KillExpPart87 = 0;	m_i64KillExpPart85 = 0;	m_i64ExpOfferPart88 = 0;	m_i64XpShareExp = 0;	m_dwXpSharePoint = 0;	memset(m_setActionTime, 0, sizeof(m_setActionTime));	m_dwLastTimeStamp = 0;
	m_nPickCheatCount = 0;	memset(m_dwPart89, 0, sizeof(m_dwPart89));	m_nSmallCodeCount = 0;
	memset(m_dwPart90, 0, sizeof(m_dwPart90));	m_nDiscountPart91 = 0;	memset(m_dwPart92, 0, sizeof(m_dwPart92));	memset(&m_infoTutorSharePart93, 0, sizeof(m_infoTutorSharePart93));
	memset(m_mapEquipmentsUsed, 0, sizeof(m_mapEquipmentsUsed));		memset(m_setVarData, 0, sizeof(m_setVarData));
	memset(m_setPart94, 0, sizeof(m_setPart94));	memset(m_ApplyFriendidArray, 0, sizeof(m_ApplyFriendidArray));

	SetObjType(OBJ_USER);

	m_link.Init(this);
	m_nStep			= STEP_LOGIN;

	m_pWeaponR		= NULL;
	m_pWeaponL		= NULL;
	m_pHelmet		= NULL;
	m_pNecklace		= NULL;
	m_pArmor		= NULL;
	m_pRingR		= NULL;
	m_pRingL		= NULL;
	m_pShoes		= NULL;
	m_pMount		= NULL;
	m_pSprite		= NULL;
	m_pMantle		= NULL;
	m_pCoat			= NULL;
	m_pStatistic	= NULL;	m_pHungGame = NULL;	m_pBusiness = NULL;	m_pFlowerMgr = NULL;	m_pBizPartner = NULL;	m_pSuspicion = NULL;

	m_bUpdateWeight	= true;
	m_ucSpendEmoneyStatus	= 0;

	m_nPose			= 0;
	m_nEmotin		= 0;

	m_dwXP			= 0;
	m_pTeam			= NULL;

	m_pTicker		= new CGameTick;

	m_ifaceSquareDeal	= new XUserSquareDeal;
	m_ifaceSquareDeal->m_pParent	= this;

	m_pBattleSystem	= NULL;
	m_pStorage		= NULL;
	m_pUserStorage	= NULL;
	m_idTaskNpc		= ID_NONE;
	m_idTaskItem	= ID_NONE;
	m_idTaskItemAction	= ID_NONE;
	m_bDebugAction	= false;
	m_pPackage		= CUserPackage::CreateNew();

	m_pUserWeaponSkillSet	= CUserWeaponSkillSet::CreateNew(true);
	m_pMagic		= NULL;
	m_pSkill		= NULL;
	m_pSyn			= NULL;
	m_bGhost		= false;

	m_bHaveLeaveWord	= true;
	m_pTransformation	= NULL;

	m_pBooth		= NULL;
	m_idxLastArrow	= -1;

	m_tFootPrint	= 0;
	m_posFootPrint.x	= 0;
	m_posFootPrint.y	= 0;

	m_nCurrSupermanKills	= 0;
	m_nTopSupermanKills		= 0;
	m_nSupermanOrder		= 0;

	m_dwLastJump = 0;
	m_dwMsgCount = 0;

	m_pTutor	= NULL;
	m_dwTutorLev	= 0;
	m_idGrandTutor	= ID_NONE;
	m_fTutorExpPool	= 0;

	m_pMineTarget	= NULL;

	m_nSynDressArmorType = 0;
	m_pTaskDetail	= NULL;
	m_bIsEnableWarGhostExp = false;

	m_pEudemonPackage	= NULL;	m_pEudBroodPack	= NULL;	m_pLostItemStorage	= NULL;	m_pCombineRole	= NULL;	m_pHatchBatchPackage	= NULL;	m_pTutorContriData	= NULL;	m_pGrandTutorContri	= NULL;
	m_pFreeUnionMagicSet	= CFreeUnionMagicSet::CreateNew();
	m_i64ExpOfferPart95	= 0;	m_i64ExpOfferPart96	= 0;

	m_bUnionMagic = false;	m_ucTeamStatus = 0;	m_ucTeamMemberAmount = 0;	m_nApplyFriendAmount = 0;	m_bLogoutPart97 = false;	m_bDelThis = false;	m_bXpExtension = false;
	m_infoExtraExpPart98[2] = 0;	m_infoExtraExpPart98[1] = 0;	m_infoExtraExpPart98[0] = 0;	m_bElockLocked = true;	m_dwVipLevel = 0;	m_dwIPAddress = 0;	m_dwPart99 = 0;	m_nPractisePoint = 0;	m_dwPart5 = 0;
	m_ucRedFlowerRank = 0;	m_ucRedFlowerRank2 = 0;	m_ucWhiteFlowerRank = 0;	m_ucWhiteFlowerRank2 = 0;	m_posBout00.x = 0;	m_posBout00.y = 0;	m_posBout11.x = 0;	m_posBout11.y = 0;	m_idBoutTarget = ID_NONE;	m_bBoutInviter = false;
	m_nPart100 = 0;	m_pFamilyAttr = NULL;	m_nPkGameKill = 0;	m_nPkGameLev = 0;	m_i64PkGameExp = 0;	m_nPkGameGroup = 0;	m_nBatchBrooderSize = 0;	m_nPart64 = 0;
	m_dwPart101 = 0;
	m_idPart102 = ID_NONE;	m_dwElockFailCount = 0;	m_pLevExpData = NULL;	m_dwPasswordCardId = 0;	m_dwFatigueStart = 0;	m_cAgeType = 0;	m_nFatigueOfflineAdd = 0;	m_dwBusinessStartTime = 0;	m_pSynHireAndDismiss = NULL;
	m_idMountedEudemon = ID_NONE;	m_dwMountPart103 = 0;	m_ucMountPart104 = 0;	m_ucMounted = 0;	m_bVipLocalReborn = false;	m_idWarRecordMap = ID_NONE;	m_nWarRecordX = 0;	m_nWarRecordY = 0;
	m_nSynWarKill = 0;	m_nSynWarBeKilled = 0;	m_nSynWarMoney = 0;	m_bQuizShowAward = false;	m_nUplevtimeInQuiz = 0;	m_nQuizType = 0;	m_nQuizTotalScore = 0;	m_nQuizPart105 = 0;	m_nQuizPart106 = 0;	m_ucQuizAnswered = 0;
	m_pContactPerson = NULL;	m_idGodTranslateMap = ID_NONE;	m_nGodTranslateX = 0;	m_nGodTranslateY = 0;	m_pShortcutKeyData = NULL;	m_pEudemonOfficial = NULL;
	m_tPart107.Startup(600);	m_tEudemonOfficial.Startup(180);
	m_nFatigueOnlineSecs = 0;	m_nFatigueOfflineSecs = 0;	m_pControlCenter = NULL;	m_pEudStorageSet = NULL;	m_pIpLog = NULL;	m_ucMainCastleLev = 0;	m_dwPkGameDieTime = 0;	m_ucWingLev = 0;	m_fSoulValueRest = 0;	m_dwEvocatorDelay = 0;
	m_idNewTrainBackMap = ID_NONE;	m_nNewTrainBackX = 0;	m_nNewTrainBackY = 0;	m_bNewTraining = false;	m_idNewTrainMagicType = ID_NONE;	m_idNewTrainNpc = ID_NONE;
	m_tNewTrain.Startup(3000);	m_ucPart108 = 0;	m_bNewTrain = false;	m_dwNewTrainStamp = 0;
	memset(&m_infoMainUser, 0, sizeof(m_infoMainUser));	m_setSubUser.clear();	m_dwPart109 = 0;	m_bAllQuit = false;
}

bool CUser::FindAroundObj(OBJID idObjType, OBJID idObj, void** pp)
{
	return GetMap()->QueryObj(GetPosX(), GetPosY(), idObjType, idObj, pp);
}

#include "AttribSynchroObj.h"
#include "GameLogicFunc.h"
#include "Family.h"
#include "SynManager.h"
#include "GameAction.h"
#include "MsgTeam.h"
#include "MsgFreeUnionMagicInfo.h"
#include "NpcManager.h"
#include "MsgTeamMemberInfo.h"
#include "LotteryData.h"
#include "MsgEffectInfo.h"
#include "BegTradeMgr.h"
#include "MsgWeaponSkill.h"
#include "RemoteBoothMgr.h"
#include "VarData.h"
#include "QuizManager.h"
const int	UPLEVTIME_TO_POINT		= 10;
#include "DynaSort.h"
#include "MsgAction2.h"
#include "MsgQuiz.h"
#include "MsgTrain.h"
#include "MsgEffect.h"
#include "MsgBattleLevAttrib.h"
void	MkUserViewsFree(void* pApplyFriend, void* pVarStr, void* pVarData);
CUser::~CUser()
{
	SquareDealSub()->StopTrade(this);
	if(GetType() > 0)
	{
		SUBUSER_INFO* pMainInfo = QueryMainUserInfo();
		if(pMainInfo)
		{
			CUser* pMainUser = UserManager()->GetUser(pMainInfo->id);
			if(pMainUser)
			{
				long lData[2] = { (long)GetID(), 0 };
				pMainUser->SendDataArray(235, 2, lData);
				pMainUser->SetSubUserOnline(GetID(), false);
			}
		}
	}
	SAFE_DELETE(m_ifaceSquareDeal);
	NewTrainMgr()->OnUserLogout(this);
	CGameMap* pMap = GetMap();
	if(pMap && pMap->IsPkGameMap() && MapGroup(PID)->GetPKGameMgr()->GetState())
		MapGroup(PID)->GetPKGameMgr()->RemoveTopGroupUser(GetID());
	CEudemonOfficial* pOfficial = QueryEudemonOfficial();
	if(pOfficial)
	{
		OFFICIALEUD_JUMPDATA* pJumpData = pOfficial->QueryJumpData();
		if(pJumpData)
			VariableSet()->SetCoolDown(GetID(), 9, pJumpData->usBusinessJumpCount);
	}
	if(pMap && MapGroup(PID)->GetSynWarMgr()->IsWarTime() && pMap->IsSynMap())
	{
		VariableSet()->SetCoolDown(GetID(), 7, GetSynWarBeKill());
		VariableSet()->SetCoolDown(GetID(), 6, GetSynWarKill());
		if(!IsAlive())
			SetRecordPos(GetMap()->GetLinkMap(), GetMap()->GetLinkX(), GetMap()->GetLinkY(), false);
	}
	if(m_setStatus)
	{
		if(QueryStatus(166))
		{
			DataInterim()->Set(GetID(), 1, 180, m_idGodTranslateMap, m_nGodTranslateX, m_nGodTranslateY);
		}
		if(QueryStatus(150))
			EudemonEquipAction();
		DetachStatus(184);
		if(QueryStatus(STATUS_BOUT))
			MapGroup(PID)->GetBout()->Finish(GetID(), GetBoutTargetID(), GetBoutType() != 0, true, 4);
		if(QueryStatus(157) && GetLife() == 0)
		{
			QueryBusiness()->BusinessFail();
			DetachStatus(157);
		}
		m_pHungGame->SaveHungTime();
	}
	DWORD dwNow = ::TimeGet(TIME_SECOND);
	m_data.SetLastLogout(dwNow, false);
	DWORD dwAccu = (dwNow - m_dwFatigueStart) / 180 + m_data.m_Info.dwAccu_online_time;
	if(dwAccu >= 120)
		dwAccu = 120;
	m_data.SetAccuOnlineTime(dwAccu, false);
	SaveShortcutKey();
	LeaveMapGroup();

	SAFE_DELETE(m_pBattleSystem);
	SAFE_RELEASE (m_setStatus);
	SAFE_RELEASE (m_pStorage);
	SAFE_RELEASE (m_pUserStorage);
	SAFE_RELEASE (m_pEudemonPackage);
	SAFE_RELEASE (m_pEudBroodPack);
	SAFE_RELEASE (m_pLostItemStorage);
	SAFE_RELEASE (m_pHatchBatchPackage);
	SAFE_RELEASE (m_pEudStorageSet);

	SAFE_RELEASE (m_pPackage);
	SAFE_RELEASE (m_pUserWeaponSkillSet);
	if (m_pMagic)
		m_pMagic->ReleaseByOwner();
	if (m_pSyn)
		m_pSyn->ReleaseByOwner();

	SAFE_RELEASE (m_pSkill);
	SAFE_RELEASE (m_pCombineRole);
	if (m_pTeam)
		m_pTeam->ReleaseByOwner();

	SAFE_RELEASE (m_pTransformation);
	SAFE_RELEASE (m_pTaskDetail);
	SAFE_RELEASE (m_pFreeUnionMagicSet);

	DEBUG_TRY
	MapGroup(PID)->GetAnnounce()->DeleteAnnounceByUserID(this->GetID(),false);
	DEBUG_CATCH("Announce()->DeleteAnnounceByUserID(this->GetID()) ERROR!");

	this->DestroyBooth();

	SAFE_RELEASE (m_pTicker);

	SAFE_RELEASE (m_pStatistic);

	SAFE_RELEASE (m_pBusiness);

	SAFE_RELEASE (m_pHungGame);

	SAFE_RELEASE (m_pFamilyAttr);

	SAFE_RELEASE (m_pFlowerMgr);

	SAFE_RELEASE (m_pBizPartner);

	SAFE_RELEASE (m_pSynHireAndDismiss);

	SAFE_RELEASE (m_pContactPerson);

	SAFE_RELEASE (m_pShortcutKeyData);
	SAFE_RELEASE (m_pEudemonOfficial);
	SAFE_RELEASE (m_pControlCenter);

	SAFE_RELEASE (m_pIpLog);
	SAFE_RELEASE (m_pSuspicion);	MkUserViewsFree(m_ApplyFriendidArray, m_setPart94, m_setVarData);
}
DWORD CUser::GetMasterSynID() { if(QuerySynAttr()->GetSynID()==ID_NONE) return ID_NONE; return this->GetSyndicate()->GetMasterSynID(); }	UCHAR CUser::GetMemberTitle() { CSyndicate* pSyn = GetSyndicate(); if(!pSyn) return 0; return pSyn->GetMemberTitle(); }
CUser* CUser::CreateNewUser(PROCESS_ID idProcess, SOCKET_ID idSocket, UserInfoStruct* pInfo)
{
	CHECKF(CMapGroup::IsValidMapGroupProcessID(idProcess));
	CHECKF(pInfo);

	CUserPtr pUser = CUser::CreateNew();
	CHECKF(pUser);
	if(pUser)
	{
		pUser->m_idProcess	= idProcess;
		pUser->m_idSocket	= idSocket;
		memcpy(&pUser->m_data.m_Info, pInfo, sizeof(UserInfoStruct));
		pUser->m_data.m_pRes = MapGroup(idProcess)->QueryDataDefault()->GetUserData()->CreateNewRecord(pInfo->id);
		if(!pUser->m_data.m_pRes)
		{
			pUser->ReleaseByOwner();
			return NULL;
		}
	}

	pUser->Init();
	pUser->QueryEnemy()->Create(idProcess, pUser);
	pUser->m_pMap	= NULL;

	if(pUser->m_data.m_Info.dwMonsterType && pUser->m_data.m_Info.dwMonsterSecs)
	{
		ASSERT(pUser->Transform(pUser->m_data.m_Info.dwMonsterType, pUser->m_data.m_Info.dwMonsterSecs));
	}

	return pUser;
}

bool CUser::IsCheater(OBJID idKind)
{
	CHECKF(idKind < 32);

	return (m_maskCheat & (1<<idKind)) != 0;
}

char* g_setName[] = { "_TYPE_MAGIC", "_TYPE_WS", "_TYPE_FY", "_TYPE_USE_LIFE", "_TYPE_USE_MANA", "_TYPE_USE_SOULVALUE", "null", "null", "null", "null", "null", "null", "null", "null", "null",
		"null", "null", "null", "null", "null", "null", "null", "null", "null", "null", "null", "null", "null", "null", "null", "null", "null", "null", "null", "null",  };

void CUser::SetCheatMark(OBJID idCheatKind, DWORD dwCheatMark)
{
	CHECK(idCheatKind < 32);

	LOGCHEAT("client: user[%s], account[%u], type[%s], mark[%d]", GetName(), GetAccountID(), g_setName[idCheatKind], dwCheatMark);

	m_maskCheat = m_maskCheat | (1<<idCheatKind);
}

void CUser::KickoutCheat(OBJID idKind)
{
	CHECK(idKind < 32);
	CHECK(IsCheater(idKind));

#if	!defined(_DEBUG)
#endif

	if(GetLev() >= LOGIN_FREE_LEVEL && (g_sKickoutCheat&(1<<idKind)) != 0 )
	{
#if	defined(_DEBUG)
		SendSysMsg("★CHEAT★");
#endif
		UserManager()->KickOutSocket(m_idSocket, "cheat");
	}
	else
	{
		LOGCHEAT("need kick: user[%s], account[%u], type[%s]", GetName(), GetAccountID(), g_setName[idKind]);
	}
}

bool CUser::IsMagicAtkCheat (OBJID idTarget, int nTargetX, int nTargetY, DWORD dwTimeStamp)
{
	IRole* pRole = RoleManager()->QueryRole(idTarget);
	if (!pRole)
		return false;

	{
		if (dwTimeStamp-m_dwLastJump < 100)
		{
			return true;
		}
	}

	if (nTargetX == 0 && nTargetY == 0)
		return true;

	return false;
}

void CUser::DoCheaterPunish	(int nData )
{
	CONST OBJID idMapCheaterPrison = 6010;
	CONST int nPosX = 34, nPosY = 74;

	if (this->GetMapID() == idMapCheaterPrison)
		return;

	this->SetRecordPos(idMapCheaterPrison, nPosX, nPosY, true);
	this->FlyMap(idMapCheaterPrison, nPosX, nPosY);
}

bool CUser::StartLogoutTimer(int nMode)
{
	m_nLogoutMode	= nMode;
	if(m_bLogoutPart97)
		return false;
	m_bLogoutPart97	= true;
	m_tLogout.Startup(8000);
	SetStatus(132, true);
	return true;
}

void CUser::CancelLogoutTimer()
{
	if(m_nLogoutMode == 2)
	{
		m_bLogoutPart97	= false;
		m_tLogout.Clear();
		DetachStatus(132);
	}
}

bool CUser::ProcessLogoutTimer()
{
	if(m_tLogout.TimeOver())
		UserManager()->LogoutUser(m_idSocket, 3, "CUser::Logout()", true);
	return true;
}

bool CUser::EnterMap()
{
	if(m_nStep != STEP_LOGIN)
		return false;

	SendLight();

	CMapPtr pMap = GetMap();
	if(pMap)
	{

		pMap->EnterRoom(this->QueryMapThing(), WITH_BLOCK);
		pMap->SendRegionInfo(this);
		pMap->SendMapInfo(this);
		pMap->SendBlockInfo((IRole*)this);

		SendSelfToBlock();
	}
	if(!CheckMountMap(GetMap()))
		Dismount(1);

	if (pMap && (pMap->IsBoothEnable() || pMap->IsInRegionType(0x80, GetPosX(), GetPosY())))
		((IRole*)this)->DetachStatus(STATUS_XPFULL);

	((IRole*)this)->AttachStatus(STATUS_PK_PROTECT, 0, CHGMAP_LOCK_SECS, 0, 0, 0, 0);
	CTeam* pTeam = GetTeam();
	if(pTeam && pMap && (pMap->GetType() & 0x10000000))
		pTeam->CalcFamilyShareBattle();
	if(pMap)
	{
		if(pMap->GetType() & 0x00200000)
			DetachStatus(164);
		if((pMap->GetType() & 0x80000000) && IsProfession(3) && GetXpMagicType() == 2005)
			DetachStatus(STATUS_XPFULL);
	}
	MgcFieldMgr()->OnUserEnterMap(this);
	MapGroup(PID)->GetDonationSortMgr()->SendNobilityNotice(this);
	m_nStep = STEP_ENTERMAP;
	return true;
}

bool CUser::SendSelfToBlock()
{
	CHECKF(m_pMap);

	CMsgPlayer msg;
	if (msg.Create((IRole*)this))
		m_pMap->BroadcastBlockUserMsg(this->QueryMapThing(), &msg, EXCLUDE_SELF);

	CMsgAI_Player	msgAI;
	if(msgAI.Create(this ? QueryRole() : NULL))
		g_pMapGroupMsg->SendNpcMsg(ID_NONE, &msgAI);

	if(IsNewTraining() && (GetMap()->GetType() & 0x200) != 0 && QueryMagic())
	{
		IMagicData* pMagicData = QueryMagic()->FindMagic(GetTrainMagicType());
		if(pMagicData)
		{
			CMsgTrain msgTrain;
			IF_OK(msgTrain.Create(MSG_TRAIN_ATTACK, this->GetID(), this->GetTrainMagicType(), pMagicData->GetInt(MAGICDATA_LEVEL), this->GetTrainTargetId()))
				m_pMap->BroadcastBlockUserMsg(this->QueryMapThing(), &msgTrain, true);	}	}
	return true;
}

void CUser::SetMaxLifePercent(int nPercent, BOOL bUpdate )
{
	bool bAboveHalfLife = this->GetLife()*2 >= this->GetMaxLife(1);
	m_data.SetMaxLifePercent(nPercent);
	bool bBelowHalfLife = this->GetLife()*2 < this->GetMaxLife(1);
	bool bSpeedChanged = (bAboveHalfLife && bBelowHalfLife) || (!bAboveHalfLife && !bBelowHalfLife);

	CMsgUserAttrib	msg;
	if (msg.Create(GetID(), _USERATTRIB_MAXLIFE, GetMaxLife(1)))
	{
		IStatus* pStatus = this->QueryStatus(STATUS_SLOWDOWN2);
		if (pStatus && bSpeedChanged)
			msg.Append(_USERATTRIB_SPEED, AdjustSpeed(GetSpeed()));

		SendMsg(&msg);
	}
	const bool bMaxLife = true;
	this->BroadcastTeamLife(bMaxLife);
}

bool CUser::AddAttrib(int idxAttr, __int64 i64Data, int nSynchro)
{
	CMsgUserAttrib	msg;
	IF_NOT (msg.Create(GetID(), _USERATTRIB_NONE, 0))
		return false;

	if(i64Data)
	{
		switch(idxAttr)
		{
		case _USERATTRIB_EXTRA_BATCHHATCH_SIZE:
			{
				UCHAR ucData = m_data.GetExtraHatchSize() + i64Data;
				m_data.SetExtraHatchSize(ucData, false);
				IF_NOT (msg.Append(_USERATTRIB_EXTRA_BATCHHATCH_SIZE, ucData))
					return false;
			}
			break;
		case _USERATTRIB_EMONEY:
			{
				int nData = this->GetEmoney() + i64Data;
				IF_NOT (nData >= 0)
					return false;

				EmoneyTrace()->AddUserEmoney(i64Data);
				m_data.SetEmoney(nData);
				msg.Append(_USERATTRIB_EMONEY, nData);
			}
			break;
		case _USERATTRIB_TOKEN_EMONEY:
			{
				int nData = this->GetEmoney2() + i64Data;
				IF_NOT (nData >= 0)
					return false;

				m_data.SetEmoney2(nData);
				msg.Append(_USERATTRIB_TOKEN_EMONEY, nData);
			}
			break;
		case _USERATTRIB_TEAM_XP:
			{
				if((int)i64Data != 0)
				{
					m_nTeamXP = ::CutRange<int>(m_nTeamXP+(int)i64Data, 0, MAX_USER_XP);
					if(m_nTeamXP == MAX_USER_XP)
					{
						CMsgAction msgAction;
						if(msgAction.Create(GetID(), GetPosX(), GetPosY(), GetDir(), 98, 1000000))
						{
							this->BroadcastRoomMsg(&msgAction, INCLUDE_SELF);
						}
					}
					IF_NOT (msg.Append(_USERATTRIB_TEAM_XP, m_nTeamXP))
						return false;
				}
			}
			break;
		case	_USERATTRIB_LEV:
			{
				IF_NOT (i64Data >= 0)
					return false;

				int nOldLev = this->GetLev();
				int nNewLev = __min(MAX_USERLEV, nOldLev+i64Data);
				m_data.SetLev(nNewLev, true);

				void* pLevExpData = m_pLevExpData;
				m_pLevExpData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev());
				IF_NOT (m_pLevExpData)
					m_pLevExpData = pLevExpData;

				IF_NOT (msg.Append(_USERATTRIB_LEV, this->GetLev()))
					return false;
			}
			break;

		case	_USERATTRIB_LIFE:
			{
				DWORD dwOldLife = this->GetLife();
				DWORD dwMaxLife = this->GetMaxLife(1);
				if ((int)this->GetLife() + i64Data <= 0)
				{
					SetLife(0, false);
				}
				else
				{
					SetLife(__min(dwMaxLife, this->GetLife() + i64Data), false);
				}

				if (dwMaxLife > 0 && GetLife()*100/dwMaxLife > MAX_FRENZY_LIFE_PERCENT)
				{
					this->DetachStatus(STATUS_FRENZY);
				}

				IF_NOT (msg.Append(_USERATTRIB_LIFE, this->GetLife()))
					return false;

				if (dwOldLife != this->GetLife())
					this->BroadcastTeamLife(false);
			}
			break;
		case _USERATTRIB_MAXLIFEPERCENT:
			{
				SetMaxLifePercent(m_data.GetMaxLifePercent() + i64Data, false);
				IF_NOT (msg.Append(_USERATTRIB_MAXLIFEPERCENT, m_data.GetMaxLifePercent()))
					return false;
			}
			break;
		case	_USERATTRIB_MANA:
			{
				if ((int)this->GetMana() + i64Data <= 0)
					m_data.SetMana(0);
				else
					m_data.SetMana(__min(this->GetMaxMana(), this->GetMana() + i64Data));

				IF_NOT (msg.Append(_USERATTRIB_MAXMANA, this->GetMaxMana()))
					return false;
				IF_NOT (msg.Append(_USERATTRIB_MANA, this->GetMana()))
					return false;

				if (this->GetTeam())
					this->GetTeam()->BroadcastMemberMana(this, false);
			}
			break;
		case	_USERATTRIB_EXP:
			{
				__int64 i64Exp = this->GetExp() + i64Data;
				m_data.SetExp(__max(0, i64Exp));
				IF_NOT (msg.Append(_USERATTRIB_EXP, this->GetExp()))
					return false;
			}
			break;
		case	_USERATTRIB_PK:
			{
				m_data.SetPk(this->GetPk() + i64Data, false);
				IF_NOT (msg.Append(_USERATTRIB_PK, this->GetPk()))
					return false;
			}
			break;
		case	_USERATTRIB_MONEY:
			{
				if (i64Data < 0 && this->GetMoney() + i64Data < 0)
				{
					return false;
				}

				if (i64Data >= PILEMONEY_CHANGE || i64Data <= -PILEMONEY_CHANGE)
					m_dwPart101 |= 2;

				m_data.SetMoney(GetMoney() + i64Data);

				IF_NOT (msg.Append(_USERATTRIB_MONEY, this->GetMoney()))
					return false;
			}
			break;
		case _USERATTRIB_MONEYSAVED:
			{
				I64 i64MoneySaved = this->GetMoneySaved();
				if (i64Data >= PILEMONEY_CHANGE || i64Data <= -PILEMONEY_CHANGE)
					m_dwPart101 |= 2;

				m_data.SetMoneySaved(this->GetMoneySaved() + i64Data);
			}
			break;
		case _USERATTRIB_ADDPOINT:
			{
				if (i64Data < 0)
				{
					return false;
				}
				m_data.SetAddPoint(m_data.GetAddPoint()+i64Data);
				IF_NOT (msg.Append(_USERATTRIB_ADDPOINT, this->GetAddPoint()))
					return false;
			}
			break;
		case _USERATTRIB_SOUL:
			{
				m_data.SetSoul(__max(0, m_data.GetSoul()+i64Data));
				IF_NOT (msg.Append(_USERATTRIB_SOUL, this->GetSoul()))
					return false;
			}
			break;
		case _USERATTRIB_HEALTH:
			{
				m_data.SetHealth(__max(0, m_data.GetHealth()+i64Data), false);
				IF_NOT (msg.Append(_USERATTRIB_HEALTH, this->GetHealth()))
					return false;
			}
			break;
		case _USERATTRIB_FORCE:
			{
				m_data.SetForce(__max(0, m_data.GetForce()+i64Data), false);
				IF_NOT (msg.Append(_USERATTRIB_FORCE, this->GetForce()))
					return false;
			}
			break;
		case _USERATTRIB_SPEED:
			{
				m_data.SetSpeed(__max(0, m_data.GetSpeed()+i64Data));
				IF_NOT (msg.Append(_USERATTRIB_SPEED, AdjustSpeed(this->GetSpeed())))
					return false;
			}
			break;
		case _USERATTRIB_DEX:
			{
				m_data.SetDexterity(__max(0, (int)m_data.GetDexterity()+i64Data));
				IF_NOT (msg.Append(_USERATTRIB_DEX, this->GetDex()))
					return false;
			}
			break;
		case _USERATTRIB_POTENTIAL:
			{
				m_data.SetPotential(__max(0, (int)this->GetPotential()+i64Data), false);
				IF_NOT (msg.Append(_USERATTRIB_POTENTIAL, this->GetPotential()))
					return false;
			}
			break;
		case _USERATTRIB_XP:
			{
				if((int)i64Data != 0)
				{
					m_dwXP = ::CutRange<int>(m_dwXP+(int)i64Data, 0, MAX_USER_XP);
					this->SetXp(m_dwXP);
					return true;
				}
			}
			break;
#define	GetEnergy		GetInfoWord14A
#define	GetMaxEnergy	GetStatusMaxEnergy
		case _USERATTRIB_ENERGY:
			{
				AddEnergy(i64Data);
				IF_NOT (msg.Append(_USERATTRIB_ENERGY, this->GetEnergy()))
					return false;
#ifdef	PALED_DEBUG
				SendSysMsg("ENERGY: [%d]", GetEnergy());
#endif
			}
			break;
		case _USERATTRIB_MAXENERGY:
			{
				IF_NOT (msg.Append(_USERATTRIB_MAXENERGY, this->GetMaxEnergy()))
					return false;
			}
			break;
		case _USERATTRIB_MERCENARYEXP:
			{
				m_data.SetMercenaryExp(__max(0, (int)m_data.m_Info.dwMercenaryExp+i64Data));
				IF_NOT (msg.Append(_USERATTRIB_MERCENARYEXP, this->GetMercenaryExp()))
					return false;
			}
			break;
		case _USERATTRIB_MERCENARYRANK:
			{
				m_data.SetMercenaryRank(__max(0, (int)m_data.m_Info.ucMercenaryRank + i64Data));
				IF_NOT (msg.Append(_USERATTRIB_MERCENARYRANK, this->GetMercenaryRank()))
					return false;
			}
			break;
		case _USERATTRIB_NOBILITYRANK:
			{
				m_data.SetNobilityRank(__max(0, (int)m_data.GetNobilityRank() + i64Data));
				IF_NOT (msg.Append(_USERATTRIB_NOBILITYRANK, this->GetNobilityRank()))
					return false;

				this->BroadcastNobilityRank();
			}
			break;
		case _USERATTRIB_EXPLOIT:
			{
				m_data.SetExploit(__max(0, (int)m_data.GetExploit()+i64Data));
				IF_NOT (msg.Append(_USERATTRIB_EXPLOIT, this->GetExploit()))
					return false;
			}
			break;
		case _USERATTRIB_TUTOR_EXP:
			{
				__int64 i64TutorExp = this->GetTutorExp()+i64Data;
				m_data.SetTutorExp(__min(0x7FFFFFFF, i64TutorExp), false);
				IF_NOT (msg.Append(_USERATTRIB_TUTOR_EXP, this->GetTutorExp()))
					return false;
			}
			break;
		case _USERATTRIB_TUTOR_LEVEL:
			{
				m_data.SetTutorLevel(__max(0, (int)this->GetTutorLevel()+i64Data));
				IF_NOT (msg.Append(_USERATTRIB_TUTOR_LEVEL, this->GetTutorLevel()))
					return false;
			}
			break;
		case _USERATTRIB_MAXEUDEMON:
			{
				m_data.SetMedalSelect(__max(0, (int)this->GetMedalSelect()+i64Data));
				IF_NOT (msg.Append(_USERATTRIB_MAXEUDEMON, this->GetMedalSelect()))
					return false;
			}
			break;
		case _USERATTRIB_BONUS_POINT:
			{
				m_data.SetBonusPoints(__max(0, (int)m_data.GetBonusPoint()+i64Data), true);
				IF_NOT (msg.Append(_USERATTRIB_BONUS_POINT, m_data.GetBonusPoint()))
					return false;
			}
			break;
		case _USERATTRIB_DONATION:
			{
				m_data.SetDonation(m_data.GetDonaiton()+i64Data, true);
				IF_NOT (msg.Append(_USERATTRIB_DONATION, m_data.GetDonaiton()))
					return false;
			}
			break;
		case _USERATTRIB_WOOD:
			{
				if (i64Data < 0 && this->GetWood() + i64Data < 0)
					return false;

				DWORD dwWood = this->GetWood() + i64Data;
				if (i64Data > 4000000000UL - this->GetWood())
				{
					dwWood = 4000000000UL;
					this->SendSysMsg("Your wood has reached its limit; you cannot get more.");
				}
				m_data.SetWood(dwWood, false);
				IF_NOT (msg.Append(_USERATTRIB_WOOD, this->GetWood()))
					return false;
			}
			break;
		case _USERATTRIB_STONE:
			{
				if (i64Data < 0 && this->GetStone() + i64Data < 0)
					return false;

				DWORD dwStone = this->GetStone() + i64Data;
				if (i64Data > 4000000000UL - this->GetStone())
				{
					dwStone = 4000000000UL;
					this->SendSysMsg("Your stone has reached its limit; you cannot get more.");
				}
				m_data.SetStone(dwStone, false);
				IF_NOT (msg.Append(_USERATTRIB_STONE, this->GetStone()))
					return false;
			}
			break;
		case _USERATTRIB_COACH:
			{
				m_data.SetCoach(__max(0, (int)m_data.GetCoach()+i64Data), false);
				CMsgPlayer msgPlayer;
				IF_OK (msgPlayer.Create(this))
					this->BroadcastRoomMsg(&msgPlayer, INCLUDE_SELF);

				IF_NOT (msg.Append(_USERATTRIB_COACH, m_data.GetCoach()))
					return false;
			}
			break;
		case _USERATTRIB_COACH_TIME:
			{
				m_data.SetCoachTime(__max(0, (int)m_data.GetCoachTime()+i64Data), false);
				IF_NOT (msg.Append(_USERATTRIB_COACH_TIME, m_data.GetCoachTime()))
					return false;
			}
			break;
		case _USERATTRIB_COACH_DEED:
			{
				m_data.SetCoachDeed(__max(0, (int)m_data.GetCoachDeed()+i64Data), false);
				IF_NOT (msg.Append(_USERATTRIB_COACH_DEED, m_data.GetCoachDeed()))
					return false;
			}
			break;
		case _USERATTRIB_SOUL_VALUE:
			{
				__int64 i64SoulValue = this->GetSoulValue() + i64Data;
				if (i64SoulValue <= 0)
					m_data.SetSoulValue(0, false);
				else
					m_data.SetSoulValue(__min(this->GetMaxSoulValue(), i64SoulValue), false);

				IF_NOT (msg.Append(_USERATTRIB_SOUL_VALUE, this->GetSoulValue()))
					return false;
			}
			break;
		default:
			return false;
		}
	}

	if(nSynchro != SYNCHRO_FALSE)
	{
		switch(nSynchro)
		{
		case SYNCHRO_TRUE:
			this->SendMsg(&msg);
			break;
		case SYNCHRO_BROADCAST:
			this->BroadcastRoomMsg(&msg, INCLUDE_SELF);
			break;
		default:
			break;
		}
	}

	return true;
}
#undef	GetEnergy
#undef	GetMaxEnergy

void CUser::SetAttrib(int idxAttr, __int64 i64Data, int nSynchro)
{
	CMsgUserAttrib	msg;
	if(!msg.Create(GetID(), _USERATTRIB_NONE, 0))
		return;

	switch(idxAttr)
	{
	case	_USERATTRIB_TYPE:
		{
			this->SetUserType(i64Data, false);
			IF_NOT (msg.Append(_USERATTRIB_TYPE, this->GetType()))
				return;
		}
		break;
	case	_USERATTRIB_EXTRA_BATCHHATCH_SIZE:
		{
			m_data.SetExtraHatchSize(i64Data, false);
			if(!msg.Append(_USERATTRIB_EXTRA_BATCHHATCH_SIZE, m_data.GetExtraHatchSize()))
				return;
		}
		break;
	case	_USERATTRIB_EMONEY:
	case	_USERATTRIB_TOKEN_EMONEY:
		{
			ASSERT(!"not support chg emoney here!");
		}
		break;
	case	_USERATTRIB_TEAM_XP:
		{
			m_nTeamXP = ::CutRange<int>((int)i64Data, 0, MAX_USER_XP);
			IF_NOT (msg.Append(_USERATTRIB_TEAM_XP, m_nTeamXP))
				return;
		}
		break;
	case	_USERATTRIB_ENERGY:
		{
			this->SetEnergy(i64Data);
			if(!msg.Append(_USERATTRIB_ENERGY, this->GetInfoWord14A()))
				return;
		}
		break;
	case	_USERATTRIB_MAXENERGY:
		{
			if (!msg.Append(_USERATTRIB_MAXENERGY, this->GetStatusMaxEnergy()))
				return;
		}
		break;

	case	_USERATTRIB_PK:
		{
			m_data.SetPk(i64Data, false);
			if(!msg.Append(_USERATTRIB_PK, this->GetPk()))
				return;
		}
		break;
	case	_USERATTRIB_LIFE:
		{
			i64Data = __max(0, __min(this->GetMaxLife(1), i64Data));

			SetLife(i64Data, false);

			DWORD dwMaxLife = this->GetMaxLife(1);
			if (dwMaxLife > 0 && GetLife()*100/dwMaxLife > MAX_FRENZY_LIFE_PERCENT)
			{
				this->DetachStatus(STATUS_FRENZY);
			}

			if(!msg.Append(_USERATTRIB_LIFE, GetLife()))
				return;
		}
		break;
	case _USERATTRIB_LEV:
		{
			int nOldLev = this->GetLev();
			int nNewLev = __max(0, __min(MAX_USERLEV, i64Data));

			m_data.SetLev(nNewLev);

			void* pLevExpData = m_pLevExpData;
			m_pLevExpData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev());
			IF_NOT (m_pLevExpData)
				m_pLevExpData = pLevExpData;

			if(!msg.Append(_USERATTRIB_LEV, GetLev()))
				return;
		}
		break;
	case _USERATTRIB_ADDPOINT:
		{
			i64Data = __max(0, i64Data);

			m_data.SetAddPoint(i64Data);
			if(!msg.Append(_USERATTRIB_ADDPOINT, GetAddPoint()))
				return;
		}
		break;
	case	_USERATTRIB_MANA:
		{
			i64Data = __max(0, __min(this->GetMaxMana(), i64Data));

			m_data.SetMana(i64Data);
			if(!msg.Append(_USERATTRIB_MANA, GetMana()))
				return;

			if (this->GetTeam())
				this->GetTeam()->BroadcastMemberMana(this, true);
		}
		break;
	case _USERATTRIB_FORCE:
		{
			m_data.SetForce(__max(0, i64Data), false);
			if(!msg.Append(_USERATTRIB_FORCE, GetForce()))
				return;
		}
		break;
	case _USERATTRIB_SOUL:
		{
			m_data.SetSoul(__max(0, i64Data));
			if(!msg.Append(_USERATTRIB_SOUL, GetSoul()))
				return;
		}
		break;
	case _USERATTRIB_HEALTH:
		{
			m_data.SetHealth(__max(0, i64Data), false);
			if(!msg.Append(_USERATTRIB_HEALTH, GetHealth()))
				return;
		}
		break;
	case _USERATTRIB_SPEED:
		{
			m_data.SetSpeed(__max(0, i64Data));
			if(!msg.Append(_USERATTRIB_SPEED, AdjustSpeed(GetSpeed())))
				return;
		}
		break;
	case _USERATTRIB_DEX:
		{
			m_data.SetDexterity(__max(0, i64Data));
			if(!msg.Append(_USERATTRIB_DEX, GetDex()))
				return;
		}
		break;
	case _USERATTRIB_POTENTIAL:
		{
			m_data.SetPotential(__max(0, i64Data), false);
			if (!msg.Append(_USERATTRIB_POTENTIAL, GetPotential()))
				return;
		}
		break;
	case _USERATTRIB_XP:
		{
			m_dwXP = ::CutRange<int>((int)i64Data, 0, MAX_USER_XP);
			IF_NOT (msg.Append(_USERATTRIB_XP, m_dwXP))
				return;
		}
		break;
	case	_USERATTRIB_EXP:
		{
			m_data.SetExp(__max(0, i64Data));
			if(!msg.Append(_USERATTRIB_EXP, GetExp()))
				return;
		}
		break;
	case	_USERATTRIB_MONEY:
		{
			m_data.SetMoney(__max(0, i64Data));
			if(!msg.Append(_USERATTRIB_MONEY, GetMoney()))
				return;
		}
		break;
	case	_USERATTRIB_KEEPEFFECT:
		{
			ASSERT(!"Disable _USERATTRIB_KEEPEFFECT.");
		}
		break;
	case	_USERATTRIB_HAIR:
		{
			m_data.SetHair(__max(0, i64Data));

			if(!msg.Append(idxAttr, m_data.GetHair()))
				return;

			if (nSynchro != SYNCHRO_FALSE)
				nSynchro = SYNCHRO_BROADCAST;
		}
		break;
	case	_USERATTRIB_PORFESSION:
		{
			m_data.SetProfession(i64Data, true);
			if(!msg.Append(idxAttr, m_data.GetProfession()))
				return;
		}
		break;
	case	_USERATTRIB_LOOKFACE:
		{
			if(!msg.Append(idxAttr, i64Data))
				return;
		}
		break;
	case	_USERATTRIB_SIZEADD:
		{
			if(!msg.Append(idxAttr, i64Data))
				return;
		}
		break;
	case	_USERATTRIB_SUPERMAP_ORDER:
		{
			if(!msg.Append(idxAttr, i64Data))
				return;
		}
		break;
	case	_USERATTRIB_MERCENARYEXP:
		{
			m_data.SetMercenaryExp(i64Data, true);
			if(!msg.Append(idxAttr, m_data.m_Info.dwMercenaryExp))
				return;
		}
		break;
	case	_USERATTRIB_MERCENARYRANK:
		{
			m_data.SetMercenaryRank(i64Data, true);
			if (!msg.Append(idxAttr, m_data.m_Info.ucMercenaryRank))
				return;
		}
		break;
	case _USERATTRIB_NOBILITYRANK:
		{
			m_data.SetNobilityRank(__max(0, i64Data));
			if (!msg.Append(idxAttr, m_data.GetNobilityRank()))
				return;

			this->BroadcastNobilityRank();
		}
		break;
	case	_USERATTRIB_EXPLOIT:
		{
			m_data.SetExploit(__max(0, i64Data), true);
			if (!msg.Append(idxAttr, m_data.GetExploit()))
				return;
		}
		break;
	case	_USERATTRIB_ACTIONSPEED:
		{
		}
		break;
	case	_USERATTRIB_TUTOR_EXP:
		{
			m_data.SetTutorExp(__min(0x7FFFFFFF, i64Data), false);
			IF_NOT (msg.Append(_USERATTRIB_TUTOR_EXP, this->GetTutorExp()))
				return ;
		}
		break;
	case	_USERATTRIB_TUTOR_LEVEL:
		{
			m_data.SetTutorLevel(__max(0, i64Data));
			IF_NOT (msg.Append(_USERATTRIB_TUTOR_LEVEL, this->GetTutorLevel()))
				return ;
		}
		break;
	case _USERATTRIB_MAXEUDEMON:
		{
			m_data.SetMedalSelect(__max(0, i64Data));
			IF_NOT (msg.Append(_USERATTRIB_MAXEUDEMON, this->GetMedalSelect()))
				return ;
		}
		break;
	case _USERATTRIB_MAXLIFEPERCENT:
		{
			SetMaxLifePercent(i64Data, false);
			IF_NOT (msg.Append(_USERATTRIB_MAXLIFEPERCENT, m_data.GetMaxLifePercent()))
				return ;
		}
		break;
	case _USERATTRIB_EUDBROODPACKSIZE:
		{
			m_data.SetEudPackSize(i64Data, true);
			IF_NOT (msg.Append(_USERATTRIB_EUDBROODPACKSIZE, m_data.GetEudPackSize()))
				return ;
		}
		break;
	case _USERATTRIB_BONUS_POINT:
		{
			m_data.SetBonusPoints(i64Data, true);
			IF_NOT (msg.Append(_USERATTRIB_BONUS_POINT, i64Data))
				return ;
		}
		break;
	case _USERATTRIB_SENDGOODS:
		{
			IF_NOT (msg.Append(_USERATTRIB_SENDGOODS, i64Data))
				return ;
		}
		break;
	case _USERATTRIB_SOUL_VALUE:
		{
			i64Data = __min(this->GetMaxSoulValue(), i64Data);
			m_data.SetSoulValue(__max(0, i64Data), false);
			IF_NOT (msg.Append(_USERATTRIB_SOUL_VALUE, this->GetSoulValue()))
				return ;
		}
		break;

	default:
		return;
	}

	switch(nSynchro)
	{
	case SYNCHRO_TRUE:
		this->SendMsg(&msg);
		break;

	case SYNCHRO_BROADCAST:
		this->BroadcastRoomMsg(&msg, INCLUDE_SELF);
		break;

	default:
		break;
	}
}

bool CUser::SynPosition(int nPosX, int nPosY, int nMaxDislocation )
{
	if (nMaxDislocation <= 0 || (nPosX == 0 && nPosY == 0))
		return true;

	int nDislocation = this->GetDistance(nPosX, nPosY);
	if (nDislocation >= nMaxDislocation)
		return false;

	if (nDislocation <= 0)
		return true;

	if (this->IsGM())
		this->SendSysMsg("syn move: (%u, %u)->(%u, %u)",
									this->GetPosX(), this->GetPosY(),
									nPosX, nPosY);

	CMapPtr pMap = this->GetMap();
	IF_NOT(pMap && pMap->IsValidPoint(nPosX, nPosY))
		return false;

	CMsgAction msg;
	if (msg.Create(this->GetID(), nPosX, nPosY, this->GetDir(), actionSynchro, nPosX, nPosY))
		this->BroadcastRoomMsg(&msg, EXCLUDE_SELF);

	this->ProcessOnMove(MOVEMODE_SYNCHRO);
	this->JumpPos(nPosX, nPosY);
	return true;
}

void CUser::ProcessAfterMove()
{
	if(GetMap()->GetDataEx(GetPosX(), GetPosY()) & 1)
	{
		IThingSet* pSet = GetMap()->QueryBlock(GetPosX(), GetPosY()).QuerySet();
		for(int i = 0; i < pSet->GetAmount(); i++)
		{
			IMapThing* pTarget = pSet->GetObjByIndex(i);
			CMapTrap* pTrap;
			if(pTarget && pTarget->QueryObj(OBJ_TRAP, IPP_OF(pTrap))
					&& pTrap->IsTrapSort() && pTarget->GetPosX() == GetPosX() && pTarget->GetPosY() == GetPosY())
			{
				pTrap->TrapAttack(QueryRole());
			}
		}
	}

	DEBUG_TRY
	if(GetTeam())
		GetTeam()->UpdateLeaderDistance(this);
	DEBUG_CATCH("MemberMove")
}

void CUser::ProcessOnMove(int nMoveMode)
{
	if(QueryBooth())
		DestroyBooth();

	if (nMoveMode != MOVEMODE_TRACK)
		SetPose(_ACTION_STANDBY);

	if(nMoveMode != MOVEMODE_TRACK && nMoveMode != MOVEMODE_JUMPMAGICATTCK
		&& nMoveMode != MOVEMODE_COLLIDE && nMoveMode != MOVEMODE_SYNCHRO)
	{
		ClrAttackTarget();
	}

	if(m_idStatus125Target)
		ClrTargetStatus125();

	if(nMoveMode == MOVEMODE_RUN || nMoveMode == MOVEMODE_JUMP || nMoveMode == MOVEMODE_WALK
		|| (nMoveMode >= MOVEMODE_RUN_DIR0 && nMoveMode <= MOVEMODE_RUN_DIR7))
	{
		if (QueryMagic())
			QueryMagic()->AbortMagic(true);

		if(nMoveMode == MOVEMODE_RUN || (nMoveMode >= MOVEMODE_RUN_DIR0 && nMoveMode <= MOVEMODE_RUN_DIR7))
		{
	#ifdef	PALED_DEBUG
			if(!m_bRun)
				SendSysMsg("RUN");
	#endif
			m_bRun	= true;
		}
	}

	if(nMoveMode == MOVEMODE_WALK)
		SetPart99(1);
	else if(nMoveMode == MOVEMODE_RUN || (nMoveMode >= MOVEMODE_RUN_DIR0 && nMoveMode <= MOVEMODE_RUN_DIR7))
		SetPart99(2);
	else if(nMoveMode == MOVEMODE_JUMP)
		SetPart99(3);
	else
		SetPart99(4);

	this->StopMine();

	m_tFootPrint = ::TimeGet();
	m_posFootPrint.x = this->GetPosX();
	m_posFootPrint.y = this->GetPosY();

	this->DetachStatus(STATUS_PK_PROTECT);
}

void CUser::ProcessOnAttack()
{
	this->DetachStatus(STATUS_PK_PROTECT);
	this->DetachStatus(STATUS_HIDDEN);
}
void CUser::GetFootPrint	(int& nPosX, int& nPosY)
{
	if (::TimeGet()-m_tFootPrint >= TIME_FOOTPRINT)
	{
		nPosX = this->GetPosX();
		nPosY = this->GetPosY();
	}
	else
	{
		nPosX = m_posFootPrint.x;
		nPosY = m_posFootPrint.y;
	}
}

void CUser::SetLife(int nLife, BOOL bUpdate)
{
	int nOldLife = this->GetLife();
	if(QueryTransformation())
	{
		if(nLife > 0)
		{
			QueryTransformation()->SetLife(nLife);

			nLife = ::CutTrail(1, MulDiv(nLife, GetMaxLife(1), QueryTransformation()->GetMaxLife()));
		}
		else
		{
			SAFE_RELEASE(m_pTransformation);
			SynchroTransform();
		}
	}

	m_data.SetLife(nLife, bUpdate);

	IStatus* pStatus = this->QueryStatus(STATUS_SLOWDOWN2);
	if (pStatus)
	{
		if ((nOldLife*2 < this->GetMaxLife(1) && this->GetLife()*2 >= this->GetMaxLife(1))
			|| (nOldLife*2 >= this->GetMaxLife(1) && this->GetLife()*2 < this->GetMaxLife(1)))
		{
			CMsgUserAttrib msg;
			if (msg.Create(this->GetID(), _USERATTRIB_SPEED, AdjustSpeed(this->GetSpeed())))
				this->BroadcastRoomMsg(&msg, INCLUDE_SELF);
		}
	}
}

void CUser::UpdateMaxLife(bool bSynchro)
{
	int nLife		= this->GetLife();
	int nMaxLife	= this->GetMaxLife(1);
	if (nLife > nMaxLife)
		SetLife(nMaxLife, false);

	if (bSynchro)
	{
		CMsgUserAttrib msg;
		IF_OK(msg.Create(this->GetID(), _USERATTRIB_LIFE, this->GetLife()))
		{
			msg.Append(_USERATTRIB_MAXLIFE, nMaxLife);
			this->SendMsg(&msg);
		}
	}
}

DWORD CUser::GetLife()
{
	if(QueryTransformation())
		return QueryTransformation()->GetLife();

	int nMaxLife = this->GetMaxLife(1);
	if (m_data.GetLife() > nMaxLife)
		m_data.SetLife(nMaxLife);

	return m_data.GetLife();
}

DWORD CUser::GetMaxLife(DWORD dwFlag)
{
	if(QueryTransformation())
		return QueryTransformation()->GetMaxLife();

	int nMaxLife = m_data.GetHealth()*10;

	IStatus* pStatus = QueryStatus(67);
	if (pStatus)
		nMaxLife	= ::CutTrail(0, CRole::AdjustDataEx(nMaxLife, pStatus->GetPower(), 0));

	nMaxLife	= nMaxLife * m_data.GetMaxLifePercent() / 1000;

	for(int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		CItem* pEquip = this->GetEquipItemByPos(i);
		if(pEquip)
			nMaxLife += pEquip->GetLife();
	}

	pStatus = QueryStatus(STATUS_MAXLIFE);
	if (pStatus)
	{
		nMaxLife	= ::CutTrail(0, AdjustData(nMaxLife, pStatus->GetPower(), 100));
	}

	if (dwFlag)
	{
		CEudemonOfficial* pOfficial = QueryEudemonOfficial();
		if (pOfficial && pOfficial->GetPart3() > 0)
			nMaxLife += MulDiv(nMaxLife, pOfficial->GetPart3(), 1000);
	}

	return __max(0, nMaxLife);
}

DWORD CUser::GetMaxMana()
{
	int nMaxMana = GetSoulSum()*20;

	int nAddMana = 0;
	IStatus* pStatus = QueryStatus(74);
	if (pStatus)
		nAddMana = CRole::AdjustDataEx(nMaxMana, pStatus->GetPower(), 0) - nMaxMana;
	pStatus = QueryStatus(141);
	if (pStatus)
		nAddMana += CRole::AdjustDataEx(nMaxMana, pStatus->GetPower(), 0) - nMaxMana;

	for(int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		CItem* pEquip = this->GetEquipItemByPos(i);
		if(pEquip)
			nMaxMana += pEquip->GetMana();
	}

	nMaxMana += nAddMana;
	return __max(0, nMaxMana);
}

DWORD CUser::GetMaxEnergy()
{
	if (IsProfession(PROFSORT_EVOCATOR))
	{
		CSoulValueLevData* pData = SoulValueLevSet()->GetObj(m_data.m_Info.ucSoul_value_lev);
		if (pData)
			return pData->GetInt(SOULVALUELEVDATA_SOUL_MAX);
	}
	return 0;
}

DWORD CUser::GetAttack()
{
	if(QueryTransformation())
		return QueryTransformation()->GetAttack();

	return m_data.GetForce();
}

DWORD CUser::GetMagicAttack()
{
	if(QueryTransformation())
		return QueryTransformation()->GetAttack();

	return GetSoulSum();
}

DWORD CUser::GetAtkHitRate()
{
	if (QueryTransformation())
		return QueryTransformation()->GetHitRate();

	int nAtkHitRate = 0;

	for(int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		CItemPtr* ppEquip = GetEquipItemPtr(i);
		CHECKF(ppEquip);
		CItemPtr& pEquip = *ppEquip;
		if (pEquip)
		{
			nAtkHitRate += pEquip->GetHitRate();
		}
	}

	return nAtkHitRate;
}

DWORD CUser::GetMinAtk()
{
	if(QueryTransformation())
		return QueryTransformation()->GetMinAtk();

	int nMinAtk	= this->GetAttack();

	for(int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		CItem* pEquip = this->GetEquipItemByPos(i);
		if (pEquip)
		{
			int nEquipAtk = pEquip->GetMinAtk();

			if (ITEMPOSITION_WEAPONL == i && !pEquip->IsShield())
				nEquipAtk = nEquipAtk/2;
			else if (ITEMPOSITION_SPRITE == i)
				nEquipAtk = nEquipAtk/100;

			nMinAtk += nEquipAtk;
		}
	}

	return __max(0, nMinAtk);
}

DWORD CUser::GetMaxAtk()
{
	if(QueryTransformation())
		return QueryTransformation()->GetMaxAtk();

	int nMaxAtk	= this->GetAttack();

	for(int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		CItem* pEquip = this->GetEquipItemByPos(i);
		if(pEquip)
		{
			int nEquipAtk = pEquip->GetMaxAtk();

			if (ITEMPOSITION_WEAPONL == i && !pEquip->IsShield())
				nEquipAtk = nEquipAtk/2;
			else if (ITEMPOSITION_SPRITE == i)
				nEquipAtk = nEquipAtk/100;

			nMaxAtk += nEquipAtk;
		}
	}

	return __max(0, nMaxAtk);
}

DWORD CUser::GetMgcMinAtk()
{
	if(QueryTransformation())
		return QueryTransformation()->GetMgcMinAtk();

	int nMinAtk	= this->GetMagicAttack();

	for(int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		CItem* pEquip = this->GetEquipItemByPos(i);
		if (pEquip)
		{
			int nEquipAtk = pEquip->GetMgcMinAtk();

			if (ITEMPOSITION_WEAPONL == i && !pEquip->IsShield())
				nEquipAtk = nEquipAtk/2;
			else if (ITEMPOSITION_SPRITE == i)
				nEquipAtk = nEquipAtk/100;

			nMinAtk += nEquipAtk;
		}
	}

	return __max(0, nMinAtk);
}

DWORD CUser::GetMgcMaxAtk()
{
	if(QueryTransformation())
		return QueryTransformation()->GetMaxAtk();

	int nMaxAtk	= this->GetMagicAttack();

	for(int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		CItem* pEquip = this->GetEquipItemByPos(i);
		if(pEquip)
		{
			int nEquipAtk = pEquip->GetMgcMaxAtk();

			if (ITEMPOSITION_WEAPONL == i && !pEquip->IsShield())
				nEquipAtk = nEquipAtk/2;
			else if (ITEMPOSITION_SPRITE == i)
				nEquipAtk = nEquipAtk/100;

			nMaxAtk += nEquipAtk;
		}
	}

	return __max(0, nMaxAtk);
}

DWORD CUser::GetDefence()
{
	if(QueryTransformation())
		return QueryTransformation()->GetDefence();

	return 0;
}

DWORD CUser::GetDef()
{
	if(QueryTransformation())
		return QueryTransformation()->GetDef();

	int nDef = this->GetDefence();

	for(int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		CItem* pEquip = this->GetEquipItemByPos(i);
		if(pEquip)
		{
			int nEquipDef = pEquip->GetDef();

			if (ITEMPOSITION_SPRITE == i)
				nEquipDef = nEquipDef / 100;

			nDef += nEquipDef;
		}
	}

	return __max(0, nDef);
}

DWORD CUser::GetSoulSum()
{
	int nData = this->GetSoul();

	return __max(0, nData);
}

DWORD CUser::GetDefence2()
{
	if(QueryTransformation())
		return QueryTransformation()->GetDefence2();

	return (GetMetempsychosis() && this->GetProfessionLevel() >= 3) ? 7000 : DEFAULT_DEFENCE2;
}

DWORD CUser::GetDexterity()
{
	if(QueryTransformation())
		return QueryTransformation()->GetDexterity();

	return m_data.GetDexterity();
}

DWORD CUser::GetDex()
{
	if(QueryTransformation())
		return QueryTransformation()->GetDex();

	int nDex = this->GetDexterity();

	for(int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		CItem* pEquip = this->GetEquipItemByPos(i);
		if(pEquip)
			nDex += pEquip->GetDexteriy();
	}

	return nDex;
}

DWORD CUser::GetDodge()
{
	if(QueryTransformation())
		return QueryTransformation()->GetDodge();

	return GetDexterity();
}

DWORD CUser::GetDdg()
{
	if(QueryTransformation())
		return QueryTransformation()->GetDdg();

	int nDge = this->GetDodge();

	for(int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		CItem* pEquip = this->GetEquipItemByPos(i);
		if(pEquip)
			nDge +=	pEquip->GetDodge();
	}

	IStatus * pStatus = QueryStatus(STATUS_ADJUST_DODGE);
	if (pStatus)
	{
		nDge = ::CutTrail(0, AdjustData(nDge, pStatus->GetPower()));
	}

	return __max(0, nDge);
}

int	 CUser::GetLuck()
{

	int nLuck = 0;

	for(int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		CItem* pEquip = GetEquipItemByPos(i);
		if(pEquip)
			nLuck += pEquip->GetLuck();
	}

	ASSERT(nLuck <= 35);
	return __max(0, nLuck);
}

DWORD CUser::GetMagicDef()
{
	if(QueryTransformation())
		return QueryTransformation()->GetMagicDef();

	float fDef = 0.0f;

	for(int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		CItem* pEquip = this->GetEquipItemByPos(i);
		if(pEquip)
		{
			int nEquipDef = pEquip->GetMgcDef();

			if (ITEMPOSITION_SPRITE == i)
				nEquipDef = nEquipDef / 100;

			fDef += nEquipDef;
		}
	}

	double dDef = (double)fDef + 0.5f;

	return dDef;
}

int CUser::GetAddPoint()
{
	return m_data.GetAddPoint();
}

int CUser::GetEquipMinQuality()
{
	int setPos[] = { ITEMPOSITION_HELMET, ITEMPOSITION_NECKLACE, ITEMPOSITION_ARMOR, ITEMPOSITION_WEAPONR, ITEMPOSITION_RINGL, ITEMPOSITION_SHOES };
	int nQuality = 4;
	for(int i = 0; i < sizeof(setPos)/sizeof(setPos[0]); i++)
	{
		CItem* pEquip = this->GetEquipItemByPos(setPos[i]);
		if (!pEquip)
			return 0;

		if (pEquip->GetInt(ITEMDATA_TYPE)%10 < nQuality)
			nQuality = pEquip->GetInt(ITEMDATA_TYPE)%10;
	}
	return nQuality;
}

int CUser::GetEquipAddition(int nType)
{
	int setPos[] = { ITEMPOSITION_HELMET, ITEMPOSITION_NECKLACE, ITEMPOSITION_ARMOR, ITEMPOSITION_WEAPONR, ITEMPOSITION_RINGL, ITEMPOSITION_SHOES };
	int nAddition = 0;
	for(int i = 0; i < sizeof(setPos)/sizeof(setPos[0]); i++)
	{
		CItem* pEquip = this->GetEquipItemByPos(setPos[i]);
		if (pEquip)
			nAddition += pEquip->GetGemAttr(nType, false);
	}
	return nAddition;
}

int CUser::GetEquipBattleValue()
{
	int setPos[] = { ITEMPOSITION_HELMET, ITEMPOSITION_NECKLACE, ITEMPOSITION_ARMOR, ITEMPOSITION_WEAPONR, ITEMPOSITION_RINGL, ITEMPOSITION_SHOES };
	int nCount = 0, nQualitySum = 0, nMinAddition = 255;
	for(int i = 0; i < sizeof(setPos)/sizeof(setPos[0]); i++)
	{
		CItem* pEquip = this->GetEquipItemByPos(setPos[i]);
		if (pEquip)
		{
			nQualitySum += __min(pEquip->GetInt(ITEMDATA_TYPE)%10, 4);
			if (pEquip->GetSuperAddition() < nMinAddition)
				nMinAddition = pEquip->GetSuperAddition();
			if (this->IsEquipUpLevelLimit(pEquip))
				nCount++;
			nCount += pEquip->GetGemAttr(0, false);
			if (pEquip->GetInt(ITEMDATA_GEM1))
				nCount++;
			if (pEquip->GetInt(ITEMDATA_GEM2))
				nCount++;
		}
		else
			nMinAddition = 0;
	}
	return nCount + nMinAddition + nQualitySum;
}

void CUser::UpdateBattleValue(BATTLECHANGE_INFO* pInfo)
{
	CHECK(pInfo);
	if (pInfo->nType)
	{
		if (GetTeam())
			GetTeam()->CalcFamilyShareBattle();
		this->UpdateTutorShareBattle();
	}
}

int CUser::GetLevTotalEx(BYTE ucMode)
{
	int nLevTotal = 0;
	if (!(ucMode & 0x10))
	{
		CEudemonPackage* pPackage = QueryEudemonPackage();
		if (pPackage)
		{
			for(int i = 0; i < pPackage->Size(); i++)
			{
				CEudemon* pEudemon = pPackage->QueryEudemonByIndex(i);
				if (!pEudemon)
					continue;

				if (pEudemon->IsPart12() || pEudemon->IsShowAsOwner())
				{
					TALENT_INFO* pInfo = pEudemon->QueryTalentInfoBySort(190);
					if (pInfo)
						nLevTotal += pInfo->nPower;
				}

				if (pEudemon->IsRebornOrEvolved())
				{
					if (pEudemon->IsAlive())
					{
						if (pEudemon->IsPart12() || pEudemon->IsShowAsOwner())
							nLevTotal += pEudemon->GetStarLevel() + pEudemon->GetStarRankValue();
					}
					else if (pEudemon->IsPart12())
						nLevTotal += __max(0, pEudemon->GetStarLevel()-2) + pEudemon->GetStarRankValue();
				}
			}
		}
	}

	nLevTotal = this->GetEquipBattleValue() + nLevTotal;
	if ((ucMode & 8) != 8)
		nLevTotal += this->GetBattleLevXpAdd();

	CSyndicate* pSyn = this->GetSyndicate();
	if (pSyn)
		nLevTotal += pSyn->GetTotemShare(this->GetSynRank());
	nLevTotal += CDonationDynaSortMgr::NobilityToValue(this->GetNobilityRank());

	if ((ucMode & 1) != 1)
		nLevTotal += this->GetMagicFieldEffect();

	nLevTotal += QueryEudemonOfficial()->GetOfficialBonusTotal();
	return m_ucMainCastleLev + nLevTotal;
}

DWORD CUser::GetLevAddition(DWORD dwFlags)
{
	DWORD dwAddition = 0;
	if (!(dwFlags & 2))
		dwAddition = __max((DWORD)m_infoDefence.nOfferBattle, (DWORD)m_infoDefence.nBattle);
	return dwAddition + this->GetLevTotalEx(dwFlags);
}

int CUser::GetBittenLevAddition()
{
	return this->GetBittenBattleLev() / 10;
}

int CUser::GetMagicFieldEffect()
{
	return MgcFieldMgr()->GetFieldEffect(this);
}

DWORD CUser::GetLevTotal(DWORD dwFlags)
{
	int nLevTotal = m_data.GetLev() + this->GetLevAddition(dwFlags);
	if (!(dwFlags & 4))
		nLevTotal += this->GetBittenLevAddition();
	return __max(0, nLevTotal);
}

int CUser::GetBattleValue(int nMode)
{
	int nBattleValue = m_data.GetLev() + this->GetEquipBattleValue();
	DWORD dwMaxEudemon = this->GetMedalSelect();
	vector<DWORD> setEudemonValue;
	CEudemonPackage* pPackage = QueryEudemonPackage();
	if (pPackage)
	{
		for(int i = 0; i < pPackage->Size(); i++)
		{
			CEudemon* pEudemon = pPackage->QueryEudemonByIndex(i);
			if (!pEudemon)
				continue;
			if (pEudemon->GetLev() >= this->GetLev() + 10)
				continue;
			if (!pEudemon->IsCallOutEnable())
				continue;

			DWORD dwValue = 0;
			TALENT_INFO* pInfo = pEudemon->QueryTalentInfoBySort(190);
			if (pInfo)
				dwValue += pInfo->nPower;
			if (pEudemon->IsRebornOrEvolved())
			{
				dwValue += pEudemon->GetStarLevel();
				dwValue += pEudemon->GetStarRankValue();
			}

			if (dwValue > 0)
			{
				if (setEudemonValue.size() < dwMaxEudemon)
					setEudemonValue.push_back(dwValue);
				else
				{
					StlSort(setEudemonValue.begin(), setEudemonValue.end());
					if (dwValue > setEudemonValue[0])
					{
						setEudemonValue.erase(setEudemonValue.begin());
						setEudemonValue.push_back(dwValue);
					}
				}
			}
		}
	}

	for(vector<DWORD>::iterator it = setEudemonValue.begin(); it != setEudemonValue.end(); it++)
		nBattleValue += *it;

	CSyndicate* pSyn = this->GetSyndicate();
	if (pSyn)
		nBattleValue += pSyn->GetTotemShare(this->GetSynRank());
	nBattleValue += CDonationDynaSortMgr::NobilityToValue(this->GetNobilityRank());
	nBattleValue += QueryEudemonOfficial()->GetOfficialBonusTotal();
	nBattleValue += m_ucMainCastleLev;

	if (!(nMode & 2))
		nBattleValue += __max((DWORD)m_infoDefence.nOfferBattle, (DWORD)m_infoDefence.nBattle);
	return nBattleValue;
}

int CUser::GetBattleLev()
{
	int nBattleLev = this->GetLevTotal(0x12);
	int nAmount = this->GetMedalSelect();
	if (nAmount > 3)
		nAmount = 3;

	DWORD setValue[3] = { 0, 0, 0 };
	CEudemonPackage* pPackage = QueryEudemonPackage();
	if (pPackage)
	{
		for(int i = 0; i < pPackage->Size(); i++)
		{
			CEudemon* pEudemon = pPackage->QueryEudemonByIndex(i);
			if (!pEudemon)
				continue;
			if (pEudemon->GetLev() >= this->GetLev() + 10)
				continue;
			if (!pEudemon->IsCallOutEnable())
				continue;

			DWORD dwValue = 0;
			TALENT_INFO* pInfo = pEudemon->QueryTalentInfoBySort(190);
			if (pInfo)
				dwValue = pInfo->nPower;
			if (pEudemon->IsRebornOrEvolved())
			{
				if (pEudemon->IsAlive())
					dwValue += pEudemon->GetStarLevel();
				else
					dwValue += __max(0, pEudemon->GetStarLevel()-2);
				dwValue += pEudemon->GetStarRankValue();
			}

			if (dwValue > setValue[0])
			{
				setValue[2] = setValue[1];
				setValue[1] = setValue[0];
				setValue[0] = dwValue;
			}
			else if (dwValue > setValue[1])
			{
				setValue[2] = setValue[1];
				setValue[1] = dwValue;
			}
			else if (dwValue > setValue[2])
				setValue[2] = dwValue;
		}
	}

	for(int j = 0; j < nAmount; j++)
		nBattleLev += setValue[j];
	return nBattleLev;
}

void CUser::IncLev(int nLev)
{
	int nOldLev = this->GetLev();
	int nNewLev	= nOldLev + nLev;
	this->SetAttrib(_USERATTRIB_LEV, nNewLev, SYNCHRO_TRUE);
	CounterMgr()->UserLevelUp(nOldLev, nNewLev);

	MapGroup(PID)->QueryIntraMsg()->LevelUp(GetID(), nNewLev);

	if (QueryMagic())
	{
		QueryMagic()->OwnerUpLevel(nNewLev);
		QueryMagic()->AutoLearnMagic();
	}
	if(GetSynID() != ID_NONE)
	{
		QuerySynAttr()->UpLevel(nNewLev);
		if (QuerySynAttr()->GetSynRank() == 100 && GetLev() >= SYN_CONDITION_NEWBIE)
			QuerySynAttr()->SetRank(RANK_Normal, false);
	}

	if (this->GetLev() >= _MIN_TUTOR_LEVEL)
	{
		CTutorexpData* pExpData = TutorexpManager()->QueryTutorexp(GetID());
		if (pExpData)
		{
			if (pExpData->GetInt(TUTOREXPDATA_TUTOR_LEV) != this->GetLev())
			{
				pExpData->SetInt(TUTOREXPDATA_TUTOR_LEV, this->GetLev());
				pExpData->Update();
			}
		}
		else
		{
			TUTOREXP_ST	st = { GetID(), this->GetLev() };
			TutorexpManager()->CreateTutorexp(&st);
		}
	}

	CSyndicate* pSyn = this->GetSyndicate();
	if (pSyn && pSyn->QueryTotemGroup())
		pSyn->QueryTotemGroup()->SendRegLimitFlag(this);

	if (nOldLev >= 132)
	{
		CSkill* pSkill = QuerySkill();
		IF_OK(pSkill)
			pSkill->ClearReward(8);
	}
}

void CUser::AllotPoint()
{
	int nProf = this->GetProfessionSort();
	if (nProf > 10)
		nProf = (nProf/10)*10;

	int nAmount = AddPointSet()->GetAmount();
	for(int i = 0; i < nAmount; i++)
	{
		CAddPointData* pData = AddPointSet()->GetObjByIndex(i);
		if(pData
				&& pData->GetInt(ADDPOINTDATA_PROF) == nProf
				&& pData->GetInt(ADDPOINTDATA_LEVEL) == this->GetLev())
		{
			m_data.SetForce(pData->GetInt(ADDPOINTDATA_FORCE), false);
			m_data.SetHealth(pData->GetInt(ADDPOINTDATA_HEALTH), false);
			m_data.SetSoul(pData->GetInt(ADDPOINTDATA_SOUL));
			m_data.SetDexterity(pData->GetInt(ADDPOINTDATA_DEX), UPDATE_TRUE);

			{
				CMsgUserAttrib	msg;
				if(msg.Create(GetID(), _USERATTRIB_FORCE, GetForce())
						&& msg.Append(_USERATTRIB_DEX, GetDex())
						&& msg.Append(_USERATTRIB_HEALTH, GetHealth())
						&& msg.Append(_USERATTRIB_SOUL, GetSoul())	)
					SendMsg(&msg);
			}
			return ;
		}
	}

	this->AddAttrib(_USERATTRIB_ADDPOINT, _ADDITIONALPOINT_NUM, SYNCHRO_TRUE);
	return;
}

int CUser::GetPose()
{
	return m_nPose;
}

bool CUser::IsAllNonsuchEquip (void)
{
	CItemPtr pWeaponR = NULL;
	for(int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		if (i == ITEMPOSITION_RINGL)
			continue;

		CItem* pEquip = GetEquipItemByPos(i);

		if (i == ITEMPOSITION_WEAPONR)
			pWeaponR = pEquip;

		if (!pEquip)
		{
			if (i == ITEMPOSITION_WEAPONL)
			{
				switch(this->GetProfessionSort())
				{
				case PROFSORT_SOLDIER:
					{
						if (this->GetLev() >= 40)
						{
							if (pWeaponR && !pWeaponR->IsWeapon2())
								return false;
						}
					}
					break;

				default:
					break;
				}

				continue;
			}
			else
				return false;
		}

		if (pEquip->GetInt(ITEMDATA_TYPE)%10 != 9)
			return false;
	}

	return true;
}

int CUser::GetDir()
{
	return m_nDir;
}

DWORD CUser::GetLookFace()
{
	enum {LOOK_MALEGHOST=98, LOOK_FEMALEGHOST};

	if (IsGhost())
	{
		if (SEX_MAN == this->GetSex())
			return m_data.GetLookFace() + MASK_CHANGELOOK*LOOK_MALEGHOST;
		else
			return m_data.GetLookFace() + MASK_CHANGELOOK*LOOK_FEMALEGHOST;
	}
	else if(QueryStatus(164))
		return m_data.GetLookFace() + MASK_CHANGELOOK*97;
	else if(IStatus* pStatus = QueryStatus(174))
		return m_data.GetLookFace() + MASK_CHANGELOOK*pStatus->GetPart3();
	else if(QueryTransformation())
	{
		return m_data.GetLookFace()
				+ MASK_CHANGELOOK * QueryTransformation()->GetLook();
	}
	else if(IsProfession(PROFSORT_EVOCATOR) && QueryStatus(STATUS_XPFULL) && GetXpMagicType() == 2005)
		return m_data.GetLookFace() + MASK_CHANGELOOK*84;
	else
		return m_data.GetLookFace();
}

DWORD CUser::GetWeightLimit()
{
	if(this->GetProfessionSort() == PROFSORT_SOLDIER)
		return 30 - 3 + 3*GetLev();
	else
		return 20 - 2 + 2*GetLev();
}

bool CUser::LeaveMap()
{
	if(m_nStep != STEP_ENTERMAP)
		return false;

	StopMine();
	DestroyBooth();
	KillCallPet();
	CallBackAllEudemon(true);

	CMapPtr pMap = GetMap();
	if(pMap)
	{
		pMap->LeaveRoom(QueryMapThing(), this->IsAlive());
		StandTurnoff();
		pMap->ClearRegionInfo(this);

		CMsgAction msg;
		if (msg.Create(GetID(), 0,0,0, actionLeaveMap))
			this->BroadcastRoomMsg(&msg, EXCLUDE_SELF);

	}

	m_nStep = STEP_LOGIN;
	return true;
}

bool CUser::SendItemSet()
{
	SendAllItemInfo();
	return true;
}

bool CUser::SendGoodFriend()
{
	SendFriendInfo();
	return true;
}

bool CUser::SetAttackTarget(IRole* pTarget )
{
	if (!m_pBattleSystem)
		return false;

	if(pTarget == NULL)
	{
		m_pBattleSystem->ResetBattle();
		return true;
	}

	if(pTarget->QueryOwnerUser() && GetMap()->IsInRegionType(0x08, GetPosX(), GetPosY()))
		return false;

	if (!this->IsAtkable(pTarget, true))
		return false;

	if(pTarget->IsWing() && !this->IsWing() && !(this->IsBowman() || this->IsSimpleMagicAtk()))
		return false;

	CNpc* pNpc;
	pTarget->QueryObj(OBJ_NPC, IPP_OF(pNpc));
	if(pNpc && pNpc->IsNpcKindA() && (GetLev() < pNpc->GetLev() || pNpc->GetType()!=_WEAPONGOAL_NPC))
		return false;

	if(this->GetDistance(pTarget->QueryMapThing()) > GetAttackRange(pTarget->GetSizeAdd()))
	{
		m_pBattleSystem->ResetBattle();
		return false;
	}

	CheckCrime(pTarget);

	if(IsBowman() && !IsArrowPass(pTarget->GetPosX(), pTarget->GetPosY()))
		return false;

	m_pBattleSystem->CreateBattle(pTarget->GetID());
	CalcFightRate();

	if (QueryMagic())
		QueryMagic()->AbortMagic(true);

	CItem* pEquipL = GetEquipItemByPos(ITEMPOSITION_WEAPONL);
	if(!pEquipL || pEquipL->GetInt(ITEMDATA_MAGIC1) == MAGIC_NONE)
		UnequipMagicItem(ITEMPOSITION_WEAPONL);

	return true;
}

void CUser::ClrAttackTarget()
{
	SetAttackTarget(NULL);
	if (m_pMagic)
		m_pMagic->BreakAutoAttack();

	CCombineRole* pCombineRole = QueryCombineRole();
	if (pCombineRole)
	{
		for (int i = 0; i < pCombineRole->GetMemberAmount(); i++)
		{
			IRole* pRole = pCombineRole->GetMemberByIndex(i);
			if (pRole)
				pRole->ClrAttackTarget();
		}
	}
}

OBJID CUser::GetAttackTargetID()
{
	if (m_pBattleSystem)
		return m_pBattleSystem->GetTargetID();
	return ID_NONE;
}

int CUser::GetGemMgcExpEffect()
{
	int nAddPercent = 0;
	for (int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		CItem* pEquip = GetEquipItemByPos(i);
		if (pEquip)
			nAddPercent += pEquip->GetGemMgcExpEffect();
	}

	return nAddPercent;
}

int CUser::GetGemExpEffect()
{
	return GetEquipAddition(4);
}
void CUser::SendGemEffect(void)
{
	vector<int> setGem;

	int nGem = 0;
	for(int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		CItem* pEquip = GetEquipItemByPos(i);
		if (pEquip)
		{
			nGem = pEquip->GetInt(ITEMDATA_GEM1);
			if (nGem != GEM_NONE && nGem != GEM_HOLE)
				setGem.push_back(nGem);

			nGem = pEquip->GetInt(ITEMDATA_GEM2);
			if (nGem != GEM_NONE && nGem != GEM_HOLE)
				setGem.push_back(nGem);
		}
	}

	int nGems = setGem.size();
	if (nGems <= 0)
		return;

	string strEffect;
	switch(setGem[::RandGet(nGems)])
	{
	case 3:
		strEffect = "phoenix";
		break;
	case 13:
		strEffect = "goldendragon";
		break;
	case 23:
		strEffect = "fastflash";
		break;
	case 33:
		strEffect = "rainbow";
		break;
	case 43:
		strEffect = "goldenkylin";
		break;
	case 53:
		strEffect = "purpleray";
		break;
	case 63:
		strEffect = "moon";
		break;
	default:
		return;
	}

	CMsgName msg;
	IF_OK (msg.Create(NAMEACT_ROLEEFFECT, strEffect.c_str(), this->GetID()))
		this->BroadcastRoomMsg(&msg, true);
}

int CUser::Attack(IRole* pTarget, DAMAGE_INFO* pInfo)
{
 	CHECKF(pTarget && pInfo);

	if (IsMounted())
	{
		CConfigData* pConfig = ConfigSet()->QueryConfig(1100);
		if (!pConfig || !(pConfig->GetInt(CONFIGDATA_DATA1) & 1))
			Dismount(2);
	}

	CNpc* pNpc;
	pTarget->QueryObj(OBJ_NPC, IPP_OF(pNpc));

	int nAtk=0;
	int nDef=0;
	pInfo->usType	= DAMAGETYPE_PHYSICAL;
	int nDamage = CBattleSystem::CalcPower(pInfo, QueryRole(), pTarget, &nAtk, &nDef, true);
	pInfo->nDamage	= nDamage;

	if (nDamage>0 && pTarget->TransferShield(IsSimpleMagicAtk(), QueryRole(), nDamage))
	{
	}
	else
	{
		if (nDamage > 0)
		{
			CUser* pTargetUser = NULL;
			if (pTarget->QueryObj(OBJ_USER, IPP_OF(pTargetUser)))
				nDamage = pTargetUser->ShareDamage(QueryRole(), nDamage, pInfo);
			int nLoseLife = ::CutOverflow(nDamage, (int)pTarget->GetLife());
			if (nLoseLife > 0)
			{
				pTarget->AddAttrib(_USERATTRIB_LIFE, -1*nLoseLife, SYNCHRO_TRUE);
				pInfo->nLifeLost	+= nLoseLife;
			}

			if (::RandGet(10) == 7)
				this->SendGemEffect();
		}

		pTarget->BeAttack(IsSimpleMagicAtk(), QueryRole(), nDamage);
	}

	CGameMap* pMap = this->GetMap();
	if (pMap)
	{
		if (!pTarget->IsEvil()
				&& !pMap->IsDeadIsland()
				&& !pMap->IsInRegionType(0x4000, GetPosX(), GetPosY()) && !QueryStatus(STATUS_BOUT)
				&& !pMap->IsPkGameMap() && !pMap->IsSynMap())
		{
			if (!QueryStatus(STATUS_CRIME))
				this->SetCrimeStatus(STATUS_CRIME, CRIME_KEEP_SECS);
		}

		if (!(pMap->GetType() & 0x8000) && !pMap->IsInRegionType(0x2000, GetPosX(), GetPosY()) && !(pMap->GetType() & 0x200))
			this->DecEquipmentDurability(ATTACK_TIME, IsSimpleMagicAtk(), (nDamage < nAtk/10) ? 10 : 1);
	}

	IStatus* pStatus = QueryStatus(STATUS_DMG2LIFE);
	if (pStatus)
	{
		int nLifeGot = ::CutTrail(0, MulDiv(nDamage, pStatus->GetPower(), 100));
		if (nLifeGot > 0)
			this->AddAttrib(_USERATTRIB_LIFE, nLifeGot, SYNCHRO_TRUE);
	}

	ProcessMagicLaunch();

	return nDamage;
}

bool CUser::BeAttack(bool bMagic, IRole* pTarget, int nPower, bool bReflectEnable )
{
	CHECKF(pTarget);

	ResetEnergyInc();
	if (QueryStatus(STATUS_BOUT) && !IsPkAllowed(pTarget) && pTarget->IsObjType(OBJ_USER|OBJ_EUDEMON))
	{
		CUser* pBoutTarget = UserManager()->GetUser(GetBoutTargetID());
		if (pBoutTarget)
		{
			if (pTarget->IsObjType(OBJ_USER))
			{
				this->SendSysMsg("Due to %s's interference, the duel between %s and %s was forcibly stopped.", pTarget->GetName(), this->GetName(), pBoutTarget->GetName());
				pBoutTarget->SendSysMsg("Due to %s's interference, the duel between %s and %s was forcibly stopped.", pTarget->GetName(), this->GetName(), pBoutTarget->GetName());
			}
			else if (pTarget->QueryOwnerUser())
			{
				this->SendSysMsg("Due to %s's interference, the duel between %s and %s was forcibly stopped.", pTarget->QueryOwnerUser()->GetName(), this->GetName(), pBoutTarget->GetName());
				pBoutTarget->SendSysMsg("Due to %s's interference, the duel between %s and %s was forcibly stopped.", pTarget->QueryOwnerUser()->GetName(), this->GetName(), pBoutTarget->GetName());
			}
		}
		MapGroup(PID)->GetBout()->Finish(GetID(), GetBoutTargetID(), GetBoutType(), 1, 2);
	}

	if (GetEquipItemByPos(ITEMPOSITION_MOUNT))
		UnEquipItem(ITEMPOSITION_MOUNT, SYNCHRO_TRUE);

	QueryRole()->DetachStatus(STATUS_LURKER);
	QueryRole()->DetachStatus(STATUS_HIDDEN);
	QueryRole()->DetachStatus(STATUS_FREEZE);
	QueryRole()->DetachStatus(184);
	StopMine();

	IStatus* pStatus = QueryStatus(bMagic?STATUS_REFLECTMAGIC:STATUS_REFLECT);
	if(nPower>0 && pStatus && bReflectEnable)
	{
		int nPower2 = AdjustData(nPower, pStatus->GetPower());
		if(nPower2 > 0 && (bMagic || !pTarget->QueryStatus(124)))
		{
			int nLoseLife = ::CutOverflow((int)pTarget->GetLife(), nPower2);
			pTarget->AddAttrib(_USERATTRIB_LIFE, -1*nLoseLife, SYNCHRO_TRUE);
			pTarget->BeAttack(bMagic, this, nPower2, false);

			CMsgInteract msg;
			if (msg.Create(bMagic?INTERACT_REFLECTMAGIC:INTERACT_REFLECTWEAPON, GetID(), pTarget->GetID(), GetPosX(), GetPosY(), nPower2))
				BroadcastRoomMsg(&msg, INCLUDE_SELF);

			if (!pTarget->IsAlive())
				pTarget->BeKill();
		}
	}

	if (!bMagic && nPower > 0 && nPower < GetLife())
	{
		pStatus = QueryStatus(128);
		if (pStatus)
		{
			int nLifeGot = MulDiv(nPower, pStatus->GetPower(), 100);
			if (nLifeGot > 0)
				AddAttrib(_USERATTRIB_LIFE, nLifeGot, SYNCHRO_TRUE);
		}
	}

	if (!(GetMap()->GetType() & 0x8000) && !GetMap()->IsInRegionType(0x2000, GetPosX(), GetPosY()) && !(GetMap()->GetType() & 0x200))
	{
		this->DecEquipmentDurability(BEATTACK_TIME, bMagic, (nPower > this->GetMaxLife(1)/4) ? 10 : 1);
	}

	if (QueryMagic() && QueryMagic()->IsIntone())
		QueryMagic()->AbortMagic(true);

	return true;
}

void CUser::SendDamageMsg(OBJID idTarget, int nDamage, DAMAGE_INFO* pInfo)
{
	OBJID idMagicType = ID_NONE;
	if(QueryTransformation())
		idMagicType = QueryTransformation()->GetMagicType();

	if(idMagicType != ID_NONE)
	{
		CMsgMagicEffect	msg;
		IF_OK(msg.Create(GetID(), idMagicType, 0, idTarget, nDamage, GetDir()))
			BroadcastRoomMsg(&msg, INCLUDE_SELF);
	}
	else if(IsBowman())
	{
		CMsgInteract msg;
		IF_OK(msg.Create(INTERACT_SHOOT, GetID(), idTarget, GetPosX(), GetPosY(), nDamage))
			BroadcastRoomMsg(&msg, INCLUDE_SELF);
	}
	else
	{
		DWORD dwDmgStyle = pInfo ? pInfo->dwDmgStyle : 0;
		CMsgInteract msg;
		IF_OK(msg.CreateByDmg(INTERACT_ATTACK, GetID(), idTarget, GetPosX(), GetPosY(), nDamage, dwDmgStyle))
			BroadcastRoomMsg(&msg, INCLUDE_SELF);
	}
}

bool CUser::TransferShield(bool bMagic, IRole* pAtker, int nDamage)
{
	IStatus* pStatus = QueryStatus(STATUS_TRANSFER_SHIELD);
	if (!pStatus)
		return false;

	int nMagicType = pStatus->GetPower();
	vector<CEudemon*>	setEudemon;

	for (int i=0; i<this->GetEudemonAmount(); i++)
	{
		CEudemon* pEudemon = this->GetEudemonByIndex(i);
		if (pEudemon && pEudemon->QueryMagic() && pEudemon->QueryMagic()->FindMagic(nMagicType))
			setEudemon.push_back(pEudemon);
	}

	if (setEudemon.empty())
		return false;

	nDamage = nDamage/setEudemon.size();
	for (int i=0; i<setEudemon.size(); i++)
	{
		int nLostLife = ::CutOverflow(nDamage, (int)setEudemon[i]->GetLife());
		if (nLostLife>0)
			setEudemon[i]->AddAttrib(_USERATTRIB_LIFE, -1*nLostLife, SYNCHRO_TRUE);
		setEudemon[i]->BeAttack(bMagic, pAtker, nDamage);

		if (!setEudemon[i]->IsAlive())
			pAtker->Kill(setEudemon[i], bMagic?DIE_MAGIC:DIE_NORMAL);
	}
	return true;
}

bool CUser::BroadcastTeamLife(bool bMaxLife)
{
	CTeam* pTeam	= GetTeam();
	if (pTeam && pTeam->GetMemberAmount() > 1)
	{
		pTeam->BroadcastMemberLife(this, bMaxLife);
		return true;
	}
	return false;
}

bool CUser::BroadcastTeamMana(bool bMaxMana)
{
	CTeam* pTeam	= GetTeam();
	if (pTeam && pTeam->GetMemberAmount() > 1)
	{
		pTeam->BroadcastMemberMana(this, bMaxMana);
		return true;
	}
	return false;
}

bool CUser::BroadcastTeamPos()
{
	CTeam* pTeam	= GetTeam();
	if (pTeam && pTeam->GetMemberAmount() > 1)
	{
		pTeam->BroadcastMemberPos(this);
		return true;
	}
	return false;
}

bool CUser::BroadcastTeamLev()
{
	CTeam* pTeam	= GetTeam();
	if (pTeam && pTeam->GetMemberAmount() > 1)
	{
		pTeam->BroadcastMemberLev(this);
		return true;
	}
	return false;
}

bool CUser::DecEquipmentDurability(bool bBeAttack, bool bMagic, int bDurValue )
{
	int nInc = -1 * bDurValue;
	for(int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		if (!bMagic)
		{
			if (i == ITEMPOSITION_RINGR ||
					i == ITEMPOSITION_RINGL ||
						i == ITEMPOSITION_SHOES ||
							i == ITEMPOSITION_WEAPONR ||
								i == ITEMPOSITION_WEAPONL || i == 12)
			{
				if(!bBeAttack)
					AddEquipmentDurability(i, nInc);
			}
			else
			{
				if(bBeAttack)
					AddEquipmentDurability(i, nInc);
			}
		}
		else
		{
			if (i == ITEMPOSITION_RINGR ||
					i == ITEMPOSITION_RINGL ||
						i == ITEMPOSITION_SHOES ||
							i == ITEMPOSITION_WEAPONR ||
								i == ITEMPOSITION_WEAPONL || i == 12)
			{
				if(!bBeAttack)
					AddEquipmentDurability(i, -5);
			}
			else
			{
				if(bBeAttack)
					AddEquipmentDurability(i, nInc);
			}
		}
	}
	return true;
}

bool CUser::MagicAttack(int nType, OBJID idTarget, int x, int y)
{
	if (!m_pMagic)
		return false;

	if (m_pMagic->FindMagic(nType))
	{
		m_pMagic->MagicAttack(nType, idTarget, x, y);
		return AutoSkillAttack(RoleManager()->QueryRole(idTarget), true);
	}

	for (int i = 0; i < QueryCombineRole()->GetMemberAmount(); i++)
	{
		IRole* pRole = QueryCombineRole()->GetMemberByIndex(i);
		if (pRole && pRole->QueryMagic() && pRole->QueryMagic()->FindMagic(nType))
		{
			IMagicData* pData = pRole->QueryMagic()->FindMagic(nType);
			if (pData && (pData->GetInt(MAGICDATA_AUTO_ACTIVE) & 0x04))
				return false;
			m_pMagic->AddTempMagic(nType, pRole->QueryMagic()->FindMagic(nType)->GetInt(MAGICDATA_LEVEL));
			return m_pMagic->MagicAttack(nType, idTarget, x, y, 0, false, true);
		}
	}
	return false;
}

int CUser::CalcDeathExpLost()
{
	int nLossExpPercent = 0;
	if (GetPk() < PKVALUE_REDNAME)
		nLossExpPercent	= 1;
	else if (GetPk() < PKVALUE_BLACKNAME)
		nLossExpPercent	= 2;
	else
		nLossExpPercent	= 3;

	__int64 i64LevExp = 0;
	CLevExpData* pLevExp = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev());
	if (!pLevExp)
		pLevExp = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev()-1);
	if (pLevExp)
		i64LevExp = pLevExp->GetInt64(LEVEXPDATA_USRUPLEVEXP);

	__int64 i64ExpLost = i64LevExp * nLossExpPercent / 100;
	__int64 i64Exp = GetExp();
	if (i64ExpLost >= i64Exp)
		i64ExpLost = i64Exp;

	__int64 i64MaxLost = 300000000;
	if (GetLev() >= 125)
		i64MaxLost = 1800000000;
	return (int)__min(i64ExpLost, i64MaxLost);
}

void CUser::PkAward(CUser* pTarget, __int64 i64ExpLost)
{
	CHECK(pTarget);

	if (i64ExpLost == 0)
		return;

	CLevExpData* pData		= LevExpSet()->QueryLevExp(pTarget->GetEudemonQueryA(), pTarget->GetLev());
	CLevExpData* pSelfData	= LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev());
	IF_OK(pData && pSelfData)
	{
		__int64 i64Exp = 0;
		if (GetLev() < pTarget->GetLev())
		{
			if (pTarget->GetLev() >= 125)
				i64Exp = pSelfData->GetInt(LEVEXPDATA_UPLEVTIME) * i64ExpLost * 70 / pData->GetInt(LEVEXPDATA_UPLEVTIME) / 1500;
			else
				i64Exp = pSelfData->GetInt(LEVEXPDATA_UPLEVTIME) * i64ExpLost * 70 / pData->GetInt(LEVEXPDATA_UPLEVTIME) / 100;

			if (i64Exp < 0)
			{
				if (pTarget->GetLev() >= 125)
					i64Exp = i64ExpLost * 70 / pData->GetInt(LEVEXPDATA_UPLEVTIME) * pSelfData->GetInt(LEVEXPDATA_UPLEVTIME) / 1500;
				else
					i64Exp = i64ExpLost * 70 / pData->GetInt(LEVEXPDATA_UPLEVTIME) * pSelfData->GetInt(LEVEXPDATA_UPLEVTIME) / 100;
			}
		}
		else
			i64Exp = i64ExpLost * 70 / 100;

		if (i64Exp > 0)
			AwardTeamXPExp(i64Exp, 0);
	}
}

void CUser::RandDropItemByPk(bool bLowChance)
{
	if (bLowChance || GetPk() < PKVALUE_REDNAME)
		m_pPackage->RandDropItem(_MAP_NONE, 10 + ::RandGet(40));
	else if (GetPk() < PKVALUE_BLACKNAME)
		m_pPackage->RandDropItem(_MAP_NONE, 50 + ::RandGet(50));
	else
		m_pPackage->RandDropItem(_MAP_NONE, 100);
}

void CUser::PkItemDrop(IRole* pKiller)
{
	int nPk = GetPk();
	if (nPk < PKVALUE_REDNAME)
		return;

	bool bDropEquipment = false;
	int nEquipDropNum = 0;
	if (nPk >= PKVALUE_BLACKNAME && nPk <= 299)
		nEquipDropNum = 1;
	else if (nPk >= 300 && nPk <= 999)
		nEquipDropNum = 2;
	else if (nPk >= 1000)
		nEquipDropNum = 3;

	std::vector<OBJID>	setPosition;
	for(int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		CItem* pEquip = GetEquipItemByPos(i);
		if(i != 12 && pEquip)
			setPosition.push_back(i);
	}
	if (setPosition.empty())
		return;

	CUser* pKillerUser = NULL;
	if (pKiller)
		pKillerUser = pKiller->QueryOwnerUser();
	int nTotalDropNum = 0;
	for (int j = 0; j < nEquipDropNum; j++)
	{
		if ((int)setPosition.size() <= 0)
			break;

		int nIndex = ::RandGet(setPosition.size());
		OBJID idPosition = setPosition[nIndex];
		setPosition.erase(setPosition.begin() + nIndex);

		CItemPtr& refpEquip = GetEquipItemRef(idPosition);
		CItem* pEquip = refpEquip;
		refpEquip = NULL;
		if (pEquip && pKiller)
		{
			PKItemDataDetail()->AddItem(pEquip, true);

			PKITEMINFO	info;
			info.idItem		= pEquip->GetID();
			info.idTarget	= this->GetID();
			SafeCopy(info.szTargetName, this->GetName(), _MAX_NAMESIZE);
			if (pKillerUser)
			{
				info.idHunter	= pKillerUser->GetID();
				SafeCopy(info.szHunterName, pKillerUser->GetName(), _MAX_NAMESIZE);
			}
			else
			{
				info.idHunter	= ID_NONE;
				SafeCopy(info.szHunterName, pKiller->GetName(), _MAX_NAMESIZE);
			}
			info.nBonus		= 0;
			info.dwManhuntTime	= TimeGet(TIME_MINUTE) / 10000;
			PkItemDataSet()->AddData(&info);

			if (pEquip->IsNonsuchItem())
				::MyLogSave("gmlog/PKItemDrop", "%s[%u] bekill by %s[%u],impound item:[id=%u,type=%u,addition_level=%d,gem1=%d,gem2=%d] pkval:[%d]----%u", this->GetName(), this->GetID(), info.szHunterName, info.idHunter,
						pEquip->GetID(), pEquip->GetInt(ITEMDATA_TYPE), pEquip->GetInt(ITEMDATA_ADDITION), pEquip->GetInt(ITEMDATA_GEM1), pEquip->GetInt(ITEMDATA_GEM2), nPk, TimeGet(TIME_MINUTE));

			bDropEquipment = true;
			int nFlag = 2;
			if (pEquip->IsPlunder())
				nFlag = 3;

			CMsgItem msg;
			if (msg.Create(pEquip->GetID(), ITEMACT_DROPEQUIPMENT, idPosition))
				this->SendMsg(&msg);

			pEquip->WarGhostLevelReset();
			UpdateWeight();

			POINT	pos;
			pos.x	= GetPosX();
			pos.y	= GetPosY();
			if (GetMap()->FindDropItemCell(USERDROPITEM_RANGE, &pos))
			{
				CMsgMapItem msgMapItem;
				IF_OK(msgMapItem.Create(pEquip->GetID(), MSGMAPITEM_CREATE, pEquip->GetInt(ITEMDATA_TYPE), pos.x, pos.y, nFlag))
					this->BroadcastRoomMsg(&msgMapItem, INCLUDE_SELF);
			}
			nTotalDropNum++;
		}
		else
			::LogSave("GetEquipItemByPos failed item does not exists in position [ %d ].", idPosition);
	}

	if (bDropEquipment)
	{
		MSGBUF szBuf;
		sprintf(szBuf, "%u %s %u %s", pKiller->GetID(), pKiller->GetName(), this->GetID(), this->GetName());
		CMsgName msgBlack;
		IF_OK(msgBlack.Create(NAMEACT_PK_ITEM_KILL_BLACK, szBuf, nTotalDropNum))
		{
			this->SendMsg(&msgBlack);
			if (pKillerUser)
				pKillerUser->SendMsg(&msgBlack);
		}

		CMsgPlayer msg;
		if (msg.Create(this->QueryRole()))
			this->BroadcastRoomMsg(&msg, EXCLUDE_SELF);
	}
}

int CUser::PkPunish(CUser* pKiller)
{
	CHECKF(pKiller);

	CGameMap* pMap = this->GetMap();

	CHECKF(pMap != NULL);

	bool bDeadIsland = pMap->IsDeadIsland() || pMap->IsInRegionType(0x4000, GetPosX(), GetPosY());
	pMap->GetType();

	if (!QueryStatus(STATUS_CRIME))
		QueryEnemy()->Add(pKiller->GetID(), pKiller->GetName(), SYNCHRO_TRUE, UPDATE_TRUE);

	bool bDropItem	= true;
	bool bDropExp	= true;
	bool bDropMoney	= true;
	CItem* pItem = this->GetItemByType(GHOST_GEM_SCAPEGOAT);
	if (pItem && pItem->GetInt(ITEMDATA_AMOUNT) != 0)
	{
		this->SendSysMsg("The %s gem was used automatically: you escaped the penalty.", pItem->GetStr(ITEMDATA_NAME));
		this->EraseItem(pItem->GetID(), true, true);
		bDropExp = bDropItem = false;
	}

	IStatus* pStatus = QueryStatus(133);
	if (pStatus)
	{
		bDropMoney = false;
		CEudemon* pEudemon = QueryEudemonPackage()->QueryEudemon(pStatus->GetPart3());
		if (pEudemon)
			this->SendSysMsg("You were killed. Your Eudemon %s protected the money you carried.", pEudemon->GetName());
	}

	if (pMap->IsPkField() || pMap->IsSynMap() || pMap->IsInRegionType(0x10, GetPosX(), GetPosY()))
	{
		int nChance = 30;
		if(!bDeadIsland && bDropItem)
			m_pPackage->RandDropItem(_MAP_PKFIELD, nChance);
		return 0;
	}
	else if (pMap->IsPrisonMap() || pMap->IsInRegionType(0x8000, GetPosX(), GetPosY()))
	{
		if(!bDeadIsland && bDropItem)
		{
			int nChance = __min(90, 20+this->GetPk()/2);
			m_pPackage->RandDropItem(_MAP_PRISON, nChance);
		}
		return 0;
	}

	if (bDropMoney)
	{
		DWORD dwMoneyDroped = 0;
		int nPk = GetPk();
		if (pMap->IsDeadIsland() || pMap->IsInRegionType(0x4000, GetPosX(), GetPosY()) || nPk < PKVALUE_REDNAME)
			dwMoneyDroped = this->GetMoney()*(RandGet(40)+10)/100;
		else if (nPk < PKVALUE_BLACKNAME)
			dwMoneyDroped = this->GetMoney()*(RandGet(50)+50)/100;
		else
			dwMoneyDroped = this->GetMoney();

		if (dwMoneyDroped > 0)
			this->DropMoney(dwMoneyDroped, this->GetPosX(), this->GetPosY());
	}

	if (bDropItem)
		RandDropItemByPk(bDeadIsland);

	if (!bDeadIsland)
		PkItemDrop(pKiller->QueryRole());

	if(m_pSprite)
		m_pSprite->AddGrowth(-1);

	if (this->GetPk() > 0)
		this->AddPk(-1*PKVALUE_DEC_PERDEATH);

	int nExpLost = 0;
	if (QueryStatus(152) && !pKiller->QueryStatus(152))
	{
		CMsgAction msg;
		if (msg.Create(GetID(), GetPosX(), GetPosY(), GetDir(), 162, 0))
			this->SendMsg(&msg);
		pKiller->AttachStatus(154, 0, 300, 0, 0, 0, 0);
		bDropExp = false;
	}
	if (!pKiller->QueryStatus(154) && bDropExp)
	{
		nExpLost = CalcDeathExpLost();
		CEudemon* pEudemon = QueryExpGuardEudemon(33);
		if (pEudemon)
		{
			int nSaved = (int)((double)(nExpLost*50) * (double)0.01f);
			int nLost = nExpLost - nSaved;
			this->SendSysMsg("You were killed and lost %u Exp. Eudemon %s won back %u Exp for you; your actual loss is %u Exp.", nExpLost, pEudemon->GetName(), nSaved, nLost);
			nExpLost = __max(0, nLost);
		}
		if (nExpLost > 0)
			AddAttrib(_USERATTRIB_EXP, -1*nExpLost, SYNCHRO_TRUE);
	}

	CSynAttr* pSynAttr			= QuerySynAttr();
	CSynAttr* pKillerSynAttr	= pKiller->QuerySynAttr();
	CSyndicate* pSyn		= this->GetSyndicate();
	CSyndicate* pSynKiller	= pKiller->GetSyndicate();
	if (pSyn && pSynKiller && pSynAttr && (pSyn->IsHostile(pSynKiller->GetID(), true) || pSynKiller->IsHostile(pSyn->GetID(), true)))
	{
		int nProffer = ::MulDiv(nExpLost, QuerySynAttr()->GetRankPower(), 10000000);
		if (nProffer <= 1)
			nProffer = 1;
		else if (nProffer >= 100)
			nProffer = 100;
		pSyn->AddData(SYNDATA_REPUTE, -1*SYNREPUTE_BEKILL, false, true);
		pSynAttr->AddExploitProffer(-1*nProffer);
		int nKillerProffer = nProffer;
		if (ConfigSet()->IsOpen(6005))
		{
			int nFatigue = pKiller->GetFatigueState();
			if (nFatigue == 1)
				nKillerProffer = nProffer/2;
			else if (nFatigue == 2)
				nKillerProffer = 0;
		}
		int nGot = pKillerSynAttr->AddExploitProffer(nKillerProffer);
		pKiller->SendSysMsg("You killed %s %s of an enemy /rank9999 and gained %u Exp and %u PK contribution. A great service to your /rank9999!", pSynAttr->GetRankTitle(0), this->GetName(), nExpLost, nGot);
		this->SendSysMsg("You were killed by %s %s of an enemy /rank9999 and lost %u Exp and %u PK contribution.", pKillerSynAttr->GetRankTitle(0), pKiller->GetName(), nExpLost, nProffer);
		if ((int)this->GetSynRank() > 600)
		{
			MSGBUF szMsg;
			sprintf(szMsg, "Our /rank9999's %s %s was careless and, at %s, was killed by enemy /rank9999 %s's %s %s. An insult to every member of our /rank9999!", pSynAttr->GetRankTitle(0), this->GetName(), pMap->GetName(), pSynKiller->GetStr(SYNDATA_NAME), pKillerSynAttr->GetRankTitle(0), pKiller->GetName());
			pSyn->BroadcastSynTalk(szMsg, NULL, _TXTATR_SYNDICATE);
			sprintf(szMsg, "Our /rank9999's %s %s showed peerless valor: at %s, they killed enemy /rank9999 %s's %s %s, bringing glory to our /rank9999!", pKillerSynAttr->GetRankTitle(0), pKiller->GetName(), pMap->GetName(), pSyn->GetStr(SYNDATA_NAME), pSynAttr->GetRankTitle(0), this->GetName());
			pSynKiller->BroadcastSynTalk(szMsg, NULL, _TXTATR_SYNDICATE);
		}
	}
	return nExpLost;
}

void CUser::Kill(IRole* pTarget, DWORD dwDieWay)
{
	CHECK(pTarget);

	if (QueryMagic())
		QueryMagic()->UserKillTarget(pTarget);

	CMonster* pMonster = NULL;
	if (pTarget->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
	{
		QueryStatistic()->AddEvent(pMonster->GetMonsterType() + 1000000000, 1);
		QueryStatistic()->AddEvent(1000000000, 1);
	}

	CUser* pTargetUser	= NULL;
	if(pTarget->QueryObj(OBJ_USER, IPP_OF(pTargetUser)))
	{
		if (MapGroup(PID)->GetSynWarMgr()->IsWarTime() && GetMap()->IsSynMap())
		{
			AddSynWarKill(1);
			MapGroup(PID)->GetSynWarMgr()->UpdateKillSort(this);
		}
		if (GetMap()->IsPkGameMap() && MapGroup(PID)->GetPKGameMgr()->GetState() == 2)
		{
			int nPkGameKill = AddPkGameKill();
			MapGroup(PID)->GetPKGameMgr()->UpdateScore(GetID(), GetPkGameGroup(), GetName(), nPkGameKill);
		}
	}

	pTarget->BeKill((IRole*)this);
}

int CUser::CalcKillPk(CUser* pKiller)
{
	if (!pKiller)
		return 0;

	CGameMap* pMap = pKiller->GetMap();
	IF_OK(pMap)
	{
		if (pMap->IsDeadIsland() || pMap->IsInRegionType(0x4000, pKiller->GetPosX(), pKiller->GetPosY()))
			return 0;
		if (QueryStatus(STATUS_CRIME))
			return 0;
		if (GetPk() >= PKVALUE_BLACKNAME)
			return 0;

		int nPkValue = PKVALUE_ONEKILL;
		if (GetPk() >= PKVALUE_REDNAME)
			nPkValue /= 2;
		if (pKiller->IsHostileSynMember(this))
			nPkValue /= 2;
		return nPkValue;
	}
	return 0;
}

void CUser::ProcessPk (CUser* pTargetUser)
{
	ASSERT(pTargetUser);

	CGameMap* pMap = this->GetMap();
	IF_OK (pMap)
	{
		if (pMap->IsPkField() || pMap->IsInRegionType(0x10, GetPosX(), GetPosY()))
		{
		}
		else if (pMap->IsPkGameMap() || pMap->IsInRegionType(0x20, GetPosX(), GetPosY()))
		{
			pTargetUser->DelAllBadge();
			AddBadge();
		}
		else if (pMap->IsSynMap())
		{
		}
		else if (pMap->IsPrisonMap() || pMap->IsInRegionType(0x8000, GetPosX(), GetPosY()))
		{
		}
		else
		{
			if (!pMap->IsDeadIsland() && !pMap->IsInRegionType(0x4000, GetPosX(), GetPosY())
				&& !pTargetUser->QueryStatus(STATUS_CRIME)
				&& !(pTargetUser->GetStatus() & 0x01)
				&& pTargetUser->GetPk() < PKVALUE_BLACKNAME)
			{
				int nPkValue = PKVALUE_ONEKILL;
				if (pTargetUser->GetPk() >= PKVALUE_REDNAME)
					nPkValue /= 2;
				if (this->IsHostileSynMember(pTargetUser))
					nPkValue /= 2;
				if (pTargetUser->QueryStatus(157))
					nPkValue *= 2;
				if (QueryStatus(STATUS_BOUT) && pTargetUser->QueryStatus(STATUS_BOUT))
					nPkValue = 0;

				this->AddPk(nPkValue);

				if (!QueryStatus(STATUS_CRIME) && !QueryStatus(STATUS_BOUT) && !GetMap()->IsPkGameMap() && !GetMap()->IsSynMap())
				{
					CONST int CRIME_TIME_PERMURDER = 30;
					this->SetCrimeStatus(STATUS_CRIME, CRIME_TIME_PERMURDER);
				}

				if (this->GetPk() < PKVALUE_REDNAME)
					this->SendSysMsg("Your PK points keep rising; you will be punished as a red name.");
				else if (this->GetPk() < PKVALUE_BLACKNAME)
					this->SendSysMsg("Your PK points keep rising; you will be punished as a black name.");
				else
					this->SendSysMsg("Your PK points keep rising; your black-name punishment will last longer.");
			}

			DEBUG_TRY
			PkAward(pTargetUser, pTargetUser->PkPunish(this));
			DEBUG_CATCH("ProcessPK::PkPunish & PkAward")

			if (this->IsMyWantedTarget(pTargetUser))
			{
				OBJID idWanted = this->GetWantedID();
				CWantedData* pData = CWantedList::s_WantedList.GetWanted(idWanted);

				int nBonuty = 0;
				if (pData)
					nBonuty = pData->GetInt(DATA_BOUNTY);

				this->AddAttrib(_USERATTRIB_MONEY, nBonuty*(100-_BONUTY_TAX)/100, SYNCHRO_TRUE);

				CWantedList::s_WantedList.DelWanted(idWanted);

				this->ResetWantedInfo();

				CMsgName msg;
				IF_OK_ (msg.Create(NAMEACT_WANTED, ""))
					this->SendMsg(&msg);

				__int64 i64LevExp = 0;
				CLevExpData* pLevExp = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev());
				if (pLevExp)
					i64LevExp = pLevExp->GetInt64(LEVEXPDATA_USRUPLEVEXP);

				__int64 i64CurExp = pTargetUser->GetExp();
				__int64 i64ExpLost = __min((__int64)nBonuty, i64LevExp);

				if (i64CurExp >= 0)
				{
					if (i64CurExp - i64ExpLost <= 0)
						i64ExpLost = i64CurExp + (i64ExpLost-i64CurExp)/2;
				}
				else
				{
					int nFactor = (int)((-1*i64CurExp/i64LevExp + 1)*2);
					i64ExpLost = i64ExpLost/nFactor;
				}

				pTargetUser->AddAttrib(_USERATTRIB_EXP, -1*i64ExpLost, SYNCHRO_TRUE);
			}

			CMercenaryTaskData* pTaskData = MapGroup(PID)->GetMercenaryTask()->QueryTaskDataAccepted(GetID());
			if (pTaskData && pTaskData->GetInt(MTASKDATA_TYPE) == _WANT_PK
				&& pTaskData->GetInt(MTASKDATA_STATE) == MTASKSTATE_ACCEPTED)
			{
				if (strcmp(pTaskData->GetStr(MTASKDATA_TARGET_NAME), pTargetUser->GetName()) == 0)
				{
					pTaskData->SetInt(MTASKDATA_STATE, MTASKSTATE_FINISHED, true);
					this->SendSysMsg("Quest completed.");
				}
			}

			if (pTargetUser->GetID() == this->PoliceWantedID())
			{
				this->PoliceWantedID() = ID_NONE;

				int nKillAward = __min(-1, -1*(int(pTargetUser->GetLev())-40)/10);
				this->AddAttrib(_USERATTRIB_PK, nKillAward, SYNCHRO_TRUE);
			}
			else
			{
				CTeam* pTeam = this->GetTeam();
				if (pTeam)
				{
					CUser* pLeader = UserManager()->GetUser(pTeam->GetLeader());
					if (pLeader)
					{
						if (pLeader->PoliceWantedID() == pTargetUser->GetID())
							pLeader->TeamHuntKill(pTargetUser->GetID(), pTargetUser->GetLev(), pTargetUser->GetName());
					}
					else
					{
						char buf[1024] = {0};
						REMOTE_CALL0* pInfo = (REMOTE_CALL0*)&buf;
						pInfo->ucFuncType	= REMOTE_CALL_TEAM_HUNTKILL;
						pInfo->idUser		= pTeam->GetLeader();
						pInfo->IntParam[0]	= pTargetUser->GetID();
						pInfo->IntParam[1]	= pTargetUser->GetLev();
						strcpy((char*)(pInfo->IntParam[2]), pTargetUser->GetName());
						pInfo->nSize		= sizeof(REMOTE_CALL0) + 2*sizeof(int)+strlen(pTargetUser->GetName())+1;
						MapGroup(PID)->QueryIntraMsg()->RemoteCall(pInfo);
					}
				}
			}
		}
	}
}

void CUser::TeamHuntKill (OBJID idTarget, int nTargetLev, const char* pszTargetName)
{
	if (idTarget != this->PoliceWantedID())
		return;

	CTeam* pTeam = this->GetTeam();
	IF_NOT (pTeam)
		return;

	IF_NOT (pTeam->GetLeader() == this->GetID())
		return;

	this->PoliceWantedID() = ID_NONE;

	int nKillAward = __min(-1, -1*(nTargetLev-40)/10);
	this->AddAttrib(_USERATTRIB_PK, nKillAward, SYNCHRO_TRUE);

	MSGBUF szMsg = "";
	sprintf(szMsg, "Notorious %s was finally hunted down by the detective team headed by %s!", pszTargetName, this->GetName());
	this->BroadcastMapMsg(szMsg, true);
}

bool CUser::IsMyWantedTarget (CUser* pTarget)
{
	IF_NOT (pTarget)
		return false;

	OBJID idWanted = this->GetWantedID();
	if (ID_NONE == idWanted)
		return false;

	CWantedData* pData = CWantedList::s_WantedList.GetWanted(idWanted);
	return (pData && 0 == strcmp(pData->GetStr(DATA_TARGET_NAME), pTarget->GetName()));
}

void CUser::BeKill(IRole* pRole )
{
	CRole::BeKill(pRole);
	m_dwPkGameDieTime = TimeGet(TIME_SECOND);
	if (IsMounted())
		Dismount(0);

	if (QueryStatus(STATUS_BOUT))
	{
		if (IsPkAllowed(pRole))
		{
			MapGroup(PID)->GetBout()->Finish(GetID(), GetBoutTargetID(), GetBoutType(), 1, 1);
			return;
		}
		MapGroup(PID)->GetBout()->Finish(GetID(), GetBoutTargetID(), GetBoutType(), 0, 1);
	}

	if (UseWatchMoppet(pRole))
		return;

	CMsgInteract msg;
	if(msg.Create(INTERACT_KILL, pRole->GetID(), this->GetID(), GetPosX(), GetPosY(), 0, 0))
		BroadcastRoomMsg(&msg, true);

	CUser* pUserKiller = NULL;
	if (!pRole->QueryObj(OBJ_USER, IPP_OF(pUserKiller)))
	{
		CMonster* pMonster = NULL;
		if (pRole->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
			pUserKiller = pMonster->QueryOwnerUser();
	}

	if (GetMap()->IsSynMap() && MapGroup(PID)->GetSynWarMgr()->IsWarTime())
	{
		if (pUserKiller)
		{
			CMsgEffect msgEffectKill;
			IF_OK(msgEffectKill.CreateA(EFFECT_USER_BEKILL_IN_SYNWAR, this->GetID(), 1))
			{
				bool bAppend = msgEffectKill.AppendString(this->GetName());	if(bAppend & msgEffectKill.AppendString(pUserKiller->GetName()))
					UserManager()->BroadcastMapMsg(this->GetMapID(), &msgEffectKill, NULL);
			}
		}
	}

	if (pUserKiller)
	{
		DEBUG_TRY
		pUserKiller->ProcessPk(this);
		DEBUG_CATCH("Process PK")
	}

	if (QueryStatus(157))
	{
		if (pUserKiller)
			QueryBusiness()->BeKillByUser(pUserKiller);
		else
			QueryBusiness()->BusinessFail();
		QueryRole()->DetachStatus(157);
		MSGBUF szMsg;
		sprintf(szMsg, "%s was robbed while transporting wood and suffered heavy losses.", this->GetName());
		BroadcastRoomMsg(szMsg, true);
	}

	if (m_idStatus125Target)
		ClrTargetStatus125();

	CTeam* pTeam = GetTeam();
	if (pTeam)
		pTeam->EndShareXp(this->GetID());

	CGameMap* pMap = this->GetMap();
	CHECK(pMap);

	pMap->DecRole(this->GetPosX(), this->GetPosY());

	ClrAttackTarget();
	if (QueryMagic())
		QueryMagic()->AbortMagic(true);
	CallBackAllEudemon(true);

	bool bDropItem	= true;
	CItem* pItem = NULL;
	if (this->GetItemByType(GHOST_GEM_AVOID_DEATH))
	{
	}
	else if ((pItem = this->GetItemByType(GHOST_GEM_AMULET)) && pItem->GetInt(ITEMDATA_AMOUNT) != 0)
	{
		this->SendSysMsg("The %s gem was used automatically: you escaped death once.", pItem->GetStr(ITEMDATA_NAME));
		this->EraseItem(pItem->GetID(), true, true);
		this->SetAttrib(_USERATTRIB_LIFE, 1, SYNCHRO_TRUE);
		return;
	}
	else if ((pItem = this->GetItemByType(GHOST_GEM_SCAPEGOAT)) && pItem->GetInt(ITEMDATA_AMOUNT) != 0)
	{
		this->SendSysMsg("The %s gem was used automatically: you escaped the penalty.", pItem->GetStr(ITEMDATA_NAME));
		this->EraseItem(pItem->GetID(), true, true);
		bDropItem = false;
	}
	else if ((pItem = this->GetItemByType(GHOST_GEM_REBORN)) && pItem->GetInt(ITEMDATA_AMOUNT) != 0)
	{
		m_tAutoReborn.Startup(AUTO_REBORN_SECS);
	}

	this->SetStatus(STATUS_DIE, true);
	StandTurnoff();

	m_bGhost	= false;
	OBJID	idRebornMap = ID_NONE;
	POINT	pos;
	if (!pMap->IsPkGameMap() && !GetMap()->IsInRegionType(0x20, GetPosX(), GetPosY())
		&& !pMap->IsRecordDisable() && !pMap->IsInRegionType(0x100, GetPosX(), GetPosY()))
	{
		IF_OK(pMap->GetRebornMap(&idRebornMap, &pos))
			this->SetRecordPos(idRebornMap, pos.x, pos.y);
	}
	KillCallPet();
	if(m_pMount)
	{
		m_pMount->SetInt(ITEMDATA_INTIMACY, ::CutTrail(0, m_pMount->GetInt(ITEMDATA_INTIMACY) - INTIMACY_DEAD_DEC), UPDATE_TRUE);
		this->SendSysMsg("Your Mount's intimacy has decreased.");

		CMsgItemInfo	msg;
		IF_OK(msg.Create(m_pMount, ITEMINFO_UPDATE))
			SendMsg(&msg);
	}

	if(!pRole)
		return ;

	if (pRole->IsObjType(OBJ_MONSTER))
	{
		CMonster* pMonster = NULL;
		if (pRole->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
		{
			CUser* pUser = pMonster->QueryOwnerUser();
			if (pUser && !QueryStatus(STATUS_CRIME))
				QueryEnemy()->Add(pUser->GetID(), pUser->GetName(), SYNCHRO_TRUE, UPDATE_TRUE);
		}

		if (!pMap->IsDeadIsland() && !pMap->IsInRegionType(0x4000, GetPosX(), GetPosY()))
		{
			DWORD dwMoneyLost = ::RandGet(this->GetMoney()/3);
			if (dwMoneyLost > 0)
				this->DropMoney(dwMoneyLost, this->GetPosX(), this->GetPosY());

			if (bDropItem)
			{
				int nChance = 33;
				if (this->GetLev() < 10)
					nChance = 5;

				m_pPackage->RandDropItem(_MAP_NONE, nChance);
			}
			if(m_pSprite)
			{
				m_pSprite->AddGrowth(-1);
			}
		}
	}

	IRole* pKiller = pRole;
	if (pUserKiller)
		pKiller = pUserKiller->QueryRole();
	MgcFieldMgr()->DelFieldByUser(this, 3, pKiller);

	if (this->GetPk() >= PKVALUE_BLACKNAME && !pMap->IsPrisonMap() && !pMap->IsInRegionType(0x8000, GetPosX(), GetPosY())
		&& !pMap->IsPkField() && !pMap->IsInRegionType(0x10, GetPosX(), GetPosY()))
		GotoJail();

	vector<OBJID> setEudemon;
	for (int i = 0; i < QueryCombineRole()->GetMemberAmount(); i++)
	{
		IRole* pMember = QueryCombineRole()->GetMemberByIndex(i);
		if (pMember)
			setEudemon.push_back(pMember->GetID());
	}
	for (int j = 0; j < setEudemon.size(); j++)
	{
		CEudemon* pEudemon = QueryEudemonPackage()->QueryEudemon(setEudemon[j]);
		if (pEudemon)
			RefreshEudemon(pEudemon->GetItemID());
	}

	if (QueryStatus(150))
		EudemonEquipAction();
	QueryRole()->DetachStatus(184);
	if (MapGroup(PID)->GetSynWarMgr()->IsWarTime() && GetMap()->IsSynMap())
		AddSynWarBeKill(1);
	m_tRevivePart110.Startup(10);
	m_tRevivePart111.Startup(20);
	m_tRevivePart112.Startup(60);
}
bool CUser::CheckLevExpData(int nType)
{
	IF_NOT(m_pLevExpData)
	{
		m_pLevExpData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev());
		if(!m_pLevExpData)
		{
			::DataLogSave("Level experience table: type[%u] level[%u] wrong.", GetEudemonQueryA(), GetLev());
			return false;
		}
	}

	if(((CLevExpData*)m_pLevExpData)->GetInt(LEVEXPDATA_EXPLIMIT) == 1 && !QueryStatus(161))
	{
		if(nType == 1 || nType == 2 || nType == 3)
			return false;
	}
	return true;
}

bool CUser::IsExpBallRefineFull()
{
	if(m_dwVipLevel < 4 && VariableSet()->GetCoolDown(GetID(), 2) >= 10)
		return true;
	return false;
}

bool CUser::RefineExpBall(__int64 i64Exp)
{
	if(IsExpBallRefineFull())
		return false;

	CItem* pItem = GetEquipItemByPos(12);
	if(!pItem)
		return false;
	if(!CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind40))
		return false;
	if(pItem->GetInt(ITEMDATA_DATA) >= 1000000)
		return false;

	CGameMap* pMap = GetMap();
	if(GetTeam())
		return false;
	if(pMap)
	{
		if((pMap->GetType() & 0x8000) != 0 || pMap->IsInRegionType(0x2000, GetPosX(), GetPosY()) || (pMap->GetType() & 0x200) != 0)
			return false;
	}

	CLevExpData* pData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev());
	IF_NOT(pData)
		return false;

	DWORD dwBallExp = pData->GetInt(LEVEXPDATA_EXPBALLMAX) > 0 ? pData->GetInt(LEVEXPDATA_EXPBALLMAX) : (DWORD)-2;
	int nAdd = (int)(i64Exp * 1000000 / dwBallExp);
	if(ConfigSet()->IsOpen(6005))
	{
		int nFatigue = GetFatigueState();
		if(nFatigue == 1)
			nAdd = nAdd / 2;
		else if(nFatigue == 2)
			return false;
	}

	if(pItem->GetInt(ITEMDATA_DATA) == 0)
		pItem->SetStr(ITEMDATA_FORGENAME, GetName(), _MAX_NAMESIZE, false);

	int nOldData = pItem->GetInt(ITEMDATA_DATA);
	int nNewData = nAdd + pItem->GetInt(ITEMDATA_DATA);
	if(nNewData >= 1000000)
		nNewData = 1000000;
	pItem->SetInt(ITEMDATA_DATA, nNewData, false);
	pItem->SendInfo(this);

	if(nOldData/200000 != nNewData/200000)
	{
		pItem->SaveInfo();
		if(nNewData >= 1000000)
			VariableSet()->AddCoolDown(GetID(), 2, 1);
	}

	if(nOldData < 500000 && nNewData >= 500000)
		::MyLogSave("gmlog/ExpBall", "Exp ball 50 percent refined: player[id=%u, name=%s, lev=%d, BattleLev=%d], on map[map_id=%d], time[%u]",
					GetID(), GetName(), GetLev(), GetLevTotal(0), GetMapID(), ::TimeGet(TIME_MINUTE));
	return true;
}

struct MK_EXPAWARD_INFO { DWORD dwPart33; DWORD dwSource; __int64 i64Exp; __int64 i64Exp2; };

void CUser::AwardBattleExp(__int64 i64Exp, bool bGemEffect , DWORD dwData )
{
	if(QueryStatus(154))
		return;

	if(!CheckLevExpData(dwData ? ((MK_EXPAWARD_INFO*)dwData)->dwSource : 0))
		return;

	if(i64Exp > 0 && RefineExpBall(i64Exp))
		return;

	AwardTeamXPExp(i64Exp, (int)dwData);
}

void CUser::AwardTeamXPExp(__int64 i64Exp, int nData)
{
	if(i64Exp == 0)
		return;
	if(GetLev() >= ConfigSet()->GetType2001())
		return;

	if(i64Exp < 0)
	{
		AddAttrib(_USERATTRIB_EXP, i64Exp, SYNCHRO_TRUE);
		return;
	}

	CLevExpData* pLevExp = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev());
	if(!pLevExp)
	{
		::DataLogSave("Level experience table: type[%u] level[%u] wrong.", GetEudemonQueryA(), GetLev());
		return;
	}

	MK_EXPAWARD_INFO* pInfo = (MK_EXPAWARD_INFO*)nData;
	int nSourceType = 0;
	__int64 i64ShareExp = 0;
	if(pInfo)
	{
		nSourceType	= pInfo->dwSource;
		i64ShareExp	= pInfo->i64Exp2;
	}
	if(!CheckLevExpData(nSourceType))
		return;

	if(ConfigSet()->IsOpen(6005))
	{
		int nFatigue = GetFatigueState();
		if(nFatigue == 1)
		{
			i64Exp		= i64Exp / 2;
			i64ShareExp	= i64ShareExp / 2;
		}
		else if(nFatigue == 2)
			return;
	}

	if(i64ShareExp > 0 && (nSourceType == 1 || nSourceType == 3 || nSourceType == 5))
	{
		if(nSourceType == 5)
		{
			EXPSHARE_INFO infoShare;
			infoShare.i64Exp	= i64ShareExp;
			infoShare.dwPoint	= 0;
			ShareExpToFriend(&infoShare, 3);
		}
		else
		{
			EXPSHARE_INFO* pShare = QueryExpShareInfo();
			if(pShare)
				pShare->i64Exp += i64ShareExp;
		}
	}

	__int64 i64CurExp	= GetExp();
	__int64 i64NewExp	= i64CurExp + i64Exp;
	int nOrgProgress	= (int)(i64CurExp * 1000 / pLevExp->GetInt64(LEVEXPDATA_USRUPLEVEXP));

	int nUpLev = 0;
	int nLoop = 0;
	while(i64NewExp > 0)
	{
		CLevExpData* pData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev());
		if(!pData)
		{
			::DataLogSave("Level experience table: type[%u] level[%u] wrong.", GetEudemonQueryA(), GetLev());
			return;
		}
		__int64 i64LevupExp = pData->GetInt64(LEVEXPDATA_USRUPLEVEXP);
		if(i64NewExp < i64LevupExp)
			break;

		UpLevelOne();
		i64NewExp -= i64LevupExp;
		nUpLev++;
		if(GetLev() >= ConfigSet()->GetType2001())
			break;
		DEAD_LOOP_BREAK(nLoop, 30)
	}

	if(nUpLev > 0)
		BroadcastUpLevel(nUpLev);

	{
		bool bSave = false;
		if(GetLev() >= 30 && nUpLev > 0)
			bSave = true;

		CLevExpData* pData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev());
		if(!pData)
		{
			::DataLogSave("Level experience table: type[%u] level[%u] wrong.", GetEudemonQueryA(), GetLev());
			return;
		}
		__int64 i64LevupExp = pData->GetInt64(LEVEXPDATA_USRUPLEVEXP);
		SetAttrib(_USERATTRIB_EXP, i64NewExp, SYNCHRO_TRUE);

		int nLev = GetLev();
		if(nLev >= 30)
		{
			int nCurProgress = (int)(i64NewExp * 1000 / i64LevupExp);
			if (nLev >= 110)
			{
				if (nOrgProgress/5 != nCurProgress/5)
					bSave = true;
			}
			else if (nLev >= 100)
			{
				if (nOrgProgress/10 != nCurProgress/10)
					bSave = true;
			}
			else if (nLev >= 80)
			{
				if (nOrgProgress/20 != nCurProgress/20)
					bSave = true;
			}
			else if (nLev >= 60)
			{
				if (nOrgProgress/50 != nCurProgress/50)
					bSave = true;
			}
			else
			{
				if (nOrgProgress/100 != nCurProgress/100)
					bSave = true;
			}
		}

		if (bSave)
			m_data.SaveInfo();

		if(m_pTutor && m_pTutor->GetInfo()->dwBetrayalFlag == 0 && nLev >= _MIN_GIVEEXP_LEV && nLev <= (int)m_dwTutorLev && nSourceType != 4)
			*(__int64*)m_infoTutorSharePart93.dwShareExp += i64Exp;
		if(nSourceType == 5)
			AwardToTutorProfit();
	}
}

void CUser::AddTutorShareExp(__int64 i64Exp)
{
	if(i64Exp > 0 && i64Exp < 0x7FFFFFFF)
	{
		int nLev = GetLev();
		if(m_pTutor && m_pTutor->GetInfo()->dwBetrayalFlag == 0 && nLev >= _MIN_GIVEEXP_LEV && nLev <= (int)m_dwTutorLev)
			*(__int64*)m_infoTutorSharePart93.dwShareExp += i64Exp;
	}
}

void CUser::AddTutorSharePoint(int nPoint)
{
	if(nPoint > 0 && nPoint < 0x7FFFFFFF)
	{
		int nLev = GetLev();
		if(m_pTutor && m_pTutor->GetInfo()->dwBetrayalFlag == 0 && nLev >= _MIN_GIVEEXP_LEV && nLev <= (int)m_dwTutorLev)
			m_infoTutorSharePart93.nSharePoint += nPoint;
	}
}

bool CUser::UpLevelOne()
{
	this->IncLev(1);
	if(IsAutoAllot())
		this->AllotPoint();
	else
		this->AddAttrib(_USERATTRIB_ADDPOINT, _ADDITIONALPOINT_NUM, SYNCHRO_TRUE);

	this->SetAttrib(_USERATTRIB_LIFE, this->GetMaxLife(1), SYNCHRO_TRUE);
	this->SetAttrib(_USERATTRIB_MANA, this->GetMaxMana(), SYNCHRO_TRUE);
	UpdateSoulValueLev(true);
	SendSubUserLevel();

	m_data.SaveInfo();
	return true;
}

bool CUser::BroadcastUpLevel(int nLev)
{
	CMsgUserAttrib	msg;
	if (msg.Create(GetID(), _USERATTRIB_MAXLIFE, GetMaxLife(1)))
		SendMsg(&msg);

	CMsgAction msgAction;
	if (msgAction.Create(this->GetID(), 0, 0, 0, actionUplev, nLev))
		this->BroadcastRoomMsg(&msgAction, INCLUDE_SELF);

	this->BroadcastTeamLev();
	if (this->GetTeam())
		this->BroadcastTeamLife(true);
	return true;
}

int CUser::GetExpPercent()
{
	int nPercent = 100;
	if(QueryStatus(152))
		nPercent = 120;

	int nPower = 0;
	if(m_pTeam && m_pTeam->GetLeader() != GetID())
	{
		CUser* pLeader = UserManager()->GetUser(m_pTeam->GetLeader());
		if(pLeader)
		{
			IStatus* pStatus = pLeader->QueryStatus(STATUS_ADD_EXP);
			if(pStatus)
				nPower = pStatus->GetPower();
		}
	}

	IStatus* pStatus = QueryStatus(STATUS_ADD_EXP);
	if(pStatus && nPower <= pStatus->GetPower())
		nPower = pStatus->GetPower();
	pStatus = QueryStatus(158);
	if(pStatus && nPower <= pStatus->GetPower())
		nPower = pStatus->GetPower();

	if(nPower > 0)
		nPercent = (nPower + 100) * nPercent / 100;
	int nGem = GetGemExpEffect();
	if(nGem > 0)
		nPercent = (nGem + 100) * nPercent / 100;

	CConfigData* pConfig = ConfigSet()->QueryConfig(2000);
	if(pConfig)
	{
		int nHour = ::DateHourStamp(0);
		if(nHour >= pConfig->GetInt(CONFIGDATA_DATA1) && nHour <= pConfig->GetInt(CONFIGDATA_DATA2))
			nPercent = nPercent * 2;
	}

	if(m_dwVipLevel >= 5)
		return nPercent * 105 / 100;
	return nPercent;
}

__int64 CUser::AdjustXpShareExp(IRole* pTarget, int nExp)
{
	__int64 i64Exp = AdjustExp(pTarget, nExp, false);
	i64Exp = LevExpSet()->AdjustExp(QueryRole(), i64Exp, OVERADJUST_AUTO, 100);

	CMonster* pMonster = NULL;
	if(pTarget->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
	{
		int nLevDiff = 0, nRate = 0;
		if(pMonster->GetLevAddition(0) > 0)
		{
			nLevDiff	= GetLevAddition(0) - pMonster->GetLevAddition(0);
			nRate		= pMonster->QueryNpcType()->GetInt(NPCTYPEDATA_EXTRA_EXP);
		}
		else if(pMonster->GetType() == (int)m_infoExtraExpPart98[0])
		{
			nLevDiff	= GetLevAddition(0);
			nRate		= m_infoExtraExpPart98[2];
		}
		if(nLevDiff > 0 && nRate > 0)
			i64Exp += i64Exp * ((__int64)nLevDiff * nRate) / 10000;
	}
	return i64Exp * GetExpPercent() / 100;
}

int CUser::CalcKillShareExp(IRole* pAtker, IRole* pTarget, int nExp, EXPOFFER_INFO* pInfo)
{
	CHECKF(pTarget);

	CUser* pAtkUser = pAtker->QueryOwnerUser();
	if(!pAtkUser)
		return 0;
	if(pTarget->IsAlive())
		return 0;
	if(IsMate(pAtkUser))
		nExp = nExp * 2;

	int nAdjustExp = (int)LevExpSet()->AdjustExp(QueryRole(), nExp, OVERADJUST_KILLBONUS, 100);
	int nAwardExp = nAdjustExp;
	CMonster* pMonster = NULL;
	if(pTarget->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
	{
		int nLevDiff = 0, nRate = 0;
		if(pMonster->GetLevAddition(0) > 0)
		{
			nLevDiff	= GetLevAddition(0) - pMonster->GetLevAddition(0);
			nRate		= pMonster->QueryNpcType()->GetInt(NPCTYPEDATA_EXTRA_EXP);
		}
		else if(pMonster->GetType() == (int)m_infoExtraExpPart98[0])
		{
			nLevDiff	= GetLevAddition(0);
			nRate		= m_infoExtraExpPart98[2];
		}
		if(nLevDiff > 0 && nRate > 0)
			nAwardExp += ::MulDiv(nAwardExp, nRate * nLevDiff, 10000);
	}
	nAwardExp = ::MulDiv(nAwardExp, GetExpPercent(), 100);
	if(pInfo)
	{
		pInfo->i64Exp2Role	= nAwardExp;
		pInfo->i64ExpPart11	= ::MulDiv(nAdjustExp, GetExpPercent(), 100);
	}
	return nAwardExp;
}

enum { EXP_SOURCE_LifeBySelf = 0, EXP_SOURCE_KillBySelf, EXP_SOURCE_LifeFromTeamShare, EXP_SOURCE_KillFromTeamShare };
const char*	g_szExpSource[]	= { "LifeExpBySelf", "KillExpBySelf", "LifeExpFromTeamShare", "KillExpFromTeamShare" };

int CUser::EudemonActionA(DWORD dw0, DWORD dw1, DWORD dw2, DWORD dw3, DWORD dw4)
{
	if(QueryStatus(STATUS_XPFULL))
	{
		if(GetTeam())
		{
			CUser* pLeader = UserManager()->GetUser(GetTeam()->GetLeader());
			if(pLeader && pLeader->GetTeam())
				pLeader->GetTeam()->AwardXpShareExp(QueryRole(), (IRole*)dw0, dw1);
			return 0;
		}

		for(int i = 0; i < QueryEudemonPackage()->Size(); i++)
		{
			CEudemon* pEudemon = QueryEudemonPackage()->QueryEudemonByIndex(i);
			if(pEudemon && pEudemon->IsAlive() && (pEudemon->IsPart12() || pEudemon->IsPart28()))
				pEudemon->AwardHitExp((IRole*)dw0, dw1, true, 0);
		}
		for(int i = 0; i < QueryCombineRole()->GetMemberAmount(); i++)
		{
			IRole* pRole = QueryCombineRole()->GetMemberByIndex(i);
			CEudemon* pEudemon = NULL;
			if(pRole && pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
				pEudemon->AwardHitExp((IRole*)dw0, dw1, true, 0);
		}
	}
	return AwardSourceExp((IRole*)dw0, dw1, EXP_SOURCE_LifeBySelf, (BYTE)dw3 != 0, dw4);
}

int CUser::AwardSourceExp(IRole* pTarget, int nExp, int nSourceType, bool bAward, DWORD dwData)
{
	CHECKF(nSourceType == EXP_SOURCE_LifeBySelf || nSourceType == EXP_SOURCE_LifeFromTeamShare);

	__int64 i64Exp = AdjustXpShareExp(pTarget, nExp);
	m_setPart113[nSourceType] += i64Exp;
	LOGDUMP("%s gained experience type:%s exp:%I64u\n", GetName(), g_szExpSource[nSourceType], i64Exp);
	if(bAward)
		EudemonActionC(1);
	return (int)i64Exp;
}

int CUser::EudemonActionB(void* p0, DWORD dw1, DWORD dw2, DWORD dw3, DWORD dw4)
{
	IRole* pKiller = (IRole*)p0;
	IRole* pTarget = (IRole*)dw1;
	CHECKF(pKiller && pTarget);

	if(!pKiller->QueryOwnerUser())
		return 0;
	if(pTarget->IsAlive())
		return 0;

	if(QueryStatus(STATUS_XPFULL) && GetTeam())
	{
		CUser* pLeader = UserManager()->GetUser(GetTeam()->GetLeader());
		if(pLeader && pLeader->GetTeam())
		{
			pLeader->GetTeam()->AwardXpShareKill(pKiller, pTarget, this);
			return 0;
		}
	}

	int nSourceType = dw2 ? *(int*)dw2 : EXP_SOURCE_KillBySelf;
	return AwardKillSourceExp(pKiller, pTarget, nSourceType, (BYTE)dw3 != 0, dw4);
}

int CUser::AwardKillSourceExp(IRole* pKiller, IRole* pTarget, int nSourceType, bool bAward, DWORD dwData)
{
	CHECKF(nSourceType == EXP_SOURCE_KillBySelf || nSourceType == EXP_SOURCE_KillFromTeamShare);

	EXPOFFER_INFO infoExpOffer = { 0, 0 };
	int nExp = CalcKillShareExp(pKiller, pTarget, pTarget->GetMaxLife(1) * 5 / 100, &infoExpOffer);
	m_setPart113[nSourceType] += nExp;
	if(nSourceType == EXP_SOURCE_KillBySelf)
		m_i64KillExpPart87 += infoExpOffer.i64ExpPart11;
	else if(nSourceType == EXP_SOURCE_KillFromTeamShare)
		m_i64KillExpPart85 += infoExpOffer.i64ExpPart11;
	LOGDUMP("%s gained experience type:%s exp:%u\n", GetName(), g_szExpSource[nSourceType], nExp);
	if(bAward)
		EudemonActionC(1);
	return nExp;
}

int CUser::EudemonActionC(DWORD dw0)
{
	__int64 i64Exp = 0;
	for(int i = 0; i < 4; i++)
		i64Exp += m_setPart113[i];
	if(i64Exp <= 0)
		return 0;

	int nKillExp = (int)(m_setPart113[EXP_SOURCE_KillFromTeamShare] + m_setPart113[EXP_SOURCE_KillBySelf]);
	CGameMap* pMap = GetMap();
	if(nKillExp > 0 && pMap
			&& !((pMap->GetType() & 0x8000) != 0 || pMap->IsInRegionType(0x2000, GetPosX(), GetPosY()) || (pMap->GetType() & 0x200) != 0)
			&& CheckLevExpData(1))
		SendSysMsg("Extra kill Exp gained: %u.", nKillExp);

	if((int)(m_i64KillExpPart85 + m_i64KillExpPart87) > 0 && IsProfession(3))
		AddSoulValue(CalcSoulByExp(m_i64KillExpPart87, m_i64KillExpPart85));
	m_i64KillExpPart87	= 0;
	m_i64KillExpPart85	= 0;

	MK_EXPAWARD_INFO info = { 0, 1, i64Exp, 0 };
	for(int i = 0; i < 4; i++)
	{
		if(i == 0 || i == 1)
			info.i64Exp2 += m_setPart113[i];
		m_setPart113[i] = 0;
	}
	AwardBattleExp(i64Exp, true, (DWORD)&info);
	return (int)i64Exp;
}

void CUser::AddExpOffer(const EXPOFFER_INFO& infoExpOffer, bool bAll)
{
	CHECK(infoExpOffer.i64Exp2Role >= 0);

	m_i64ExpOfferPart96 += infoExpOffer.i64Exp2Role;
	if(bAll)
		m_i64ExpOfferPart88 += infoExpOffer.i64ExpPart11;
}

__int64 CUser::GetXpShareAwardExp()
{
	if(m_i64ExpOfferPart96 > 0 && IsAlive())
		return LevExpSet()->AdjustExp(QueryRole(), m_i64ExpOfferPart96, OVERADJUST_XPTEAM, GetExpPercent());
	return 0;
}

void CUser::AwardTeamXpSoulValue()
{
	if(!IsAlive())
		return;

	__int64 i64Offer = m_i64ExpOfferPart88;
	if(IsProfession(3) && i64Offer > 0 && !QueryStatus(154))
	{
		bool bNotFull = GetMaxSoulValue() > GetEnergy();
		double dSoul = CalcSoulByExp(i64Offer, 0);
		AddSoulValue(dSoul);
		if(bNotFull && dSoul > 0.0000099999997473787516)
		{
			CMsgName msg;
			IF_OK(msg.CreateHead(NAMEACT_TEAMXP_AWARD_SOUL_VALUE, 0))
				SendMsg(&msg);
		}
	}
	m_i64ExpOfferPart88 = 0;

	__int64 i64Exp = GetXpShareAwardExp();
	if(i64Exp <= 0)
		return;
	if(!QueryStatus(154))
	{
		MK_EXPAWARD_INFO info = { 0, EXP_SOURCE_LifeFromTeamShare, i64Exp, 0 };
		AwardTeamXPExp(i64Exp, (int)&info);
	}
	m_i64ExpOfferPart95 = m_i64ExpOfferPart96;
	m_i64ExpOfferPart96 = 0;

	bool bStatus = QueryStatus(152) != NULL;
	CEudemonPackage* pPackage = QueryEudemonPackage();
	CHECK(pPackage);
	for(int i = 0; i < pPackage->Size(); i++)
	{
		CEudemon* pEudemon = pPackage->QueryEudemonByIndex(i);
		if(pEudemon)
			pEudemon->AwardTeamShareTotal();
		if(bStatus && pEudemon->IsAlive() && !pEudemon->IsPart12() && !pEudemon->IsShowAsOwner() && !pEudemon->IsPart28())
			pEudemon->AwardOwnerXpShareExp(i64Exp >= 0x7FFFFFFF ? 0x7FFFFFFF : (DWORD)i64Exp);
	}
}
void CUser::UseExpCrystalBall(OBJID idItem)
{
	CItem* pItem = GetItem(idItem);
	if(!pItem || !CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind43))
		return;
	if(GetLev() < 70 || !IsAlive() || QueryStatus(STATUS_XPFULL))
		return;
	if(m_i64ExpOfferPart95 <= 0)
	{
		SendSysMsg("The Team Exp Ball cannot be opened now; it can be opened only after the XP state ends.");
		return;
	}

	int nUsage = GetExpCrystalUsage();
	if(nUsage >= 2)
	{
		SendSysMsg("You have used many Team Exp Balls today; the ball cannot gather more energy. Please try again tomorrow.");
		return;
	}
	CTeam* pTeam = GetTeam();
	if(!pTeam)
		return;

	int nSelfPercent = 5000, nMemberPercent = 500;
	if(nUsage == 1)
	{
		nSelfPercent = 2500;
		nMemberPercent = 300;
	}
	m_data.SetExpCrystalUsage(::DateStamp(0) % 10000, nUsage, true);
	AwardExpCrystal(nSelfPercent);

	CMsgItem msg;
	if(msg.Create(GetID(), 58, 0, 0))
		BroadcastRoomMsg(&msg, INCLUDE_SELF);

	for(int i = 0; i < pTeam->GetMemberAmount(); i++)
	{
		OBJID idMember = pTeam->GetMemberByIndex(i);
		if(idMember == GetID())
			continue;
		CUser* pMember = UserManager()->GetUser(idMember);
		if(pMember && pMember->IsAlive())
		{
			char szMsg[1024];
			__int64 i64Exp = pMember->AwardExpCrystal(nMemberPercent);
			if(i64Exp == 0)
			{
				sprintf(szMsg, "%s opened the Team Exp Ball. You stored no energy, so you gained no Exp.", GetName());
				pMember->SendSysMsg(szMsg);
			}
			else
			{
				sprintf(szMsg, "%s opened the Team Exp Ball. You stored some energy and gained %I64u Exp.", GetName(), i64Exp);
				pMember->SendSysMsg(szMsg);
				CMsgItem msgMember;
				if(msgMember.Create(pMember->GetID(), 58, 1, 0))
					pMember->BroadcastRoomMsg(&msgMember, INCLUDE_SELF);
			}
		}
	}
	EraseItem(idItem, true, true);
}

__int64 CUser::AwardExpCrystal(int nPercent)
{
	if((unsigned __int64)m_i64ExpOfferPart95 > 0)
	{
		__int64 i64Exp = (unsigned __int64)m_i64ExpOfferPart95 * nPercent / 100;
		AwardTeamXPExp(i64Exp, 0);
		m_i64ExpOfferPart95 = 0;
		return i64Exp;
	}
	return m_i64ExpOfferPart95;
}

float CUser::GetEnergyCostRate()
{
	CConfigData* pConfig = ConfigSet()->QueryConfig(1);
	if(!pConfig)
		return 0.0f;
	return pConfig->GetInt(CONFIGDATA_DATA1) / 100;
}

float CUser::GetEnergyRate2()
{
	CConfigData* pConfig = ConfigSet()->QueryConfig(1);
	if(!pConfig)
		return 0.0f;
	return pConfig->GetInt(CONFIGDATA_DATA2);
}

void CUser::SpendEnergyTimes(int nTimes)
{
	float fCost = GetEnergyCostRate() * nTimes;
	if((int)GetInfoWord14A() >= fCost)
		AddAttrib(_USERATTRIB_ENERGY, (__int64)(fCost * -1), SYNCHRO_TRUE);
}

bool CUser::IsEnergyEnough(int nTimes)
{
	float fEnergy = (int)GetInfoWord14A();
	if(GetEnergyCostRate() * nTimes <= fEnergy)
		return true;
	return false;
}

void CUser::RecoverEnergy()
{
	CConfigData* pConfig = ConfigSet()->QueryConfig(2);
	if(!pConfig)
		return;
	int nLimit1 = pConfig->GetInt(CONFIGDATA_DATA1), nAmount1 = pConfig->GetInt(CONFIGDATA_DATA2), nLimit2 = pConfig->GetInt(CONFIGDATA_DATA3);
	int nAmount2 = pConfig->GetInt(CONFIGDATA_DATA4), nAmount3 = pConfig->GetInt(CONFIGDATA_DATA5);

	int nRecover;
	if((int)GetInfoWord14A() <= nLimit1)
		nRecover = nAmount1;
	else if((int)GetInfoWord14A() > nLimit1 && (int)GetInfoWord14A() <= nLimit2)
		nRecover = nAmount2;
	else
		nRecover = nAmount3;

	DWORD dwFlag = GetPart99();
	SetPart99(0);
	if(dwFlag == 1 || dwFlag == 2)
		nRecover = nRecover / 2;
	else if(dwFlag == 3 || dwFlag == 4)
		return;

	IStatus* pStatus = QueryStatus(173);
	if(pStatus)
	{
		nRecover -= ::MulDiv(pStatus->GetPower() * nRecover, pStatus->GetPart3() + 1000, 100000);
		if(nRecover < 0)
			nRecover = 0;
	}

	if((int)GetInfoWord14A() + nRecover < 0)
		nRecover = -(int)GetInfoWord14A();
	else if((int)GetInfoWord14A() + nRecover > GetStatusMaxEnergy())
		nRecover = GetStatusMaxEnergy() - (int)GetInfoWord14A();
	AddAttrib(_USERATTRIB_ENERGY, nRecover, SYNCHRO_TRUE);
}

bool CUser::IsAtkable(IRole* pTarget, bool bSendHint, DWORD dwData)
{
	if (!pTarget)
		return false;

	if (!this->IsAlive())
	{
		if (bSendHint)
			this->SendSysMsg(STR_DIE_FORGIVE);
		return false;
	}

	if (!pTarget->IsAlive())
	{
		return false;
	}

	if (pTarget->IsMonsterTypeFlag() && (GetStatusMask() & 6) != 0)
		return false;
	if (pTarget->IsObjType(OBJ_MONSTER) && !QueryStatus(159))
		return true;

	if (!this->CheckRelation(pTarget))
	{
		if (bSendHint)
			this->SendSysMsg(STR_NOT_PK_MODE);
		return false;
	}

	if(GetID() == pTarget->GetID())
		return false;

	if(!pTarget->IsBeAtkable(dwData))
		return false;
	if(pTarget->QueryStatus(STATUS_HIDDEN))
		return false;

	if (this->QueryEudemonByID(pTarget->GetID()))
		return false;

	if (QueryStatus(159))
		return IsPkAllowed(pTarget);

	CUser* pTargetUser = pTarget->QueryOwnerUser();
	if (pTargetUser && (IsMate(pTargetUser) || ((GetStatusMask() & 6) != 0 && !GetMap()->IsPrisonMap()))
			&& !GetMap()->IsPkField() && !GetMap()->IsInRegionType(0x10, GetPosX(), GetPosY())
			&& !GetMap()->IsPkGameMap() && !GetMap()->IsInRegionType(0x20, GetPosX(), GetPosY())
			&& !IsPkAllowed(pTarget))
		return false;

	CNpc* pNpc;
	if(pTarget->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
	{
		if(pNpc->IsSynFlag() || pNpc->GetType() == 124 || pNpc->GetType() == _ROLE_CITY_GATE_NPC)
		{
			if(QueryStatus(164))
				return false;
			if(GetSynID() != ID_NONE && pNpc->GetSynID() != ID_NONE)
			{
				CSyndicate* pSyn = GetSyndicate();
				if(pSyn)
				{
					OBJID idSyn = ID_NONE;
					if(pNpc->IsSynFlag())
						idSyn = pNpc->GetSynID();
					else
					{
						CGameMap* pNpcMap = pNpc->GetMap();
						if(pNpcMap)
							idSyn = pNpcMap->GetSynID();
					}
					if(idSyn != ID_NONE && idSyn == pSyn->GetID())
						return false;
				}
			}
		}
	}

	CGameMap* pMap = this->GetMap();
	CGameMap* pTargetMap = pTarget->GetMap();
	CHECKF(pMap && pTargetMap);
	if (pMap->GetID() != pTargetMap->GetID())
		return false;

	if (pMap->GetID() == 10100
		|| (pTarget->IsObjType(OBJ_USER|OBJ_EUDEMON) && (pMap->IsPkDisable() || pMap->IsInRegionType(8, GetPosX(), GetPosY()))))
	{
		if (bSendHint)
			this->SendSysMsg(STR_PK_FORBIDDEN);
		return false;
	}
	if (QueryStatus(160) && GetMap() && GetMap()->IsPkGameMap() && pTarget->IsObjType(OBJ_USER|OBJ_EUDEMON))
		return false;

	if (pTargetUser)
	{
		if (pTargetMap->GetID() == 1000 || pTargetMap->GetID() == 2000 || pTargetMap->GetID() == 3000 || pTargetMap->GetID() == 2010)
		{
			if (pTargetUser->GetLev() <= 35)
			{
				if (this->GetPk() >= PKVALUE_BLACKNAME && pTargetUser->GetPk() < PKVALUE_REDNAME)
				{
					this->SendSysMsg("Attacking newbies angers gods and men!");
					if (!pTargetUser->IsEvil() && !pMap->IsDeadIsland() && !pMap->IsInRegionType(0x4000, GetPosX(), GetPosY()) && !QueryStatus(159)
							&& !pMap->IsPkGameMap() && !pMap->IsSynMap() && !QueryStatus(STATUS_CRIME))
						this->SetCrimeStatus(STATUS_CRIME, 30);
					this->GotoJail();
					return false;
				}
				if (this->GetLev() >= 36)
				{
					this->SendSysMsg("You may not attack newbies of level 35 or below.");
					return false;
				}
			}
			if (this->GetLev() <= 35)
			{
				this->SendSysMsg("No PK at level 35 or below.");
				return false;
			}
		}
		if (this->GetPk() >= 1000 && pTargetUser->GetPk() < PKVALUE_BLACKNAME && !pTargetUser->QueryStatus(STATUS_CRIME))
			return false;
	}

	return true;
}
bool CUser::Create(PROCESS_ID idProcess, SOCKET_ID idSocket, OBJID idUser, struct MK_USER_LOGIN_INFO* pInfo)
{
	CHECKF(CMapGroup::IsValidMapGroupProcessID(idProcess));
	m_idProcess	= idProcess;
	m_idSocket	= idSocket;

	m_nDir		= 0;
	m_nPose		= 0;
	m_nEmotin	= 0;

	CAnalystTimer	timer(ANALYST_USERLOGIN);
	RebuildVarData();

	if(!m_data.Create(idUser))
		return false;

	if(pInfo)
	{
		m_dwVipLevel	= ((DWORD*)pInfo)[3];
		SetAccProtectState(((DWORD*)pInfo)[4], true);
		m_dwIPAddress	= ((DWORD*)pInfo)[5];
	}

	m_pHungGame = new CHungGame;
	if(m_pHungGame)
		m_pHungGame->Create(m_idProcess, this);
	m_pBusiness = new CBusiness;
	if(m_pBusiness)
		m_pBusiness->Create(m_idProcess, this);
	m_pFlowerMgr = new CFlowerMgr;
	if(m_pFlowerMgr)
		m_pFlowerMgr->Create(m_idProcess, this);
	m_pBizPartner = new CBizPartner;
	if(m_pBizPartner)
		m_pBizPartner->Create(m_idProcess, this);

	m_data.m_Info.usMaxEnergy	= 100;
	m_data.m_Info.usEnergy		= 0;

	OBJID idMap = ID_NONE;
	if(m_data.m_Info.dwCheat_time != 0 && ::TimeGet(TIME_DAY) > m_data.m_Info.dwCheat_time)
	{
		idMap	= 8710;
		m_nPosX	= 81;
		m_nPosY	= 119;
		::MyLogSave("gmlog/cheater_prison", "Cheater %s[%d] sent to prison.", GetName(), GetID());
	}
	else if(m_pHungGame && m_pHungGame->IsAutoExercise())
	{
		CGameMap* pMap = MapManager()->GetGameMap(601);
		CHECKF(pMap);
		POINT pos;
		pMap->GetRebornMap(&idMap, &pos);
		idMap	= 601;
		m_nPosX	= pos.x;
		m_nPosY	= pos.y;
	}
	else if(CMerge::IsForceRenameName(GetName()))
	{
		idMap	= 8707;
		m_nPosX	= 53;
		m_nPosY	= 55;
	}
	else
	{
		m_nPosX		= this->m_data.m_Info.usRecordX;
		m_nPosY		= this->m_data.m_Info.usRecordY;
		idMap		= this->m_data.m_Info.idRecordmap;
	}

	m_pMap		= MapManager()->GetGameMap(idMap);
	if(!m_pMap || !m_pMap->IsStandEnable(m_nPosX, m_nPosY))
	{
		m_nPosX		= 159;
		m_nPosY		= 366;
		idMap		= DEFAULT_LOGIN_MAPID;
	}
	m_pMap		= MapManager()->GetGameMap(idMap);
	CHECKF(m_pMap);

	Init();

	m_pEudemonOfficial = new CEudemonOfficial;
	if(m_pEudemonOfficial)
		m_pEudemonOfficial->Create(this);

	IDatabase* pDb = Database();
	CAutoPtr<IRecordset> pRes(g_pMemDb->GetRecordset(GetID(), 18));
	m_pStatistic = CStatistic::CreateNew();
	IF_NOT(m_pStatistic && m_pStatistic->Create(m_idProcess, this, pRes))
		return false;
	if(!CreateAllFriend(pDb))
		return false;
	if(!CreateAllTutor(pDb))
		return false;
	if(!CreateEnemy())
		return false;
	if(!CreateAllItem(pDb))
		return false;
	if(!CreateSynAttr())
		return false;
	if(!CreateEudemonPackage(pDb))
		return false;
	if(!CreateEudBroodPack())
		return false;
	if(!CreateHatchBatchPackage())
		return false;
	if (!CreateWeaponSkill(pDb))
		return false;
	if(!CreateMagic())
		return false;
	if(!CreateSkill())
		return false;
	if(!CreateUserStorage())
		return false;
	if(!CreateLostItemStorage())
		return false;
	if(!CreateEudStorageSet())
		return false;
	if (!m_setStatus)
		return false;
	LoadPasswordCard();

	m_pContactPerson = new CContactPerson;
	if(m_pContactPerson)
		m_pContactPerson->Create(this, pDb);
	if(!m_pFamilyAttr || !m_pFamilyAttr->Create())
		return false;

	UpdateEquipmentExp_Init();

	if(!CreateTaskDetail())
		return false;

	SetStatus(STATUS_NORMAL);
	m_data.SetLastLogin();
	m_dwFatigueStart		= ::TimeGet(TIME_SECOND);
	m_nFatigueOfflineAdd	= (m_dwFatigueStart - m_data.m_Info.dwLast_logout) / 60;

	if (this->GetLife() <= 0)
		this->AddAttrib(_USERATTRIB_LIFE, 1, SYNCHRO_TRUE);

	m_pLevExpData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev());
	CHECKF(m_pLevExpData);

	m_pSynHireAndDismiss = new CSynHireAndDismiss;
	if(m_pSynHireAndDismiss)
		m_pSynHireAndDismiss->Create(m_idProcess, this);

	if(GetSex() == SEX_WOMAN)
	{
		CSynAttr* pSyn = QuerySynAttr();
		CUserData* pData = QueryUserData();
		if(pSyn && pData)
		{
			if(pData->m_Info.dwFlower != pSyn->GetRedFlower())
				pSyn->SetRedFlower(pData->m_Info.dwFlower);
			if(pData->m_Info.dwFlower_w != pSyn->GetWhiteFlower())
				pSyn->SetWhiteFlower(pData->m_Info.dwFlower_w);
		}
	}

	IF_NOT(CreateShortcutKey())
		{}

	m_pControlCenter = new CControlCenter;
	if(!m_pControlCenter || !m_pControlCenter->Create(this))
		return false;
	m_pIpLog = new CIpLog;
	if(!m_pIpLog || !m_pIpLog->Create(this))
		return false;
	m_pSuspicion = new CSuspicion;
	if(!m_pSuspicion || !m_pSuspicion->Create(this))
		return false;

	LoadMainUser();
	LoadSubUser();
	LoadDelSubUser();
	SubUserLogin();
	return true;
}

void CUser::CreateOK()
{
	if(m_dwPart101 & 0x01)
	{
		LOGERROR("CreateOK already execute, user_id[%u].", GetID());
		return;
	}
	m_dwPart101 |= 0x01;

	MapGroup(m_idProcess)->QueryIntraMsg()->UserCreated(GetID());
	ProcessEquipUnlock(true);
	CheckBusiness();
	CMsgAction msg;
	if(msg.Create(GetID(), 0, 0, 0, 149, 0))
		SendMsg(&msg);
	ProcessTutorBetrayal();
	if(m_dwPart101 & 0x10)
		UserManager()->KickOutSocket(m_idSocket, "offline cheater.");
	SendBusinessFirstLogin();
	UpdateEvocatorLev(false, false);
	::MyLogSave("syslog/track_login", "4 User::CreateOK User:%s idSocket:%u idAccount:%u", GetName(), m_idSocket, m_data.m_Info.idAccount);
}

#undef	SAFE_RELEASEBYOWNER
#define	SAFE_RELEASEBYOWNER(ptr) { if(ptr){ try{ ptr->ReleaseByOwner(); }catch(...){ LOGERROR("CATCH: *** SAFE_RELEASE() crash! ***\n"); } ptr = 0; } }

bool CUser::Init			()
{
	m_tFight.SetInterval(this->GetIntervalAtkRate());
	m_tFight.Update();

	m_tXp.SetInterval(30);
	m_tXp.Update();

	m_tSlowHealLife.SetInterval(SLOWHEALLIFE_MS);
	m_tSlowHealLife.Update();

	m_tSlowHealMana.SetInterval(SLOWHEALLIFE_MS);
	m_tSlowHealMana.Update();

	m_tSlowHealSoul.SetInterval(SLOWHEALLIFE_MS);
	m_tSlowHealSoul.Update();

	m_tAutoHealLife.SetInterval(AUTOHEALLIFE_TIME);
	m_tAutoHealLife.Update();

	m_tEquipmentDurability.SetInterval(DURABILITY_DEC_TIME);
	m_tEquipmentDurability.Update();

	m_tPK.SetInterval(120);
	m_tPK.Update();

	m_tTeam.SetInterval(TIME_TEAMPRC);
	m_tTeam.Update();

	m_tCheckEquipDurability.SetInterval(300);	m_tCheckEquipDurability.Update();
	m_tBlessLight.SetInterval(60);				m_tBlessLight.Update();
	m_tPart114.SetInterval(900);					m_tPart114.Update();
	m_tTutorPart115.SetInterval(5);				m_tTutorPart115.Update();
	m_tPart116.SetInterval(180);					m_tPart116.Update();
	m_tTutorPart117.SetInterval(300);				m_tTutorPart117.Update();

	SAFE_DELETE(m_pBattleSystem);
	SAFE_RELEASEBYOWNER(m_pMagic);
	SAFE_RELEASE(m_pSkill);
	SAFE_RELEASEBYOWNER(m_pSyn);
	SAFE_RELEASE(m_setStatus);
	SAFE_RELEASE(m_pFamilyAttr);

	m_pBattleSystem	= new CBattleSystem(this->m_idProcess, this);
	ASSERT(m_pBattleSystem);
	m_pMagic = CMagic::CreateNew(m_idProcess, this->QueryRole());
	ASSERT(m_pMagic);
	m_pSkill = new CSkill(m_idProcess, this);
	ASSERT(m_pSkill);
	m_pSyn	= CSynAttr::CreateNew(m_idProcess, this);
	ASSERT(m_pSyn);
	m_setStatus	= CStatusSet::CreateNew(true);
	ASSERT(m_setStatus);
	m_pFamilyAttr = CFamilyAttr::CreateNew(m_idProcess, this);
	ASSERT(m_pFamilyAttr);
	DEBUG_TRY
	if(m_nStep == STEP_LOGIN)
		if(this->IsStudentFull())
			Announce()->DeleteAnnounceByUserID(this->GetID(),true);
		else
		{
			CAutoPtr<IRecordset> pRes(g_pMemDb->GetRecordset(this->GetID(), 1));
            Announce()->Create(pRes, this->GetID());
		}
	DEBUG_CATCH("Announce()->Create(Database(),this->GetID()) ERROR!");

	m_pTicker->Create(this, m_idProcess);
	m_tPractise.SetInterval(30);	m_tPractise.Update();
	m_nXpMagicType	= 0;
	m_nBattleLevXpBonus	= 0;
	return true;
}

void CUser::OnLogin()
{
	if(m_pIpLog)
		m_pIpLog->OnLogin(m_dwIPAddress);
	StartBittenTimer();
	CastleMgr()->OnUserLogin(this);
	CounterMgr()->UserEnter(GetLev());
	MapGroup(m_idProcess)->GetDonationSortMgr()->OnUserLogin(this);
	SendFriendRecord();
	ResetDailyData();
	SuspicionMgr()->OnUserLogin(this);
}

void CUser::ResetDailyData()
{
	DWORD dwNow = ::TimeGet(TIME_MINUTE);
	int nHour = (dwNow / 100) % 100;
	int nToday = ((dwNow / 100000000) * 100 + (dwNow / 1000000) % 100) * 100 + (dwNow / 10000) % 100;
	time_t tLogout = m_data.m_Info.dwLast_logout;
	tm* pTm = localtime(&tLogout);
	int nLogoutDay = ((pTm->tm_year % 100) * 100 + pTm->tm_mon + 1) * 100 + pTm->tm_mday;
	if(nLogoutDay == nToday)
		return;

	m_data.SetTodoList1(0, false);
	m_data.SetTodoListMask1(0, false);
	m_data.SetTodoListHex1(0, false);
	int nCoach = 0;
	if(GetLev() >= 100)
		nCoach = 100;
	nCoach += GetVipExpPercent();
	nCoach += MapGroup(m_idProcess)->GetDonationSortMgr()->GetNobilityBonus(this);
	m_data.SetCoach(nCoach, false);

	CSyndicate* pSyn = GetSyndicate();
	if(pSyn && pSyn->GetInt(SYNDATA_COACH_DATE) / 100 != nToday)
	{
		pSyn->ClearCoaches(true);
		pSyn->SetInt(SYNDATA_COACH_DATE, nToday * 100 + nHour);
	}
}

void CUser::SaveMoneyInfo()
{
	m_data.SaveInfo();
	m_dwPart101 &= ~0x02;
}

void CUser::SaveInfo			()
{
	m_data.SaveInfo();
	SaveItemInfo();
	SaveAllWeaponSkillInfo();
	if(m_pMagic)
		m_pMagic->SaveInfo();
	if(m_pSkill)
		m_pSkill->SaveInfo();
	if(m_pSyn)
		m_pSyn->SaveInfo();
	if(m_pFreeUnionMagicSet)
	{
		for(CFreeUnionMagicSet::Iterator it = m_pFreeUnionMagicSet->NewEnum(); it.Next(); )
			it->Update();
	}
	if(m_pFamilyAttr)
		m_pFamilyAttr->SaveInfo();
	if(m_pStatistic)
		m_pStatistic->SaveInfo();

	if (m_pTutor && m_pTutor->GetInfo()->dwBetrayalFlag == 0 && GetLev() >= _MIN_GIVEEXP_LEV)
	{
		CTutorexpData* pData = TutorexpManager()->QueryTutorexp(m_pTutor->GetTutorID());
		if(pData)
			pData->Update();
	}
}

bool CUser::SaveAllWeaponSkillInfo()
{
	for(int i = 0; i < m_pUserWeaponSkillSet->GetAmount(); i++)
	{
		CUserWeaponSkill* pData = m_pUserWeaponSkillSet->GetObjByIndex(i);
		if(pData)
			pData->SaveInfo();
	}
	return true;
}

bool CUser::SendMsg(CNetMsg* pMsg)
{
	return MapGroup(PID)->QueryIntraMsg()->SendClientMsg(m_idSocket, pMsg);
}

void CUser::BroadcastRoomMsg(CNetMsg* pMsg, bool bSendSelf )
{
	CRole::BroadcastRoomMsg(pMsg, bSendSelf);
}

void CUser::BroadcastRoomMsg(LPCTSTR szMsg, bool bSendSelf )
{
	CMsgTalk	msg;
	if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xff0000, _TXTATR_SYSTEM))
		this->BroadcastRoomMsg(&msg, bSendSelf);
}

void CUser::BroadcastMapMsg(CNetMsg* pMsg, bool bSendSelf )
{
	CMapPtr pMap = this->GetMap();
	if(pMap)
		UserManager()->BroadcastMapMsg(pMap->GetID(), pMsg, bSendSelf?NULL:this);
}

void CUser::BroadcastMapMsg(LPCTSTR szMsg, bool bSendSelf )
{
	CMsgTalk	msg;
	if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xff0000, _TXTATR_SYSTEM))
		this->BroadcastMapMsg(&msg, bSendSelf);
}

void CUser::BroadcastMapMsg(USHORT unAttribute, LPCTSTR szMsg, bool bSendSelf)
{
	CMsgTalk	msg;
	if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xff0000, unAttribute))
		this->BroadcastMapMsg(&msg, bSendSelf);
}

bool CUser::SendSysMsg(const char* fmt, ...)
{
	MSGBUF	szMsg;
    vsprintf( szMsg, fmt, (char*) ((&fmt)+1) );

	CMsgTalk msg;
	if (msg.Create(SYSTEM_NAME, GetName(), szMsg, NULL, 0xff0000, _TXTATR_SYSTEM))
		return this->SendMsg(&msg);

	return false;
}

bool CUser::SendSysMsg(int nChannel, const char* fmt, ...)
{
	MSGBUF	szMsg;
    vsprintf( szMsg, fmt, (char*) ((&fmt)+1) );

	CMsgTalk msg;
	if (msg.Create(SYSTEM_NAME, GetName(), szMsg, NULL, 0x00ffff00, nChannel))
		return this->SendMsg(&msg);

	return false;
}

bool CUser::SendMessageBox(const char* fmt, ...)
{
	MSGBUF	szMsg;
    vsprintf( szMsg, fmt, (char*) ((&fmt)+1) );

	CMsgTalk msg;
	if (msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xffffff, _TXTATR_MESSAGEBOX))
		return this->SendMsg(&msg);

	return true;
}

bool CUser::SendDataArray(int nType, int nSize, long* lData)
{
	CMsgDataArray	msg;
	IF_OK(msg.Create(nType, nSize, lData))
		this->SendMsg(&msg);
	return true;
}

bool CUser::TeamMemberChangeMap(int nPosX, int nPosY)
{
	CHECKF(this->IsTeamXpMember());

	int nX[9]={0,1,-1,1,0,1,-1,-1,0};
	int nY[9]={0,1,-1,0,1,-1,1,0,-1};
	for (int i=0; i<9; i++)
	{
		POINT posTest;
		posTest.x = nPosX + nX[i];
		posTest.y = nPosY + nY[i];

		OBJID	idMap = ID_NONE;
		POINT	posTarget = {0, 0};
		if (GetMap()->GetPassageMap(&idMap, &posTarget, posTest, NULL))
		{
			if(FlyMap(idMap, posTarget.x, posTarget.y) != FLYMAP_ERROR)
				return true;
			else
				break;
		}
	}

	FlyMap(DEFAULT_LOGIN_MAPID, 159, 366);
	UserManager()->KickOutSocket(m_idSocket, "No portal!");
	return false;
}

bool CUser::ChangeMap()
{
	POINT	pos;
	pos.x	= GetPosX();
	pos.y	= GetPosY();

	int nX[9]={0,1,-1,1,0,1,-1,-1,0};
	int nY[9]={0,1,-1,0,1,-1,1,0,-1};
	for (int i=0; i<9; i++)
	{
		POINT posTest = pos;
		posTest.x += nX[i];
		posTest.y += nY[i];

		OBJID	idMap = ID_NONE;
		POINT	posTarget = {0, 0};
		OBJID	idControl = ID_NONE;
		if (GetMap()->GetPassageMap(&idMap, &posTarget, posTest, &idControl))
		{
			DWORD setCount[3];
			if(idControl != ID_NONE && !CounterMgr()->IsOpen(idControl, true, setCount))
			{
				long lData[4] = { idControl, setCount[0], setCount[1], setCount[2] };
				CMsgDataArray msg;
				IF_OK(msg.Create(_DATAARRAY_PortalControlData, 4, lData))
					SendMsg(&msg);
				return false;
			}

			CMsgName msgAble;
			IF_OK(msgAble.CreateHead(NAMEACT_CHG_MAP_ABLE, 0))
				SendMsg(&msgAble);
			if(FlyMap(idMap, posTarget.x, posTarget.y) != FLYMAP_ERROR)
				return true;
			else
				break;
		}
	}

	FlyMap(DEFAULT_LOGIN_MAPID, 159, 366);
	UserManager()->KickOutSocket(m_idSocket, "No portal!");
	return false;
}

OBJID CUser::GetMapID()
{
	if(m_pMap)
		return m_pMap->GetID();
	return ID_NONE;
}

OBJID CUser::GetRecordMapID()
{
	return m_data.GetRecordMap();
}

int CUser::GetRecordPosX()	{ return m_data.m_Info.usRecordX; }
int CUser::GetRecordPosY()	{ return m_data.m_Info.usRecordY; }

void CUser::GotoJail(void)
{
	CGameMap* pMap = MapManager()->QueryMap(MAP_PRISON);
	IF_OK (pMap)
	{
		char szMsg[1024] = "";
		sprintf(szMsg, STR_GOTO_JAIL, this->GetName());
		UserManager()->BroadcastMsg(szMsg);

		this->QuitTeam();

		POINT pos = pMap->GetPortal();
		this->FlyMap(MAP_PRISON, pos.x, pos.y);

		{
			OBJID	idRebornMap = ID_NONE;
			POINT	pos;
			IF_OK(GetMap()->GetRebornMap(&idRebornMap, &pos))
				this->SetRecordPos(idRebornMap, pos.x, pos.y);
		}
	}
}

int CUser::FlyMap(OBJID idMap, int nPosX, int nPosY)
{
	if(m_pMap == NULL)
	{
		LOGWARNING("A player jumps between maps repeatedly.");
		return FLYMAP_ERROR;
	}
	if(m_pBooth)
		return FLYMAP_NORMAL;

	DEBUG_TRY
	if(m_pMap && idMap != ID_NONE && idMap != GetMapID())
	{
		ClrOwnTrap(0);
		for(int i = 0; i < QueryEudemonPackage()->Size(); i++)
		{
			CEudemon* pEudemon = QueryEudemonPackage()->QueryEudemonByIndex(i);
			if(pEudemon && pEudemon->IsAlive() && pEudemon->IsPart12())
				pEudemon->ClrOwnTrap(0);
		}
		MgcFieldMgr()->DelFieldByUser(this, 1, NULL);
		CGameMap* pNewMap = MapManager()->GetGameMap(idMap);
		if(pNewMap && m_pMap->IsSynMap() && !pNewMap->IsSynMap())
			SetPkMode(1);
	}
	DEBUG_CATCH("CUser::FlyMap RemoveDomain")

	if (idMap == ID_NONE)
		idMap = this->GetMapID();

	PROCESS_ID idProcess = MapManager()->GetProcessID(idMap);
	if(!CMapGroup::IsValidMapGroupProcessID(idProcess) || idProcess == m_idProcess)
	{
		bool bPkGame = m_pMap->IsPkGameMap();
		CGameMap* pNewMap = MapManager()->GetGameMap(idMap);
		if(!pNewMap || !pNewMap->IsValidPoint(nPosX, nPosY))
		{
			LOGMSG("FLY map[%u]: illegal coordinates [%u][%u]!", idMap, nPosX, nPosY);
			return FLYMAP_ERROR;
		}

		DEBUG_TRY
		LeaveMap();
		m_pMap		= pNewMap;
		m_nPosX		= nPosX;
		m_nPosY		= nPosY;

		CMsgAction	msg;
		if(msg.Create(GetID(), nPosX, nPosY, GetDir(), actionFlyMap, pNewMap->GetDocID()))
			SendMsg(&msg);

		EnterMap();
		DEBUG_CATCH("FlyMap")

		DEBUG_TRY
		for(int i = 0; i < QueryEudemonPackage()->Size(); i++)
		{
			CEudemon* pEudemon = QueryEudemonPackage()->QueryEudemonByIndex(i);
			if(pEudemon)
			{
				pEudemon->ClrAttackTarget();
				pEudemon->SetPos(idMap, nPosX, nPosY);
			}
		}
		DEBUG_CATCH("Eudemon FlyMap")

		DEBUG_TRY
		if(GetTeam())
			GetTeam()->UpdateLeaderDistance(this);
		DEBUG_CATCH("CUser Flymap: team member move")

		if(bPkGame && !pNewMap->IsPkGameMap())
			ProcessPkGame();
		return FLYMAP_NORMAL;
	}
	else
	{
		ChangeMapGroup(idProcess, idMap, nPosX, nPosY);
		return FLYMAP_MAPGROUP;
	}
}

void CUser::OnTimer(time_t tCurr, int* pTimerState)
{
	CAnalystTimer	timer(ANALYST_USER_ONTIMER);
	const MK_ONTIMER_INFO* pTimer = (const MK_ONTIMER_INFO*)pTimerState;
	if(m_pMap == NULL)
		return;

#ifndef _DEBUG
	DEBUG_TRY
	m_pTicker->OnTimer();
	DEBUG_CATCH("@m_dwServerTickCount@")
#endif

	DEBUG_TRY
	ProcessAutoAttack();
	DEBUG_CATCH("CUser ProcAttack_Hand2Hand carsh")

	DEBUG_TRY
	if (QueryMagic())
		QueryMagic()->OnTimer(tCurr);
	DEBUG_CATCH("CUser magic timer crash.")

	if(m_dwPart101 & 0x02)
		SaveMoneyInfo();

	if(IsAlive() && GetMap()->IsWingEnable() && m_bNewTrain && (int)(::TimeGet() - m_dwNewTrainStamp) >= 6000)
		NewTrainMgr()->Enter(this);
	if(m_bNewTraining && m_tNewTrain.ToNextTime())
	{
		if(CMagic* pMagic = QueryMagic())
			pMagic->AwardExp(m_idNewTrainMagicType, 0, 1);
		int nAmount = GetEudemonAmount();
		for(int i = 0; i < nAmount; i++)
		{
			CEudemon* pEudemon = QueryEudemonByIndex(i);
			if(pEudemon && pEudemon->m_bPart29 && pEudemon->m_bPart12 && pEudemon->IsAlive() && pEudemon->QueryMagic())
				pEudemon->QueryMagic()->AwardExp(pEudemon->m_dwPart30, 0, 1);
		}
	}

	DWORD dwMinute = ::TimeGet(TIME_MINUTE);
	int nYear = dwMinute / 100000000;	int nMonth = (dwMinute / 1000000) % 100;	int nDay = (dwMinute / 10000) % 100;	int nHour = (dwMinute / 100) % 100;
	if(pTimer && pTimer->bNewMinute && pTimer->nHour == 0 && pTimer->nMinute == 0)
	{
		SendVisShopItemUse();
		m_data.SetTodoList1(0, false);
		m_data.SetTodoListMask1(0, false);
		m_data.SetTodoListHex1(0, false);
		CMsgUserAttrib	msgTodoList;
		IF_OK(msgTodoList.Create(GetID(), _USERATTRIB_TODOLISTMASK1, 0))
		{
			BOOL bAppend = msgTodoList.Append(_USERATTRIB_TODO_LIST1, 0);	if(bAppend & msgTodoList.Append(_USERATTRIB_TODO_HEX1, 0))
				SendMsg(&msgTodoList);
		}
		m_data.SetCoach(0, false);
		int nCoach = 0;
		if(GetLev() >= 100)
			nCoach = 100;
		int nNobility = MapGroup(m_idProcess)->GetDonationSortMgr()->GetNobilityBonus(this);
		m_data.SetCoach(nCoach + GetVipExpPercent() + nNobility, false);
		SendTaskDataAttrib(_USERATTRIB_COACH, 1);
		CMsgPlayer	msgPlayer;
		IF_OK(msgPlayer.Create(this))
			BroadcastRoomMsg(&msgPlayer, true);
		CSyndicate* pSyn = GetSyndicate();
		int nToday = (nYear * 100 + nMonth) * 100 + nDay;
		if(pSyn && pSyn->GetInt(SYNDATA_COACH_DATE) / 100 != nToday)
		{
			pSyn->ClearCoaches(true);
			pSyn->SetInt(SYNDATA_COACH_DATE, nToday * 100 + nHour);
		}
		ProcessEquipUnlock(true);
		if(CheckBusiness())
			SendMessageBox("You have passed the review and are now an official merchant account.");
	}
	if(pTimer && pTimer->bNewMinute && pTimer->nHour == 23 && pTimer->nMinute == 50)
	{
		if(GetCoach() / 100 >= 1)
		{
			CMsgName	msgCoach;
			IF_OK(msgCoach.CreateHead(NAMEACT_GET_INTERVAL_SEC_TO_ZERO, 10*60))
				SendMsg(&msgCoach);
		}
	}
	if(m_tPart107.ToNextTime() && GetCoachTime() > 0 && IsAlive())
	{
		int nCoachTime = GetCoachTime() < 20 ? GetCoachTime() : 20;
		int nRest = GetCoachTime() - nCoachTime;
		SetCoachTime(nRest, false);
		if(nRest <= 0)
			SendSysMsg("You have fully absorbed the teaching Exp.");
		MK_UPLEV_INFO	infoUplev;
		if(CalcExpPointAdjust(nCoachTime*10, &infoUplev, true))
			ApplyUplevInfo(&infoUplev);
	}

	DEBUG_TRY
	for(int i = QueryStatusSet()->GetAmount()-1; i >= 0; i--)
	{
		IStatus* pStatus = QueryStatusSet()->GetObjByIndex(i);
		if(pStatus)
		{
			pStatus->OnTimer(tCurr);
			if (!pStatus->IsValid())
			{
				OBJID idStatus = pStatus->GetID();
				if(idStatus == 184 && GetMap() && GetMap()->IsInRegionType(0x80, GetPosX(), GetPosY()))
				{
					AttachStatus(184, 0, 300, 0, 0, 0, 1);
					continue;
				}
				QueryStatusSet()->DelObj(idStatus);

				if (idStatus == STATUS_XPFULL)
				{
					CalcSupermanKills();
					CalcFightRate();
				}
				else if(idStatus == 166 && !(GetMap()->GetType() & 0x40000000) && !QueryStatus(157) && IsAlive())
				{
					OBJID idMap = m_idGodTranslateMap;	int nPosX = m_nGodTranslateX;	int nPosY = m_nGodTranslateY;
					if(idMap == ID_NONE)
					{
						MK_DATAINTERIM_DATA* pData = DataInterim()->Get(GetID(), 1);
						if(!pData)
							continue;
						idMap = pData->dwData0;	nPosX = pData->dwData1;	nPosY = pData->dwData2;
						DataInterim()->Del(GetID(), 1);
						if(idMap == ID_NONE)
							continue;
					}
					int nRet = FlyMap(idMap, nPosX, nPosY);
					CMsgName	msgGodTranslate;
					IF_OK(msgGodTranslate.CreateHead(NAMEACT_GODTRANSLATE_FLYBACK, nRet))
						SendMsg(&msgGodTranslate);
				}
			}
		}
	}
	DEBUG_CATCH("CUser status timer crash.")

	DEBUG_TRY
	if (m_pTransformation)
	{
		if(!QueryStatus(STATUS_XPFULL))
			AbortTransform();
		else if(m_tTransformation.TimeOver())
			AbortTransform();
	}
	DEBUG_CATCH("CUser Transformation crash.")

	DEBUG_TRY
	if(!m_bStand && m_tStand.TimeOver(KEEP_STAND_MS) && IsAlive())
	{
		StandTurnon();
	}
	DEBUG_CATCH("Stand crash.")

	if(!m_tSecondGate.ToNextTime(1000))
		return;
	if(m_tClientCheck.TimeOver())
		SendCheatProbe();
	if(m_tProbeReply.TimeOver())
		::MyLogSave("gmlog/cheater", "CODE check not reply | %s[%d].", GetName(), GetID());
	if(m_tAuthCheck.TimeOver())
		AskAuthCode();
	if(m_tAuthAnswer.TimeOver())
	{
		if(m_ucAuthCheck)
			::MyLogSave("gmlog/cheater", "Cheater found: %s[%u]. Auth code timeout.", GetName(), GetID());
		m_ucAuthCheck = 0;
	}
	if(m_tKick.TimeOver())
		UserManager()->KickOutSocket(m_idSocket, "cheater");

	DEBUG_TRY
	DEADLOOP_CHECK(PID, "UpdateEquipmentExp")
	UpdateEquipmentExp();
	DEBUG_CATCH("CUser UpdateEquipmentExp crash");

	DEBUG_TRY
	if(this->GetSyndicate())
	{
		if(!m_tTimeOnline.IsActive())
			m_tTimeOnline.Startup(SYNMEM_TIMEONLINE_INTERVAL);

		if(this->m_tTimeOnline.ToNextTime(SYNMEM_TIMEONLINE_INTERVAL))
		{
			this->QuerySynAttr()->IncTimeOnline(SYNMEM_TIMEONLINE_INTERVAL/60);
		}
	}
	DEBUG_CATCH("this->QuerySynAttr()->IncTimeOnline(TIMEONLINE_INTERVAL_DETECT/60); //10 more minutes online");

	DEBUG_TRY
	if (m_tXp.ToNextTime())
		this->ProcXpVal();
	DEBUG_CATCH("CUser ProcXpVal crash")

	DEBUG_TRY
	if (m_tSlowHealLife.ToNextTime() && m_setSlowHealUp2Life.Size() > 0)
		this->ProcSlowHealLifeUp();
	DEBUG_CATCH("CUser ProcSlowHealLifeUp crash")

	DEBUG_TRY
	if (m_tSlowHealMana.ToNextTime() && m_setSlowHealUp2Mana.Size() > 0)
		this->ProcSlowHealManaUp();
	DEBUG_CATCH("CUser ProcSlowHealManaUp crash")

	DEBUG_TRY
	if (m_tSlowHealSoul.ToNextTime() && m_setSlowHealUp2Soul.Size() > 0)
		this->ProcSlowHealSoulUp();
	DEBUG_CATCH("CUser ProcSlowHealSoulUp crash")

	DEBUG_TRY
	if(IsAlive())
	{
		if(QueryStatus(STATUS_PELT))
		{
			if (m_tEnergy.ToNextTime(DEL_ENERGY_PELT_SECS))
			{
				if ((int)this->GetInfoWord14A() < DEL_ENERGY_PELT)
					DetachStatus(STATUS_PELT);
				else
					AddAttrib(_USERATTRIB_ENERGY, -1*DEL_ENERGY_PELT, SYNCHRO_TRUE);
			}
		}
		else if((int)GetInfoWord14A() < GetStatusMaxEnergy())
		{
			if (m_tEnergy.ToNextTime(ADD_ENERGY_STAND_SECS))
				RecoverEnergy();
		}
	}
	DEBUG_CATCH("CUser ENERGY timer crash.")

	DEBUG_TRY
	if(m_tCheckEquipDurability.ToNextTime())
		CheckEquipDurability();
	DEBUG_CATCH("CUser check equip dur crash.")

	DEBUG_TRY
	if (m_tPK.ToNextTime())
		this->ProcessPkTimer();
	DEBUG_CATCH("CUser pk timer crash.")

	DEBUG_TRY
	if (m_tMine.IsActive() && m_tMine.ToNextTime())
	{
		this->ProcessMineTimer();
		ResetEnergyInc();
	}
	DEBUG_CATCH("CUser mine timer crash.")

	DEBUG_TRY
	if (this->GetTeam() && m_tTeam.ToNextTime())
		this->ProcessTeamTimer();
	DEBUG_CATCH("CUser team timer crash.")

	DEBUG_TRY
	if(m_tCallPet.IsActive() && m_tCallPet.TimeOver())
	{
		KillCallPet();
	}
	DEBUG_CATCH("CUser CallPet crash.")

	DEBUG_TRY
	if(m_pMount)
	{
		if(!m_tMount.IsActive())
			m_tMount.Startup(MOUNT_ADD_INTIMACY_SECS);
		else if(m_tMount.ToNextTime())
		{
			if(m_pMount->GetInt(ITEMDATA_INTIMACY) < MAX_INTIMACY)
			{
				m_pMount->SetInt(ITEMDATA_INTIMACY, m_pMount->GetInt(ITEMDATA_INTIMACY) + 1, UPDATE_TRUE);
				this->SendSysMsg(STR_INC_MOUNT_INTIMACY);

				CMsgItemInfo	msg;
				if (msg.Create(m_pMount, ITEMINFO_UPDATE))
					SendMsg(&msg);
			}
		}
	}
	DEBUG_CATCH("CUser CallPet crash.")

	DEBUG_TRY
	if(m_pSprite)
	{
		if (!m_tSprite.IsActive())
			m_tSprite.Startup(SPRITE_ADD_EXP_SECS);
		else if (m_tSprite.ToNextTime())
		{
			if (m_pSprite->AwardExp(SPRITE_ADD_EXP, this->GetLuck()) > 0)
			{
				CMsgItemInfo	msg;
				if (msg.Create(m_pSprite, ITEMINFO_UPDATE))
					SendMsg(&msg);
			}
		}
	}
	DEBUG_CATCH("CUser Sprite crash.")

	if(m_tBlessLight.ToNextTime())
	{
		IStatus* pStatus = QueryStatus(152);
		if(pStatus)
		{
			StatusInfoStruct	info;
			pStatus->GetInfo(&info);
			if(info.nSecs <= 60)
			{
				CMsgAction	msg;
				if(msg.CreateWithTime(GetID(), GetPosX(), GetPosY(), GetDir(), actionGodBlessTime, info.nSecs, m_data.m_Info.dwGod_status % 100000000))
					SendMsg(&msg);
			}
		}
	}

	DEBUG_TRY
	CTeam* pTeam = GetTeam();
	if(pTeam)
		pTeam->OnTimerTeamXP(GetID());
	DEBUG_CATCH("ITeam ProcTeamXpVal crash")

	DEBUG_TRY
	if (this->GetSynID() != ID_NONE)
	{
		if (!m_tIncRepute.IsActive())
			m_tIncRepute.Startup(SYNREPUTE_SECS);
		else if (m_tIncRepute.ToNextTime())
		{
			CSyndicate* pSyn = this->GetSyndicate();
			if (pSyn)
			{
				if(this->GetSynRank()>100)
				{
					pSyn->AddData(SYNDATA_REPUTE, SYNREPUTE_VAL_PEREACH, false, false);
				}
			}
		}
	}
	DEBUG_CATCH("Auto inc syndicate repute crash.");

	DEBUG_TRY
	if (!m_tIncPotential.IsActive())
		m_tIncPotential.Startup(INC_POTENTIAL_SECS);
	else if (m_tIncPotential.ToNextTime())
	{
		this->AddAttrib(_USERATTRIB_POTENTIAL, INC_POTENTIAL_NUM, SYNCHRO_TRUE);
	}
	DEBUG_CATCH("Inc potential crash.");

	DEBUG_TRY
	if (IsAlive() && m_data.GetMaxLifePercent() < 1000)
	{
		if (!m_tAutoHealMaxLife.IsActive())
			m_tAutoHealMaxLife.Startup(AUTOHEAL_MAXLIFE_TIME);
		else if (m_tAutoHealMaxLife.ToNextTime())
		{
			int nMaxLifePercent = m_data.GetMaxLifePercent();
			if (nMaxLifePercent >= 500)
				nMaxLifePercent += AUTOHEAL_MAXLIFE_FLESH_WOUND;
			else
				nMaxLifePercent += AUTOHEAL_MAXLIFE_GBH;
			SetAttrib(_USERATTRIB_MAXLIFEPERCENT, nMaxLifePercent, SYNCHRO_TRUE);
			if (nMaxLifePercent >= 1000)
				m_tAutoHealMaxLife.Clear();
		}
	}
	DEBUG_CATCH("Auto heal max life crash.");

	DEBUG_TRY
	if (m_tAutoReborn.IsActive() && m_tAutoReborn.IsTimeOut())
	{
		m_tAutoReborn.Clear();
		if (!IsAlive())
		{
			CItem* pItem = this->GetItemByType(GHOST_GEM_REBORN);
			if (pItem && pItem->GetInt(ITEMDATA_AMOUNT) != 0)
			{
				this->SendSysMsg(STR_AUTO_USE_REBORN, pItem->GetStr(ITEMDATA_NAME));
				this->EraseItem(pItem->GetID(), true, true);
				this->Reborn(false, false, false);
			}
		}
	}
	DEBUG_CATCH("Auto use reborn gem crash")

	if(TestEffect(38) && m_tStatusPart118.ToNextTime())
		ClsStatus(45, true);
	if(m_bLogoutPart97)
		ProcessLogoutTimer();

	DEBUG_TRY
	CTeam* pTeam = GetTeam();
	if(pTeam && pTeam->GetLeader() == GetID())
		pTeam->OnTimer(this);
	DEBUG_CATCH("User::Team::OnTimer")

	if(m_tPractise.ToNextTime())
	{
		CGameMap* pMap = GetMap();
		if(QueryStatus(152) && pMap && !(pMap->GetType() & 0x8000) && !pMap->IsInRegionType(0x2000, GetPosX(), GetPosY()) && pMap->IsWingEnable() && GetMapID() != 601)
		{
			m_nPractisePoint += 5;
			if(m_nPractisePoint % 10 == 0)
			{
				CMsgAction	msgExpAction;
				IF_OK(msgExpAction.Create(this->GetID(),0,0,0,actionGetExpPoint,m_nPractisePoint))
					SendMsg(&msgExpAction);
			}
			if(m_nPractisePoint >= 100)
			{
				QueryHungGame()->AwardHungTime(10);
				m_nPractisePoint = 0;
			}
		}
	}
	if(m_pBooth && m_tBooth.ToNextTime())
	{
		IRole* pRole = RoleManager()->QueryRole(m_pBooth->GetNpcID());
		CNpc* pNpc = NULL;
		IF_OK(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		{
			if(pNpc->GetType() == 33 && !pNpc->IsBoothOwner(this))
			{
				DWORD dwRent = pNpc->GetInt(NPCDATA_INCOME_VALUE);
				if(GetMoney() >= dwRent)
				{
					if(SpendMoney(dwRent, SYNCHRO_TRUE))
					{
						pNpc->PayOldOwner(dwRent);
						SendSysMsg("After paying %u gold to %s, you may use the booth for one hour; when the time is up, you must pay again to keep using it.", dwRent, pNpc->GetInt(NPCDATA_OWNERTYPE) ? pNpc->GetStr(NPCDATA_OWNER_NAME) : pNpc->GetStr(NPCDATA_DEFAULT_OWNER_NAME));
					}
				}
				else
				{
					DestroyBooth();
					SendSysMsg("Not enough money to use the booth.");
					JumpPosRand(GetPosX(), GetPosY(), 5, 5, false);
				}
			}
		}
	}
	if(m_infoExtraExpPart98[0] && m_tExtraExp.ToNextTime())
	{
		m_infoExtraExpPart98[1] -= 30;
		if((int)m_infoExtraExpPart98[1] <= 0)
			ClearMonsterExpBonus();
		else
			SendMonsterExpBonus();
	}
	if(QueryStatus(159) && !IsTrackEnable(GetMapID(), GetPosX(), GetPosY()))
		MapGroup(m_idProcess)->GetBout()->Finish(GetID(), GetBoutTargetID(), GetBoutType(), true, 4);
	if(!m_tDailyEudemon.IsActive())
		m_tDailyEudemon.Startup(3600);
	else if(m_tDailyEudemon.ToNextTime() && ::DateHourStamp(0) % 100 == 0)
	{
		for(int i = 0; i < QueryEudemonPackage()->Size(); i++)
		{
			CEudemon* pEudemon = QueryEudemonPackage()->QueryEudemonByIndex(i);
			if(pEudemon)
				pEudemon->SendFeedTimes();
		}
	}
	if(!CheckMountMap(GetMap()))
		Dismount(1);

	DEBUG_TRY
	if(this->QueryBizPartner())
		this->QueryBizPartner()->OnTimer();
	DEBUG_CATCH("this->QueryBizPartner()->OnTimer()")

	DEBUG_TRY
	BittenRestore();
	DEBUG_CATCH("CUser::BittenRestore()")

	DEBUG_TRY
	if(m_tTutorPart115.ToNextTime())
	{
		UpdateTutorShareBattle();
		SendTutorPositions();
	}
	DEBUG_CATCH("CalcTutorShareBattle")

	DEBUG_TRY
	if(m_tEudemonOfficial.ToNextTime())
	{
		if(QueryEudemonOfficial())
			QueryEudemonOfficial()->ClearRegionJumpCount(true);
	}
	DEBUG_CATCH("CEudemonOfficial::ClearJumpCounter()")

	if(!m_tMinuteGate.ToNextTime(60))
		return;
	UpdateEvocatorLev(true, true);
	if(GetAdultAccountType() == 1)
	{
		int nMinutes = GetFatigueMinutes();
		if(nMinutes >= 175 && nMinutes < 180)
			SendSysMsg(_TXTATR_GM, "You will soon enter the anti-addiction half-earnings state. If you have not used Exp Balls, souls or other level-up items today, use them soon so they are not wasted.");
		if(m_tPart114.ToNextTime())
			SendOnlineOfflineTime();
	}

	DEBUG_TRY
	if(m_pHatchBatchPackage)
		m_pHatchBatchPackage->CheckHatchNotify(tCurr);
	DEBUG_CATCH("m_pHatchBatchPackage->OnTimer()")

	if(!(m_dwPart101 & 0x01) && m_tPart116.ToNextTime())
		CreateOK();
	if(m_tTutorPart117.ToNextTime())
		SendTutorContribution();

	DEBUG_TRY
	if(m_pSuspicion)
		m_pSuspicion->OnTimer();
	DEBUG_CATCH("CSuspicion::OnTimer()")
}
void CUser::ProcessAutoAttack		()
{
	int nFightPause = m_nFightRate + m_nFightPause;
	if (m_pBattleSystem && m_pBattleSystem->IsActived()
		&& m_tFight.ToNextTick(nFightPause)
		&& (!QueryMagic() || !QueryMagic()->IsActive()))
	{
		m_pBattleSystem->ProcAttack_Hand2Hand();
		m_nFightPause	= 0;
		if(m_pBattleSystem->GetTargetID() != ID_NONE)
			ResetEnergyInc();
	}
}
void CUser::ClearAllStatus		()
{
	ClsXpVal();
	for(int i = QueryStatusSet()->GetAmount() - 1; i >= 0; i--)
	{
		IStatus* pStatus = QueryStatusSet()->GetObjByIndex(i);
		if(pStatus)
			QueryStatusSet()->DelObj(pStatus->GetID());
	}
}
void CUser::ProcessPkTimer()
{
	if (this->GetPk() > 0)
	{
		CGameMap* pMap = this->GetMap();
		IF_OK (pMap)
		{
			if (pMap->IsPrisonMap() || pMap->IsInRegionType(0x8000, GetPosX(), GetPosY()))
			{
				this->AddPk(-1*PKVALUE_DEC_ONCE_IN_PRISON);
				return;
			}
		}
		this->AddPk(-1*PKVALUE_DEC_ONCE);
	}
}
bool CUser::CheckRelation(IRole* pRole)
{
	CHECKF(pRole);

	CMonster* pMonster = NULL;
	if (pRole->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
	{
		if (pMonster->IsMonster() || pMonster->IsSynPet())
			return true;
	}

	if (pRole->IsObjType(OBJ_NPC))
		return true;

	OBJID idOwner = ID_NONE;
	CUser* pOwner = pRole->QueryOwnerUser();
	if (pOwner)
		idOwner = pOwner->GetID();
	if (this->GetID() == idOwner)
		return false;

	CGameMap* pMap = GetMap();	CFamily* pFamily = NULL;
	if (pMap && pMap->IsFamilyMap() && m_pFamilyAttr && (pFamily = m_pFamilyAttr->QueryFamily()) != NULL && pFamily->IsMember(idOwner))
		return false;

	bool bCanPk = false;
	switch(this->GetPkMode())
	{
	case	0:
		return true;

	case	1:
		bCanPk = false;
		break;

	case	2:
		{
			if (pMonster && pMonster->IsVirtuous())
				return false;

			CTeam* pTeam = this->GetTeam();
			if(pTeam && pTeam->IsTeamMember(idOwner))
				return false;

			if (this->GetFriend(idOwner))
				return false;

			if (!pOwner)
				return true;
			if (this->IsMate(pOwner))
				return false;

			if (this->GetSynID() == ID_NONE)
				return true;
			if (this->GetMasterSynID() == pOwner->GetMasterSynID() || this->IsMate(pOwner))
				return false;

			CSyndicate* pSyn = SynManager()->QuerySyndicate(this->GetMasterSynID());
			if (pSyn && (pSyn->IsFriendly(pOwner->GetSynID()) || pSyn->IsNearSyn(pOwner->GetSynID())))
				return false;
			return true;
		}
		break;

	case	3:
		{
			if(pRole->IsEvil())
				bCanPk = true;
		}
		break;

	case	4:
		{
			if (!pOwner || this->GetSynID() == ID_NONE || this->GetMasterSynID() != pOwner->GetMasterSynID())
				return true;
			return false;
		}
		break;

	default:
		ASSERT(!"switch pk mode");
		bCanPk = false;
		break;
	}

	return bCanPk;
}
void CUser::Reborn(bool bChgPos , bool bVipRevive, bool bSynRevive)
{
	if (this->IsAlive())
		return;

	CGameMap* pMap = this->GetMap();
	CHECK(pMap);

	bool bLastOne = false;
	bool bOldChgPos = bChgPos;
	bool bSynMap = pMap->IsSynMap();
	if (bSynMap)
	{
		bChgPos = true;
		if (bSynRevive)
			bChgPos = bOldChgPos;
	}
	if (pMap->GetID() == 8710)
		bChgPos = false;

	bool bPkGameMap = pMap->IsPkGameMap();
	bool bFamilyMap = pMap->IsFamilyMap();
	if (bPkGameMap && !bFamilyMap)
	{
		bChgPos = true;
		if (pMap->GetUserAmount(false) <= 2)
			bLastOne = true;
		else if (::RandGet(100) < 33)
			bChgPos = false;
	}

	SetStatus(STATUS_NORMAL);
	m_bGhost	= false;
	m_tAutoHealMaxLife.Clear();

	SetAttrib(_USERATTRIB_LIFE, GetMaxLife(1), SYNCHRO_FALSE);
	SetAttrib(_USERATTRIB_MANA, GetMaxMana(), SYNCHRO_FALSE);
	CAttribSynchroObj	objBroadcast;
	objBroadcast.Add(_USERATTRIB_KEEPEFFECT);
	objBroadcast.Add(_USERATTRIB_LOOKFACE);
	SynchroAttrib(&objBroadcast, SYNCHRO_BROADCAST);
	CAttribSynchroObj	objSynchro;
	objSynchro.Add(_USERATTRIB_LIFE);
	objSynchro.Add(_USERATTRIB_MANA);
	objSynchro.Add(_USERATTRIB_MAXENERGY);
	SynchroAttrib(&objSynchro, SYNCHRO_TRUE);

	if (bPkGameMap)
	{
		for(int i = 0; i < QueryEudemonPackage()->Size(); i++)
		{
			CEudemon* pEudemon = QueryEudemonPackage()->QueryEudemonByIndex(i);
			if (pEudemon && !pEudemon->IsAlive())
				pEudemon->Reborn(true);
		}

		bool bLucky = false;
		bool bNoVip = bLastOne;
		if (bFamilyMap)
		{
			bChgPos = true;
			bNoVip = true;
		}
		else if (!bChgPos)
			bLucky = true;
		if (!bLucky && bVipRevive && !bNoVip && pMap->GetID() != 8777 && pMap->GetID() != 8778 && pMap->GetID() != 8779
				&& pMap->GetID() != 8780 && m_dwVipLevel >= 5)
		{
			if (!this->IsVipRebornInPkGame())
			{
				bChgPos = false;
				this->SetVipRebornInPkGame(true);
				this->SendSysMsg("You slipped and nearly left the arena! Luckily the VIP magic support team healed you in time, and you are back in the PK arena!");
				bLucky = true;
			}
			else if (::RandGet(100) < 50)
			{
				bChgPos = false;
				this->SendSysMsg("You slipped and nearly left the arena! Luckily the VIP magic support team healed you in time, and you are back in the PK arena!");
				bLucky = true;
			}
		}

		if (bLucky)
		{
			char szMsg[1024];
			sprintf(szMsg, "%s slipped and nearly left the arena! By great luck they won another chance in the PK tournament and are back in the PK arena to shine again!", this->GetName());
			this->BroadcastMapMsg(szMsg, true);
		}
		else
		{
			if (!bFamilyMap)
			{
				PKGAME_KILL_INFO	stPKGameKill;
				stPKGameKill.id	= ID_NONE;
				::SafeCopy(stPKGameKill.szName, this->GetName(), _MAX_NAMESIZE);
				CMsgPKGame	msgPKGame;
				IF_OK(msgPKGame.Create(MSGPKGAME_DEADANDLEAVE, MapGroup(PID)->GetPKGameMgr()->GetRank(this), 0, 1, &stPKGameKill))
					this->BroadcastMapMsg(&msgPKGame, false);
				IF_OK(msgPKGame.Create(MSGPKGAME_DEADANDLEAVE, MapGroup(PID)->GetPKGameMgr()->GetRank(this), 1, 1, &stPKGameKill))
					this->SendMsg(&msgPKGame);
				PKGAME_BALANCE_INFO	stPKGameBalance;
				stPKGameBalance.dwData0	= m_nPkGameKill;
				__int64 i64PkGameExp = MapGroup(PID)->GetPKGameMgr()->GetGainedExp(this);
				stPKGameBalance.dwData1	= (DWORD)i64PkGameExp;	stPKGameBalance.dwData2	= (DWORD)(i64PkGameExp >> 32);
				IF_OK(msgPKGame.CreateA(MSGPKGAME_BALANCE, 0, 0, 1, &stPKGameBalance))
					this->SendMsg(&msgPKGame);
				if (GetMap()->IsPkGameMap() && MapGroup(PID)->GetPKGameMgr()->IsInTopGroup(GetID()))
				{
					int nRank = MapGroup(PID)->GetPKGameMgr()->GetTopGroupAmount();
					if (nRank <= 5 && nRank > 0)
						MapGroup(PID)->GetPKGameMgr()->RewardRank(this, nRank);
					MapGroup(PID)->GetPKGameMgr()->RemoveTopGroupUser(GetID());
				}
			}
			this->SetVipRebornInPkGame(false);
			this->SetPkMode(1);
			this->SendSysMsg("Peace mode. You can only attack monsters and won't hurt other players.");
			if (QueryStatus(160))
				((IRole*)this)->DetachStatus(160);
		}
	}

	this->BroadcastTeamLife(true);

	if (MapGroup(PID)->GetSynWarMgr()->IsWarTime() && pMap->IsSynMap())
	{
		if (bChgPos)
		{
			OBJID	idRebornMap = ID_NONE;
			POINT	pos;
			IF_OK(pMap->GetRebornMap(&idRebornMap, &pos))
				this->FlyMap(idRebornMap, pos.x, pos.y);
			this->RebornAllEudemons();
		}
		else
			((IRole*)this)->AttachStatus(STATUS_PK_PROTECT, 0, CHGMAP_LOCK_SECS, 0, 0, 0, 0);
	}
	else if (bChgPos && ID_NONE != m_data.GetRecordMap())
	{
		if (GetMap()->IsSynMap())
			this->SetPkMode(1);
		this->FlyMap(m_data.GetRecordMap(), m_data.GetRecordX(), m_data.GetRecordY());
	}
	else
	{
		((IRole*)this)->AttachStatus(STATUS_PK_PROTECT, 0, CHGMAP_LOCK_SECS, 0, 0, 0, 0);
	}

	if (m_i64ExpOfferPart96 > 0)
		this->AwardTeamXpSoulValue();

	if (!bSynRevive)
	{
		if (m_tRevivePart110.IsActive() && !m_tRevivePart110.IsTimeOut())
		{
			::MyLogSave("gmlog/cheater", "Cheater found: %s[%d] | Reborn immediately.", this->GetName(), this->GetID());
			if (m_data.m_Info.dwCheat_time == 0)
				m_data.SetCheatTime(::TimeGet(TIME_DAY), true);
		}
	}
	else if (!bChgPos)
	{
		if (m_tRevivePart110.IsActive() && !m_tRevivePart110.IsTimeOut())
			::MyLogSave("gmlog/cheater", "Cheater found: %s[%d] | Reborn immediately.", this->GetName(), this->GetID());
	}
	else
	{
		if (m_tRevivePart112.IsActive() && !m_tRevivePart112.IsTimeOut())
			::MyLogSave("gmlog/cheater", "Cheater found: %s[%d] | Syn Reborn immediately.", this->GetName(), this->GetID());
	}
	m_tRevivePart110.Clear();
	m_tRevivePart111.Clear();
	m_tRevivePart112.Clear();
	m_dwPkGameDieTime	= 0;
	this->SendRebornEffect();
}
bool CUser::RebornByLife(int nLife)
{
	if (nLife <= 0)
		return false;

	SetStatus(STATUS_NORMAL);
	m_bGhost	= false;
	m_tAutoHealMaxLife.Clear();

	SetAttrib(_USERATTRIB_LIFE, nLife, SYNCHRO_FALSE);
	SetAttrib(_USERATTRIB_MANA, GetMaxMana(), SYNCHRO_FALSE);
	CAttribSynchroObj	objBroadcast;
	objBroadcast.Add(_USERATTRIB_KEEPEFFECT);
	objBroadcast.Add(_USERATTRIB_LOOKFACE);
	SynchroAttrib(&objBroadcast, SYNCHRO_BROADCAST);
	CAttribSynchroObj	objSynchro;
	objSynchro.Add(_USERATTRIB_LIFE);
	objSynchro.Add(_USERATTRIB_MANA);
	objSynchro.Add(_USERATTRIB_MAXENERGY);
	SynchroAttrib(&objSynchro, SYNCHRO_TRUE);

	this->BroadcastTeamLife(nLife >= GetMaxLife(1));

	((IRole*)this)->AttachStatus(STATUS_PK_PROTECT, 0, CHGMAP_LOCK_SECS, 0, 0, 0, 0);

	if (m_i64ExpOfferPart96 > 0)
		this->AwardTeamXpSoulValue();

	m_tRevivePart110.Clear();
	m_tRevivePart111.Clear();
	m_tRevivePart112.Clear();
	m_dwPkGameDieTime	= 0;
	this->SendRebornEffect();
	return true;
}

bool CUser::ActionPart54()
{
	if (!m_tRevivePart111.IsActive())
		return true;
	return m_tRevivePart111.IsTimeOut();
}

void CUser::TransformGhost()
{
	m_bGhost = true;

	SetEffect(3);
	CAttribSynchroObj	objBroadcast;
	objBroadcast.Add(_USERATTRIB_KEEPEFFECT);
	objBroadcast.Add(_USERATTRIB_LOOKFACE);
	SynchroAttrib(&objBroadcast, SYNCHRO_BROADCAST);
}
int CUser::AddPk(int nAdd)
{
	if (nAdd == 0)
		return m_data.GetPk();

	if(abs(m_data.GetPk() + nAdd) < MAX_PKLIMIT)
		m_data.SetPk(__max(0, m_data.GetPk() + nAdd), false);
	else
		m_data.SetPk(MAX_PKLIMIT, false);

	if(nAdd > 0)
		SetStatus(STATUS_PKVALUE, SYNCHRO_TRUE);
	else
		ClsStatus(STATUS_PKVALUE, SYNCHRO_TRUE);

	this->SetAttrib(_USERATTRIB_PK, this->GetPk(), SYNCHRO_TRUE);
	return m_data.GetPk();
}

int CUser::GetAddXpValue()
{
	int nAddXpValue = ADD_XP_VALUE;
	IStatus* pStatus = QueryStatus(STATUS_ADJUST_XP);
	if (pStatus)
		nAddXpValue = ::CutTrail(0, AdjustData(nAddXpValue, pStatus->GetPower()));

	for(int i = 0; i < QueryEudemonPackage()->Size(); i++)
	{
		CEudemon* pEudemon = QueryEudemonPackage()->QueryEudemonByIndex(i);
		if (pEudemon && pEudemon->IsAlive() && pEudemon->m_bPart12)
		{
			IStatus* pEudemonStatus = pEudemon->QueryStatus(STATUS_ADJUST_XP);
			if (pEudemonStatus)
				nAddXpValue = ::CutTrail(0, AdjustData(nAddXpValue, pEudemonStatus->GetPower()));
		}
	}
	return nAddXpValue;
}
void CUser::ProcXpVal()
{
	CTeam* pTeam = GetTeam();
	if (pTeam)
	{
		if (pTeam->GetLeader() == GetID())
			pTeam->IncPersonXpVal();
		return;
	}

	IStatus* pStatus = QueryStatus(STATUS_XPFULL);
	if (pStatus)
		return;

	if (m_dwXP == MAX_USER_XP)
		SetXp(0);
	else
		AddXp(GetAddXpValue());
}

void CUser::ClsXpVal(bool bSynchro)
{
	SetXp(0);

	if (bSynchro)
		((IRole*)this)->DetachStatus(STATUS_XPFULL);
}
bool CUser::BurstXp(int nType)
{
	if(GetXp() < MAX_USER_XP)
		return false;

	CGameMap* pMap = GetMap();
	CHECKF(pMap);
	if (!IsAlive() || pMap->IsBoothEnable() || (pMap->GetType() & 0x8000) != 0
		|| pMap->IsInRegionType(0x80, GetPosX(), GetPosY()) || pMap->IsInRegionType(0x2000, GetPosX(), GetPosY())
		|| (pMap->GetType() & 0x200) != 0)
		return false;

	IStatus* pStatus = QueryStatus(STATUS_XPFULL);
	if (pStatus)
		return false;

	if (nType == 2005 && (pMap->GetType() & 0x80000000) != 0)
	{
		ClsXpVal(false);
		return false;
	}

	this->SetXpMagicType(nType);
	if (m_bXpExtension)
	{
		((IRole*)this)->AttachStatus(STATUS_XPFULL, 0, 75, 0, 0, 0, 0);
		m_bXpExtension = false;
	}
	else
		((IRole*)this)->AttachStatus(STATUS_XPFULL, 0, 60, 0, 0, 0, 0);
	((IRole*)this)->DetachStatus(164);
	m_dwPart5	= 0;
	if (nType == 2005)
	{
		((IRole*)this)->DetachStatus(174);
		this->Dismount(2);
		((IRole*)this)->AttachStatus(175, GetID(), 86400, 0, 0, 0, 0);
	}
	if (m_pTransformation)
		this->AbortTransform();

	DEBUG_TRY
	CTeam* pTeam = GetTeam();
	if (pTeam)
	{
		CMsgAction	msg;
		IF_OK(msg.Create(this->GetID(),0,0,0,actionTeamXpLight,1))
			pTeam->BroadcastTeamMsg(&msg, this);

		OBJID idLeader = pTeam->GetLeader();
		if (idLeader != GetID())
		{
			CUser* pLeader = UserManager()->GetUser(idLeader);
			if (!pLeader)
				return false;
			pTeam = pLeader->GetTeam();
		}
		if (pTeam)
			pTeam->OnBurstXp(this);
	}
	DEBUG_CATCH("TEAM ON BURST XP")

	return true;
}
void CUser::SetXp(int nXp)
{
	if (nXp < 0 || nXp > MAX_USER_XP)
		return;

	m_tXp.Update();
	this->SetAttrib(_USERATTRIB_XP, nXp, SYNCHRO_TRUE);
	if (nXp == 0)
	{
		this->ShareXpExpToFriend();
		this->AwardToTutorProfit();
	}

	if (GetXp() >= MAX_USER_XP)
	{
		if (m_pMagic && m_pMagic->HaveXpMagic())
		{
			CEudemon* pEudemon = this->QueryExpGuardEudemon(0x22);
			if (pEudemon)
			{
				m_bXpExtension = true;
				this->SendSysMsg("Your Eudemon %s extended your XP state.", pEudemon->GetName());
			}
			CGameMap* pMap = GetMap();
			if (pMap && !pMap->IsInRegionType(0x80, GetPosX(), GetPosY()))
			{
				CMsgAction	msg;
				if (msg.Create(GetID(), GetPosX(), GetPosY(), GetDir(), 60, 1000000))
					this->BroadcastRoomMsg(&msg, INCLUDE_SELF);
			}
		}
		m_i64ExpOfferPart95	= 0;
	}
}

void CUser::AddXp(int nXp)
{
	if (nXp < 0 || nXp > MAX_USER_XP)
		return;

	this->AddAttrib(_USERATTRIB_XP, nXp, SYNCHRO_TRUE);
}
void CUser::ProcSlowHealLifeUp()
{
	CHECK(m_setSlowHealUp2Life.Size());

	if(!IsAlive() || GetLife() >= GetMaxLife(1))
	{
		m_setSlowHealUp2Life.Clear();
		return ;
	}

	int nAddLife = m_setSlowHealUp2Life.At(0);
	m_setSlowHealUp2Life.DelObj(0);
	AddAttrib(_USERATTRIB_LIFE, nAddLife, SYNCHRO_TRUE);
}
void CUser::ProcSlowHealManaUp()
{
	CHECK(m_setSlowHealUp2Mana.Size());

	if(!IsAlive() || GetMana() >= GetMaxMana())
	{
		m_setSlowHealUp2Mana.Clear();
		return ;
	}

	int nAddMana = m_setSlowHealUp2Mana.At(0);
	m_setSlowHealUp2Mana.DelObj(0);
	AddAttrib(_USERATTRIB_MANA, nAddMana, SYNCHRO_TRUE);
}

void CUser::ProcSlowHealSoulUp()
{
	CHECK(m_setSlowHealUp2Soul.Size());

	if(!IsAlive() || GetEnergy() >= GetMaxEnergy())
	{
		m_setSlowHealUp2Soul.Clear();
		return ;
	}

	int nAddSoul = m_setSlowHealUp2Soul.At(0);
	m_setSlowHealUp2Soul.DelObj(0);
	AddAttrib(_USERATTRIB_SOUL_VALUE, nAddSoul, SYNCHRO_TRUE);
}

void CUser::ProcessTick(DWORD dwClientTime)
{
	m_pTicker->ProcessTick(dwClientTime);
	m_ucAuthCheck	= 1;
}

CFriend* CUser::GetFriend(OBJID idFriend)
{
	for(int i = 0; i < m_setFriend.size(); i++)
	{
		CFriend* pFriend = m_setFriend[i];
		if(pFriend && pFriend->GetFriendID() == idFriend)
			return m_setFriend[i];
	}

	return NULL;
}
CFriend* CUser::GetFriend(LPCTSTR lpcszName)
{
	CHECKF(lpcszName && strlen(lpcszName)>0);
	for(int i = 0; i < m_setFriend.size(); i++)
	{
		CFriend* pFriend = m_setFriend[i];
		if(pFriend && strcmp(pFriend->GetFriendName(), lpcszName) == 0)
			return m_setFriend[i];
	}

	return NULL;
}

bool CUser::AddFriend(OBJID idFriend, LPCTSTR szFriendName)
{
	CFriend* pFriend = CFriend::CreateNew();
	if(pFriend && pFriend->CreateRecord(GetID(), idFriend, szFriendName, Database()))
	{
		m_setFriend.push_back(pFriend);
		CUser* pFriendUser = UserManager()->GetUser(idFriend);
		this->AddRelationRecord(pFriendUser->GetID(), (BYTE)pFriendUser->GetNobilityRank(), 2);
		return true;
	}

	return false;
}

bool CUser::DelFriend(OBJID idFriend)
{
	for(int i = 0; i < m_setFriend.size(); i++)
	{
		CFriend* pFriend = m_setFriend[i];
		if(pFriend && pFriend->GetFriendID() == idFriend)
		{
			pFriend->DeleteRecord(Database());
			delete pFriend;
			m_setFriend.erase(m_setFriend.begin() + i);
			this->DelRelationRecord(idFriend, 2);
			return true;
		}
	}

	return false;
}
BOOL CUser::CreateWeaponSkill(IDatabase* pDb)
{
	CHECKF(pDb);

	IRecordset* pRes = g_pMemDb->GetRecordset(GetID(), 12);
	CAutoPtr<IRecordset>	pAutoRes(pRes);
	if(pRes)
	{
		for (int i=0; i<pRes->RecordCount(); i++)
		{
			CUserWeaponSkill*	pSkill	= CUserWeaponSkill::CreateNew(pRes);
			if (pSkill)
				m_pUserWeaponSkillSet->AddObj(pSkill);

			pRes->MoveNext();
		}
	}
	return true;
}
bool CUser::CheckWeaponSubType(int nSubType, int nNum)
{
	CHECKF(nSubType);

	if (m_pWeaponR && m_pWeaponR->GetItemSubType() == nSubType && m_pWeaponR->GetInt(ITEMDATA_AMOUNT) >= nNum)
		return true;
	if (m_pWeaponL && m_pWeaponL->GetItemSubType() == nSubType && m_pWeaponL->GetInt(ITEMDATA_AMOUNT) >= nNum)
		return true;

	if (nSubType == 400)
	{
		int setTypes[2]	= {410, 420};

		if (m_pWeaponR && (m_pWeaponR->GetItemSubType() == setTypes[0] || m_pWeaponR->GetItemSubType() == setTypes[1])
			&& m_pWeaponR->GetInt(ITEMDATA_AMOUNT) >= nNum)
		{
			return true;
		}
		if (m_pWeaponL && (m_pWeaponL->GetItemSubType() == setTypes[0] || m_pWeaponL->GetItemSubType() == setTypes[1])
			&& m_pWeaponL->GetInt(ITEMDATA_AMOUNT) >= nNum)
		{
			return true;
		}
	}

	return false;
}
CUserWeaponSkill* CUser::GetWeaponSkill (int nSkillType)
{
	IF_NOT (m_pUserWeaponSkillSet)
		return NULL;

	int nWeaponSkills = m_pUserWeaponSkillSet->GetAmount();
	for (int i=0; i<nWeaponSkills; i++)
	{
		CUserWeaponSkill* pSkill	= m_pUserWeaponSkillSet->GetObjByIndex(i);
		if (pSkill && pSkill->GetType() == nSkillType)
			return pSkill;
	}

	return NULL;
}

BOOL CUser::AwardWeaponSkill (int nSkillType, int nLev)
{
	CUserWeaponSkill* pSkill = this->GetWeaponSkill(nSkillType);
	if (pSkill)
	{
		pSkill->SetLevel(nLev, true);

		CMsgWeaponSkill msg;
		IF_OK (msg.Create(pSkill->GetType(), pSkill->GetLevel(), pSkill->GetExp()))
			this->SendMsg(&msg);

		SendSysMsg(STR_WEAPON_SKILL_UPLEV);
		return true;
	}
	else
	{
		UserWeaponSkillInfoStruct info;
		info.id			= ID_NONE;
		info.idowner	= this->GetID();
		info.nExp		= 0;
		info.nType		= nSkillType;
		info.ucLevel	= nLev;
		info.ucOldLev	= 1;

		OBJID idNew = ID_NONE;
		SQLBUF	szSQL;
		sprintf(szSQL, "SELECT id FROM %s WHERE owner_id=%u && type=%d", _TBL_WEAPONSKILL, GetID(), nSkillType);
		CAutoPtr<IRecordset> pRes = _Database(PID)->CreateNewRecordset(szSQL);
		if(pRes)
			idNew = pRes->GetInt(0);

		CUserWeaponSkill* pSkill = CUserWeaponSkill::InsertNewRecord(&info, GameDataDefault()->GetUserWeaponSkill(), idNew);
		IF_OK (pSkill)
		{
			m_pUserWeaponSkillSet->AddObj(pSkill);

			CMsgWeaponSkill msg;
			IF_OK (msg.Create(pSkill->GetType(), pSkill->GetLevel(), pSkill->GetExp()))
				this->SendMsg(&msg);
		}

		return true;
	}
}

void CUser::SendAllWeaponSkillInfo()
{
	for (int i=0; i<m_pUserWeaponSkillSet->GetAmount(); i++)
	{
		CUserWeaponSkill* pSkill	= m_pUserWeaponSkillSet->GetObjByIndex(i);
		if (pSkill)
		{
			CMsgWeaponSkill msg;
			if (msg.Create(pSkill->GetType(), pSkill->GetLevel(), pSkill->GetExp()))
				this->SendMsg(&msg);
		}
	}
}
bool CUser::CreateAllFriend(IDatabase* pDb)
{
	IRecordset*	pRes = g_pMemDb->GetRecordset(GetID(), 2);
	CAutoPtr<IRecordset>	pAutoRes(pRes);
	if(pRes)
	{
		for(int i = 0; i < pRes->RecordCount(); i++)
		{
			CFriendPtr	pFriend = CFriend::CreateNew();
			if(pFriend)
			{
				if(pFriend->Create(pRes))
					m_setFriend.push_back(pFriend);
				else
					delete pFriend;
			}
			pRes->MoveNext();
		}
	}
	return true;
}

void CUser::DeleteAllFriend()
{
	for(int i = 0; i < m_setFriend.size(); i++)
	{
		SAFE_DELETE(m_setFriend[i]);
	}
	m_setFriend.clear();
}
void CUser::SendFriendInfo()
{
	int	nAmount = m_setFriend.size();
	CHECK(nAmount <= _MAX_USERFRIENDSIZE);

	for(int i = 0; i < nAmount; i++)
	{
		CFriend* pFriend = m_setFriend[i];
		if(pFriend)
		{
			OBJID	idFriend	= pFriend->GetFriendID();
			CUser* pFriendUser	= UserManager()->GetUser(idFriend);
			bool	bOnline		= pFriendUser!=0;
			DWORD	dwLookFace	= pFriendUser ? pFriendUser->GetLookFace() : 0;
			int		nLevel		= pFriendUser ? pFriendUser->GetLev() : 0;

			CMsgFriend	msg;
			if(msg.Create(_FRIEND_GETINFO, idFriend, pFriend->GetFriendName(), bOnline, dwLookFace, nLevel))
				SendMsg(&msg);

			if(!bOnline)
				MapGroup(PID)->QueryIntraMsg()->TransmitMsg(&msg, GetSocketID(), GetID());
		}
	}

	for(int i = 0; i < nAmount; i++)
	{
		CFriend* pFriend = m_setFriend[i];
		if(pFriend)
		{
			OBJID	idFriend	= pFriend->GetFriendID();
			CMsgFriend	msg;
			IF_OK(msg.Create(_FRIEND_ONLINE, GetID(), GetName(), CMsgFriend::ONLINE_STATUS, GetLookFace(), GetLev()))
				MapGroup(PID)->QueryIntraMsg()->TransmitWorldMsg(&msg, idFriend);
		}
	}

	return;
}

void CUser::BroadcastFriendsMsg	(CNetMsg* pMsg)
{
	if (!pMsg)
		return;

	int	nAmount = m_setFriend.size();
	CHECK(nAmount <= _MAX_USERFRIENDSIZE);

	for(int i = 0; i < nAmount; i++)
	{
		CFriend* pFriend = m_setFriend[i];
		if(pFriend)
		{
			OBJID	idFriend	= pFriend->GetFriendID();
			CUser* pUserFriend = UserManager()->GetUser(idFriend);
			if (pUserFriend)
				pUserFriend->SendMsg(pMsg);
			else
			{
				MapGroup(PID)->QueryIntraMsg()->TransmitWorldMsg(pMsg, pFriend->GetFriendID());
			}
		}
	}

	return;
}

int CUser::GetMaxFriendAmount(int nVipLevel)
{
	if (nVipLevel <= 0)
		return 50;
	switch(nVipLevel)
	{
	case 1:		return 60;
	case 2:		return 70;
	case 3:		return 80;
	case 4:		return 90;
	}
	return 100;
}
bool CUser::ChangeMapGroup(PROCESS_ID idProcess, OBJID idMap, int nPosX, int nPosY)
{
	SaveInfo();
	m_data.m_Info.dwMonsterType	= 0;
	m_data.m_Info.dwMonsterSecs = m_tTransformation.GetRemain();
	if(QueryTransformation() && m_data.m_Info.dwMonsterSecs > 0)
	{
		m_data.m_Info.dwMonsterType	= QueryTransformation()->GetMonsterType();
	}

	MapGroup(PID)->QueryIntraMsg()->SendSocketUserInfo(idProcess, m_idSocket, GetInfo());

	DWORD	dwVipLevel = m_dwVipLevel;
	MapGroup(PID)->QueryIntraMsg()->SendObjInfo(idProcess, GetID(), (INFO_ID)9, &dwVipLevel, sizeof(dwVipLevel));

	for(int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		CItem* pEquip = GetEquipItemByPos(i);
		if(pEquip)
		{
			ItemInfoStruct info;
			pEquip->GetInfo(&info);
			MapGroup(PID)->QueryIntraMsg()->SendObjInfo(idProcess, GetID(), INFO_ITEM, &info, sizeof(info));
		}
	}

	m_pPackage->SendAllObjInfo(MapGroup(PID), idProcess);

	for(int i = 0; i < m_setFriend.size(); i++)
	{
		CFriendPtr pFriend = m_setFriend[i];
		if(pFriend)
			MapGroup(PID)->QueryIntraMsg()->SendObjInfo(idProcess, GetID(), INFO_FRIEND, pFriend->GetInfo(), sizeof(FriendInfoStruct));
	}

	{
		CEnemyInfoStruct	info;
		if(QueryEnemy()->GetInfo(&info))
			MapGroup(PID)->QueryIntraMsg()->SendObjInfo(idProcess, GetID(), INFO_ENEMY, &info, sizeof(CEnemyInfoStruct));
	}

	for(int i = 0; i < QueryWeapenSkill()->GetAmount(); i++)
	{
		CUserWeaponSkill* pSkill = QueryWeapenSkill()->GetObjByIndex(i);
		if(pSkill)
			MapGroup(PID)->QueryIntraMsg()->SendObjInfo(idProcess, GetID(), INFO_WEAPONSKILL, pSkill->GetInfo(), sizeof(UserWeaponSkillInfoStruct));
	}

	if (QueryMagic())
	{
		for(int i = 0; i < QueryMagic()->QuerySet()->GetAmount(); i++)
		{
			MagicInfoStruct	info;
			if(QueryMagic()->GetInfoByIndex(&info, i))
				MapGroup(PID)->QueryIntraMsg()->SendObjInfo(idProcess, GetID(), INFO_MAGIC, &info, sizeof(info));
		}
	}
	{
		SynAttrInfoStruct info;
		QuerySynAttr()->GetInfo(&info);
		MapGroup(PID)->QueryIntraMsg()->SendObjInfo(idProcess, GetID(), INFO_SYNATTR, &info, sizeof(info));
	}

	for(int i = 0; i < QueryStatusSet()->GetAmount(); i++)
	{
		IStatus* pStatus = QueryStatusSet()->GetObjByIndex(i);
		if(pStatus)
		{
			StatusInfoStruct	info;
			if(pStatus->GetInfo(&info))
				MapGroup(PID)->QueryIntraMsg()->SendObjInfo(idProcess, GetID(), INFO_STATUS, &info, sizeof(info));
		}
	}

	if(GetTeam())
	{
		TeamInfoStruct info;
		GetTeam()->GetInfo(&info);
		MapGroup(PID)->QueryIntraMsg()->SendObjInfo(idProcess, GetID(), INFO_TEAM, &info, sizeof(info));

		ClrTeam();
	}

	MapGroup(PID)->QueryIntraMsg()->ChangeMapGroup(idProcess, GetID(), idMap, nPosX, nPosY);

	UserManager()->LogoutUser(GetSocketID(), 3, "CUser::ChangeMapGroup", false);

	{
		extern struct STAT_STRUCT	g_stat;
		InterlockedIncrement(&g_stat.setDebug[3]);
	}

	return true;
}

bool CUser::LeaveMapGroup()
{

	CMsgAction msg;
	if (msg.Create(GetID(), 0,0,0, actionLeaveMap))
		this->BroadcastRoomMsg(&msg, EXCLUDE_SELF);

	DestroyBooth();

	if (m_pTeam)
		this->QuitTeam();

	SaveInfo();

	LeaveMap();

	if (m_pEudemonPackage)
		m_pEudemonPackage->DeleteAll();

	DeleteAllTutor();
	DeleteAllFriend();
	DeleteAllItem();

	return true;
}

bool CUser::JoinMap(OBJID idMap, int nPosX, int nPosY)
{
	m_pMap		= MapManager()->GetGameMap(idMap);
	m_nPosX		= nPosX;
	m_nPosY		= nPosY;

	CMsgAction	msg;
	if(msg.Create(GetID(), nPosX, nPosY, GetDir(), actionFlyMap, m_pMap->GetDocID()))
		SendMsg(&msg);

	EnterMap();

	return true;
}

bool CUser::AppendObjInfo(INFO_ID nType, void* pInfo)
{
	switch(nType)
	{
	case	INFO_ITEM:
		AppendItem((ItemInfoStruct*)pInfo);
		break;
	case	INFO_FRIEND:
		AppendFriend((FriendInfoStruct*)pInfo);
		break;
	case	INFO_ENEMY:
		QueryEnemy()->AppendInfo((CEnemyInfoStruct*)pInfo);
		break;
	case	INFO_WEAPONSKILL:
		AppendWeaponSkill((UserWeaponSkillInfoStruct*)pInfo);
		break;
	case	INFO_MAGIC:
		if (QueryMagic())
			QueryMagic()->AppendMagic((MagicInfoStruct*)pInfo);
		break;
	case	INFO_SYNATTR:
		QuerySynAttr()->AppendSynAttr((SynAttrInfoStruct*)pInfo);
		break;
	case	INFO_STATUS:
		AppendStatus((StatusInfoStruct*)pInfo);
		break;
	case	INFO_TEAM:
		AppendTeam((TeamInfoStruct*)pInfo);
		break;
	case	9:
		if (*(DWORD*)pInfo != 0)
			m_dwVipLevel	= *(DWORD*)pInfo;
		break;
	default:
		ASSERT(!"switch INFO_TYPE");
	}
	return true;
}
bool CUser::AppendItem(ItemInfoStruct* pInfo)
{
	ASSERT("!AppendItem not support");
	return false;
}
bool CUser::AppendFriend(FriendInfoStruct* pInfo)
{
	CHECKF(pInfo->idUser == GetID());

	CFriendPtr pFriend;
	pFriend = CFriend::CreateNewFriend(pInfo);
	if(!pFriend)
		return false;

	m_setFriend.push_back(pFriend);

	return true;
}
bool CUser::AppendWeaponSkill(UserWeaponSkillInfoStruct* pInfo)
{
	CHECKF(pInfo->idowner == GetID());

	CUserWeaponSkill*	pSkill	= CUserWeaponSkill::CreateNew(pInfo, GameDataDefault()->GetUserWeaponSkill());
	if (!pSkill)
		return false;

	m_pUserWeaponSkillSet->AddObj(pSkill);

	return true;
}

bool CUser::AppendStatus(StatusInfoStruct* pInfo)
{
	if(pInfo->nTimes > 0)
	{
		CStatusMore* pStatus = CStatusMore::CreateNew();
		if(pStatus)
		{
			pStatus->Create(QueryRole(), pInfo->nStatus, pInfo->nPower, pInfo->nSecs, pInfo->nTimes, pInfo->dwData0, pInfo->dwData1);
			QueryStatusSet()->AddObj(pStatus->QueryInterface());
		}
	}
	else
	{
		CStatusOnce* pStatus = CStatusOnce::CreateNew();
		if(pStatus)
		{
			pStatus->Create(QueryRole(), pInfo->nStatus, pInfo->nPower, pInfo->nSecs, pInfo->dwData0, pInfo->dwData1);
			QueryStatusSet()->AddObj(pStatus->QueryInterface());
		}
	}

	return true;
}

bool CUser::SpendMoney(DWORD dwMoney, bool bSynchro)
{
	if(dwMoney == 0)
		return true;

	if (this->GetMoney() < dwMoney)
		return false;

	if (dwMoney >= PILEMONEY_CHANGE)
		m_dwPart101 |= 0x02;

	DWORD dwNewMoney = this->GetMoney() - dwMoney;
	m_data.SetMoney(dwNewMoney);

	if(bSynchro)
	{
		CMsgUserAttrib	msg;
		if(msg.Create(this->GetID(), _USERATTRIB_MONEY, dwNewMoney))
			SendMsg(&msg);
	}

	return true;
}

bool CUser::GainEmoney(DWORD dwEmoney, bool bSynchro)
{
	if(dwEmoney == 0)
		return true;

	DWORD dwNewEmoney = m_data.m_Info.dwEmoney + dwEmoney;
	if (dwEmoney > _MAX_MONEYLIMIT - m_data.m_Info.dwEmoney)
		dwNewEmoney = _MAX_MONEYLIMIT;
	m_data.SetEmoney(dwNewEmoney);

	if(bSynchro)
	{
		CMsgUserAttrib	msg;
		if(msg.Create(this->GetID(), _USERATTRIB_EMONEY, dwNewEmoney))
			SendMsg(&msg);
	}

	return true;
}

DWORD CUser::GainMoney(DWORD dwMoney, bool bSynchro )
{
	if(dwMoney == 0)
		return 0;

	DWORD dwNewMoney = this->GetMoney() + dwMoney;
	if (dwMoney > _MAX_MONEYLIMIT - this->GetMoney())
	{
		this->SendSysMsg("The money you carry has reached its limit; you cannot get more.");
		dwNewMoney = _MAX_MONEYLIMIT;
	}

	DWORD dwGained = dwNewMoney - this->GetMoney();
	m_data.SetMoney(dwNewMoney);

	if(bSynchro)
	{
		CMsgUserAttrib	msg;
		if(msg.Create(this->GetID(), _USERATTRIB_MONEY, dwNewMoney))
			SendMsg(&msg);
	}

	return dwGained;
}

bool CUser::SaveMoney(DWORD dwMoney, bool bSynchro )
{
	if (this->GetMoney() < dwMoney)
	{
		this->SendSysMsg(STR_NOT_SO_MUCH_MONEY);
		return false;
	}

	DWORD dwNewMoney = this->GetMoney() - dwMoney;
	I64 i64NewMoneySaved = this->GetMoneySaved() + dwMoney;
	if (dwMoney >= PILEMONEY_CHANGE)
		m_dwPart101 |= 0x02;

	m_data.SetMoney(dwNewMoney);
	m_data.SetMoneySaved(i64NewMoneySaved);

	if(bSynchro)
	{
		CMsgUserAttrib	msg;
		if(msg.Create(this->GetID(), _USERATTRIB_MONEY, dwNewMoney))
			SendMsg(&msg);
		CMsgItem	msgMoneySaved;
		IF_OK(msgMoneySaved.CreateUint64( this->GetID(), ITEMACT_QUERYMONEYSAVED, this->GetMoneySaved() ))
			SendMsg(&msgMoneySaved);
	}

	this->SendSysMsg("You deposited %u gold.", dwMoney);
	return true;
}
bool CUser::DrawMoney(DWORD dwMoney, bool bSynchro )
{
	if (this->GetMoneySaved() < dwMoney)
	{
		SendSysMsg(STR_NOT_SO_MUCH_MONEY);
		return false;
	}

	DWORD dwNewMoney = this->GetMoney() + dwMoney;
	I64 i64NewMoneySaved = this->GetMoneySaved() - dwMoney;
	if (dwNewMoney > _MAX_MONEYLIMIT)
	{
		SendSysMsg("Operation error: you cannot carry more than 4 billion gold.");
		return false;
	}
	if (dwMoney >= PILEMONEY_CHANGE)
		m_dwPart101 |= 0x02;

	m_data.SetMoney(dwNewMoney);
	m_data.SetMoneySaved(i64NewMoneySaved);

	if(bSynchro)
	{
		CMsgUserAttrib	msg;
		if(msg.Create(this->GetID(), _USERATTRIB_MONEY, dwNewMoney))
			SendMsg(&msg);
		CMsgItem	msgMoneySaved;
		IF_OK(msgMoneySaved.CreateUint64( this->GetID(), ITEMACT_QUERYMONEYSAVED, this->GetMoneySaved() ))
			SendMsg(&msgMoneySaved);
	}

	this->SendSysMsg("You withdrew %u gold.", dwMoney);
	return true;
}
bool CUser::SpendMoneySaved(I64 i64Money, bool bSynchro)
{
	if (i64Money == 0)
		return true;

	I64 i64MoneySaved = this->GetMoneySaved();
	if (i64MoneySaved < i64Money)
		return false;

	if (i64Money >= PILEMONEY_CHANGE)
		m_dwPart101 |= 0x02;
	m_data.SetMoneySaved(i64MoneySaved - i64Money);

	if (bSynchro)
	{
		CMsgItem	msg;
		IF_OK(msg.CreateUint64( this->GetID(), ITEMACT_QUERYMONEYSAVED, this->GetMoneySaved() ))
			SendMsg(&msg);
	}
	return true;
}
I64 CUser::GainMoneySaved(I64 i64Money, bool bSynchro)
{
	if (i64Money == 0)
		return 0;

	if (i64Money >= PILEMONEY_CHANGE)
		m_dwPart101 |= 0x02;
	m_data.SetMoneySaved(this->GetMoneySaved() + i64Money);

	if (bSynchro)
	{
		CMsgItem	msg;
		IF_OK(msg.CreateUint64( this->GetID(), ITEMACT_QUERYMONEYSAVED, this->GetMoneySaved() ))
			SendMsg(&msg);
	}
	return i64Money;
}
bool CUser::GiveMoneyTo(CUser* pTarget, DWORD dwMoney, bool bSynchro)
{
	CHECKF(pTarget);
	if (this->GetMoney() < dwMoney)
		return false;

	DWORD dwGotMoney = pTarget->GainMoney(dwMoney, bSynchro);
	ASSERT(dwGotMoney <= dwMoney);
	if (dwGotMoney == 0)
		return false;
	return this->SpendMoney(dwMoney, bSynchro);
}
bool CUser::SpendWood(DWORD dwWood, bool bSynchro)
{
	if (dwWood == 0)
		return true;
	if (m_data.m_Info.dwWood < dwWood)
		return false;

	DWORD dwNewWood = m_data.m_Info.dwWood - dwWood;
	m_data.SetWood(dwNewWood, false);
	if (bSynchro)
	{
		CMsgUserAttrib	msg;
		IF_OK(msg.Create(this->GetID(), _USERATTRIB_WOOD, dwNewWood))
			SendMsg(&msg);
	}
	return true;
}
DWORD CUser::GainWood(DWORD dwWood, bool bSynchro)
{
	if (dwWood == 0)
		return true;

	DWORD dwNewWood = m_data.m_Info.dwWood + dwWood;
	if (dwWood > _MAX_MONEYLIMIT - m_data.m_Info.dwWood)
	{
		this->SendSysMsg("Your wood has reached its limit; you cannot get more.");
		dwNewWood = _MAX_MONEYLIMIT;
	}

	DWORD dwGained = dwNewWood - m_data.m_Info.dwWood;
	m_data.SetWood(dwNewWood, false);
	if (bSynchro)
	{
		CMsgUserAttrib	msg;
		IF_OK(msg.Create(this->GetID(), _USERATTRIB_WOOD, dwNewWood))
			SendMsg(&msg);
	}
	return dwGained;
}
bool CUser::SpendStone(DWORD dwStone, bool bSynchro)
{
	if (dwStone == 0)
		return true;
	if (m_data.m_Info.dwStone < dwStone)
		return false;

	DWORD dwNewStone = m_data.m_Info.dwStone - dwStone;
	m_data.SetStone(dwNewStone, false);
	if (bSynchro)
	{
		CMsgUserAttrib	msg;
		IF_OK(msg.Create(this->GetID(), _USERATTRIB_STONE, dwNewStone))
			SendMsg(&msg);
	}
	return true;
}
void CUser::SendTaskDataAttrib(int nAttr, int nMode)
{
	CAttribSynchroObj	obj;
	obj.Add(nAttr);
	SynchroAttrib(&obj, nMode);
}

void CUser::SendShow(IRole* pRole)
{
	CMsgPlayer	msg;
	if(msg.Create((IRole*)this))
		pRole->SendMsg(&msg);

	if(IsNewTraining() && (GetMap()->GetType() & 0x200) != 0 && QueryMagic())
	{
		IMagicData* pMagicData = QueryMagic()->FindMagic(GetTrainMagicType());
		if(pMagicData)
		{
			CMsgTrain msgTrain;
			IF_OK(msgTrain.Create(MSG_TRAIN_ATTACK, this->GetID(), this->GetTrainMagicType(), pMagicData->GetInt(MAGICDATA_LEVEL), this->GetTrainTargetId()))	pRole->SendMsg(&msgTrain);
		}	}	}
void CUser::SetStatus(int nStatus, bool bSynchro)
{
	DWORD dwOldEffect[4];
	GetEffect(dwOldEffect);
	switch (nStatus)
	{
	case	STATUS_NORMAL:
		{
			m_data.m_Info.dwStatus	= nStatus;
			const int setKeepEffect[] = { 0x25, 0x3D, 0x21 };
			KeepEffect(setKeepEffect, 3);

			if (m_data.GetPk() >= PKVALUE_BLACKNAME)
				SetEffect(7);
			else if (m_data.GetPk() >= PKVALUE_REDNAME)
				SetEffect(6);

			CTeam* pTeam = GetTeam();
			if(pTeam && pTeam->GetLeader() == GetID())
				SetEffect(1);
		}
		break;
	case	STATUS_DIE:
		{
			m_data.m_Info.dwStatus	= nStatus;
			const int setKeepEffect[] = { 1, 6, 7, 0x25, 0x3D, 0x21 };
			KeepEffect(setKeepEffect, 6);
			SetEffect(2);

			ClsXpVal(true);
			for(int i = QueryStatusSet()->GetAmount() - 1; i >= 0; i--)
			{
				IStatus* pStatus = QueryStatusSet()->GetObjByIndex(i);
				if(pStatus)
				{
					OBJID idStatus = pStatus->GetID();
					if (idStatus != 152 && idStatus != STATUS_ADD_EXP && idStatus != 158 && idStatus != 154 && idStatus != 160 && idStatus != 162
						&& idStatus != 166 && idStatus != 155 && idStatus != 156 && idStatus != 167 && idStatus != 168 && idStatus != 169
						&& idStatus != 170 && idStatus != 171 && idStatus != 172 && idStatus != 173 && idStatus != 174 && idStatus != 180
						&& idStatus != 181 && idStatus != 182 && idStatus != 183 && !(idStatus >= 240 && idStatus <= 249))
					{
						QueryStatusSet()->DelObj(pStatus->GetID());
						switch (idStatus)
						{
						case	STATUS_XPFULL:
							SetXpMagicType(0);
							break;
						case	163:
							ClrBattleLevXpBonus();
							break;
						case	164:
							SynchroLookFace();
							break;
						case	165:
							SendBittenInfo();
							break;
						}
					}
				}
			}
		}
		break;
	case	STATUS_PKVALUE:
		{
			if (m_data.GetPk() >= PKVALUE_BLACKNAME)
				SetEffect(7);
			else if (m_data.GetPk() >= PKVALUE_REDNAME)
				SetEffect(6);
		}
		break;
	default:
		{
			int nEffect = ::GetEffectByStatus(nStatus);
			if (nEffect)
				SetEffect(nEffect);
		}
		break;
	}

	switch (nStatus)
	{
	case	STATUS_ATTRACT_MONSTER:
		m_tStatusPart118.Startup(10);
		break;
	case	STATUS_FRENZY:
		((IRole*)this)->DetachStatus(66);
		break;
	case	164:
	case	174:
	case	175:
		((IRole*)this)->DetachStatus(184);
		break;
	}

	if (nStatus == STATUS_FREEZE || nStatus == STATUS_FAINT)
	{
		ClrAttackTarget();
		if (GetEquipItemByPos(9))
			UnEquipItem(9, true);
	}
	if (nStatus == 74 || nStatus == 141)
		SynchroMaxMana();

	if (bSynchro && !IsEffectEqual(dwOldEffect))
	{
		CMsgUserAttrib msg;
		if (msg.Create(GetID(), GetEffect(NULL)))
		{
			if (nStatus == STATUS_TEAMSPEED || nStatus == STATUS_SLOWDOWN1 || nStatus == STATUS_SLOWDOWN2 || nStatus == STATUS_PELT)
				msg.Append(_USERATTRIB_SPEED, AdjustSpeed(m_data.GetSpeed()));
			else if (nStatus == STATUS_MAXLIFE)
			{
				msg.Append(_USERATTRIB_MAXLIFE, GetMaxLife(1));
				msg.Append(_USERATTRIB_LIFE, GetLife());
			}
			else if (nStatus == STATUS_MAXENERGY || nStatus == 152)
			{
				msg.Append(_USERATTRIB_MAXENERGY, GetStatusMaxEnergy());
				msg.Append(_USERATTRIB_ENERGY, (int)GetInfoWord14A());
			}
			else if (nStatus == 74 || nStatus == 141)
			{
				msg.Append(_USERATTRIB_MAXMANA, GetMaxMana());
				msg.Append(_USERATTRIB_MANA, GetMana());
			}
			IF_OK(m_pMap)
				m_pMap->BroadcastBlockUserMsg(QueryMapThing(), &msg, INCLUDE_SELF);
			g_pMapGroupMsg->SendNpcMsg(ID_NONE, &msg);
			Statis()->m_dwPart1++;
			if (GetTeam())
				GetTeam()->BroadcastTeamMsg(&msg, this);
		}
	}

	if (nStatus == 152)
		SendTaskDataAttrib(_USERATTRIB_MAXENERGY, SYNCHRO_TRUE);
	else if (nStatus == 164)
		SynchroLookFace();
	else if (nStatus == 174)
		SendTaskDataAttrib(_USERATTRIB_LOOKFACE, SYNCHRO_BROADCAST);
}
void CUser::ClsStatus(int nStatus, bool bSynchro)
{
	DWORD dwOldEffect[4];
	GetEffect(dwOldEffect);
	if (nStatus != STATUS_PKVALUE)
	{
		int nEffect = ::GetEffectByStatus(nStatus);
		if (nEffect)
			ClrEffect(nEffect);
	}
	else
	{
		if (m_data.GetPk() < PKVALUE_REDNAME)
		{
			ClrEffect(6);
			ClrEffect(7);
		}
		else if (m_data.GetPk() < PKVALUE_BLACKNAME)
		{
			ClrEffect(7);
			SetEffect(6);
		}
	}

	switch (nStatus)
	{
	case	STATUS_HIDDEN:
	case	STATUS_LURKER:
		DetachEudemonStatus(nStatus);
		break;
	case	STATUS_XPFULL:
		{
			if (GetProfessionSort() == 3)
			{
				((IRole*)this)->DetachStatus(175);
				if(IsAlive() && GetXpMagicType() == 2005)
					{ CMsgAction2 msg; if(msg.Create(action2_XpLookFace, GetID(), 0, 0, 0, GetLookFace())) BroadcastRoomMsg(&msg, true); }
			}
			SetXpMagicType(0);
			ClsXpVal(false);

			CTeam* pTeam = GetTeam();
			if (pTeam)
			{
				CMsgAction	msg;
				IF_OK(msg.Create(this->GetID(),0,0,0,actionTeamXpLight,0))
					pTeam->BroadcastTeamMsg(&msg, this);
			}
			if (GetTeam())
			{
				CUser* pLeader = UserManager()->GetUser(GetTeam()->GetLeader());
				if (pLeader && pLeader->GetTeam())
					pLeader->GetTeam()->OnBurstXpEnd(this);
			}
			if (QueryStatus(150))
				EudemonEquipAction();
		}
		break;
	case	74:
	case	141:
		SynchroMaxMana();
		break;
	case	120:
		ClsTeamXp(false);
		break;
	case	152:
		{
			CMsgAction	msg;
			if (msg.CreateWithTime(GetID(), GetPosX(), GetPosY(), GetDir(), actionGodBlessTime, 0, 0))
				SendMsg(&msg);
		}
		break;
	case	157:
		QueryBusiness()->CheckTimeOut();
		break;
	case	163:
		ClrBattleLevXpBonus();
		break;
	case	165:
		SendBittenInfo();
		break;
	case	184:
		{
			QueryMagic()->AbortMagic(false);
			m_dwEvocatorDelay	+= ::TimeGet(TIME_SECOND);
			CGameMap* pMap = GetMap();
			if (pMap && pMap->IsInRegionType(0x80, GetPosX(), GetPosY()))
				m_dwEvocatorDelay	= 0;
		}
		break;
	}

	if (nStatus == 155 || nStatus == 156 || nStatus == 158 || nStatus == 167 || nStatus == 168 || nStatus == 169 || nStatus == 170
		|| (nStatus >= 240 && nStatus <= 249))
	{
		DWORD dwNow = ::TimeGet(TIME_SECOND);
		DWORD dwFinishTime = 0;
		QuerySpecialStatusEnd(nStatus, &dwFinishTime);
		if (dwNow >= dwFinishTime)
			DeleteSpecialStatus(nStatus);
	}

	if (bSynchro && !IsEffectEqual(dwOldEffect))
	{
		CMsgUserAttrib msg;
		if (msg.Create(GetID(), GetEffect(NULL)))
		{
			if (nStatus == STATUS_TEAMSPEED || nStatus == STATUS_SLOWDOWN1 || nStatus == STATUS_SLOWDOWN2 || nStatus == STATUS_PELT)
				msg.Append(_USERATTRIB_SPEED, AdjustSpeed(m_data.GetSpeed()));
			else if (nStatus == STATUS_MAXLIFE)
			{
				msg.Append(_USERATTRIB_MAXLIFE, GetMaxLife(1));
				msg.Append(_USERATTRIB_LIFE, GetLife());
			}
			else if (nStatus == STATUS_MAXENERGY || nStatus == 152)
			{
				msg.Append(_USERATTRIB_MAXENERGY, GetStatusMaxEnergy());
				msg.Append(_USERATTRIB_ENERGY, (int)GetInfoWord14A());
			}
			else if (nStatus == 74 || nStatus == 141)
			{
				msg.Append(_USERATTRIB_MAXMANA, GetMaxMana());
				msg.Append(_USERATTRIB_MANA, GetMana());
			}
			IF_OK(m_pMap)
				m_pMap->BroadcastBlockUserMsg(QueryMapThing(), &msg, INCLUDE_SELF);
			g_pMapGroupMsg->SendNpcMsg(ID_NONE, &msg);
			Statis()->m_dwPart1++;
		}
	}

	if (nStatus == 152)
		SendTaskDataAttrib(_USERATTRIB_MAXENERGY, SYNCHRO_TRUE);
	else if (nStatus == 164)
		SynchroLookFace();
	else if (nStatus == 174)
		SendTaskDataAttrib(_USERATTRIB_LOOKFACE, SYNCHRO_BROADCAST);
}
bool CUser::IsAlive()
{
	if ((GetStatus() & STATUS_DIE) == STATUS_DIE || this->GetLife() <= 0)
		return false;

	return true;
}

void CUser::SetFace(DWORD dwFace)
{

	DWORD dwLookFace = m_data.GetLookFace();
	dwLookFace = (dwLookFace-this->GetFace()*10000)+(dwFace%1000)*10000;

	m_data.SetLookFace(dwLookFace, true);
}

bool CUser::IsJumpPass(int x, int y, int nAlt)
{
	vector<POINT>	setLine;
	DDALineEx(GetPosX(), GetPosY(), x, y, setLine);

	int nSize = setLine.size();
	if(nSize <= 2)
		return true;
	ASSERT(x == setLine[nSize-1].x);
	ASSERT(y == setLine[nSize-1].y);
	float	fAlt	= (float)(GetMap()->GetFloorAlt(GetPosX(), GetPosY()) + nAlt) + 0.5;
	float	fDelta	= (float)(GetMap()->GetFloorAlt(x, y) - fAlt) / nSize;
	for(int i = 0; i < nSize; i++)
	{
		if(GetMap()->IsAltOver(setLine[i], (int)fAlt))
			return false;
	}

	return true;
}
bool CUser::IsArrowPass(int x, int y, int nAlt )
{
	return true;
	vector<POINT>	setLine;
	DDALineEx(GetPosX(), GetPosY(), x, y, setLine);
	int nSize = setLine.size();
	if(nSize <= 2)
		return true;
	ASSERT(x == setLine[nSize-1].x);
	ASSERT(y == setLine[nSize-1].y);
	float	fAlt	= (float)(GetMap()->GetFloorAlt(GetPosX(), GetPosY()) + nAlt) + 0.5;
	float	fDelta	= (float)(GetMap()->GetFloorAlt(x, y) - fAlt) / nSize;
	for(int i = 0; i < nSize; i++)
	{
		if(GetMap()->IsAltOver(setLine[i], (int)fAlt))
			return false;
		fAlt	+= fDelta;
	}

	return true;
}
enum { REMOTE_CALL_TEAM_CLOSE_EUDEMON = REMOTE_CALL_TEAM_HUNTKILL + 1, REMOTE_CALL_TEAM_CLOSE_EQUIP, REMOTE_CALL_TEAM_AUTOINVITE, REMOTE_CALL_TEAM_CLOSE };
bool	CUser::EquipMagicItem(CItem* pItem, int nPosition)
{
	int idxMagic = pItem->GetInt(ITEMDATA_MAGIC1);
	if(idxMagic != MAGIC_NONE && QueryMagic())
		ASSERT(QueryMagic()->EquipWeaponMagic(POSITION2MAGIC_ID(nPosition), MagicType(idxMagic), WEAPONMAGIC_LEVEL));

	return true;
}

bool	CUser::UnequipMagicItem(int nPosition)
{
	OBJID idMagic = POSITION2MAGIC_ID(nPosition);

	if (QueryMagic())
		QueryMagic()->UnequipWeaponMagic(idMagic);

	return true;
}

void	CUser::SynchroSupermanOrder(int nOrder)
{
	m_nSupermanOrder	= nOrder;

	SetAttrib(_USERATTRIB_SUPERMAP_ORDER, nOrder, SYNCHRO_TRUE);
}

void	CUser::CalcSupermanKills()
{
	if(IsGM() || m_nCurrSupermanKills < MIN_SUPERMAP_KILLS || m_nCurrSupermanKills <= m_nTopSupermanKills)
	{
		m_nCurrSupermanKills	= 0;
		return ;
	}

	m_nTopSupermanKills		= m_nCurrSupermanKills;
	m_nCurrSupermanKills	= 0;

	char	buf[sizeof(long)*2];
	VARIANT_SET0* pInfo = (VARIANT_SET0*)buf;
	pInfo->IntParam(0)	= GetID();
	pInfo->IntParam(1)	= m_nTopSupermanKills;
	MapGroup(PID)->QueryMsgPort()->Send(MSGPORT_WORLD, KERNEL_SUPERMANLIST, STRUCT_TYPE(buf), buf);
}

void	CUser::QuerySupermanSecs()
{
	char	buf[sizeof(long)*2];
	VARIANT_SET0* pInfo = (VARIANT_SET0*)buf;
	pInfo->IntParam(0)	= GetID();
	pInfo->IntParam(1)	= 0;
	MapGroup(PID)->QueryMsgPort()->Send(MSGPORT_WORLD, KERNEL_SUPERMANLIST, STRUCT_TYPE(buf), buf);
}

CUser*	CUser::FindAroundUser(OBJID id)
{
	IRole* pRole = FindAroundRole(id);
	CUser* pUser = NULL;
	if(pRole)
		pRole->QueryObj(OBJ_USER, IPP_OF(pUser));

	return pUser;
}

DWORD	CUser::GetInterAtkRate()
{
	if(QueryTransformation())
		return QueryTransformation()->GetInterAtkRate();

	int nRate = GetIntervalAtkRate();
	int nRateR = 0, nRateL = 0;
	if (m_pWeaponR && m_pWeaponR->IsWeapon())
		nRateR = m_pWeaponR->GetAtkSpeed();
	if (m_pWeaponL && m_pWeaponL->IsWeapon())
		nRateL = m_pWeaponL->GetAtkSpeed();

	if(nRateR && nRateL)
		nRate = (nRateR + nRateL) / 2;
	else if(nRateR)
		nRate = nRateR;
	else if(nRateL)
		nRate = nRateL;

	IStatus* pStatus = QueryStatus(STATUS_ATKSPEED);
	if (pStatus)
	{
		nRate	= ::CutTrail(0, AdjustData(nRate, pStatus->GetPower()));
		if (this->IsPM())
			this->SendSysMsg(_TXTATR_NORMAL, "atack speed+: %d", pStatus->GetPower());
	}

	return nRate;
}

DWORD	CUser::GetIntervalAtkRate()
{
	if(QueryTransformation())
		return QueryTransformation()->GetIntervalAtkRate();

	return USER_ATTACK_SPEED;
}

int	CUser::GetAttackRange(int nTargetSizeAdd)
{
	if(QueryTransformation())
		return QueryTransformation()->GetAttackRange(nTargetSizeAdd);

	int nRange = 1;
	int nRangeR = 0, nRangeL = 0;
	if (m_pWeaponR && m_pWeaponR->IsWeapon())
		nRangeR = m_pWeaponR->GetAtkRange();
	if (m_pWeaponL && m_pWeaponL->IsWeapon())
		nRangeL = m_pWeaponL->GetAtkRange();

	if(nRangeR && nRangeL)
		nRange = (nRangeR + nRangeL) / 2;
	else if(nRangeR)
		nRange = nRangeR;
	else if(nRangeL)
		nRange = nRangeL;

	nRange += (GetSizeAdd()+nTargetSizeAdd+1)/2;

	if (QueryMagic())
		nRange += QueryMagic()->GetExtendAtkRange(m_pWeaponR, m_pWeaponL);
	return nRange;
}

int	CUser::GetSizeAdd()
{
	if(QueryTransformation())
		return QueryTransformation()->GetSizeAdd();

	return 0;
}

int CUser::AdjustHitRate(int nHitRate)
{

	IStatus* pStatus = QueryStatus(69);
	if(pStatus)
		return ::CutTrail(0, AdjustData(nHitRate, pStatus->GetPower()));

	return nHitRate;
}

int CUser::AdjustAttack(int nAtk)
{
	int nAddAtk = 0;
	IStatus* pStatus = QueryStatus(STATUS_DEF2ATK);
	if (pStatus)
	{
		nAddAtk += ::CutTrail(0, MulDiv(this->GetDef(), pStatus->GetPower(), 100));
#ifdef _DEBUG
		this->SendSysMsg(_TXTATR_NORMAL, "attack adjust STATUS_DEF2ATK+: %d%% of def", pStatus->GetPower());
#endif
	}

	pStatus = QueryStatus(STATUS_ATTACK);
	if(pStatus)
	{
		nAddAtk += ::CutTrail(0, AdjustData(nAtk, pStatus->GetPower())) - nAtk;
#ifdef _DEBUG
		this->SendSysMsg(_TXTATR_NORMAL, "atack adjust STATUS_ATTACK+: %d", pStatus->GetPower());
#endif
	}

	pStatus = QueryStatus(STATUS_SUPER_ATK);
	if(pStatus)
	{
		nAddAtk += ::CutTrail(0, AdjustData(nAtk, pStatus->GetPower())) - nAtk;
#ifdef _DEBUG
		this->SendSysMsg(_TXTATR_NORMAL, "atack adjust STATUS_SUPER_ATK+: %d", pStatus->GetPower());
#endif
	}

	pStatus = QueryStatus(66);
	if (pStatus)
	{
		int nPower = ::CutRange(pStatus->GetPower(), 30000, 30100);
		nAddAtk += ::CutTrail(0, CRole::AdjustDataEx(nAtk, 60100 - nPower, 0)) - nAtk;
	}

	return ::CutTrail(0, MulDiv(nAtk + nAddAtk, GetEquipAddition(1) + 100, 100));
}

int CUser::AdjustDefence(int nDef)
{
	int nAddDef = 0;

	IStatus* pStatus = QueryStatus(STATUS_DEF2ATK);
	if (pStatus)
	{
#ifdef _DEBUG
		this->SendSysMsg(_TXTATR_NORMAL, "def adjust STATUS_DEF2ATK-: %d%%", pStatus->GetPower());
#endif
		nAddDef += ::CutTrail(0, MulDiv(nDef, 100-__max(100, pStatus->GetPower()), 100)) - nDef;
	}

	pStatus = QueryStatus(STATUS_DEFENCE3);
	if (!pStatus)
		pStatus = QueryStatus(STATUS_DEFENCE2);
	if (!pStatus)
		pStatus = QueryStatus(STATUS_DEFENCE1);
	if(pStatus)
	{
		nAddDef += ::CutTrail(0, AdjustData(nDef, pStatus->GetPower())) - nDef;
#ifdef _DEBUG
		this->SendSysMsg(_TXTATR_NORMAL, "def adjust STATUS_DEFENCE+: %d", pStatus->GetPower());
#endif
	}

	pStatus = QueryStatus(STATUS_SUPER_DEF);
	if(pStatus)
	{
		nAddDef += ::CutTrail(0, AdjustData(nDef, pStatus->GetPower())) - nDef;
#ifdef _DEBUG
		this->SendSysMsg(_TXTATR_NORMAL, "def adjust STATUS_SUPER_DEF+: %d", pStatus->GetPower());
#endif
	}

	pStatus = QueryStatus(STATUS_DEF2ATK);
	if (pStatus)
	{
#ifdef _DEBUG
		this->SendSysMsg(_TXTATR_NORMAL, "def adjust STATUS_DEF2ATK-: %d%%", pStatus->GetPower());
#endif
		return (::CutTrail(0, MulDiv(nDef+nAddDef, 100-__max(100, pStatus->GetPower()), 100)));
	}

	pStatus = QueryStatus(66);
	if (pStatus)
		nDef = ::CutTrail(0, CRole::AdjustDataEx(nDef, ::CutRange(pStatus->GetPower(), 30000, 30100) + 100, 0));

	pStatus = QueryStatus(126);
	if (pStatus)
		nDef = ::CutTrail(0, AdjustData(nDef, pStatus->GetPower()));

	return nDef + nAddDef;
}

int CUser::AdjustMagicAtk(int nAtk)
{
	IStatus* pStatus = QueryStatus(72);
	if(pStatus)
		nAtk = ::CutTrail(0, AdjustData(nAtk, pStatus->GetPower()));

	pStatus = QueryStatus(STATUS_SUPER_MATK);
	if(pStatus)
		nAtk = ::CutTrail(0, AdjustData(nAtk, pStatus->GetPower()));

	return ::CutTrail(0, MulDiv(nAtk, GetEquipAddition(1) + 100, 100));
}

int CUser::AdjustMagicDef(int nDef)
{
	int nAddDef = 0;
	IStatus* pStatus = QueryStatus(STATUS_SUPER_MDEF);
	if(pStatus)
		nAddDef += ::CutTrail(0, AdjustData(nDef, pStatus->GetPower()));

	pStatus = QueryStatus(STATUS_MAGICDEFENCE);
	if (pStatus)
		nAddDef += ::CutTrail(0, AdjustData(nDef, pStatus->GetPower()));

	pStatus = QueryStatus(126);
	if (pStatus)
		return nAddDef + ::CutTrail(0, AdjustData(nDef, pStatus->GetPower()));

	return nDef + nAddDef;
}

int CUser::AdjustBowDefence(int nDef)
{
	return nDef;
}

int CUser::AdjustWeaponDamage(int nDamage)
{

	int nAddition = GetEquipAddition(2);
	if(nAddition < -100)
		nAddition = -100;
	nDamage = ::CutTrail(0, MulDiv(nDamage, nAddition + 100, 100));

	nDamage=MulDiv(nDamage, GetDefence2(), DEFAULT_DEFENCE2);
	return nDamage;
}

DWORD CUser::AdjustSpeed(int nSpeed)
{
	if (!m_setStatus)
		return nSpeed;

	int nAddSpeed = 0;
	IStatus* pStatus = QueryStatus(STATUS_TEAMSPEED);
	if (pStatus)
		nAddSpeed += nSpeed * pStatus->GetPower()/100;

	pStatus = QueryStatus(STATUS_PELT);
	if (pStatus)
		nAddSpeed += ::CutTrail(0, AdjustData(nSpeed, pStatus->GetPower())) - nSpeed;

	pStatus = QueryStatus(STATUS_SLOWDOWN1);
	if (pStatus)
		nAddSpeed += ::CutTrail(0, AdjustData(nSpeed, pStatus->GetPower())) - nSpeed;

	pStatus = QueryStatus(STATUS_SLOWDOWN2);
	if (pStatus && (this->GetLife()*2 < this->GetMaxLife(1)))
	{
		nAddSpeed += ::CutTrail(0, AdjustData(nSpeed, pStatus->GetPower())) - nSpeed;
	}

	nSpeed = __min(255, __max(1, nSpeed + nAddSpeed));
	return nSpeed;
}

void CUser::SendBonusInfo(void)
{
	CAutoPtr<IRecordset> pRes(g_pMemDb->GetRecordset(GetID(), 15));
	if (!pRes)
		return;

	int nBonus = pRes->RecordCount();
	if (nBonus > 0)
	{
		this->SendSysMsg(_TXTATR_GM, STR_BONUS, nBonus);
	}
}

bool CUser::DoBonus(void)
{
	for (int i=ITEMPOSITION_BACKPACK; i<55; i++)
	{
		if (this->IsPackFull(i))
		{
			this->SendSysMsg(STR_BAG_FULL);
			return false;
		}
	}

	enum{
		BONUSDATA_ACTION = 0,
		BONUSDATA_ID,
		BONUSDATA_ACCOUNT,
	};

	char szSQL[256] = "";
	sprintf(szSQL, "SELECT * FROM %s WHERE id_account=%u and flag=0 LIMIT 1", _TBL_BONUS, this->GetAccountID());

	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL);
	if (!pRes || pRes->RecordCount() <= 0)
		return false;

	OBJID idRecord	=pRes->GetInt(BONUSDATA_ID);
	OBJID idAction	=pRes->GetInt(BONUSDATA_ACTION);

	DEBUG_TRY
	{
		if(!GameAction()->ProcessAction(idAction, this))
		{
			this->SendSysMsg(STR_BAG_FULL);
			return false;
		}

		::MyLogSave("gmlog/bonus", "###Bonus: AccountID(%u), Player(%u) take bonus(%u).", this->GetAccountID(), this->GetID(), idAction);

		char szSQL[256] = "";
		sprintf(szSQL, "UPDATE %s SET flag=1 WHERE id=%u LIMIT 1", _TBL_BONUS, idRecord);

		ASSERT(g_db.ExecuteSQL(szSQL));

		return true;
	}
	DEBUG_CATCH("DoBonus(void)")

	return false;
}

void CUser::RemoteCall(REMOTE_CALL0* pInfo)
{
	switch(pInfo->ucFuncType)
	{
	case	REMOTE_CALL_TEAM_HUNTKILL:
		{
			this->TeamHuntKill((OBJID)pInfo->IntParam[0], pInfo->IntParam[1], (const char*)pInfo->IntParam[2]);
		}
		break;
	case	REMOTE_CALL_DROP_LEADER:
		{
			CHECK(GetSynRank() == RANK_Leader);

			QuerySynAttr()->SetIdRank(pInfo->IntParam[0], pInfo->IntParam[1]);
		}
		break;
	case	REMOTE_CALL_LEAVE_SYN:
		{
			if(GetSynID() == pInfo->IntParam[0])
			{
				QuerySynAttr()->LeaveSyn(true, DELRECORD_FALSE, SYNCHRO_TRUE, false);
				SendSysMsg("You have been expelled from the /rank9999 by %s.", (char*)&pInfo->IntParam[1]);
			}
		}
		break;
	case	REMOTE_CALL_TEAM_CLOSE_MONEY:
		{
			CTeam* pTeam = GetTeam();
			if(pTeam)
			{
				if(pInfo->IntParam[0])
				{
					pTeam->SetCloseMoney(true);
					CMsgTeam MsgTeam;
					IF_OK(MsgTeam.Create(pTeam->GetLeader(),_MSGTEAM_CLOSEMONEYACCESS))
						this->SendMsg(&MsgTeam);
				}
				else
				{
					pTeam->SetCloseMoney(false);
					CMsgTeam MsgTeam;
					IF_OK(MsgTeam.Create(pTeam->GetLeader(),_MSGTEAM_OPENMONEYACCESS))
						this->SendMsg(&MsgTeam);
				}
			}
		}
		break;
	case	REMOTE_CALL_TEAM_CLOSE_ITEM:
		{
			CTeam* pTeam = GetTeam();
			if(pTeam)
			{
				if(pInfo->IntParam[0])
				{
					pTeam->SetCloseItem(true);
					CMsgTeam MsgTeam;
					IF_OK(MsgTeam.Create(pTeam->GetLeader(),_MSGTEAM_CLOSEITEMACCESS))
						this->SendMsg(&MsgTeam);
				}
				else
				{
					pTeam->SetCloseItem(false);
					CMsgTeam MsgTeam;
					IF_OK(MsgTeam.Create(pTeam->GetLeader(),_MSGTEAM_OPENITEMACCESS))
						this->SendMsg(&MsgTeam);
				}
			}
		}
		break;
	case	REMOTE_CALL_TEAM_CLOSE_GEM_ACCESS:
		{
			CTeam* pTeam = GetTeam();
			if(pTeam)
			{
				if(pInfo->IntParam[0])
				{
					pTeam->SetCloseGemAccess(true);
					CMsgTeam MsgTeam;
					IF_OK(MsgTeam.Create(pTeam->GetLeader(),_MSGTEAM_CLOSEGEMACCESS))
						this->SendMsg(&MsgTeam);
				}
				else
				{
					pTeam->SetCloseGemAccess(false);
					CMsgTeam MsgTeam;
					IF_OK(MsgTeam.Create(pTeam->GetLeader(),_MSGTEAM_OPENGEMACCESS))
						this->SendMsg(&MsgTeam);
				}
			}
		}
		break;
	case	REMOTE_CALL_TEAM_CLOSE_EUDEMON:
		{
			CTeam* pTeam = GetTeam();
			if(pTeam)
			{
				if(pInfo->IntParam[0])
				{
					pTeam->SetCloseEudemonAccess(true);
					CMsgTeam MsgTeam;
					IF_OK(MsgTeam.Create(pTeam->GetLeader(),_MSGTEAM_CLOSEEUDEMONACCESS))
						this->SendMsg(&MsgTeam);
				}
				else
				{
					pTeam->SetCloseEudemonAccess(false);
					CMsgTeam MsgTeam;
					IF_OK(MsgTeam.Create(pTeam->GetLeader(),_MSGTEAM_OPENEUDEMONACCESS))
						this->SendMsg(&MsgTeam);
				}
			}
		}
		break;
	case	REMOTE_CALL_TEAM_CLOSE_EQUIP:
		{
			CTeam* pTeam = GetTeam();
			if(pTeam)
			{
				if(pInfo->IntParam[0])
				{
					pTeam->SetCloseEquipAccess(true);
					CMsgTeam MsgTeam;
					IF_OK(MsgTeam.Create(pTeam->GetLeader(),_MSGTEAM_CLOSEEQUIPACCESS))
						this->SendMsg(&MsgTeam);
				}
				else
				{
					pTeam->SetCloseEquipAccess(false);
					CMsgTeam MsgTeam;
					IF_OK(MsgTeam.Create(pTeam->GetLeader(),_MSGTEAM_OPENEQUIPACCESS))
						this->SendMsg(&MsgTeam);
				}
			}
		}
		break;
	case	REMOTE_CALL_TEAM_AUTOINVITE:
		{
			CTeam* pTeam = GetTeam();
			if(pTeam)
			{
				CMsgTeam MsgTeam;
				if(pInfo->IntParam[0])
				{
					pTeam->SetCloseAutoInvite(true);
					IF_OK(MsgTeam.Create(pTeam->GetLeader(),_MSGTEAM_CLOSEAUTOINVITE))
						this->SendMsg(&MsgTeam);
				}
				else
				{
					pTeam->SetCloseAutoInvite(false);
					IF_OK(MsgTeam.Create(pTeam->GetLeader(),_MSGTEAM_OPENAUTOINVITE))
						this->SendMsg(&MsgTeam);
				}
			}
		}
		break;
	case	REMOTE_CALL_TEAM_CLOSE:
		{
			CTeam* pTeam = GetTeam();
			if(pTeam)
			{
				CMsgTeam MsgTeam;
				if(pInfo->IntParam[0])
				{
					IF_OK(MsgTeam.Create(pTeam->GetLeader(),_MSGTEAM_CLOSETEAM))
						this->SendMsg(&MsgTeam);
				}
				else
				{
					IF_OK(MsgTeam.Create(pTeam->GetLeader(),_MSGTEAM_OPENTEAM))
						this->SendMsg(&MsgTeam);
				}
			}
		}
		break;
	}
}

bool CUser::Transform(DWORD dwType, int nKeepSecs, bool bSynchro )
{
	bool bBack = false;

	if(m_pTransformation)
	{
		m_pTransformation->Release();
		m_pTransformation = NULL;
		bBack = true;
	}

	CNpcType* pType = MonsterType()->GetObj(dwType);
	CHECKF(pType);

	CTransformation* pTransform = CTransformation::CreateNew();
	IF_OK(pTransform)
	{
		IF_OK(pTransform->Create(this, pType))
		{
			m_pTransformation = pTransform;
			m_tTransformation.Startup(nKeepSecs);
			if(bSynchro)
				SynchroTransform();

			this->StopMine();
			return true;
		}
		else
			pTransform->Release();
	}

	if(bBack)
		SynchroTransform();

	return false;
}

void CUser::AbortTransform()
				{ SAFE_RELEASE(m_pTransformation); SynchroTransform(); }

bool CUser::SynchroTransform()
{
	CMsgUserAttrib	msg;
	IF_OK( msg.Create(GetID(), _USERATTRIB_LOOKFACE, GetLookFace()) && msg.Append(_USERATTRIB_MAXLIFE, GetMaxLife()) && msg.Append(_USERATTRIB_LIFE, GetLife()) && msg.Append(_USERATTRIB_SIZEADD, GetSizeAdd()) )
		BroadcastRoomMsg(&msg, INCLUDE_SELF);

	this->BroadcastTeamLife(true);

	return true;
}

bool CUser::CallPet(OBJID idMonsterType, int x, int y, int nKeepSecs )
{
	KillCallPet();

	CMonster* pMonster = NpcManager()->CreateCallPet(this, idMonsterType, x, y);
	CHECKF(pMonster);
	m_pCallPet = pMonster->QueryLink();

	if(nKeepSecs)
		m_tCallPet.Startup(nKeepSecs);
	else
		m_tCallPet.Clear();

	return true;
}

void CUser::KillCallPet(bool bNow )
{
	if(!m_pCallPet)
		return ;

	if(!m_pCallPet->IsDeleted())
		m_pCallPet->DelMonster(bNow);
}

OBJID CUser::GetCallPetID()			{ CMonster* pCallPet = m_pCallPet; if(pCallPet) return pCallPet->GetID(); return ID_NONE; }

bool CUser::IsSimpleMagicAtk	()
{ return QueryTransformation() && QueryTransformation()->GetMagicType() != ID_NONE; }

int CUser::GetSimpleMagicHitRate()
{ IF_OK(QueryTransformation()) return QueryTransformation()->GetMagicHitRate(); else return 100; }

void CUser::SendLight()
{
	int	nKeepSecs = 0;

	CMsgAction	msg;
	IF_OK(msg.Create(GetID(), GetPosX(), GetPosY(), nKeepSecs, actionMapARGB, GetMap()->GetLight()))
		SendMsg(&msg);
}

void CUser::AwardSynWarScore(CNpc* pNpc, int nScore)
{
	CHECK(pNpc);
	CHECK(nScore > 0);

	int nAddMoney	= MulDiv(nScore, SYNWAR_MONEY_PERCENT, 100);
	if(nAddMoney > 0)
	{
		CSyndicate* pSyn = SynManager()->QuerySyndicate(pNpc->GetSynID());
		if(pSyn)
		{
			nAddMoney	= (int)::CutOverflow((__int64)nAddMoney, pSyn->GetInt64(SYNDATA_MONEY));
			pSyn->AddMoney(-1*nAddMoney, true);
			this->GainMoney(nAddMoney, SYNCHRO_TRUE);
			m_nSynWarMoney	+= nAddMoney;
		}
	}

	if(GetSynID() == ID_NONE || GetSynID() == pNpc->GetSynID())
		return ;

	CSyndicate* pSyn = SynManager()->QuerySyndicate(GetSynID());
	if(pSyn)
	{
		int nAddProffer = MulDiv(nScore, SYNWAR_PROFFER_PERCENT, 100);
		if(nAddProffer && QuerySynAttr())
			QuerySynAttr()->AddProffer(nAddProffer);

		pSyn = pSyn->GetMasterSyn();
		pSyn->AddSynWarScore(pNpc->GetID(), nScore);
	}
}
bool CUser::IsHostileSynMember	(CUser* pTarget)
{
	IF_NOT (pTarget)
		return false;

	OBJID idSynTarget	= pTarget->GetSynID();
	OBJID idSyn			= this->GetSynID();
	if (ID_NONE != idSynTarget && ID_NONE != idSyn)
	{
		CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
		if (pSyn && pSyn->IsHostile(idSynTarget))
			return true;
	}

	return false;
}

CSyndicate* CUser::GetSyndicate(void)
{
	if(this->GetSynID() != ID_NONE)
		return SynManager()->QuerySyndicate(this->GetSynID());

	return NULL;
}

void CUser::SetRecordPos(OBJID idMap, DWORD dwX, DWORD dwY, BOOL bUpdate )
{
	PROCESS_ID idProcess = MapManager()->GetProcessID(idMap);
	CHECK(idProcess != PROCESS_NONE);
	if(idProcess == m_idProcess)
	{
		CGameMap* pMap = MapManager()->GetGameMap(idMap);
		IF_NOT (pMap)
			return;

		IF_NOT(pMap->IsStandEnable(dwX, dwY))
			return;
	}

	m_data.SetRecordPos(idMap, dwX, dwY, bUpdate);
}

bool CUser::KickBack()
{
	if(!this->IsSynchro())
		return false;

	CMsgAction	msg;
	IF_OK(msg.Create(GetID(), GetPosX(), GetPosY(), GetDir(), actionKickBack, GetPosX(), GetPosY()))
		SendMsg(&msg);

	this->SetSynchro(false);
	return true;
}

bool CUser::Synchro()
{
	CMsgAction	msg;
	IF_OK(msg.Create(GetID(), GetPosX(), GetPosY(), GetDir(), actionSynchro, GetPosX(), GetPosY()))
		SendMsg(&msg);

	this->SetSynchro(false);
	return true;
}

OBJID CUser::GetMateID()
{
	if(!IsMarried())
		return ID_NONE;

	if(m_idPart102 == ID_NONE)
	{
		SQLBUF	szSQL;
		sprintf(szSQL, "SELECT id FROM %s where name='%s' LIMIT 1", _TBL_USER, GetMate());
		CAutoPtr<IRecordset> pRes = _Database(PID)->CreateNewRecordset(szSQL);
		if(pRes)
			m_idPart102 = pRes->GetInt(0);
	}

	return m_idPart102;
}

int CUser::AdjustExp(IRole* pTarget, int nRawExp, bool bNewbieBonusMsg)
{
	CHECKF(pTarget);

	int nExp = nRawExp;
	if(nExp <= 0)
		return 0;

	nExp = CBattleSystem::AdjustExp(this, pTarget, nExp);
	CNpc* pNpc = NULL;
	pTarget->QueryObj(OBJ_NPC, IPP_OF(pNpc));

	CItem* pExpBall = GetEquipItemByPos(12);
	if(!(pExpBall && !IsExpBallRefineFull() && pExpBall->IsType(ITEMTYPE_kind40) && pExpBall->GetInt(ITEMDATA_DATA) < 1000000))
	{
		__int64 i64AddExp = 0;
		if(pTarget->IsMonster())
		{
			if(QueryEudemonOfficial())
				i64AddExp = (__int64)QueryEudemonOfficial()->GetPart33() * nExp / 1000;
		}
		else if(pNpc && pNpc->IsNpcKindA())
		{
			if(QueryEudemonOfficial() && QueryEudemonOfficial()->GetPart16() == 1)
				i64AddExp = (__int64)QueryEudemonOfficial()->GetPart33() * nExp / 1000;
		}
		nExp = (int)__min(nExp + i64AddExp, (__int64)0x7FFFFFFF);
	}

	if (pTarget->IsMonster() || (pNpc && pNpc->IsNpcKindA()))
	{
		CTutor* pTutor = QueryTutor();
		if (pTutor && pTutor->GetInfo()->dwBetrayalFlag == 0)
			nExp = MulDiv(nExp, 110, 100);
	}

	IStatus* pStatus = this->QueryStatus(STATUS_TEAMEXP);
	if (pStatus)
		nExp = ::CutTrail(0, MulDiv(nExp, 100+pStatus->GetPower(), 100));

	pStatus = this->QueryStatus(STATUS_ADJUST_EXP);
	if (pStatus)
		nExp = ::CutTrail(0, AdjustData(nExp, pStatus->GetPower()));

	pStatus = this->QueryStatus(151);
	if (pStatus)
		nExp = ::CutTrail(0, MulDiv(nExp, 100+pStatus->GetPower(), 100));

	if (pNpc && pNpc->IsNpcKindA())
		nExp = __max(nExp / 5, 1);

	return nExp;
}
bool CUser::CheckCrime(IRole* pRole)
{
	CHECKF(pRole);
	if(!pRole->IsEvil())
	{
		if (!GetMap()->IsSynMap() && !GetMap()->IsPkGameMap() && !GetMap()->IsDeadIsland() && !GetMap()->IsInRegionType(0x4000, GetPosX(), GetPosY()) && !QueryStatus(159))
			SetCrimeStatus(STATUS_CRIME, CRIME_KEEP_SECS);
		return true;
	}

	OBJID idSyn = GetMap()->GetSynID();
	if(idSyn != ID_NONE && pRole->GetSynID() == idSyn)
	{
		CNpc* pNpc;
		if(pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)) && pNpc->IsNpcKindA())
			return false;

		if (!GetMap()->IsSynMap() && !GetMap()->IsPkGameMap() && !GetMap()->IsDeadIsland() && !GetMap()->IsInRegionType(0x4000, GetPosX(), GetPosY()) && !QueryStatus(159))
			SetCrimeStatus(STATUS_SYNCRIME, CRIME_KEEP_SECS);
		return true;
	}

	return false;
}

bool CUser::IsImmunity(IRole* pRole)
{
	CHECKF(pRole);

	const bool	ATK_IT = false;
	const bool	IMMUNITY = true;
	OBJID idRole = pRole->GetID();

	if(QueryStatus(159))
	{
		if(IsPkAllowed(pRole) && pRole->IsAlive() && GetID() != pRole->GetID())
			return ATK_IT;
		return IMMUNITY;
	}

	if(IsSceneID(idRole))
	{
		CNpc* pNpc;
		pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc));
		if(pNpc && !pNpc->IsBeAtkable(false))
			return true;
		return false;
	}
	else if(IsNpcID(idRole))
	{
		return !CheckRelation(pRole);
	}

	CUser* pOwnerUser = pRole->QueryOwnerUser();
	if(pOwnerUser)
	{
		CGameMap* pMap = pOwnerUser->GetMap();
		if(pMap)
		{
			if(pMap->GetID() == 1000 || pMap->GetID() == 2000 || pMap->GetID() == 3000 || pMap->GetID() == 2010)
			{
				if(pOwnerUser->GetLev() <= 30 || this->GetLev() <= 30)
					return IMMUNITY;
			}
		}

		if(this->GetPk() >= 1000 && pOwnerUser->GetPk() < PKVALUE_BLACKNAME && !pOwnerUser->QueryStatus(STATUS_CRIME))
			return IMMUNITY;

		if(pMap && pMap->IsInRegionType(0x08, pOwnerUser->GetPosX(), pOwnerUser->GetPosY()))
			return IMMUNITY;
	}

	OBJID idOwner = ID_NONE;
	CUser* pUser = pRole->QueryOwnerUser();
	if(pUser)
		idOwner = pUser->GetID();
	{
		switch(this->GetPkMode())
		{
		case	PKMODE_FREE:
			return false;
			break;

		case	PKMODE_SAFE:
			return true;
			break;

		case	PKMODE_TEAM:
			{
				CTeam* pTeam = this->GetTeam();
				if(pTeam && pTeam->IsTeamMember(idOwner))
					return true;

				if (this->GetFriend(idOwner))
					return true;

				if (pUser && this->IsMate(pUser))
					return true;

				bool bImmunity = false;
				if (pUser && this->GetSynID() != ID_NONE)
				{
					if (this->GetSynID() == pUser->GetSynID())
						bImmunity = true;
					else
					{
						CSyndicate* pSyn = SynManager()->QuerySyndicate(this->GetSynID());
						if (pSyn)
						{
							if (pSyn->IsNearSyn(pUser->GetSynID())
								|| pSyn->IsFriendly(pUser->GetSynID()))

								bImmunity = true;
						}
					}
					if (this->IsMate(pUser))
						bImmunity = true;
				}
				return bImmunity;
			}
			break;

		case	PKMODE_ARRESTMENT:
			{
				if(pRole->IsEvil())
					return false;
				return true;
			}
			break;

		case	PKMODE_SYNDICATE:
			{
				bool bImmunity = false;
				if (pUser && this->GetSynID() != ID_NONE && this->GetSynID() == pUser->GetSynID())
					bImmunity = true;
				return bImmunity;
			}
			break;

		default:
			ASSERT(!"switch pk mode");
			break;
		}

		return false;
	}
}

void CUser::SetCrimeStatus(int nStatus , int nTime )
{
	ASSERT(nStatus == STATUS_CRIME || nStatus == STATUS_SYNCRIME);

	int nPower = 1;
	QueryRole()->AttachStatus(nStatus, nPower, nTime, 0, 0, 0, 0);
	CMonster* pCallPet = m_pCallPet;
	if(pCallPet)
		pCallPet->AttachStatus(nStatus, nPower, nTime, 0, 0, 0, 0);
	for (int i=0; i<GetEudemonAmount(); i++)
	{
		CEudemon* pEudemon = QueryEudemonByIndex(i);
		if (pEudemon)
			pEudemon->AttachStatus(nStatus, nPower, nTime, 0, 0, 0, 0);
	}
}
bool CUser::IsBeAtkable(DWORD dwData)
{
	if(QueryStatus(STATUS_PK_PROTECT) || m_pCallPet&&m_pCallPet->IsInsteadMagic())
		return false;
	if(!QueryStatus(STATUS_LOCK))
		return true;
	if(!(BYTE)dwData)
		return false;
	return QueryStatus(137) != NULL;
}

void CUser::ProcessMsgAction(int nAction, int nData, OBJID id)
{
	switch(nAction)
	{
	case actionQueryMedal:
		{
			CMsgDataArray	msg;
			IF_OK(msg.Create(_DATAARRAY_ACTION_MEDAL, strlen(this->GetMedal()), this->GetMedal()))
				SendMsg(&msg);
		}
		break;
	case actionDelMedal:
		{
			char* ptr = strchr(this->GetMedal(), nData);
			if(ptr)
			{
				memcpy(ptr, ptr+1, (ptr - this->GetMedal()));
			}
		}
		break;
	case actionQueryHonorTitle:
		{
			CMsgDataArray	msg;
			IF_OK(msg.Create(_DATAARRAY_ACTION_HONORTITLE, strlen(this->GetTitle()), this->GetTitle()))
				SendMsg(&msg);
		}
		break;
	case actionDelHonorTitle:
		{
			char* ptr = strchr(this->GetTitle(), nData);
			if(ptr)
			{
				memcpy(ptr, ptr+1, (ptr - this->GetTitle()));
			}
		}
		break;
	case actionSelectHonorTitle:
		{
		}
		break;
	default:
		ASSERT(!"CUser::ProcessMsgAction");
	}
}
bool CUser::AddBadge()
{
	CItem* pBadge = NULL;
	pBadge	= QueryPackage()->GetWPGBadge();

	if(pBadge && pBadge->GetInt(ITEMDATA_AMOUNT) == 1)
	{
		pBadge->SetInt(ITEMDATA_AMOUNT, 2);

		CMsgItem	msg;
		IF_OK(msg.Create(pBadge->GetID(), ITEMACT_SYNCHRO_AMOUNT, pBadge->GetInt(ITEMDATA_AMOUNT)))
			SendMsg(&msg);

		return true;
	}

	return false;
}

bool CUser::DelAllBadge()
{
	CItem* pBadge = NULL;

	while (pBadge = QueryPackage()->GetWPGBadge())
	{
		EraseItem(pBadge->GetID(), SYNCHRO_TRUE);
	}

	return true;
}

bool CUser::CallOutEudemon(OBJID idItem)
{
	CEudemon* pEudemon = QueryEudemonPackage()->QueryEudemonByItemID(idItem);
	if(!pEudemon)
		return false;

	if(GetEquipItemByPos(9))
		return false;

	if(pEudemon->GetLev() >= this->GetLev() + 10)
	{
		SendSysMsg("The Eudemon's level is too high; you cannot summon it for now.");
		return false;
	}

	if(QueryCombineRole()->GetMemberAmount() + GetCallOutEudemonAmount() >= GetMedalSelect())
	{
		SendSysMsg("You can summon at most %d Eudemons at a time.", GetMedalSelect());
		return false;
	}

	if(pEudemon->IsKind42or52())
	{
		int nCount = 0;
		int nAmount = QueryEudemonPackage()->Size();
		for(int i = 0; i < nAmount; i++)
		{
			CEudemon* pEud = QueryEudemonPackage()->QueryEudemonByIndex(i);
			if(pEud && (pEud->IsPart12() || pEud->IsShowAsOwner()) && pEud->IsKind42or52())
				nCount++;
		}
		if(nCount >= 2)
			return false;
	}

	POINT	pos;
	pos.x	= GetPosX();
	pos.y	= GetPosY();
	IF_OK(this->GetMap())
		GetMap()->FindDropItemCell(5, &pos);

	if(IsMounted() && GetMountedEudemonID() == pEudemon->GetID())
		Dismount(0);

	bool bRet = false;
	DEBUG_TRY
	bRet = pEudemon->CallOut(pos.x, pos.y);
	DEBUG_CATCH("Eudemon::Callout")

	if(bRet && pEudemon->IsRebornOrEvolved())
	{
		BATTLECHANGE_INFO info;
		info.pItem		= NULL;
		info.pEudemon	= pEudemon;
		info.nType		= 1;
		UpdateBattleValue(&info);
	}

	return true;
}

void CUser::CallBackEudemon(OBJID idEudemonItem, int nMk)
{
	CEudemon* pEudemon = QueryEudemonPackage()->QueryEudemonByItemID(idEudemonItem);
	if(pEudemon)
		pEudemon->CallBack();
}

void CUser::CallBackAllEudemon(bool bFlag)
{
	for(int i = 0; i < QueryEudemonPackage()->Size(); i++)
	{
		CEudemon* pEudemon = QueryEudemonPackage()->QueryEudemonByIndex(i);
		if(pEudemon)
			pEudemon->CallBack();
	}
}
CEudemon* CUser::QueryEudemonByItemID(OBJID idItem)
{
	CHECKF(idItem != ID_NONE && m_pEudemonPackage);
	return m_pEudemonPackage->QueryEudemonByItemID(idItem);
}

CEudemon* CUser::QueryEudemonByID(OBJID idEudemon)
{
	CHECKF(idEudemon != ID_NONE && m_pEudemonPackage);
	return m_pEudemonPackage->QueryEudemon(idEudemon);
}

CEudemon* CUser::QueryEudemonByIndex(int nIndex)
{
	CHECKF(m_pEudemonPackage);
	return m_pEudemonPackage->QueryEudemonByIndex(nIndex);
}

CEudemon* CUser::QueryDeadCallOutEudemon()
{ return QueryEudemonPackage()->QueryDeadCallOutEudemon(); }
bool CUser::EvolveEudemon(OBJID idItem, int nType, OBJID idNpc)
{
	CHECKF(m_pEudemonPackage);
	CEudemon* pEudemon = m_pEudemonPackage->QueryEudemonByItemID(idItem);
	if(!pEudemon || !pEudemon->IsAlive())
		return false;

	if(nType == EVO_SECOND_LEVEL && pEudemon->QueryEudemonData()->GetInt(EUDEMONDATA_CARD_ID) == 0)
	{
		CNpc* pNpc;
		if(!GetMap()->QueryObj(GetPosX(), GetPosY(), OBJ_NPC, idNpc, IPP_OF(pNpc)))
			return false;
	}

	if(!pEudemon->IsEvolveEnable(nType))
	{
		SendSysMsg("Error: the Eudemon cannot evolve!");
		return false;
	}

	if(!pEudemon->IsPart12())
	{
		SendSysMsg("A Eudemon must be summoned to evolve.");
		return false;
	}

	return pEudemon->Evolve(nType);
}

void CUser::DetachEudemonStatus(int nStatus)
{
	if(!m_pEudemonPackage)
		return;

	for(int i = 0; i < m_pEudemonPackage->Size(); i++)
	{
		CEudemon* pEudemon = m_pEudemonPackage->QueryEudemonByIndex(i);
		if(pEudemon)
			pEudemon->DetachStatus(nStatus);
	}
}
bool CUser::CreateEnemy()
{
	CAutoPtr<IRecordset> pRes(g_pMemDb->GetRecordset(GetID(), 5));
	return m_pEnemy->Create(m_idProcess, this, pRes);
}

bool CUser::CreateMagic()
{
	CAutoPtr<IRecordset> pRes(g_pMemDb->GetRecordset(GetID(), 13));
	if (m_pMagic && m_pMagic->CreateAll(pRes))
		return true;
	return false;
}

bool CUser::CreateSkill()
{
	CAutoPtr<IRecordset> pRes(g_pMemDb->GetRecordset(GetID(), 14));
	if (m_pSkill && m_pSkill->LoadInfo(pRes))
		return true;
	return false;
}

bool CUser::CreateUserStorage()
{
	CHECKF(!m_pUserStorage);
	m_pUserStorage = new CUserStorage;
	CHECKF(m_pUserStorage);

	CAutoPtr<IRecordset> pRes(g_pMemDb->GetRecordset(GetID(), 19));
	IF_OK(m_pUserStorage->Create(this, pRes))
		return true;
	return false;
}

bool CUser::CreateEudemonPackage(IDatabase* pDb)
{
	m_pEudemonPackage = new CEudemonPackage;
	CHECKF(m_pEudemonPackage);
	return m_pEudemonPackage->Create(m_idProcess, this);
}

bool CUser::CreateTaskDetail()
{
	m_pTaskDetail = CTaskDetail::CreateNew();
	CAutoPtr<IRecordset> pRes(g_pMemDb->GetRecordset(GetID(), 20));
	IF_NOT(m_pTaskDetail && m_pTaskDetail->CreateByRes(this, pRes))
		return false;
	return true;
}

bool CUser::CreateSynAttr()
{
	CAutoPtr<IRecordset> pRes(g_pMemDb->GetRecordset(GetID(), 21));
	IF_NOT(m_pSyn && m_pSyn->Create(pRes))
		return false;
	return true;
}

void CUser::SendEudemonInfo(CUser* pTarget)
{
	CHECK(m_pEudemonPackage);
	for(int i = 0; i < m_pEudemonPackage->Size(); i++)
	{
		CEudemon* pEudemon = m_pEudemonPackage->QueryEudemonByIndex(i);
		if(pEudemon)
		{
			CMsgItemInfo msg;
			IF_OK(msg.Create(pEudemon->QueryEudemonItem(),ITEMINFO_QUERY_OTHER, this->GetID()))
				pTarget->SendMsg(&msg);

			pEudemon->SendInfo(pTarget);
			pEudemon->SendAllAttrib(pTarget, 2, false);
			if(pEudemon->QueryMagic())
				pEudemon->QueryMagic()->SendInfoToClient(pTarget);
			pEudemon->SendChartInfo(pTarget, false);
		}
	}
}
void CUser::SendAllEudemonInfo()
{
	CHECK(m_pEudemonPackage);
	for(int i = 0; i < m_pEudemonPackage->Size(); i++)
	{
		CEudemon* pEudemon = m_pEudemonPackage->QueryEudemonByIndex(i);
		CMsgAction	msg;
		if(msg.Create(pEudemon->GetID(), 0, 0, 0, 210, pEudemon->GetItemID()))
			SendMsg(&msg);
		if(pEudemon)
		{
			pEudemon->SendAllAttrib(false);
			if(pEudemon->QueryMagic())
				pEudemon->QueryMagic()->SendInfoToClient();
		}
	}
}

void CUser::SendEudemonAttrib(OBJID idEudemon)
{
	if(GetLev() < 100 && GetMoney() < 10000)
		return;

	CEudemon* pEudemon = QueryEudemonPackage()->QueryEudemon(idEudemon);
	if(!pEudemon || !pEudemon->IsRebornOrEvolved())
		return;

	if(GetLev() < 100)
		SpendMoney(10000, SYNCHRO_TRUE);

	pEudemon->SendAllAttrib(true);
	CMsgEudemonAttrib	msg;
	if(msg.Create(pEudemon->GetItemID(), 0x24, pEudemon->GetInt(EUD_LIFE_GROW_RATE), 7))
	{
		msg.Append(0x25, pEudemon->GetInt(EUD_PHYATK_GROW_RATE));
		msg.Append(0x26, pEudemon->GetInt(EUD_PHYATK_GROW_RATE_MAX));
		msg.Append(0x27, pEudemon->GetInt(EUD_MAGICATK_GROW_RATE));
		msg.Append(0x28, pEudemon->GetInt(EUD_MAGICATK_GROW_RATE_MAX));
		msg.Append(0x29, pEudemon->GetInt(EUD_PHYDEF_GROW_RATE));
		msg.Append(0x2A, pEudemon->GetInt(EUD_MAGICDEF_GROW_RATE));
		SendMsg(&msg);
	}
}

void CUser::KillTargetHookA(IRole* pAtker, IRole* pTarget)
{
	if(GetMap()->GetType() & 0x8000)
		return;
	if(GetMap()->IsInRegionType(0x2000, GetPosX(), GetPosY()))
		return;
	if(GetMap()->GetType() & 0x0200)
		return;

	CTeam* pTeam = GetTeam();
	if(!pTeam)
		return;

	for(int i = 0; i < pTeam->GetMemberAmount(); i++)
	{
		OBJID idMember = pTeam->GetMemberByIndex(i);
		if(idMember == GetID())
			continue;

		CUser* pMember = UserManager()->GetUser(idMember);
		if(pMember && pMember->GetMapID() == pMember->GetMapID() && pMember->IsAlive()
				&& abs(pMember->GetPosX() - pTarget->GetPosX()) <= 32 && abs(pMember->GetPosY() - pTarget->GetPosY()) <= 32)
		{
			int setInfo[6] = { EXP_SOURCE_KillFromTeamShare, 0, 0, 0, 0, 0 };
			int nExp = pMember->EudemonActionB(pAtker, (DWORD)pTarget, (DWORD)setInfo, 1, 1);
			pMember->KillTargetHookB(pAtker, pTarget);
			this->AwardTeamTutorExp(pMember, nExp);
		}
	}
}

void CUser::AwardTeamTutorExp(CUser* pMember, int nExp)
{
	CHECK(pMember);
	if(nExp <= 0)
		return;

	bool bStudent = (GetStudent(pMember->GetID()) != NULL);
	int nLev = this->GetLev();
	int nMemberLev = pMember->GetLev();
	int nTutorExp = 0;
	int nProffer = 0;
	if(bStudent)
	{
		if(nLev - nMemberLev < 30)
			return;
		nTutorExp	= nExp / 11;
		nProffer	= nExp / 13;
	}
	else
	{
		if(nMemberLev >= nLev || nLev < 40 || nMemberLev >= 70)
			return;
		nTutorExp	= nExp / 15;
		nProffer	= nExp / 25;
	}

	if(ConfigSet()->IsOpen(6005))
	{
		int nFatigue = GetFatigueState();
		if(nFatigue == 2)
			return;
		if(nFatigue == 1)
		{
			nTutorExp	/= 2;
			nProffer	/= 2;
		}
	}

	CSynAttr* pSynAttr = QuerySynAttr();
	if(pSynAttr && GetSynID() != ID_NONE && nTutorExp > 0 && pMember->GetSynID() == GetSynID())
		pSynAttr->AddTrainProffer(nProffer);

	AddTutorProfit(::ExpToUpLevTimeF(nTutorExp, nMemberLev));
}

void CUser::KillTargetHookB(IRole* pAtker, IRole* pTarget)
{
	CEudemonPackage* pPackage = QueryEudemonPackage();
	CHECK(pPackage);

	if(QueryStatus(STATUS_XPFULL) && GetTeam())
	{
		CUser* pLeader = UserManager()->GetUser(GetTeam()->GetLeader());
		IF_OK(pLeader)
		{
			CTeam* pTeam = pLeader->GetTeam();
			for(int i = 0; i < pPackage->Size(); i++)
			{
				CEudemon* pEudemon = pPackage->QueryEudemonByIndex(i);
				if(pEudemon && pEudemon->IsAlive())
				{
					if(pEudemon->IsPart12() && abs(pEudemon->GetPosX() - pTarget->GetPosX()) <= 32 && abs(pEudemon->GetPosY() - pTarget->GetPosY()) <= 32
							|| pEudemon->IsPart28())
						pTeam->AwardEudemonXpShareKill(pAtker, pTarget, pEudemon);
				}
			}

			for(int i = 0; i < QueryCombineRole()->GetMemberAmount(); i++)
			{
				CEudemon* pEudemon = NULL;
				IRole* pRole = QueryCombineRole()->GetMemberByIndex(i);
				if(pRole && pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
					pTeam->AwardEudemonXpShareKill(pAtker, pTarget, pEudemon);
			}
			return;
		}
	}

	for(int i = 0; i < pPackage->Size(); i++)
	{
		CEudemon* pEudemon = pPackage->QueryEudemonByIndex(i);
		if(pEudemon && pEudemon->GetID() != pAtker->GetID() && pEudemon->IsAlive())
		{
			if(pEudemon->IsPart12() && abs(pEudemon->GetPosX() - pTarget->GetPosX()) <= 32 && abs(pEudemon->GetPosY() - pTarget->GetPosY()) <= 32
					|| pEudemon->IsPart28())
				pEudemon->AwardKillExp(pAtker, pTarget, true, 0);
		}
	}

	for(int i = 0; i < QueryCombineRole()->GetMemberAmount(); i++)
	{
		CEudemon* pEudemon = NULL;
		IRole* pRole = QueryCombineRole()->GetMemberByIndex(i);
		if(pRole && pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)) && pEudemon->GetID() != pAtker->GetID())
			pEudemon->AwardKillExp(pAtker, pTarget, true, 0);
	}
}
bool CUser::UseSkillAtk(OBJID idDes)
{
	return false ;
}
void CUser::UpdateEquipmentExp()
{
	if(!m_bIsEnableWarGhostExp)
		return;

	if(m_tEquipWarGhostExp.ToNextTime())
	{
		for(int i=ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)

		{
			if(m_arrTimeOutForEquipExp[i-ITEMPOSITION_EQUIPBEGIN].IsActive()
				&& m_arrTimeOutForEquipExp[i-ITEMPOSITION_EQUIPBEGIN].ToNextTime())
			{
				CItemPtr pItem = GetEquipItemByPos(i);
				if(pItem && pItem->HasForgeLev())
				{
					pItem->WarGhostLevelUpgrade(this);

#ifdef _DEBUG
					char szInfo[255];
					sprintf(szInfo,"Item %s: war soul Exp %d",pItem->GetStr(ITEMDATA_NAME),pItem->GetInt(ITEMDATA_WARGHOSTEXP));
					this->SendSysMsg(_TXTATR_NORMAL,szInfo);
#endif

					if(pItem->GetWarGhostLevel()==MAX_LEVEL_WARLEVEL-1)
						UpdateEquipmentExp_Startup(i,EQUIPMENT_EXP_ADD_SECS_AFTER9);
					else if(pItem->GetWarGhostLevel()>=MAX_LEVEL_WARLEVEL)
						UpdateEquipmentExp_Stop(i);

					if(pItem->GetWarGhostLevel()>=MAX_LEVEL_WARLEVEL-1)
					{
						m_arrEquipIncExp[i-ITEMPOSITION_EQUIPBEGIN]++;

						if(pItem->IsWeapon())
						{
							if(m_arrEquipIncExp[i-ITEMPOSITION_EQUIPBEGIN]>=WEAPON_UPEXP_MAXVALUE)
								UpdateEquipmentExp_Stop(i);
						}
						else if(pItem->IsArmor())
						{
							if(m_arrEquipIncExp[i-ITEMPOSITION_EQUIPBEGIN]>=ARMOR_UPEXP_MAXVALUE)
								UpdateEquipmentExp_Stop(i);
						}
						else if(pItem->IsNecklace())
						{
							if(m_arrEquipIncExp[i-ITEMPOSITION_EQUIPBEGIN]>=NECKLACE_UPEXP_MAXVALUE)
								UpdateEquipmentExp_Stop(i);
						}
						else if(pItem->IsShoes())
						{
							if(m_arrEquipIncExp[i-ITEMPOSITION_EQUIPBEGIN]>=SHOE_UPEXP_MAXVALUE)
								UpdateEquipmentExp_Stop(i);
						}
						else if(pItem->IsBangle()||pItem->IsRing())
						{
							if(m_arrEquipIncExp[i-ITEMPOSITION_EQUIPBEGIN]>=BANGLE_UPEXP_MAXVALUE)
								UpdateEquipmentExp_Stop(i);
						}
					}
				}
			}
		}
	}
}

void CUser::UpdateEquipmentExp_Stop(DWORD dwPos)
{
	DEBUG_TRY

	IF_NOT(dwPos>=ITEMPOSITION_EQUIPBEGIN && dwPos<ITEMPOSITION_EQUIPEND)
		return;

	m_arrTimeOutForEquipExp[dwPos-ITEMPOSITION_EQUIPBEGIN].Clear();
	m_arrEquipIncExp[dwPos-ITEMPOSITION_EQUIPBEGIN] = 0;

	DEBUG_CATCH("void CUser::UpdateEquipmentExp_Stop(DWORD dwPos)")
}
void CUser::UpdateEquipmentExp_Startup(DWORD dwPos,int nSecs)
{
	DEBUG_TRY

	IF_NOT(dwPos>=ITEMPOSITION_EQUIPBEGIN && dwPos<ITEMPOSITION_EQUIPEND)
		return;

	m_arrTimeOutForEquipExp[dwPos-ITEMPOSITION_EQUIPBEGIN].Startup(nSecs);

	DEBUG_CATCH("void CUser::UpdateEquipmentExp_Startup(DWORD dwPos)")
}
void CUser::UpdateEquipmentExp_Init()
{
	DEBUG_TRY

	if(DateStamp()!= this->GetLastLogin())
		m_bIsEnableWarGhostExp = true;

	for(int i=ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; ++i)
	{
		m_arrTimeOutForEquipExp[i-ITEMPOSITION_EQUIPBEGIN].Clear();
		m_arrEquipIncExp[i-ITEMPOSITION_EQUIPBEGIN] = 0;
	}

	if(DateStamp()!=this->GetLastLogin())
	{
		time_t	tCurr = time(NULL);

		tm	tmComp;
		memset(&tmComp, 0, sizeof(tm));
		tmComp.tm_year	= DateStamp()/10000 - 1900;
		tmComp.tm_mon	= (DateStamp()/100)%100 - 1;
		tmComp.tm_mday	= DateStamp()%100;

		time_t	tCur = mktime(&tmComp);

		memset(&tmComp, 0, sizeof(tm));
		tmComp.tm_year	= GetLastLogin()/10000 - 1900;
		tmComp.tm_mon	= (GetLastLogin()/100)%100 - 1;
		tmComp.tm_mday	= GetLastLogin()%100;

		time_t	tLast = mktime(&tmComp);

		time_t tResult = tCur - tLast;
		int nDays = tResult/86400 - 1;

		m_tEquipWarGhostExp.Startup(WARGHOST_CHECK_INTERVAL);
		for(int i=ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
		{
			CItemPtr pItem = GetEquipItemByPos(i);
			if(pItem)
			{
				pItem->WarGhostLevelDec(nDays*2);

				if(pItem->GetWarGhostLevel()==MAX_LEVEL_WARLEVEL)
					continue;
				if(pItem->GetWarGhostLevel()==MAX_LEVEL_WARLEVEL-1 )
					UpdateEquipmentExp_Startup(i,EQUIPMENT_EXP_ADD_SECS_AFTER9);
				else if(pItem->GetWarGhostLevel()< MAX_LEVEL_WARLEVEL-1 )
					UpdateEquipmentExp_Startup(i,EQUIPMENT_EXP_ADD_SECS);
			}
		}
	}

	DEBUG_CATCH("void CUser::UpdateEquipmentExp_Init()S")
}

void CUser::AddMoney(DWORD dwMoney)
{
	AddAttrib(_USERATTRIB_MONEY,dwMoney,true);
}
DWORD CUser::GetLastLogin()
{
	return this->m_data.GetLastLogin();
}
bool CUser::IsEmbedGemType(int nGemType)
{
	for(int i=ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		CItemPtr pItem = GetEquipItemByPos(i);
		if(pItem)
		{
			if(pItem->GetInt(ITEMDATA_GEMTYPE)==nGemType)
				return true;
		}
	}
	return false;
}

bool CUser::FlyToMainMap()
{
	if(!GetMap() || GetMap()->IsInRegionType(0x200, GetPosX(), GetPosY()) || (GetMap()->GetType() & 0x1000000) || QueryBooth() || QueryStatus(157))
		return false;
	if (QueryMagic())
	{
		if (QueryMagic()->IsInLaunch())
			return false;
		QueryMagic()->AbortMagic();
	}
	if(QueryStatus(154))
		return false;

	OBJID idMap = this->GetMapID();
	idMap = (idMap/1000)*1000;

	CGameMap * pMap=MapManager()->QueryMap(idMap);

	if(pMap)
	{
		OBJID idRebornMap ;
		POINT pt;
		pMap->GetRebornMap(&idRebornMap,&pt);

		CGameMap* pRebornMap = MapManager()->GetGameMap(idRebornMap);
		if(pRebornMap && pRebornMap->IsTeleportDisable())
			return false;

		ProcessOnMove(MOVEMODE_CHGMAP);

		if(this->FlyMap(idRebornMap,pt.x,pt.y) == FLYMAP_NORMAL)
		{
			m_tEnergy.Update();
			ProcessAfterMove();
			return true;
		}
		else
			return false;
	}
	else
	{
		SendSysMsg(STR_ACTION_USER_FLYTOMAINMAP_ERROR);
		return false;
	}

}
int CUser::GetAvailableSynFund()
{
	CSyndicate * pSyn = this->GetSyndicate();
	if (pSyn)
	{
		return MulDiv((int)pSyn->GetInt64(SYNDATA_MONEY),1,2);
	}
	return 0;
}
bool CUser::FlyMapRect(OBJID idMap, int x0, int y0, int x1, int y1)
{
	if(idMap == ID_NONE)
		return false;
	CGameMap* pMap = MapManager()->GetGameMap(idMap);
	if(!pMap)
		return false;

	if (QueryMagic())
		QueryMagic()->AbortMagic();

	x1++;
	y1++;
	for(int i = 10; i >= 0; i--)
	{
		int nPosX = ::RandGet(x1) + x0;
		int nPosY = ::RandGet(y1) + y0;
		if(pMap->IsStandEnable(nPosX, nPosY))
		{
			FlyMap(idMap, nPosX, nPosY);
			return true;
		}
	}
	return false;
}

bool CUser::FlyToRandomPos(OBJID idMap)
{
	if(idMap == ID_NONE)
		return FlyToRandomPos();

	CGameMap* pMap = MapManager()->GetGameMap(idMap);
	if(!pMap)
		return false;

	int nPosX = 0;
	int nPosY = 0;
	for(int i = 10; i >= 0; i--)
	{
		if(pMap->GetRandomPos(nPosX, nPosY) && !pMap->IsInRegionType(0x200, nPosX, nPosY) && !(pMap->GetType() & 0x1000000)
				&& pMap->IsStandEnable(nPosX, nPosY))
		{
			FlyMap(idMap, nPosX, nPosY);
			return true;
		}
	}
	return false;
}

bool CUser::FlyToRandomPos()
{
	if(!GetMap() || GetMap()->IsInRegionType(0x200, GetPosX(), GetPosY()) || (GetMap()->GetType() & 0x1000000) || QueryStatus(157) || QueryBooth() || QueryStatus(154))
		return false;
	if (QueryMagic())
	{
		if (QueryMagic()->IsInLaunch())
			return false;
		QueryMagic()->AbortMagic();
	}
	int nPosX = 0;
	int nPosY = 0;

	for(int i = 10; i >= 0; i--)
	{
		if (GetMap()->GetRandomPos(nPosX,nPosY) && !GetMap()->IsInRegionType(0x200, nPosX, nPosY) && !(GetMap()->GetType() & 0x1000000))
		{
			m_tEnergy.Update();
			ActiveTransPos(nPosX, nPosY);
			return true;
		}
	}
	return false;
}
bool CUser::SendFreeUnionMagicInfo()
{
	CHECKF(m_pFreeUnionMagicSet);
	int nDeadLoop = 0;
	for(int i = 0; i < m_pFreeUnionMagicSet->GetAmount(); i++)
	{
		DEAD_LOOP_BREAK(nDeadLoop, 10)
		CFreeUnionMagic* pFreeUnionMagic = m_pFreeUnionMagicSet->GetObjByIndex(i);
		IF_NOT(pFreeUnionMagic)
			continue;

		CMsgFreeUnionMagicInfo	msg;
		if(msg.Create(pFreeUnionMagic->GetID(), 0, GetID(), pFreeUnionMagic->GetInt(FREEUNIONMAGICDATA_MAGIC1), pFreeUnionMagic->GetInt(FREEUNIONMAGICDATA_MAGIC2),
				pFreeUnionMagic->GetInt(FREEUNIONMAGICDATA_MAGIC3), pFreeUnionMagic->GetInt(FREEUNIONMAGICDATA_MAGIC4)))
			SendMsg(&msg);
	}
	return true;
}

bool CUser::CombineEudemon(OBJID idEudemonItem)
{
	CEudemon* pEudemon = QueryEudemonPackage()->QueryEudemonByItemID(idEudemonItem);
	if(!pEudemon || !pEudemon->IsAlive() || !pEudemon->IsPart12())
		return false;
	if(!(pEudemon->GetInt(EUD_BASE_ABLE_MASK) & 1))
		return false;
	if(pEudemon->GetFidelity() < 50)
		return false;

	int nLev = this->GetLev();
	if(nLev < 10)
	{
		SendSysMsg("Your level is too low to merge.");
		return false;
	}

	int nMaxAmount = 0;
	if(nLev < 15)
		nMaxAmount = 1;
	else
		nMaxAmount = (nLev >= 20) + 2;
	if(QueryCombineRole()->GetMemberAmount() >= nMaxAmount)
	{
		SendSysMsg("You have merged the most Eudemons you can; you cannot merge more.");
		return false;
	}

	if(QueryCombineRole()->QueryMember(pEudemon->GetID()))
		return false;

	pEudemon->CallBack();
	pEudemon->m_bPart23 = 0;
	QueryCombineRole()->AddMember(pEudemon->QueryRole());

	CMsgItem	msg;
	if(msg.Create(pEudemon->GetItemID(), ITEMACT_ATTACH_EUDEMON, 0xFF))
		SendMsg(&msg);

	pEudemon->QueryTalent()->AttachAllStatus();
	pEudemon->SyncLife(true);
	return true;
}

bool CUser::RefreshEudemon(OBJID idEudemonItem)
{
	CEudemon* pEudemon = QueryEudemonPackage()->QueryEudemonByItemID(idEudemonItem);
	if(!pEudemon)
		return false;

	if(!QueryCombineRole()->QueryMember(pEudemon->GetID()))
		return false;

	QueryCombineRole()->DelMember(pEudemon->GetID());
	pEudemon->m_bPart23 = 1;

	CMsgItem	msg;
	if(msg.Create(pEudemon->GetItemID(), ITEMACT_DETACH_EUDEMON, 0xFF))
		SendMsg(&msg);

	pEudemon->QueryTalent()->RefreshAllStatus();
	pEudemon->SyncLife(true);
	return true;
}
CCombineRole* CUser::QueryCombineRole()
{
	if(!m_pCombineRole)
	{
		m_pCombineRole = CCombineRole::CreateNew();
		CHECKF(m_pCombineRole);
		m_pCombineRole->Create(m_idProcess, this);
	}
	return m_pCombineRole;
}

bool CUser::QueryObj(OBJID idObjType, void** ppv)
{
	*ppv = NULL;
	if(idObjType == OBJ_USER)
		return *ppv = this, true;
	if(idObjType == 0x1000000 && QueryCombineRole()->GetMainRole())
		return *ppv = QueryCombineRole(), true;
	return false;
}

int CUser::GetTypeDataByIndex(int nIndex)
{
	int nData = 0;
	for(int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		CItem* pItem = GetEquipItemByPos(i);
		if(pItem)
			nData += pItem->GetGemAttrEx(nIndex);
	}
	return __min(nData, 100);
}

IRole* CUser::QuerySelfRole()
{
	CCombineRole* pCombine = NULL;
	if(QueryObj(0x1000000, IPP_OF(pCombine)))
		return pCombine->GetMainRole();
	return this;
}

void CUser::SelfRoleAction(DWORD dw0, DWORD dw1, DWORD dw2)
{
	IRole* pGhostFrom = (IRole*)dw0;	int nAdjust = dw2;
	CHECK(nAdjust != 0);
	CHECK(pGhostFrom != NULL);
	if(IsProfession(3))
	{
		int nExp = MulDiv(CRole::AdjustDataEx(pGhostFrom->GetMaxLife(1), nAdjust, 0), 5, 100);
		AwardBattleExp(__max(0, nExp), true, 0);
		CMsgInteract msg;
		if(msg.Create(33, GetID(), pGhostFrom->GetID(), GetPosX(), GetPosY(), dw1))
			BroadcastRoomMsg(&msg, INCLUDE_SELF);
	}
}

void CUser::ClsTeamXp(bool bDetachStatus)
{
	SetTeamXP(0);
	if(bDetachStatus)
		DetachStatus(120);
	CTeam* pTeam = GetTeam();
	if(pTeam)
		pTeam->StopTeamXP(GetID());
}

bool CUser::IsTeamXpState()
{
	return QueryStatus(120) != NULL;
}

bool CUser::BurstTeamXp()
{
	if(m_nTeamXP < 100)
		return false;
	if(!QueryStatus(120))
	{
		AttachStatus(120, 0, 120, 0, 0, 0, 0);
		CMsgAction msg;
		msg.Create(GetID(), GetPosX(), GetPosY(), GetDir(), actionStartTeamXp, 0, 0);
		SendMsg(&msg);
	}
	return true;
}

void CUser::SetTeamXP(int nPercent)
{
	if(nPercent >= 0 && nPercent <= 100)
		SetAttrib(_USERATTRIB_TEAM_XP, nPercent, SYNCHRO_TRUE);
}

bool CUser::IsTeamXpMember()
{
	CTeam* pTeam = GetTeam();
	if(pTeam)
		return pTeam->IsTeamXPMember(GetID());
	return false;
}

int CUser::ShareDamage(IRole* pAtker, int nDamage, DAMAGE_INFO* pInfo)
{
	CHECKF(m_pEudemonPackage && pInfo);
	if(IsProfession(1) || IsProfession(3) || QueryStatus(68))
	{
		vector<CEudemon*> setEudemon;
		for(int i = 0; i < m_pEudemonPackage->Size(); i++)
		{
			CEudemon* pEudemon = m_pEudemonPackage->QueryEudemonByIndex(i);
			if(pEudemon && pEudemon->IsAlive() && pEudemon->IsPart12() && pEudemon->GetLife() > 1)
				setEudemon.push_back(pEudemon);
		}
		if(setEudemon.size())
		{
			DWORD dwShare = setEudemon.size() + 1;
			if((DWORD)nDamage >= dwShare)
			{
				DWORD dwEach = (DWORD)nDamage / dwShare;
				for(DWORD j = 0; j < setEudemon.size(); j++)
				{
					CEudemon* pEudemon = setEudemon[j];
					DWORD dwPart = __min(dwEach, pEudemon->GetLife() - 1);
					pEudemon->AddAttrib(_USERATTRIB_LIFE, -1*(int)dwPart, SYNCHRO_TRUE);
					pEudemon->BeAttack(false, pAtker, dwPart, true);
					pAtker->SendDamageMsg(pEudemon->GetID(), dwPart, NULL);
					nDamage			-= dwPart;
					pInfo->nLifeLost	+= dwPart;
				}
			}
		}
	}

	CTeam* pTeam = NULL;
	if(IsMarried() && (pTeam = GetTeam()) != NULL && m_idPart102 && pTeam->IsTeamMember(m_idPart102))
	{
		CGameMap* pMap = GetMap();
		CUser* pMate = QueryMateUser();
		if(pMate && pMate->IsAlive() && pMap && !(pMap->GetType() & 0x08000000)
				&& pMate->GetMapID() == GetMapID()
				&& abs(GetPosX() - pMate->GetPosX()) <= 18 && abs(GetPosY() - pMate->GetPosY()) <= 18)
		{
			if(!QueryStatus(159) || !IsPkAllowed(pAtker))
			{
				int nPart = nDamage / 2;
				if((DWORD)nPart >= pMate->GetLife() - 1)
					nPart = pMate->GetLife() - 1;
				if(nPart > 0)
				{
					pMate->AddAttrib(_USERATTRIB_LIFE, -1*nPart, SYNCHRO_TRUE);
					pMate->BeAttack(false, pAtker, nPart, true);
					nDamage			-= nPart;
					pInfo->nLifeLost	+= nPart;
					pInfo->dwDmgStyle	|= 4;
					pAtker->SendDamageMsg(pMate->GetID(), nPart, pInfo);
				}
			}
		}
	}
	return nDamage;
}

int CUser::GetStatusMaxEnergy()
{
	int nMaxEnergy = m_data.m_Info.usMaxEnergy;
	IStatus* pStatus = QueryStatus(STATUS_MAXENERGY);
	if(pStatus)
		nMaxEnergy = ::CutTrail(0, AdjustData(m_data.m_Info.usMaxEnergy, pStatus->GetPower(), 100));
	if(QueryStatus(152))
		nMaxEnergy = nMaxEnergy * 150 / 100;
	CEudemonOfficial* pOfficial = QueryEudemonOfficial();
	if(pOfficial)
		nMaxEnergy += pOfficial->GetPart21();
	return nMaxEnergy;
}

void CUser::OnTargetStatus125(OBJID idTarget)
{
	m_idStatus125Target = idTarget;
}

void CUser::ClrTargetStatus125()
{
	if(m_idStatus125Target)
	{
		IRole* pRole = RoleManager()->QueryRole(m_idStatus125Target);
		if(pRole)
			pRole->DetachStatus(125);
		m_idStatus125Target = ID_NONE;
	}
}

template<class T> struct MK_STLVEC { T* pFirst; T* pLast; T* pEnd;
	int size() const { return pLast - pFirst; }	int Size() const { return size(); }	T& operator[](int idx) { MK_STLVEC& m_set = *this; ASSERT(idx>=0 && idx<m_set.size()); return pFirst[idx]; }
	void reserve(int n) { if(n <= pEnd - pFirst) return; int nSize = size(); pFirst = (T*)realloc(pFirst, n*sizeof(T)); pLast = pFirst + nSize; pEnd = pFirst + n; }
	void resize(int n, const T& x) { if(n <= size()) { pLast = pFirst + n; return; } reserve(n); while(pLast < pFirst + n) *pLast++ = x; }
	void push_back(const T& x) { if(pLast == pEnd) reserve(size() ? size()*2 : 1); *pLast++ = x; }	void clear() { pLast = pFirst; } };
struct MK_STLSTR { char* pFirst; char* pLast; char* pEnd;
	void assign(const char* psz) { int n = strlen(psz); if(!pFirst || n >= pEnd - pFirst) { pFirst = (char*)realloc(pFirst, n+1); pEnd = pFirst + n + 1; } memcpy(pFirst, psz, n+1); pLast = pFirst + n; }
	void release() { free(pFirst); pFirst = pLast = pEnd = NULL; } };
inline void MkStlVecFree(void* pVec) { free(((MK_STLVEC<char>*)pVec)->pFirst); memset(pVec, 0, 0x0C); }
#define MK_STLVEC_OF(T, m)	MK_STLVEC<T>& m = *(MK_STLVEC<T>*)this->m
struct MK_APPLYFRIEND { OBJID idFriend; DWORD dwTickCount; };
bool	GmActionLog(DWORD d1, DWORD d2, DWORD d3, DWORD d4, DWORD d5, DWORD d6, DWORD d7, DWORD d8, DWORD d9);

const int	MAX_APPLYFRIENDID_AMOUNT		= 20;
bool CUser::IsFriendApplied(OBJID FriendId)
{	MK_STLVEC_OF(MK_APPLYFRIEND, m_ApplyFriendidArray);
	CHECKF(FriendId);
	int nLoop = 0;
	for(int i = 0; i < m_ApplyFriendidArray.Size(); i++)
	{
		DEAD_LOOP_BREAK(nLoop, MAX_APPLYFRIENDID_AMOUNT)
		if(m_ApplyFriendidArray[i].idFriend == FriendId)
			return true;
	}
	return false;
}

void CUser::AddFriendApply(OBJID FriendId)
{	MK_STLVEC_OF(MK_APPLYFRIEND, m_ApplyFriendidArray);
	CHECK(FriendId);
	int nEmptyIndex = -1;
	int nMinTickCountIndex = -1;
	DWORD dwMinTickCount = 0xFFFFFFFF;
	int nLoop = 0;
	for(int i = 0; i < m_ApplyFriendidArray.Size(); i++)
	{
		DEAD_LOOP_BREAK(nLoop, MAX_APPLYFRIENDID_AMOUNT)
		if(nEmptyIndex == -1 && m_ApplyFriendidArray[i].idFriend == ID_NONE)
		{
			nEmptyIndex = i;
			continue;
		}
		if(m_ApplyFriendidArray[i].idFriend == FriendId)
		{
			m_nApplyFriendAmount++;
			m_ApplyFriendidArray[i].dwTickCount = m_nApplyFriendAmount;
			return;
		}
		if(dwMinTickCount >= m_ApplyFriendidArray[i].dwTickCount)
		{
			nMinTickCountIndex = i;
			dwMinTickCount = m_ApplyFriendidArray[i].dwTickCount;
		}
	}

	if(nEmptyIndex >= 0 && nEmptyIndex < m_ApplyFriendidArray.Size())
	{
		m_ApplyFriendidArray[nEmptyIndex].idFriend = FriendId;
		m_nApplyFriendAmount++;
		m_ApplyFriendidArray[nEmptyIndex].dwTickCount = m_nApplyFriendAmount;
		return;
	}

	if(m_ApplyFriendidArray.Size() >= MAX_APPLYFRIENDID_AMOUNT)
	{
		IF_OK(nMinTickCountIndex>=0 && nMinTickCountIndex<MAX_APPLYFRIENDID_AMOUNT)
		{
			m_ApplyFriendidArray[nMinTickCountIndex].idFriend = FriendId;
			m_nApplyFriendAmount++;
			m_ApplyFriendidArray[nMinTickCountIndex].dwTickCount = m_nApplyFriendAmount;
		}
		return;
	}
	nMinTickCountIndex = m_ApplyFriendidArray.Size();	MK_APPLYFRIEND infoZero = { ID_NONE, 0 };
	m_ApplyFriendidArray.resize(nMinTickCountIndex + 1, infoZero);
	IF_OK(nMinTickCountIndex<m_ApplyFriendidArray.Size())
	{
		m_ApplyFriendidArray[nMinTickCountIndex].idFriend = FriendId;
		m_nApplyFriendAmount++;
		m_ApplyFriendidArray[nMinTickCountIndex].dwTickCount = m_nApplyFriendAmount;
	}
}

void CUser::DelFriendApply(OBJID FriendId)
{	MK_STLVEC_OF(MK_APPLYFRIEND, m_ApplyFriendidArray);
	CHECK(FriendId);
	int nLoop = 0;
	for(int i = 0; i < m_ApplyFriendidArray.Size(); i++)
	{
		DEAD_LOOP_BREAK(nLoop, MAX_APPLYFRIENDID_AMOUNT)
		if(m_ApplyFriendidArray[i].idFriend == FriendId)
			m_ApplyFriendidArray[i].idFriend = ID_NONE;
	}
}

void CUser::SetTeamMemberAmount(BYTE ucAmount, bool bSynchro)
{
	m_ucTeamMemberAmount = ucAmount;
	if(bSynchro)
	{	CMsgTeamMemberInfo	MsgTeamMemberInfo;
		IF_OK(MsgTeamMemberInfo.Create(TEAMMEMBERINFO_MEMBERAMOUNT,GetID(),m_ucTeamMemberAmount))
			BroadcastRoomMsg(&MsgTeamMemberInfo, INCLUDE_SELF);
	}
}

void CUser::SetTeamShareExp(DWORD dwTeamShareExp, bool bSynchro)
{
	m_dwTeamShareExp = dwTeamShareExp;
	OBJID idLeader = GetID();
	if(GetTeam())
		idLeader = GetTeam()->GetLeader();
	if(bSynchro)
	{
		CMsgTeamMemberInfo	MsgTeamMemberInfo;
		IF_OK(MsgTeamMemberInfo.Create(TEAMMEMBERINFO_TEAMSHAREEXP,idLeader,dwTeamShareExp))
			SendMsg(&MsgTeamMemberInfo);
	}
}

void CUser::AddTeamStatus(BYTE ucStatus, bool bSynchro)
{
	m_ucTeamStatus |= ucStatus;
	if(bSynchro)
	{	CMsgTeamMemberInfo	MsgTeamMemberInfo;
		IF_OK(MsgTeamMemberInfo.Create(TEAMMEMBERINFO_TEAMSTATUS,GetID(),m_ucTeamStatus))
			BroadcastRoomMsg(&MsgTeamMemberInfo, INCLUDE_SELF);
	}
}

void CUser::DelTeamStatus(BYTE ucStatus, bool bSynchro)
{
	m_ucTeamStatus &= ~ucStatus;
	if(bSynchro)
	{	CMsgTeamMemberInfo	MsgTeamMemberInfo;
		IF_OK(MsgTeamMemberInfo.Create(TEAMMEMBERINFO_TEAMSTATUS,GetID(),m_ucTeamStatus))
			BroadcastRoomMsg(&MsgTeamMemberInfo, INCLUDE_SELF);
	}
}

CEudemon* CUser::QueryExpGuardEudemon(int nType)
{
	for(int i = 0; i < QueryEudemonPackage()->Size(); i++)
	{
		CEudemon* pEudemon = QueryEudemonPackage()->QueryEudemonByIndex(i);
		if(pEudemon && pEudemon->QueryTalent()->CanTalentWork(nType, pEudemon))
			return pEudemon;
	}
	return NULL;
}

bool CUser::JumpPosRand(int nPosX, int nPosY, int nRangeX, int nRangeY, bool bMk5)
{
	if(bMk5)
	{
		if(GetMap()->IsInRegionType(0x400, GetPosX(), GetPosY()) || (GetMap()->GetType() & 0x02000000) || QueryStatus(157))
			return false;
		if(QueryMagic())
		{
			if(QueryMagic()->IsInLaunch())
				return false;
			QueryMagic()->AbortMagic(false);
		}
	}

	CGameMap* pMap = GetMap();
	CHECKF(pMap);
	for(int i = 0; i < 20; i++)
	{
		int x = nPosX - nRangeX + ::RandGet(nRangeX*2 + 1);
		int y = nPosY - nRangeY + ::RandGet(nRangeY*2 + 1);
		if(pMap->IsStandEnable(x, y)
				&& (!bMk5 || (!pMap->IsInRegionType(0x400, x, y) && !(pMap->GetType() & 0x02000000))))
		{
			ActiveTransPos(x, y);
			return true;
		}
	}
	return false;
}

int CUser::FlyNearUser(CUser* pTarget)
{
	if(!pTarget || m_pBooth)
		return FLYMAP_ERROR;
	if(QueryMagic())
	{
		if(QueryMagic()->IsInLaunch())
			return FLYMAP_ERROR;
		QueryMagic()->AbortMagic(false);
	}
	CGameMap* pMap = pTarget->GetMap();
	if(!pMap)
		return FLYMAP_ERROR;
	int nPosX = pTarget->GetPosX();
	int nPosY = pTarget->GetPosY();
	if(!GetMap())
		return FLYMAP_ERROR;
	for(int i = -5; i <= 5; i++)
	{
		for(int j = -5; j <= 5; j++)
		{
			if((i != 0 || j != 0) && pMap->IsStandEnable(nPosX + i, nPosY + j))
				return FlyMap(pMap->GetID(), nPosX + i, nPosY + j);
		}
	}
	return FLYMAP_ERROR;
}

const USHORT	actionTransSpell_light		= 223;
bool CUser::UseTransScroll(CUser* pTarget, int nMode)
{
	if(!pTarget || m_pBooth)
		return false;
	if(QueryMagic())
	{
		if(QueryMagic()->IsInLaunch())
			return false;
		QueryMagic()->AbortMagic(false);
	}
	CTeam* pTeam = pTarget->GetTeam();
	if(!pTeam)
		return false;
	int nPosX = pTarget->GetPosX();
	int nPosY = pTarget->GetPosY();
	if(GetMap())
	{
		for(int i = -5; i <= 5; i++)
		{
			for(int j = -5; j <= 5; j++)
			{
				if(i == 0 && j == 0)
					continue;
				int x = nPosX + i, y = nPosY + j;
				if(GetMap()->IsStandEnable(x, y) && !GetMap()->IsInRegionType(0x200, x, y) && !(GetMap()->GetType() & 0x01000000))
				{
					ActiveTransPos(x, y);
					if(nMode == 0)
					{
						pTeam->BroadcastTeamSysMsg(this, "%s used the magic of a teleport scroll, crossed the gate of space and appeared beside %s.", GetName(), pTarget->GetName());
						CMsgAction msg;
						IF_OK(msg.CreateA(GetID(),0,0,actionTransSpell_light))
							BroadcastRoomMsg(&msg, INCLUDE_SELF);
					}
					return true;
				}
			}
		}
	}
	SendSysMsg("The destination does not allow entry by teleport scroll.");
	return false;
}

bool CUser::IsEudemonEquipQuery()
{
	if(GetEquipItemByPos(ITEMPOSITION_MOUNT))
		return false;
	if(!QueryStatus(46) || !QueryMagic() || !QueryMagic()->HaveFlag1Magic())
		return false;

	AttachStatus(150, 0, 86400, 0, 0, 0, 0);
	for(int i = 0; i < QueryEudemonPackage()->Size(); i++)
	{
		CEudemon* pEudemon = QueryEudemonPackage()->QueryEudemonByIndex(i);
		if(pEudemon && pEudemon->IsPart12() && pEudemon->IsAlive())
			pEudemon->IsEudemonEquipQuery();
	}
	return true;
}

void CUser::EudemonEquipAction()
{
	if(!QueryStatus(150))
		return;
	DetachStatus(150);
	if(QueryStatus(46))
		ClsXpVal(true);
	if(!m_pEudemonPackage)
		return;
	for(int i = 0; i < m_pEudemonPackage->Size(); i++)
	{
		CEudemon* pEudemon = m_pEudemonPackage->QueryEudemonByIndex(i);
		if(pEudemon && pEudemon->QueryStatus(150))
			pEudemon->EudemonEquipAction();
	}
}

int CUser::GetExpBallUsage()
{
	DWORD dwUsage = m_data.m_Info.dwExpBallUsage;
	if((DWORD)(::DateStamp(0) % 10000) == dwUsage / 10)
		return dwUsage % 10 + 1;
	return 0;
}

int CUser::GetExpCrystalUsage()
{
	DWORD dwUsage = m_data.m_Info.dwExpCrystalUsage;
	if((DWORD)(::DateStamp(0) % 10000) == dwUsage / 10)
		return dwUsage % 10 + 1;
	return 0;
}

int CUser::CalcLevExpRate(__int64 i64Exp, int nLev)
{
	if(nLev >= ConfigSet()->GetType2001())
		return 0;
	CLevExpData* pData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), nLev);
	IF_NOT(pData)
		return 0;
	return (int)::MulDivInt64(i64Exp, (__int64)100000, pData->GetInt64(LEVEXPDATA_USRUPLEVEXP));
}

bool CUser::CalcExpAdjust(__int64 i64Exp, MK_UPLEV_INFO* pAdjust)
{
	CHECKF(pAdjust);
	int		nUpLev		= 0;
	double	dExpRate	= 0;
	int		nLev		= GetLev();
	__int64	i64CurExp	= GetExp();
	__int64	i64ExpUsed	= 0;
	if(ConfigSet()->IsOpen(6005))
	{
		int nFatigue = GetFatigueState();
		if(nFatigue == 1)
			i64Exp = i64Exp / 2;
		else if(nFatigue == 2)
			i64Exp = 0;
	}
	if(i64Exp == 0)
		pAdjust->bPart119 = true;

	int nLoop = 0;
	while(i64Exp >= 0)
	{
		if(nLev >= ConfigSet()->GetType2001())
		{
			dExpRate = 0;
			break;
		}
		CLevExpData* pData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), nLev);
		IF_NOT(pData)
			return false;
		__int64 n64UpLevExp		= pData->GetInt64(LEVEXPDATA_USRUPLEVEXP);
		__int64 nUpLevNeedExp	= n64UpLevExp - i64CurExp;
		CHECKF(n64UpLevExp > 0 && nUpLevNeedExp > 0 && nUpLevNeedExp >= 0);
		if(i64Exp >= nUpLevNeedExp)
		{
			nUpLev++;
			i64CurExp	= 0;
			nLev++;
			i64ExpUsed	+= nUpLevNeedExp;
		}
		else
		{
			dExpRate = (double)i64CurExp * 100000 / n64UpLevExp + (double)i64Exp * 100000 / n64UpLevExp;
		}
		i64Exp -= nUpLevNeedExp;
		nLoop++;
		CHECKF(nLoop < 100);
	}
	pAdjust->sUpLev = nUpLev;	pAdjust->dExpRate = dExpRate;
	return true;
}

bool CUser::CalcExpPointAdjust(int nPoint, MK_UPLEV_INFO* pAdjust, bool b3)
{
	CHECKF(pAdjust);
	int		nUpLev		= 0;
	double	dExpRate	= 0;
	int		nLev		= GetLev();
	__int64	i64CurExp	= GetExp();
	__int64	i64Exp		= 0;
	if(b3 && ConfigSet()->IsOpen(6005))
	{
		int nFatigue = GetFatigueState();
		if(nFatigue == 1)
			nPoint = nPoint / 2;
		else if(nFatigue == 2)
			nPoint = 0;
	}
	pAdjust->dwPart3 = nPoint;
	if(nPoint == 0)
		pAdjust->bPart119 = true;

	int nLoop = 0;
	while(nPoint >= 0)
	{
		if(nLev >= ConfigSet()->GetType2001())
		{
			dExpRate = 0;
			break;
		}
		CLevExpData* pData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), nLev);
		IF_NOT(pData)
			return false;
		__int64 n64UpLevExp		= pData->GetInt64(LEVEXPDATA_USRUPLEVEXP);
		int		nUpLevPoint		= pData->GetInt(LEVEXPDATA_UPLEVTIME) * 10;
		__int64 nUpLevNeedExp	= n64UpLevExp - i64CurExp;
		__int64 nUpLevNeedPoint	= ::MulDivInt64(nUpLevNeedExp, (__int64)nUpLevPoint, n64UpLevExp);
		CHECKF(nUpLevPoint > 0 && nUpLevNeedExp > 0 && nUpLevNeedPoint >= 0);
		if((__int64)nPoint >= nUpLevNeedPoint)
		{
			nUpLev++;
			nLev++;
			i64CurExp	= 0;
			i64Exp		+= nUpLevNeedExp;
		}
		else
		{
			double dPointRate = (double)nPoint * 100000 / nUpLevPoint;
			dExpRate	= (double)i64CurExp * 100000 / n64UpLevExp + dPointRate;
			i64Exp		+= n64UpLevExp * dPointRate * 0.00001;
		}
		nPoint -= (int)nUpLevNeedPoint;
		nLoop++;
		CHECKF(nLoop < 50);
	}
	pAdjust->sUpLev = nUpLev;	pAdjust->dExpRate = dExpRate;	pAdjust->i64Exp = i64Exp;
	return true;
}

bool CUser::CalcExpBallAdjust(OBJID idItem, MK_UPLEV_INFO* pAdjust)
{
	CItem* pExpBall = GetItem(idItem);
	CHECKF(pExpBall && pAdjust);
	pAdjust->dExpRate = 0;	pAdjust->sUpLev = 0;
	int nPoint = MulDiv(pExpBall->GetInt(ITEMDATA_DATA), 60, 10000);
	if(!CItem::IsType(pExpBall->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind41))
	{
		int nUsage = GetExpBallUsage();
		if(nUsage >= 10)
			return false;
		if(nUsage >= 5)
			nPoint = nPoint / 2;
	}
	CEudemonOfficial* pOfficial = QueryEudemonOfficial();
	if(pOfficial && pOfficial->GetPart45() == 1)
		nPoint += MulDiv(nPoint, pOfficial->GetPart33(), 1000);
	return CalcExpPointAdjust(nPoint, pAdjust, true);
}

void CUser::UseFeedItem(OBJID idItem)
{
	CItem* pItem = GetItem(idItem);
	if(!pItem || pItem->GetInt(ITEMDATA_DATA) <= 0)
		return;
	int nUsage = 0;
	if(!CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind41))
	{
		nUsage = GetExpBallUsage();
		if(nUsage >= 10)
		{
			SendSysMsg("You have used many Exp Balls today and cannot use more. Please try again tomorrow.");
			return;
		}
	}
	MK_UPLEV_INFO info;
	if(!CalcExpBallAdjust(idItem, &info))
		return;
	CMsgItem msg;
	if(msg.Create(GetID(), 50, nUsage, info.sUpLev, (int)info.dExpRate, GetID()))
		SendMsg(&msg);
}

void CUser::UseExpBallItem(OBJID idItem)
{
	bool bNotCounted = true;
	CItem* pItem = GetItem(idItem);
	if(!pItem)
		return;
	if(!CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind40))
		return;
	if(pItem->GetInt(ITEMDATA_DATA) < 1000000)
		return;
	if(GetFatigueState() == 2 && ConfigSet()->IsOpen(6005))
		return;
	int nUsage = 0;
	if(!CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind41))
	{
		nUsage = GetExpBallUsage();
		if(nUsage >= 10)
		{
			SendSysMsg("You have used many Exp Balls today and cannot use more. Please try again tomorrow.");
			return;
		}
	}
	MK_UPLEV_INFO info;
	if(!CalcExpBallAdjust(idItem, &info))
		return;
	if(!CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind41))
	{
		m_data.SetExpBallUsage(::DateStamp(0) % 10000, nUsage++, true);
		bNotCounted = false;
	}
	ApplyUplevInfo(&info);
	if((int)info.dwPart3 > 0)
	{
		EXPSHARE_INFO infoShare;	infoShare.i64Exp = 0;	infoShare.dwPoint = 6000;
		ShareExpToFriend(&infoShare, 1);
		AddTutorSharePoint(info.dwPart3);
		AwardToTutorProfit();
	}
	char szMsg[1024];
	sprintf(szMsg, " %s used an Exp Ball refined by %s and gained an Exp reward!", GetName(), pItem->GetStr(ITEMDATA_FORGENAME));
	BroadcastMapMsg(szMsg, false);
	EraseItem(pItem->GetID(), true, true);
	CMsgItem msg;
	if(msg.Create(GetID(), 51, nUsage, info.sUpLev, (int)info.dExpRate, GetID()))
		SendMsg(&msg);
	GameAction()->ProcessAction(bNotCounted ? 1000171 : 1000170, this, NULL, NULL, NULL, 0);
}

void CUser::ApplyUplevInfo(MK_UPLEV_INFO* pAdjust)
{
	CHECK(pAdjust);
	if((DWORD)GetLev() >= (DWORD)ConfigSet()->GetType2001())
		return;
	if(pAdjust->bPart119)
	{
		SendTaskDataAttrib(_USERATTRIB_EXP, true);
		return;
	}
	if(pAdjust->sUpLev > 0)
	{
		for(int i = 0; i < pAdjust->sUpLev; i++)
			UpLevelOne();
		BroadcastUpLevel(pAdjust->sUpLev);
	}

	CLevExpData* pData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev());
	IF_OK(pData)
	{
		__int64 nFinalExp = pData->GetInt64(LEVEXPDATA_USRUPLEVEXP) * pAdjust->dExpRate * 0.00001;
		IF_OK(nFinalExp >= 0)
			SetAttrib(_USERATTRIB_EXP, nFinalExp, SYNCHRO_TRUE);
	}
}

void EmoneyTraceLog(int nType, OBJID idSource, OBJID idTarget, int nNumber)
{
	DWORD	dwTime		= ::TimeGet(TIME_MINUTE, 0);
	DWORD	dwChkSum	= (nType*3 + idSource + nNumber*2 + idTarget) ^ dwTime;
	DWORD	dwSourceEmoney	= 0;
	DWORD	dwTargetEmoney	= 0;
	CUser* pSource = UserManager()->GetUser(idSource);
	if(pSource)
		dwSourceEmoney = pSource->GetEmoney();
	CUser* pTarget = UserManager()->GetUser(idTarget);
	if(pTarget)
		dwTargetEmoney = pTarget->GetEmoney();

	char szSQL[1024];
	sprintf(szSQL, "INSERT INTO %s SET type=%u, id_source=%u, id_target=%u, number=%d,time_stamp=%u,chk_sum=%u,source_emoney=%u,target_emoney=%u",
				"e_money", nType, idSource, idTarget, nNumber, dwTime, dwChkSum, dwSourceEmoney, dwTargetEmoney);
	Database()->ExecuteSQL(szSQL, true);
	EmoneyTrace()->AddDelUserEmoney(nType, nNumber);
}

bool CUser::SpendEMoney(DWORD dwEMoney, OBJID idTarget, bool bSynchro)
{
	CHECKF(dwEMoney >= 0 && dwEMoney < LONG_MAX);
	CHECKF(this->GetEmoney() >= dwEMoney);
	int nSpendEmoeny = dwEMoney;
	IF_OK(this->AddAttrib(_USERATTRIB_EMONEY, -nSpendEmoeny, SYNCHRO_TRUE))
	{
		EmoneyTraceLog(10, GetID(), idTarget, dwEMoney);
		return true;
	}
	return false;
}

bool CUser::HasElock()
{
	return strlen(m_data.m_Info.szElock) > 0;
}

bool CUser::IsElockLocked()
{
	if(strlen(m_data.m_Info.szElock) == 0)
		return false;
	return m_bElockLocked;
}

bool CUser::SetElock(LPCTSTR pszPwd)
{
	if(pszPwd && strlen(pszPwd) && ::QuoteCheck(pszPwd))
		return m_data.SetElock(pszPwd);
	return false;
}

void CUser::ClearElock()
{
	m_data.SetElock("");
}

bool CUser::UnlockElock(LPCTSTR pszPwd)
{
	if(!pszPwd || strlen(pszPwd) == 0)
		return !IsElockLocked();
	if(strcmp(pszPwd, m_data.m_Info.szElock) == 0)
	{
		m_bElockLocked		= false;
		m_dwElockFailCount	= 0;
		return true;
	}
	m_dwElockFailCount++;
	if((int)m_dwElockFailCount > 3)
		UserManager()->KickOutSocket(m_idSocket, "Open lock error.");
	return false;
}

const USHORT	actionOpenStorageLock		= 228;
void CUser::SendOpenStorageLock()
{
	CMsgAction msg;
	IF_OK(msg.Create(this->GetID(), 0, 0, 0, actionOpenStorageLock))
		SendMsg(&msg);
}

bool CUser::CheckSecondPassword()
{
	if(IsElockLocked())
	{
		SendOpenStorageLock();
		return false;
	}
	return true;
}

bool CUser::SetGodStatus(DWORD dwStatus, bool bUpdate)
{
	if(dwStatus != m_data.m_Info.dwGod_status)
		m_data.SetGodStatus(dwStatus, bUpdate);
	if(dwStatus / 100000000 == 1)
	{
		DWORD dwEndHour = dwStatus % 100000000;
		DWORD dwNowHour = ::TimeGet(TIME_MINUTE, 0) / 100;
		if(dwNowHour <= dwEndHour)
		{
			int nSecs = ::HourStampDiff(dwEndHour, dwNowHour) * 3600;
			if(nSecs > 172800)
				nSecs = 172800;
			if(nSecs > 0)
			{
				AttachStatus(152, 0, nSecs, 0, 0, 0, 0);
				CMsgAction msg;
				if(msg.CreateWithTime(GetID(), GetPosX(), GetPosY(), GetDir(), actionGodBlessTime, nSecs, dwEndHour))
					SendMsg(&msg);
			}
		}
	}
	return true;
}

bool CUser::AddGodTimePart120(int nGodTime)
{
	char szSQL[1024];
	sprintf(szSQL, "SELECT god_status FROM %s WHERE id = %u", _TBL_USER, GetID());
	CAutoPtr<IRecordset> pRes(Database()->CreateNewRecordset(szSQL, true));
	CHECKF(pRes);
	DWORD dwStatus	= pRes->GetInt(0);
	DWORD dwKind	= dwStatus / 100000000;
	DWORD dwEndHour	= dwStatus % 100000000;
	if(dwKind != 1 && dwKind != 0)
		return false;
	DWORD dwNowHour = ::TimeGet(TIME_MINUTE, 0) / 100;
	DWORD dwNewHour = ::TimeAddHour(dwEndHour > dwNowHour ? dwEndHour : dwNowHour, nGodTime);
	if(dwNewHour)
		SetGodStatus(dwNewHour + 100000000, true);
	return true;
}
bool CUser::SetMonsterExpBonus(OBJID idMonsterType, int nExtraPercent)
{
	CHECKF(nExtraPercent > 0);
	if(!MonsterType()->GetObj(idMonsterType))
		return false;
	m_infoExtraExpPart98[0] = idMonsterType;
	m_infoExtraExpPart98[1] = 3600;
	m_infoExtraExpPart98[2] = nExtraPercent;
	m_tExtraExp.Startup(30);
	SendMonsterExpBonus();
	return true;
}

void CUser::ClearMonsterExpBonus()
{
	m_infoExtraExpPart98[0] = 0;	m_infoExtraExpPart98[1] = 0;	m_infoExtraExpPart98[2] = 0;
	m_tExtraExp.Clear();
	SendMonsterExpBonus();
}

void CUser::SendMonsterExpBonus()
{
	long lData[3] = { m_infoExtraExpPart98[0], m_infoExtraExpPart98[1], m_infoExtraExpPart98[2] };
	CMsgDataArray msg;
	if(msg.Create(95, 3, lData))
		SendMsg(&msg);
}

bool CUser::AddGodHours(DWORD dwHours)
{
	NotifyTutorStatus(1);
	if(m_pTutor && m_pTutor->GetInfo()->dwBetrayalFlag == 0)
	{
		MK_USER_TUTOR_SHARE* pShare = QueryTutorShare();
		if(pShare)
			pShare->nShareGodTime += dwHours;
		AwardToTutorProfit();
		return true;
	}
	return false;
}

bool CUser::RecordMemoryGem(OBJID idItem)
{
	if(!IsAlive())
	{
		SendSysMsg("You must be revived before using a Memory Gem.");
		return false;
	}
	CItem* pItem = GetItem(idItem);
	if(!pItem)
	{
		SendSysMsg("You have no Memory Gem.");
		return false;
	}
	if(!CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind49) && !CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind50))
	{
		SendSysMsg("You have no Memory Gem.");
		return false;
	}
	if(pItem->GetInt(ITEMDATA_TYPE) % 100 != 0)
	{
		SendSysMsg("You have no Memory Gem.");
		return false;
	}
	CGameMap* pMap = GetMap();
	if(!pMap)
	{
		SendSysMsg("The map you asked to record does not exist; it cannot be recorded.");
		return false;
	}
	if(pMap->IsRecordDisable() || (pMap->GetType() & 0x00800000) || pMap->IsInRegionType(0x100, GetPosX(), GetPosY()))
	{
		SendSysMsg("The map you asked to record does not allow recording.");
		return false;
	}
	int nPosX = GetPosX();
	int nPosY = GetPosY();
	if(!pMap->IsStandEnable(nPosX, nPosY))
	{
		SendSysMsg("The spot you asked to record cannot be stood on; it cannot be recorded.");
		return false;
	}
	if(pItem->GetInt(ITEMDATA_DATA) == 0)
	{
		pItem->SetInt(ITEMDATA_DATA, pMap->GetID(), false);
		pItem->SetInt(ITEMDATA_WARGHOSTEXP, nPosX, false);
		pItem->SetInt(ITEMDATA_GEMTYPE, nPosY, true);
		CMsgItemInfo msg;
		if(msg.Create(pItem, ITEMINFO_UPDATE, 0, 0))
			SendMsg(&msg);
	}
	return true;
}

bool CUser::UseMemoryGem(OBJID idItem)
{
	if(QueryStatus(157))
		return false;
	if(QueryStatus(STATUS_CRIME))
		return false;
	if(!IsAlive())
	{
		SendSysMsg("You must be revived before using a Memory Gem.");
		return false;
	}
	CItem* pItem = GetItem(idItem);
	if(!pItem)
	{
		SendSysMsg("You have no Memory Gem.");
		return false;
	}
	if(!CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind49) && !CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind50))
	{
		SendSysMsg("You have no Memory Gem.");
		return false;
	}
	if(pItem->GetInt(ITEMDATA_TYPE) % 100 != 0)
	{
		SendSysMsg("You have no Memory Gem.");
		return false;
	}
	OBJID	idMap	= pItem->GetInt(ITEMDATA_DATA);
	int		nPosX	= pItem->GetInt(ITEMDATA_WARGHOSTEXP);
	int		nPosY	= pItem->GetInt(ITEMDATA_GEMTYPE);
	if(idMap == ID_NONE)
		return false;
	if(idMap != GetMapID())
	{
		SendSysMsg("Teleporting is allowed only within the same map; the map you asked for cannot be reached.");
		return false;
	}

	if(CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind50) || !QueryStatus(152))
	{
		int nMaxAmount	= pItem->GetInt(ITEMDATA_AMOUNTLIMIT);
		int nAmount		= pItem->GetInt(ITEMDATA_AMOUNT);
		if(nAmount > nMaxAmount)
			return false;
		if(nAmount <= 0)
			return false;
		if(GetMapID() != idMap || GetPosX() != nPosX || GetPosY() != nPosY)
			ActiveTransPos(nPosX, nPosY);
		nAmount--;
		if(nAmount <= 0)
			SpendItem(pItem, 1, 50, true);
		else
		{
			pItem->SetInt(ITEMDATA_AMOUNT, nAmount, true);
			CMsgItemInfo msg;
			if(msg.Create(pItem, ITEMINFO_UPDATE, 0, 0))
				SendMsg(&msg);
		}
	}
	else if(QueryStatus(152))
		ActiveTransPos(nPosX, nPosY);
	return true;
}

bool CUser::DirectLottery(int nBoxType, int nColor)
{
	CHECKF(nBoxType >= 0 && nBoxType < 5);
	CHECKF(nColor >= 0 && nColor < 3);

	int nTimes = m_data.m_Info.dwTodo_list_mask1 & 0x0F;
	if(nTimes > 0)
		nTimes += GetTaskDigit(1);
	if(nTimes >= 20)
		return false;
	if(GetVipLevel() < 4)
		return false;
	if(!IsBackPackSpare(1, 50, 0))
		return false;
	if(GetEmoney() < 28)
		return false;

	PAY_INFO	payInfo;
	memset(&payInfo, 0, sizeof(payInfo));
	payInfo.nKind		= 2;
	payInfo.idUser		= GetID();
	payInfo.idData		= 0;
	payInfo.nCost		= 28;
	payInfo.nPart15		= 40;
	payInfo.nPart16		= 32;
	payInfo.idEudType	= nBoxType + 1;
	payInfo.dwPart46		= nColor + 1;
	Pay(&payInfo);
	return GameAction()->ProcessAction(1000200 + nBoxType*10 + nColor, this);
}
const USHORT	actionLottery			= 242;
bool CUser::ActionPart53(int nLotteryType, int nColor, bool bFlag, bool bTest)
{
	CUserData* pData = QueryDataForAction();
	if(!pData)
		return false;
	int		nBigFails	= pData->m_Info.usBig_prize_fails;
	int		nSmallFails	= pData->m_Info.usSmall_prize_fails;
	int		nRand		= 0;
	if(!ConfigSet()->BuildGroup(nLotteryType))
	{
		::ErrorLogSave("lottery", "AddLotteryData type:%u.", nLotteryType);
		return false;
	}
	DWORD setGroup[3];
	if(!ConfigSet()->GetGroupRange(nLotteryType, setGroup))
	{
		::ErrorLogSave("lottery", "GetLotteryBaseData type:%u.", nLotteryType);
		return false;
	}
	CONFIG_GROUP* pBig		= ConfigSet()->QueryGroup(setGroup[0]);
	CONFIG_GROUP* pSmall	= ConfigSet()->QueryGroup(setGroup[1]);
	if(!pBig || !pSmall)
	{
		::ErrorLogSave("lottery", "Keep null");
		return false;
	}

	int nRank = 0;
	if(nBigFails >= pBig->nData3)
	{
		nRank = pBig->dwData2;
		pData->SetBigPrizeFails(0, false);
		pData->SetSmallPrizeFails(0, true);
	}
	else if(nSmallFails >= pSmall->nData3)
	{
		nRank = pSmall->dwData2;
		pData->SetBigPrizeFails(nBigFails+1, false);
		pData->SetSmallPrizeFails(0, true);
	}
	else
	{
		int nRandom = ::RandGet(setGroup[2]);
		nRank = ConfigSet()->RandGroupType(nLotteryType, nRandom) % 10;
		if(nRank <= (int)pBig->dwData2)
		{
			pData->SetBigPrizeFails(0, false);
			pData->SetSmallPrizeFails(0, true);
		}
		else if(nRank <= (int)pSmall->dwData2)
		{
			pData->SetBigPrizeFails(nBigFails+1, false);
			pData->SetSmallPrizeFails(0, true);
		}
		else
		{
			pData->SetBigPrizeFails(nBigFails+1, false);
			pData->SetSmallPrizeFails(nSmallFails+1, true);
		}
		nRand = nRandom;
	}

	int nAwardBase = LotteryDataSet()->SumChance(nLotteryType, nRank);
	if(nAwardBase == 0)
	{
		::ErrorLogSave("lottery", "nAwardBase == 0nLotteryType:%u Color:%u nBigType:%u nSmallType:%u\nnBaseTotal:%u nRank:%u nBigTimes:%u nSmallTimes:%u nRandom:%u",
						nLotteryType, nColor, setGroup[0], setGroup[1], setGroup[2], nRank, nBigFails, nSmallFails, nRand);
		return false;
	}
	CLotteryData* pLotteryData = LotteryDataSet()->Pick(nLotteryType, nRank, ::RandGet(nAwardBase));
	if(!pLotteryData)
	{
		::ErrorLogSave("lottery", "pLotteryData");
		return false;
	}
	if(nColor > 0 && nColor != pLotteryData->GetInt(LOTTERYDATA_COLOR))
	{
		pLotteryData = LotteryDataSet()->Pick(nLotteryType, nRank, ::RandGet(nAwardBase));
		if(!pLotteryData)
		{
			::ErrorLogSave("lottery", "pLotteryData2");
			return false;
		}
	}
	::MyLogSave("gmlog/lotterytest", "lottery [id:%u] [rank:%d] [prize_name:%s] [type:%d] [color:%d] [userid:%u] [username:%s]",
				pLotteryData->GetID(), nRank, pLotteryData->GetStr(LOTTERYDATA_PRIZE_NAME), nLotteryType, nColor, GetID(), GetName());
	if(bTest)
	{
		SendSysMsg("Congratulations! You have won %s. May the next winner be you again.", pLotteryData->GetStr(LOTTERYDATA_PRIZE_NAME));
		return true;
	}

	OBJID idItemType = pLotteryData->GetInt(LOTTERYDATA_PRIZE_ITEM);
	ItemInfoStruct info;
	CHECKF(ItemType()->GetInfo(idItemType, &info));
	info.idOwner	= GetID();
	info.idPlayer	= GetID();
	info.nPosition	= QueryPackage()->GetItemPositionByType(idItemType);
	info.nIdent		&= ~1;
	CItem* pItem = AwardItem(&info, true, true, bFlag ? 4 : 2);
	if(!pItem)
		return false;
	if(CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_weapon) || CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_helmet)
			|| CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_necklace) || CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_armor)
			|| CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_bangle) || CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_shoes))
	{
		int nHoleNum = pLotteryData->GetInt(LOTTERYDATA_HOLE_NUM);
		if(nHoleNum == 1)
		{
			pItem->SetInt(ITEMDATA_GEM1, 0xFF, false);	pItem->SetInt(ITEMDATA_GEM2, 0, false);
		}
		else if(nHoleNum == 2)
		{
			pItem->SetInt(ITEMDATA_GEM1, 0xFF, false);	pItem->SetInt(ITEMDATA_GEM2, 0xFF, false);
		}
		else if(nHoleNum == 0)
		{
			pItem->SetInt(ITEMDATA_GEM1, 0, false);	pItem->SetInt(ITEMDATA_GEM2, 0, false);
		}
		int nAddition = pLotteryData->GetInt(LOTTERYDATA_ADDITION_LEV);
		if(nAddition > 0)
			pItem->SetInt(ITEMDATA_ADDITION, nAddition, false);
		DWORD dwWarGhostExp = pLotteryData->GetInt(LOTTERYDATA_WARGHOSTEXP);
		if(dwWarGhostExp > 0)
			pItem->SetInt(ITEMDATA_WARGHOSTEXP, dwWarGhostExp, false);
		int nAtk = pLotteryData->GetInt(LOTTERYDATA_FIRE_ATK);
		if(nAtk)
			pItem->SetInt(ITEMDATA_EUDEMON_ATTACK3, nAtk, false);
		nAtk = pLotteryData->GetInt(LOTTERYDATA_WIND_ATK);
		if(nAtk)
			pItem->SetInt(ITEMDATA_EUDEMON_ATTACK4, nAtk, false);
		nAtk = pLotteryData->GetInt(LOTTERYDATA_WATER_ATK);
		if(nAtk)
			pItem->SetInt(ITEMDATA_EUDEMON_ATTACK2, nAtk, false);
		nAtk = pLotteryData->GetInt(LOTTERYDATA_EARTH_ATK);
		if(nAtk)
			pItem->SetInt(ITEMDATA_EUDEMON_ATTACK1, nAtk, false);
		pItem->SetInt(ITEMDATA_PLAYERID, GetID(), true);
		ItemLog(pItem, true);
	}
	pItem->SendInfo(this);

	if(nRank < (int)pSmall->dwData2)
	{
		char szMsg[1024];
		::wsprintf(szMsg, "%s, in high spirits, was favored by Lady Luck and won %s.", GetName(), pLotteryData->GetStr(LOTTERYDATA_PRIZE_NAME));
		RoleManager()->BroadcastMsg(szMsg, NULL);
	}
	if(!bFlag)
		SendSysMsg("Congratulations! You have won %s. May the next winner be you again.", pLotteryData->GetStr(LOTTERYDATA_PRIZE_NAME));

	CMsgAction	msgAction;
	IF_OK(msgAction.Create(this->GetID(), 0, 0, nLotteryType, actionLottery, nRank))
		BroadcastRoomMsg(&msgAction, INCLUDE_SELF);
	return true;
}

bool CUser::UseKiwiFruit(OBJID idEudemon, OBJID idItem, int nMode)
{
	if(!IsAlive())
	{
		SendSysMsg("You cannot use a Race Berry while dead. Please revive first.");
		return false;
	}
	CEudemon* pEudemon = QueryEudemonByID(idEudemon);
	if(!pEudemon)
		return false;
	if(!pEudemon->IsPart12())
	{
		SendSysMsg("Race Berry is only valid on a summoned eudemon.");
		return false;
	}
	if(!pEudemon->IsAlive())
	{
		SendSysMsg("Race Berry is invalid on a dead eudemon.");
		return false;
	}
	if(pEudemon->GetLev() != 1)
	{
		SendSysMsg("Race Berry is only valid on a level 1 eudemon.");
		return false;
	}
	if(pEudemon->GetInt(EUD_DAMAGE_TYPE) == 5)
	{
		SendSysMsg("Race Berry is not available for a Thunder eudemon.");
		return false;
	}
	if(pEudemon->GetInt(EUD_DAMAGE_TYPE) == 0)
		return false;
	if(nMode != 1 && nMode != 2 && nMode != 3 && nMode != 4)
		return false;
	CItem* pItem = GetItem(idItem);
	if(!pItem || !CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind52) || pItem->GetInt(ITEMDATA_TYPE) % 100 != 14)
		return false;
	SpendItem(pItem, 1, 50, true);
	pEudemon->SetInt(EUD_DAMAGE_TYPE, nMode, true);
	pEudemon->SendAllAttrib(false);
	SendSysMsg("Eudemon %s's race was changed successfully.", pEudemon->GetName());
	return true;
}

void CUser::SendRebornEffect()
{
	if(QueryStatus(156))
		SetStatus(156, true);
	if(QueryStatus(155))
		SetStatus(155, true);
	for(int i = 167; i <= 170; i++)
	{
		if(QueryStatus(i))
			SetStatus(i, true);
	}
	for(int j = 240; j <= 249; j++)
	{
		if(QueryStatus(j))
			SetStatus(j, true);
	}
	int setStatus[8] = { 171, 172, 173, 174, 180, 181, 182, 183 };
	for(int k = 0; k < 8; k++)
	{
		int nStatus = setStatus[k];
		IStatus* pStatus = QueryStatus(nStatus);
		if(!pStatus)
			continue;
		SetStatus(nStatus, true);
		StatusInfoStruct info;
		if(!pStatus->GetInfo(&info))
			continue;
		DWORD setEffect[4];
		if(!::GetStatusEffect(nStatus, setEffect))
			continue;
		CMsgEffectInfo msg;
		if(msg.Create(GetID(), setEffect, info.nSecs, info.nPower))
			SendMsg(&msg);
	}
}

bool CUser::AttachSpecialStatus(int nStatus, int nSecs, int nPower, int nTimes)
{
	if(!nSecs || !nStatus)
		return false;
	if((DWORD)nSecs > 2100000)
		nSecs = 2100000;
	IStatus* pStatus = NULL;
	StatusInfoStruct info;
	switch(nStatus)
	{
	case 155:
		if(QueryStatus(156))
			return true;
		for(int i = 167; i <= 170; i++)
		{
			if(QueryStatus(i))
				return true;
		}
		pStatus = QueryStatus(155);
		break;
	case 156:
		for(int i = 167; i <= 170; i++)
		{
			if(QueryStatus(i))
			{	DetachStatus(i);	DeleteSpecialStatus(i);	}
		}
		if(QueryStatus(155))
		{	DetachStatus(155);	DeleteSpecialStatus(155);	}
		pStatus = QueryStatus(156);
		break;
	case 158:
		{
			IStatus* pOld = QueryStatus(158);
			bool bRet = AttachStatus(nStatus, nPower, nSecs, nTimes, 0, 0, 0);
			if(pOld)
				UpdateSpecialStatus(nStatus, nSecs, nPower);
			else if(bRet)
				InsertSpecialStatus(nStatus, nSecs, nPower);
			return bRet;
		}
	case 167:	case 168:	case 169:	case 170:
		if(QueryStatus(156))
			return true;
		if(QueryStatus(155))
		{	DetachStatus(155);	DeleteSpecialStatus(155);	}
		pStatus = QueryStatus(nStatus);
		if(!pStatus)
		{
			for(int i = 167; i <= 170; i++)
			{
				if(QueryStatus(i))
				{	DetachStatus(i);	DeleteSpecialStatus(i);	}
			}
			AttachStatus(nStatus, nPower, nSecs, nTimes, 0, 0, 0);
			InsertSpecialStatus(nStatus, nSecs, 0);
			return true;
		}
		break;
	case 180:
		if(QueryStatus(181))
		{	DetachStatus(181);	DeleteSpecialStatus(181);	}
		AttachStatus(nStatus, nPower, nSecs, nTimes, 0, 0, 0);
		InsertSpecialStatus(nStatus, nSecs, 0);
		return true;
	case 181:
		if(QueryStatus(180))
		{	DetachStatus(180);	DeleteSpecialStatus(180);	}
		AttachStatus(nStatus, nPower, nSecs, nTimes, 0, 0, 0);
		InsertSpecialStatus(nStatus, nSecs, 0);
		return true;
	default:
		if(nStatus < 240 || nStatus > 249)
			return false;
		if(QueryStatus(181))
		{	DetachStatus(181);	DeleteSpecialStatus(181);	}
		AttachStatus(nStatus, nPower, nSecs, nTimes, 0, 0, 0);
		InsertSpecialStatus(nStatus, nSecs, 0);
		return true;
	}

	if(!pStatus)
	{
		AttachStatus(nStatus, nPower, nSecs, nTimes, 0, 0, 0);
		InsertSpecialStatus(nStatus, nSecs, 0);
		return true;
	}
	pStatus->GetInfo(&info);
	if((DWORD)info.nSecs >= (DWORD)nSecs)
		return true;
	if(UpdateSpecialStatus(nStatus, nSecs, 0))
	{
		DetachStatus(nStatus);
		AttachStatus(nStatus, nPower, nSecs, nTimes, 0, 0, 0);
	}
	return true;
}

bool CUser::UpdateSpecialStatus(int nStatus, int nSecs, int nPower)
{
	if(!nStatus)
		return false;
	DWORD dwFinish = nSecs + ::TimeGet(TIME_SECOND, 0);
	char szSQL[1024];
	sprintf(szSQL, "UPDATE %s SET finish_time=%u, power=%u WHERE user_id=%u AND status_id=%d LIMIT 1", "cq_special_status", dwFinish, nPower, GetID(), nStatus);
	return Database()->ExecuteSQL(szSQL, false);
}

bool CUser::InsertSpecialStatus(int nStatus, int nSecs, int nPower)
{
	if(!nStatus)
		return false;
	char szSQL[1024];
	sprintf(szSQL, "INSERT INTO %s SET user_id=%u, status_id=%d, finish_time=%u, power=%u", "cq_special_status", GetID(), nStatus, nSecs + ::TimeGet(TIME_SECOND, 0), nPower);
	Database()->ExecuteSQL(szSQL, false);
	return true;
}

bool CUser::QuerySpecialStatusEnd(int nStatus, DWORD* pdwFinish)
{
	if(!nStatus)
		return false;
	*pdwFinish = 0;
	char szSQL[1024];
	sprintf(szSQL, "SELECT finish_time FROM %s WHERE user_id=%u && status_id=%d", "cq_special_status", GetID(), nStatus);
	CAutoPtr<IRecordset> pRes = MapGroup(PID)->GetDatabase()->CreateNewRecordset(szSQL);
	if(!pRes)
		return false;
	*pdwFinish = pRes->GetInt(0);
	return true;
}

bool CUser::DeleteSpecialStatus(int nStatus)
{
	if(!nStatus)
		return false;
	char szSQL[1024];
	sprintf(szSQL, "DELETE from %s WHERE user_id=%u AND status_id=%d LIMIT 1", "cq_special_status", GetID(), nStatus);
	Database()->ExecuteSQL(szSQL, false);
	return true;
}

bool CUser::ResendSpecialStatus()
{
	DWORD dwNow = ::TimeGet(TIME_SECOND, 0);
	CAutoPtr<IRecordset> pRes = g_pMemDb->GetRecordset(GetID(), 17);
	if(pRes)
	{
		for(DWORD i = 0; i < pRes->RecordCount(); i++)
		{
			int nStatus	= pRes->GetInt(2);
			int nPower	= pRes->GetInt(3);
			AttachStatus(nStatus, nPower, pRes->GetInt(4) - dwNow, 0, 0, 0, 0);
			pRes->MoveNext();
		}
	}
	return true;
}

void CUser::SetFlowerRank(int nRank, int nType)
{
	if(nType == 0)
		m_ucRedFlowerRank = nRank;
	else if(nType == 1)
		m_ucWhiteFlowerRank = nRank;
}

void CUser::SetFlowerRank2(int nRank, int nType)
{
	if(nType == 0)
		m_ucRedFlowerRank2 = nRank;
	else if(nType == 1)
		m_ucWhiteFlowerRank2 = nRank;
}

int CUser::CalcEudemonSkillExp(CEudemon* pEudemon)
{
	if(!pEudemon)
		return 0;
	int nExp = 0;
	CLevExpData* pData = LevExpSet()->QueryLevExp(pEudemon->GetEudemonQueryA(), pEudemon->GetLev());
	IF_OK(pData)
	{
		int nPercent	= pData->GetInt(LEVEXPDATA_METEMPSYCHOSIS);
		int nUplevTime	= pData->GetInt(LEVEXPDATA_UPLEVTIME);
		if(pEudemon->GetInt(EUD_REBORN_TIMES) > 0)
		{
			if(nPercent <= 0)
				nPercent = 100;
			nExp = MulDiv(nUplevTime, nPercent, 100);
		}
		else
			nExp = nUplevTime;
	}
	return nExp;
}

int CUser::SumEudemonUplevTime(CEudemon* pEudemon, int nFromLev, int nToLev)
{
	if(!pEudemon)
		return 0;
	int nSum = 0;
	for(int i = nFromLev; i < nToLev; i++)
	{
		CLevExpData* pData = LevExpSet()->QueryLevExp(pEudemon->GetEudemonQueryA(), i);
		IF_OK(pData)
			nSum += pData->GetInt(LEVEXPDATA_UPLEVTIME);
	}
	return nSum;
}

void CUser::AwardEudemonSkillExp(CEudemon* pEudemon, DWORD dwExp, bool bCheckFatigue)
{
	CHECK(pEudemon);
	if(bCheckFatigue && ConfigSet()->IsOpen(6005))
	{
		int nFatigue = GetFatigueState();
		if(nFatigue == 1)
			dwExp = dwExp / 2;
		else if(nFatigue == 2)
			return;
	}
	if(dwExp == 0)
		return;
	CSkill* pSkill = QuerySkill();
	if(!pSkill)
		return;
	OBJID idSkillType = (pEudemon->GetItemType() / 10) % 100 + 500;
	if(!pSkill->QuerySkill(idSkillType))
	{
		if(!SkillTypeAction(idSkillType, 0, 1, 1))
			return;
	}
	pSkill->AddExp(idSkillType, dwExp);
}

void CUser::SetBoutInfo(OBJID idMap, int x0, int y0, int x1, int y1, OBJID idTarget, bool bInviter)
{
	m_idBoutMap = idMap;	m_posBout00.x = x0;	m_posBout00.y = y0;	m_posBout11.x = x1;	m_posBout11.y = y1;
	m_idBoutTarget = idTarget;	m_bBoutInviter = bInviter;
}

bool CUser::ClearBoutInfo()
{
	m_idBoutMap = ID_NONE;	m_posBout00.x = 0;	m_posBout00.y = 0;	m_posBout11.x = 0;	m_posBout11.y = 0;
	m_idBoutTarget = ID_NONE;	m_bBoutInviter = false;
	return true;
}

bool CUser::IsTrackEnable(OBJID idMap, int x, int y)
{
	int nMaxX = __max(m_posBout00.x, m_posBout11.x);	int nMinX = __min(m_posBout00.x, m_posBout11.x);
	int nMaxY = __max(m_posBout00.y, m_posBout11.y);	int nMinY = __min(m_posBout00.y, m_posBout11.y);
	return idMap == m_idBoutMap && x >= nMinX && x <= nMaxX && y >= nMinY && y <= nMaxY;
}

bool CUser::GetBoutArea(OBJID& idMap, POINT& pos00, POINT& pos11)
{
	idMap = m_idBoutMap;	pos00 = m_posBout00;	pos11 = m_posBout11;
	return true;
}

OBJID CUser::GetBoutTargetID()		{ return m_idBoutTarget; }

bool CUser::IsPkAllowed(IRole* pTarget)
{
	if(!pTarget)
		return false;
	OBJID idTarget = ID_NONE;
	CEudemon* pEudemon = NULL;
	if(pTarget->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
		idTarget = pEudemon->GetMasterID();
	else
		idTarget = pTarget->GetID();
	CUser* pUser = UserManager()->GetUser(idTarget);
	if(!pUser)
		return false;
	IStatus* pStatus		= QueryStatus(159);
	IStatus* pStatusTarget	= pUser->QueryStatus(159);
	if(pStatus && pStatusTarget && GetBoutTargetID() == idTarget)
		return true;
	return false;
}

int CUser::GetBoutType()		{ return m_bBoutInviter; }

bool CUser::BegTrade(int nTradeType, int nPriceType, DWORD dwPrice, OBJID idItemType, int nDataType, int nDataNeed)
{
	if(!CheckSecondPassword())
		return false;
	CHECKF(BegTradeManager()->TryBegTrade( this, nTradeType, nPriceType, dwPrice, idItemType, nDataType, nDataNeed ));
	if(nPriceType == 0)
	{
		DWORD dwCost = __max(MulDiv(dwPrice, 5, 100), 250000) + dwPrice;
		if(GetMoney() < dwCost)
			return false;
		AddAttrib(_USERATTRIB_MONEY, -1*(__int64)dwCost, SYNCHRO_TRUE);
		if(dwPrice > 2000000)
		{
			::GmActionLog(0, GetID(), 0, dwPrice, 0, 0, 0, 0, 0);
			::GmActionLog(2, GetID(), 0, dwCost - dwPrice, 0, 0, 0, 0, 0);
		}
	}
	else if(nPriceType == 1)
	{
		DWORD dwCost = __max(MulDiv(dwPrice, 5, 100), 3) + dwPrice;
		if(GetEmoney() < dwCost)
			return false;
		AddAttrib(_USERATTRIB_EMONEY, -1*(__int64)dwCost, SYNCHRO_TRUE);
		::EmoneyCostLog(3, GetID(), dwPrice, 0, 0, 0, 0, 0, 0, 0);
		::EmoneyCostLog(7, GetID(), dwCost - dwPrice, 0, 0, 0, 0, 0, 0, 0);
		EmoneyTraceLog(19, GetID(), 0, dwPrice);
		EmoneyTraceLog(21, GetID(), 0, dwCost - dwPrice);
	}
	else
		return false;
	BegTradeManager()->CreateBegTrade(this, nTradeType, nPriceType, dwPrice, idItemType, nDataType, nDataNeed);
	return true;
}

const int	BEG_SELL_COST		= 10000;
bool CUser::OfferBegTrade(OBJID idMk, OBJID idItem)
{
	CItem* pItem = GetItem(idItem);
	CHECKF(pItem);
	CEudemon* pEudemon = QueryEudemonByItemID(pItem->GetID());
	if(!pEudemon || !pEudemon->IsHaveOperatorAble(6))
		return false;
	if(!CheckSecondPassword())
		return false;
	if(GetMoney() < BEG_SELL_COST)
		return false;
	IF_OK(this->AddAttrib( _USERATTRIB_MONEY, -1 * (__int64)BEG_SELL_COST, SYNCHRO_TRUE))
	{
		BegTradeManager()->OfferEudemon(this, pItem, false, true, false);
		return true;
	}
	return false;
}

bool CUser::SellToBegTrade(OBJID idTrade, int emTradeType, OBJID idItem, OBJID idSort, bool bChargeFee)
{
	CEudemon* pEudemon = QueryEudemonByItemID(idItem);
	if(!pEudemon || !pEudemon->IsHaveOperatorAble(6))
		return false;
	DWORD	dwPrice		= 0;
	int		nPriceType	= 2;
	CItem* pItem = GetItem(idItem);
	if(!pItem)
		pItem = QueryHatchBatchPackage()->GetItemByID(idItem);
	bool bOK = BegTradeManager()->Trade(this, pItem, idTrade, emTradeType, idSort, &dwPrice, &nPriceType, bChargeFee);
	CEudemonOfficial* pOfficial = QueryEudemonOfficial();
	if(bOK && pOfficial)
		pOfficial->DelEudemon(idItem);
	DWORD dwCost = 0;
	if(bChargeFee)
	{
		dwCost = dwPrice * 3 / 100;
		if(nPriceType == 1)
			dwCost = __max(dwCost, 3);
		else
			dwCost = __max(dwCost, 24000);
	}
	if(!bOK)
	{
		if(nPriceType == 0 && (__int64)dwPrice > (__int64)4000000000 - dwCost - GetMoney())
			return false;
		long setData[3] = { idTrade, emTradeType, idItem };
		CMsgDataArray msg;
		if(msg.Create(105, 3, setData))
			SendMsg(&msg);
		return bOK;
	}
	switch(nPriceType)
	{
	case 1:
		IF_OK(this->AddAttrib(_USERATTRIB_EMONEY, dwPrice, SYNCHRO_TRUE))
		{
			::EmoneyCostLog(9, GetID(), dwPrice, 0, 0, 0, 0, 0, 0, 0);
			EmoneyTraceLog(18, GetID(), 0, dwPrice);
		}
		if(bChargeFee && dwCost > 0)
		{
			IF_OK(this->AddAttrib(_USERATTRIB_EMONEY, -1*(__int64)dwCost, SYNCHRO_TRUE))
			{
				::EmoneyCostLog(10, GetID(), dwCost, 0, 0, 0, 0, 0, 0, 0);
				EmoneyTraceLog(21, GetID(), 0, dwCost);
			}
		}
		break;
	case 0:
		AddAttrib(_USERATTRIB_MONEY, dwPrice, SYNCHRO_TRUE);
		if(dwCost > 0)
			AddAttrib(_USERATTRIB_MONEY, -1*(__int64)dwCost, SYNCHRO_TRUE);
		if(dwPrice >= 20000000)
		{
			::GmActionLog(4, GetID(), 0, dwPrice, 0, 0, 0, 0, 0);
			if(bChargeFee)
				::GmActionLog(5, GetID(), 0, dwCost, 0, 0, 0, 0, 0);
		}
		break;
	}
	return bOK;
}

const USHORT	actionUseWatchMoppet		= 301;
bool CUser::UseWatchMoppet(IRole* pKiller)
{
	if(!pKiller || !HasItemByType(832005) || !pKiller->IsObjType(OBJ_USER|OBJ_EUDEMON))
		return false;
	DWORD dwNow = ::TimeGet(TIME_SECOND, 0);
	if(dwNow - m_nPart100 <= 180)
		return false;
	CUser* pUserTarget = NULL;
	if(!pKiller->QueryObj(OBJ_USER, IPP_OF(pUserTarget)))
		pUserTarget = pKiller->QueryOwnerUser();
	if(!pUserTarget)
		return false;
	m_nPart100 = dwNow;
	SpendItemByType(832005);
	pUserTarget->AddMoney(300000);
	CMsgAction msgUseWatchMoppet;
	IF_OK(msgUseWatchMoppet.CreateA(GetID(), pUserTarget->GetID(), 0, actionUseWatchMoppet))
		BroadcastRoomMsg(&msgUseWatchMoppet, INCLUDE_SELF);
	SetAttrib(_USERATTRIB_LIFE, GetMaxLife(true), SYNCHRO_TRUE);
	AttachStatus(50, 0, 15, 0, 0, 0, 0);
	return true;
}

void CUser::RebuildVarData()
{
	MK_STLVEC_OF(int, m_setVarData);	MK_STLVEC<MK_STLSTR>& setVarStr = *(MK_STLVEC<MK_STLSTR>*)m_setPart94;
	m_setVarData.clear();
	for(int i = 0; i < setVarStr.size(); i++)	setVarStr[i].release();
	setVarStr.clear();
	for(int j = 0; j < 16; j++)
	{	m_setVarData.push_back(0);	MK_STLSTR str = { NULL, NULL, NULL };	str.assign("");	setVarStr.push_back(str);	}
}

bool CUser::GetVarData(int nIndex, int& nData)
{	MK_STLVEC_OF(int, m_setVarData);
	CHECKF(nIndex>=0 && nIndex<m_setVarData.size());
	nData = m_setVarData[nIndex];
	return true;
}

bool CUser::SetVarData(int nIndex, int nData)
{	MK_STLVEC_OF(int, m_setVarData);
	CHECKF(nIndex>=0 && nIndex<m_setVarData.size());
	m_setVarData[nIndex] = nData;
	return true;
}

const char* CUser::GetVarStr(int nIndex)
{	MK_STLVEC_OF(int, m_setVarData);
	CHECKF(nIndex>=0 && nIndex<m_setVarData.size());
	return (*(MK_STLVEC<MK_STLSTR>*)m_setPart94)[nIndex].pFirst;
}

bool CUser::SetVarStr(int nIndex, LPCTSTR pcszString)
{	MK_STLVEC_OF(int, m_setVarData);
	CHECKF(pcszString != NULL && nIndex>=0 && nIndex<m_setVarData.size());
	(*(MK_STLVEC<MK_STLSTR>*)m_setPart94)[nIndex].assign(pcszString);
	return true;
}

bool CUser::HatchBatchPart55(CNpc* pNpc, int nData, DWORD dwData)
{
	CUserHatchBatchPackage* pPackage = QueryHatchBatchPackage();
	CHECKF(pPackage);
	pPackage->OpenHatchShip();
	return true;
}

bool CUser::LearnSkillPay(DWORD dwData, DWORD dwTimeStamp)
{
	if(!IsAlive())
		return false;
	CConfigData* pConfig = ConfigSet()->QueryConfig(dwTimeStamp);
	if(!pConfig)
		return false;
	CSkill* pSkill = QuerySkill();
	if(!pSkill)
		return false;
	CSkillData* pSkillData = pSkill->QueryTrainSkill(dwData, true);
	if(!pSkillData)
		return false;
	if(pSkillData->GetInt(3) >= 69)
		return false;
	int nCost	= pConfig->GetInt(CONFIGDATA_DATA1);
	int nExp	= pConfig->GetInt(CONFIGDATA_DATA2);
	PAY_INFO payInfo;	memset(&payInfo, 0, sizeof(payInfo));
	if(!CanPay(&payInfo, nCost))
		return false;
	payInfo.idUser = GetID();	payInfo.idData = dwTimeStamp;	payInfo.nCost = nCost;	payInfo.nPart15 = 0x11;	payInfo.nPart16 = 0x0F;
	IF_NOT(this->Pay(&payInfo))
		return false;
	return pSkill->AddExp((dwData / 10) % 100 + 500, nExp);
}

bool CUser::RegisterTotemEudemon(OBJID idEudemon)
{
	CSynAttr* pSynAttr = QuerySynAttr();
	if(!pSynAttr)
		return false;
	CSyndicate* pSyn = pSynAttr->QuerySyndicate();
	if(!pSyn)
		return false;
	return pSyn->Register(this, idEudemon);
}

bool CUser::UnregisterTotemEudemon(OBJID idEudemon)
{
	CSynAttr* pSynAttr = QuerySynAttr();
	if(!pSynAttr)
		return false;
	CSyndicate* pSyn = pSynAttr->QuerySyndicate();
	if(!pSyn)
		return false;
	return pSyn->Unregister(this, idEudemon, false);
}

bool CUser::CheckMountMap(CGameMap* pMap)
{
	if(!pMap || !m_ucMounted)
		return true;
	if((pMap->GetType() & 0x00010000) || pMap->IsInRegionType(0x40, GetPosX(), GetPosY()))
		return false;
	CEudemon* pEudemon = QueryEudemonByID(m_idMountedEudemon);
	if(!pEudemon)
		return false;
	EUD_CHART_INFO* pChart = pEudemon->QueryChartInfo();
	if(!pChart)
		return false;
	if(pChart->ucBestRank == 1)
		return true;
	if(pMap->IsInRegionType(0x01, GetPosX(), GetPosY()) && m_ucMountPart104 < 25)
		return false;
	if(pMap->IsInRegionType(0x80, GetPosX(), GetPosY()) && m_ucMountPart104 < 35)
		return false;
	return true;
}

void CUser::SetMountInfo(OBJID idEudemon, DWORD dwShow, int nMount)
{
	m_idMountedEudemon = idEudemon;	m_dwMountPart103 = dwShow;	m_ucMountPart104 = LOBYTE(nMount);	m_ucMounted = HIBYTE(nMount);
}

bool CUser::Mount(CEudemon* pEudemon)
{
	if(!pEudemon)
		return false;
	if(!pEudemon->CanRide())
		return false;
	if(GetXpMagicType() == 2005)
		return false;
	if(IsMounted() && GetMoutEudemonId() == pEudemon->GetID())
		return false;
	if(pEudemon->IsPart12())
		pEudemon->CallBack();
	if(pEudemon->IsShowAsOwner())
		RefreshEudemon(pEudemon->GetItemID());
	OBJID idEudemon	= pEudemon->GetID();
	OBJID idType	= pEudemon->GetItemType();
	BYTE ucStar		= pEudemon->GetStarLevel();
	SetMountInfo(idEudemon, idType, MAKEWORD(ucStar, 1));
	pEudemon->m_bPart28 = 1;
	EUD_CHART_INFO* pChart = pEudemon->QueryChartInfo();
	long setEudData[6];
	setEudData[0] = GetID();	setEudData[1] = idType;	setEudData[2] = idEudemon;	setEudData[3] = ucStar;	setEudData[4] = 0;	setEudData[5] = 0;
	if(pChart)
	{
		setEudData[4] = pChart->ucBestRank;
		setEudData[5] = pChart->ucBestType;
	}
	CMsgDataArray msgMount;
	IF_OK(msgMount.Create(_DATAARRAY_USER_MOUNT, 6, setEudData))
		this->BroadcastRoomMsg(&msgMount, true);
	return true;
}

bool CUser::Dismount(int nType)
{
	if(!IsMounted())
		return false;
	CEudemon* pEudemon = QueryEudemonByID(GetMoutEudemonId());
	if(pEudemon)
		pEudemon->m_bPart28 = 0;
	CMsgItem msgMount;
	IF_OK(msgMount.Create(this->GetID(), ITEMACT_EUDEMON_DISMOUNT, this->GetMoutEudemonId(), nType))
		this->BroadcastRoomMsg(&msgMount, true);
	SetMountInfo(ID_NONE, 0, 0);
	return true;
}

void CUser::LoadPasswordCard()
{
	DWORD idPassword = GetPasswordId();
	if(idPassword)
	{
		LoadPasswordCardData(idPassword);
		return;
	}
	CAutoPtr<IRecordset> pRes(g_pMemDb->GetRecordset(GetID(), 0x17));
	if(pRes)
	{
		SetPasswordCardId(pRes->GetInt(0));
		LoadPasswordCardData(GetPasswordCardId());
	}
}

void CUser::LoadPasswordCardData(DWORD idPassword)
{
	CHECK(idPassword);
	CAutoPtr<IRecordset> pRes(g_pMemDb->GetRecordset(GetID(), 0x16));
	IF_OK(pRes && pRes->GetInt(0) == idPassword)
	{	for(int i = 0; i < 26; i++)	SetDataByte(i, (UCHAR)pRes->GetInt(i+1));	}
}
const int PRO_PASSWORD_CANCEL = 1, PRO_PASSWORD_ACTIVE = 2;
void CUser::SendPasswordCardQuestion(int nType)
{
	CHECK(nType == PRO_PASSWORD_CANCEL || nType == PRO_PASSWORD_ACTIVE);
	m_nPwdCheckType = nType;
	if(nType == PRO_PASSWORD_CANCEL)
	{
		m_ucPwdCancelPos[0] = ::RandGet(26);
		m_ucPwdCancelPos[1] = ::RandGet(26);
		m_ucPwdCancelPos[2] = ::RandGet(26);
		char szPos[4];
		szPos[0] = m_ucPwdCancelPos[0] + 'A';	szPos[1] = m_ucPwdCancelPos[1] + 'A';	szPos[2] = m_ucPwdCancelPos[2] + 'A';	szPos[3] = 0;
		CMsgName msg;
		if(msg.Create(NAMEACT_PASSWORD_CARD, szPos, 1))
			SendMsg(&msg);
	}
	else
	{
		m_ucPwdCheckPos[0] = ::RandGet(26);
		m_ucPwdCheckPos[1] = ::RandGet(26);
		m_ucPwdCheckPos[2] = ::RandGet(26);
		char szPos[4];	szPos[0] = m_ucPwdCheckPos[0] + 'A';	szPos[1] = m_ucPwdCheckPos[1] + 'A';	szPos[2] = m_ucPwdCheckPos[2] + 'A';	szPos[3] = 0;
		CMsgName msg;
		if(msg.Create(NAMEACT_PASSWORD_CARD, szPos, nType))
			SendMsg(&msg);
	}
}
bool CUser::CheckPasswordCard(int nType, const BYTE* pAnswer, int nLen)
{
	CHECKF(nType == PRO_PASSWORD_CANCEL || nType == PRO_PASSWORD_ACTIVE);
	CHECKF(nLen == 3);
	if(nType == PRO_PASSWORD_CANCEL)
		return false;
	CHECKF(m_nPwdCheckType == nType);
	int nPos[3] = { m_ucPwdCheckPos[0], m_ucPwdCheckPos[1], m_ucPwdCheckPos[2] };
	if(!CompareCard(pAnswer, nPos, 3))
	{
		CMsgAction msg;
		if(msg.Create(GetID(), 0, 0, 0, actionPasswordCardCheck, 2))
			SendMsg(&msg);
		return false;
	}
	SetPasswordId(GetPasswordCardId(), true);
	EraseCard3(2);
	CMsgAction msg;
	if(msg.Create(GetID(), 0, 0, 0, actionPasswordCardCheck, 3))
		SendMsg(&msg);
	return true;
}

bool CUser::CompareCard(const BYTE* pAnswer, const int* pPos, int nLen)
{
	for(int i = 0; i < nLen; i++)
	{
		if(m_setDataByte[pPos[i]] != pAnswer[i])
			return false;
	}
	return true;
}

void CUser::EraseCard3(DWORD dwUsedBy)
{
	char szSQL[1024];
	sprintf(szSQL, "DELETE FROM %s WHERE account_id=%u && type=729052", "cq_card3", GetAccountID());
	Database()->ExecuteSQL(szSQL, true);
	::MyLogSave("gmlog/card3", "Erase card3 account_id=%u type=729052 used by [%u].", GetAccountID(), dwUsedBy);
}
void CUser::ClaimEudTrainReward(OBJID idEudemonType, int nRewardLev)
{
	if(!IsAlive())
		return;
	int nLev = GetLev();
	if(nLev >= ConfigSet()->GetType2001())
		return;
	int nRequireLev = 0, nUpLevTime = 0;
	switch(nRewardLev)
	{
	case 70:	nRequireLev = 80;	nUpLevTime = 5650;	break;
	case 80:	nRequireLev = 90;	nUpLevTime = 9700;	break;
	case 100:	nRequireLev = 110;	break;
	case 132:	nRequireLev = 132;	break;
	default:	return;
	}
	if(nLev < nRequireLev)
		return;
	CSkill* pSkill = QuerySkill();
	CHECK(pSkill);
	CSkillData* pSkillData = pSkill->QueryTrainSkill(idEudemonType, false);
	CHECK(pSkillData);
	if(!pSkill->ClaimReward(idEudemonType, nRewardLev, true))
		return;
	if(nRewardLev == 70 || nRewardLev == 80)
	{
		MK_UPLEV_INFO stAdjust;
		if(this->CalcExpPointAdjust(nUpLevTime*UPLEVTIME_TO_POINT, &stAdjust))
			ApplyUplevInfo(&stAdjust);
	}
	else if(nRewardLev == 100)
	{
		int nPercent = (nLev > 129) ? 15 : ((nLev <= 125) ? 100 : 30);
		__int64 i64Exp = 0;
		CLevExpData* pData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev());
		if(!pData)
			pData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev()-1);
		if(pData)
			i64Exp = pData->GetInt64(LEVEXPDATA_USRUPLEVEXP);
		AwardTeamXPExp(i64Exp * nPercent / 1000, 0);
	}
	else if(nRewardLev == 132)
	{
		if(GetTaskDigit(5) >= 5)
			return;
		CLevExpData* pData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), GetLev());
		IF_NOT(pData)
			return;
		if(!SpendMoney(100000, true))
			return;
		int nTime = ::MulDiv(pData->GetInt(LEVEXPDATA_UPLEVTIME), 3, 1000);
		MK_UPLEV_INFO stAdjust;
		if(this->CalcExpPointAdjust(nTime*UPLEVTIME_TO_POINT, &stAdjust))
			ApplyUplevInfo(&stAdjust);
		AddTaskDigit(5, 1);
		SendTaskDataAttrib(0x37, 1);
	}
	pSkill->ClaimReward(idEudemonType, nRewardLev, false);
	CMsgAction msg;
	IF_OK(msg.Create( this->GetID(), 0, 0, nRewardLev, actionEudTrainRewardExp, idEudemonType ))
		this->SendMsg(&msg);
}

int CUser::GetXpMagicType()
{
	return m_nXpMagicType;
}

void CUser::SetXpMagicType(int nType)
{
	m_nXpMagicType = 0;
	if(nType)
	{
		CMagic* pMgc = QueryMagic();
		CHECK(pMgc);
		IMagicData* pData = pMgc->FindMagic(nType);
		if(!pData)
			return;
		if(pMgc->IsMagicFlag(pData, 4))
		{
			int nBattleLev	= pData->GetInt(MAGICDATA_POWER);
			int nSecs		= pData->GetInt(MAGICDATA_STEP);
			AddBattleLevXp(nBattleLev, nSecs);
		}
	}
	m_nXpMagicType = nType;
}

int CUser::GetBattleLevXpAdd()
{
	return m_nBattleLevXpBonus;
}

bool CUser::AddBattleLevXp(int nBattleLev, int nSecs)
{
	if(!AttachStatus(163, 0, nSecs, 0, 0, 0, 0))
		return false;
	m_nBattleLevXpBonus = nBattleLev;
	CMsgAction msg;
	IF_OK(msg.CreateD( this->GetID(), ID_NONE, nBattleLev, actionUserBattleLevXpAdd ))
		this->SendMsg(&msg);
	char szMsg[1024];
	sprintf(szMsg, "%s is blessed by divine power: spirits soar and battle power is temporarily raised!", GetName());
	BroadcastMapMsg(szMsg, true);
	return true;
}

bool CUser::ClrBattleLevXpBonus()
{
	if(m_nBattleLevXpBonus)
	{
		m_nBattleLevXpBonus = 0;
		CMsgAction msg;
		IF_OK(msg.CreateD( this->GetID(), ID_NONE, 0, actionUserBattleLevXpAdd ))
			this->SendMsg(&msg);
	}
	return true;
}

void CUser::ProcessMagicLaunch()
{
	if(GetMapID() == 601)
		return;
	if(::RandGet(100) >= 10)
		return;
	vector<int> setEffect;
	int nAmount = 0;
	for(int i = ITEMPOSITION_EQUIPBEGIN; i < ITEMPOSITION_EQUIPEND; i++)
	{
		CItem* pEquip = this->GetEquipItemByPos(i);
		if(!pEquip)
			continue;
		int nEffect1 = pEquip->GetGemEffectType(pEquip->GetGem1Type());
		int nEffect2 = pEquip->GetGemEffectType(pEquip->GetGem2Type());
		if(nEffect1)
		{	nAmount++;	setEffect.push_back(nEffect1);	}
		if(nEffect2)
		{	nAmount++;	setEffect.push_back(nEffect2);	}
	}
	int nSize = setEffect.size();
	if(nAmount && nSize)
	{
		int idx = ::RandGet(nSize);
		idx = __max(0, __min(idx, nSize-1));
		int nEffectType = setEffect[idx];
		CMsgEffect msg;
		IF_OK(msg.Create(nEffectType, this->GetID()))		this->BroadcastRoomMsg(&msg, true);
	}
}
void CUser::SetFatigueInfo(int* pData, int nSize)
{
	CHECK(nSize > 0);
	if(pData[0] == 1)
		SetFatigueState(pData, nSize);
}

void CUser::SetFatigueState(int* pData, int nSize)
{
	int nState = pData[2];
	CHECK(nState >= 0 && nState < 3);
	if(m_cAgeType != 1)
		return;
	DWORD dwAccu = m_data.m_Info.dwAccu_online_time;
	int nMinutes = (TimeGet(TIME_SECOND) - m_dwFatigueStart) / 60 + dwAccu*3;
	if(nState == 0)
	{
		if(nMinutes < 180)
			m_data.SetAccuOnlineTime((182 - nMinutes)/3 + dwAccu, false);
		m_nFatigueOnlineSecs = 0;
		int nSecs = GetOnlineSeconds();
		if(nSecs < pData[3])
			m_nFatigueOnlineSecs = pData[3] - nSecs;
		m_nFatigueOfflineSecs = pData[4];
		m_data.SetAccuOfflineTime(0, false);
	}
	else if(nState == 1)
	{
		if(nMinutes < 300)
			m_data.SetAccuOnlineTime((302 - nMinutes)/3 + dwAccu, false);
		m_nFatigueOnlineSecs = 0;
		int nSecs = GetOnlineSeconds();
		if(nSecs < pData[3])
			m_nFatigueOnlineSecs = pData[3] - nSecs;
		m_nFatigueOfflineSecs = pData[4];
		m_data.SetAccuOfflineTime(0, false);
	}
	else if(nState == 2)
		ResetFatigue(pData[3], pData[4]);
	SendOnlineOfflineTime();
}

void CUser::ResetFatigue(int nOnlineSecs, int nOfflineSecs)
{
	m_dwFatigueStart		= TimeGet(TIME_SECOND);
	m_nFatigueOnlineSecs	= nOnlineSecs;
	m_nFatigueOfflineSecs	= nOfflineSecs;
	m_data.SetAccuOnlineTime(0, false);
	m_data.SetAccuOfflineTime(0, false);
}

enum { ACC_PROTECT_PWD = 0, ACC_PROTECT_MOBILE = 1 };
int CUser::GetAccProtectState(int nType)
{
	CHECKF(nType <= ACC_PROTECT_MOBILE);
	int nState = m_data.m_Info.ucProtect_state;
	if(nType == ACC_PROTECT_PWD)
		return nState % 10;
	return (nState / 10) % 10;
}

void CUser::SetAccProtectState(int nState, bool bLogin)
{
	::MyLogSave("syslog\\account_state", "[%u][%s]:%u S:[%s].", GetID(), GetName(), nState, bLogin ? "true" : "false");
	int nNewState = nState;
	if(bLogin)
	{
		int nPwd	= (nState % 10 > 0) ? 1 : 0;
		int nMobile	= ((nState / 10) % 10 > 0) ? 10 : 0;
		int nOldPwd		= GetAccProtectState(ACC_PROTECT_PWD);
		int nOldMobile	= GetAccProtectState(ACC_PROTECT_MOBILE) * 10;
		nNewState = __max(nPwd, nOldPwd) + __max(nMobile, nOldMobile);
		CConfigData* pConfig = ConfigSet()->QueryConfig(6002);
		if(pConfig && pConfig->GetInt(CONFIGDATA_DATA1) > 0)
		{
			int nAge = TimeGet(TIME_DAY)/10000 - (nState/100)%10000 + 1900;
			m_cAgeType = (nAge < 18);
		}
	}
	if(nNewState != m_data.m_Info.ucProtect_state)
		m_data.SetProtectState(nNewState, false);
}

void CUser::QueryAccProtectState()
{
	if(GetAccProtectState(ACC_PROTECT_PWD) && GetAccProtectState(ACC_PROTECT_MOBILE))
	{
		SendAccProtectState();
		return;
	}
	g_pMapGroupMsg->QueryFee(GetAccountID(), 101);
}

void CUser::SendAccProtectState()
{
	CMsgAction msg;
	IF_OK(msg.Create(this->GetID(), GetAccProtectState(ACC_PROTECT_PWD), GetAccProtectState(ACC_PROTECT_MOBILE), 0, actionAccProtectState))
		this->SendMsg(&msg);
}

bool CUser::TryGhostExchangeAction()
{
	if(GetLev() >= 90 && GetLev() <= 136 && GetMapID() == 601 && HasGhostExchangeItems())
	{
		GameAction()->ProcessAction(3911100, this, NULL, NULL, NULL, 0);
		return true;
	}
	return false;
}

bool CUser::GhostExchgUplev()
{
	if(GetLev() < 90 || GetLev() > 136)
		return false;
	int nLev = GetLev();
	__int64 i64Exp = GetGhostExchangeExp(nLev);
	MK_UPLEV_INFO info;
	if(nLev >= 125 && nLev <= 136)
	{
		if(!this->CalcExpPointAdjust((int)i64Exp*UPLEVTIME_TO_POINT, &info))
			return false;
	}
	else if(!CalcExpAdjust(i64Exp, &info))
		return false;
	DWORD dwMaybeLev = nLev + info.sUpLev;
	CMsgItem msgMaybeExp;
	struct { double dPercent; } stAdjust = { info.dExpRate };
	IF_OK(msgMaybeExp.Create(this->GetID(), ITEMACT_GHOSTEXCHGEXP_UPLEV, dwMaybeLev, (int)stAdjust.dPercent))
		this->SendMsg(&msgMaybeExp);
	return true;
}

bool CUser::HasGhostExchangeItems()
{
	int nAmount = GetGhostGemAmount();
	return nAmount >= GetGhostExchangeItemNeed(GetLev());
}

int CUser::GetGhostExchangeItemNeed(int nLev)
{
	if(nLev >= 90 && nLev <= 110)	return 2;
	if(nLev >= 111 && nLev <= 120)	return 3;
	if(nLev >= 121 && nLev <= 122)	return 5;
	if(nLev >= 123 && nLev <= 124)	return 8;
	if(nLev >= 125 && nLev <= 126)	return 8;
	if(nLev == 127)					return 2;
	if(nLev >= 128 && nLev <= 130)	return 2;
	if(nLev >= 131 && nLev <= 134)	return 2;
	if(nLev >= 135 && nLev <= 136)	return 2;
	return 987654321;
}

int CUser::GetGhostGemAmount()
{
	int nAmount = 0;
	for(int i = 0; i < QueryPackage()->GetAmount(); i++)
	{
		CItem* pItem = QueryPackage()->GetItemByIndex(ITEMPOSITION_BACKPACK, i);
		if(pItem && pItem->GetInt(ITEMDATA_TYPE) == ITEMTYPE_GHOSTGEM_FORQUALITY)
			nAmount++;
	}
	return nAmount;
}

static const __int64 s_setGhostExchangeExp[136-90+1] = {
	1520800578i64, 1979882772i64, 1426141260i64, 2244792018i64,
	3150523221i64, 3150523221i64, 3150523221i64, 3150523221i64, 3150523221i64, 3150523221i64,
	4725784833i64, 4725784833i64, 4725784833i64, 4725784833i64, 4725784833i64, 4725784833i64, 4725784833i64, 4725784833i64, 4725784833i64, 4725784833i64, 4725784833i64,
	6301046442i64, 6301046442i64, 6301046442i64, 6301046442i64, 6301046442i64, 6301046442i64, 6301046442i64, 6301046442i64, 6301046442i64, 6301046442i64,
	6300000000i64, 6300000000i64, 6300000000i64, 12000000000i64,
	9600, 9600, 6000, 18000, 18000, 36000, 48000, 72000, 108000, 162000, 162000, 243000 };
__int64 CUser::GetGhostExchangeExp(int nLev)
{
	if(nLev >= 90 && nLev <= 136)
		return s_setGhostExchangeExp[nLev - 90];
	return 0;
}

void CUser::SendBattleLevList(CUser* pTarget)
{
	CHECK(pTarget);

	CMsgBattleLevAttrib msg;
	IF_NOT(msg.Create( actionBattleLevList, this->GetID() ))
		return;
	msg.SetAttrib(0, this->GetLev(), this->GetLev());

	int nStarValue = 0, nTalentPower = 0;
	CEudemonPackage* pPackage = QueryEudemonPackage();
	if(pPackage)
	{
		for(int i = 0; i < pPackage->Size(); i++)
		{
			CEudemon* pEudemon = pPackage->QueryEudemonByIndex(i);
			if(!pEudemon)
				continue;
			if(!pEudemon->IsPart12() && !pEudemon->IsShowAsOwner())
				continue;

			int nStar = 0;
			if(pEudemon->IsAlive())
				nStar = pEudemon->GetStarLevel();
			else
				nStar = __max(0, pEudemon->GetStarLevel()-2);
			nStarValue += pEudemon->GetStarRankValue();
			TALENT_INFO* pInfo = pEudemon->QueryTalentInfoBySort(190);
			if(pInfo)
				nTalentPower += pInfo->nPower;
			msg.AppendEudemon(pEudemon->GetName(), pEudemon->GetStarLevel(), pEudemon->IsAlive(), pEudemon->IsRebornOrEvolved(), nStar);
		}
	}

	int setPos[] = { ITEMPOSITION_HELMET, ITEMPOSITION_NECKLACE, ITEMPOSITION_ARMOR, ITEMPOSITION_WEAPONR, ITEMPOSITION_RINGL, ITEMPOSITION_SHOES };
	int nQualitySum = 0, nUpLevLimit = 0, nMinAddition = 255, nGemHole = 0;
	int nGem1 = 0, nGem2 = 0, nGem3 = 0, nGem4 = 0;
	for(int j = 0; j < sizeof(setPos)/sizeof(setPos[0]); j++)
	{
		CItem* pEquip = this->GetEquipItemByPos(setPos[j]);
		if(pEquip)
		{
			int nQuality = pEquip->GetInt(ITEMDATA_TYPE)%10;
			if(nQuality >= 4)
				nQuality = 4;
			nQualitySum += nQuality;
			int nAddition = pEquip->GetSuperAddition();
			if(nAddition < nMinAddition)
				nMinAddition = nAddition;
			if(this->IsEquipUpLevelLimit(pEquip))
				nUpLevLimit++;
			pEquip->GetGemCounts(&nGem1, &nGem2, &nGem3, &nGem4);
			if(pEquip->GetInt(ITEMDATA_GEM1))
				nGemHole++;
			if(pEquip->GetInt(ITEMDATA_GEM2))
				nGemHole++;
		}
		else
			nMinAddition = 0;
	}
	msg.SetAttrib(1, 0, nQualitySum);
	msg.SetAttrib(2, nUpLevLimit, nUpLevLimit);
	msg.SetAttrib(3, nMinAddition, nMinAddition);
	msg.SetAttrib(4, nGemHole, nGemHole);
	msg.SetAttrib(5, nGem1, nGem2);
	msg.SetAttrib(6, nGem3, nGem4);

	int nTotal = nTalentPower + nStarValue;
	nTotal += __max((DWORD)m_infoDefence.nOfferBattle, (DWORD)m_infoDefence.nBattle) + this->GetBattleLevXpAdd();
	int nShare = this->GetSyndicate() ? this->GetSyndicate()->GetTotemShare(this->GetSynRank()) : 0;
	nTotal += CDonationDynaSortMgr::NobilityToValue(this->GetNobilityRank()) + nShare;
	nTotal += this->GetBittenLevAddition();
	nTotal += this->GetMagicFieldEffect();
	nTotal += m_ucMainCastleLev;
	nTotal += QueryEudemonOfficial()->GetOfficialBonusTotal();
	msg.SetAttrib(7, 0, nTotal);
	pTarget->SendMsg(&msg);
}
void CUser::SendBattleLevExtraList(CUser* pTarget)
{
	CHECK(pTarget);

	CMsgBattleLevAttrib msg;
	IF_NOT(msg.Create( actionBattleLevExtraList, this->GetID() ))
		return;
	CEudemonPackage* pPackage = QueryEudemonPackage();
	if(pPackage)
	{
		for(int i = 0; i < pPackage->Size(); i++)
		{
			CEudemon* pEudemon = pPackage->QueryEudemonByIndex(i);
			if(!pEudemon || (!pEudemon->IsPart12() && !pEudemon->IsShowAsOwner()))
				continue;
			int nPower = 0;
			TALENT_INFO* pInfo = pEudemon->QueryTalentInfoBySort(190);
			if(pInfo)	nPower = pInfo->nPower;
			EUD_CHART_INFO* pChart = pEudemon->QueryChartInfo();
			if(pChart)
				msg.AppendEudemonEx(pEudemon->GetName(), pEudemon->GetInt(EUD_ITEM_TYPE), pChart->setRank[15], pEudemon->GetStarRankValue(), nPower);
		}
	}
	if(m_infoDefence.nOfferBattle)
	{
		MK_FAMILY_MEMBER info = { 0 };
		CFamily* pFamily = this->QueryFamily();
		if(pFamily)	pFamily->QueryMember(m_infoDefence.idBattleSource, &info);
		msg.AppendUser(info.szName, m_infoDefence.nOfferBattle);
	}
	if(m_pTutor)	msg.AppendName(10, m_pTutor->GetTutorName(), m_infoDefence.nBattle);
	msg.SetAttrib(11, this->GetSynRank(), this->GetSyndicate() ? this->GetSyndicate()->GetTotemShare(this->GetSynRank()) : 0);
	msg.SetAttrib(12, this->GetNobilityRank(), CDonationDynaSortMgr::NobilityToValue(this->GetNobilityRank()));
	msg.SetAttrib(13, 0, this->GetBattleLevXpAdd());
	msg.SetAttrib(20, 0, this->GetBittenLevAddition());
	msg.SetAttrib(14, 0, this->GetMagicFieldEffect());
	msg.SetAttrib(19, 0, m_ucMainCastleLev);
	CEudemonOfficial* pOfficial = QueryEudemonOfficial();	if(pOfficial) {
		EUDOFFICIAL_INFO* pOfficialInfo = pOfficial->IsRankEnable(OFFICIALEUD_TYPE_3);	if(pOfficialInfo)	msg.AppendValue(15, pOfficialInfo->nStar/100, pOfficial->GetPart4());
		pOfficialInfo = QueryEudemonOfficial()->IsRankEnable(OFFICIALEUD_TYPE_4);	if(pOfficialInfo)	msg.AppendValue(16, pOfficialInfo->nStar/100, pOfficial->GetPart44());
		pOfficialInfo = QueryEudemonOfficial()->IsRankEnable(OFFICIALEUD_TYPE_5);	if(pOfficialInfo)	msg.AppendValue(17, pOfficialInfo->nStar/100, pOfficial->GetPart15());
	}
	int nMax = QueryEudemonOfficial()->GetOfficialMax();	int nAmount = QueryEudemonOfficial()->GetOfficialAmount();
	msg.AppendValue3(18, nMax, nAmount, QueryEudemonOfficial()->GetOfficialCount());
	pTarget->SendMsg(&msg);
}
bool CUser::CreateBooth(int nPosX, int nPosY, int nDir, OBJID idNpc)
{
	if(m_pBooth)
		return false;
	m_tBooth.Startup(3600);
	m_pBooth = CBooth::CreateNew(m_idProcess, this, nPosX, nPosY, nDir, idNpc);
	return m_pBooth != NULL;
}

void CUser::DestroyBooth()
{
	if(!m_pBooth)
		return;
	MapGroup(m_idProcess)->GetRemoteBoothMgr()->UnRegister(this);
	SAFE_RELEASEBYOWNER(m_pBooth);
	m_tBooth.Clear();
}
bool CUser::IsVipRebornInPkGame()	{ return m_bVipLocalReborn; }

void CUser::SetVipRebornInPkGame(bool bEnable)
{
	int nStatus = (bEnable != false);		m_bVipLocalReborn = bEnable;
	CMsgName msg;
	IF_OK(msg.CreateHead(NAMEACT_VIP_REBORN_LOCAL_IN_PKGAME, nStatus))
		this->SendMsg(&msg);
}

int CUser::GetFatigueState()
{
	if(m_cAgeType != 1)
		return 0;
	int nMinutes = GetFatigueMinutes();
	if(nMinutes >= 180 && nMinutes < 300)
		return 1;
	if(nMinutes >= 300)
		return 2;
	return 0;
}

bool CUser::IsTired()
{
	return GetFatigueState() == 2;
}

int CUser::GetFatigueMinutes()
{
	int nMinutes = (::TimeGet(TIME_SECOND) - m_dwFatigueStart + m_nFatigueOnlineSecs) / 60 + m_data.m_Info.dwAccu_online_time * 3;
	if(nMinutes >= 360)
		nMinutes = 360;
	return nMinutes;
}

int CUser::GetOnlineSeconds()
{
	return ::TimeGet(TIME_SECOND) - m_dwFatigueStart + m_data.m_Info.dwAccu_online_time * 180;
}

void CUser::AccumulateOffline()
{
	DWORD dwOffline = m_data.m_Info.dwAccu_offline_time * 3 + m_nFatigueOfflineSecs + m_nFatigueOfflineAdd;
	if(dwOffline >= 300)
	{
		m_data.SetAccuOnlineTime(0, false);
		m_data.SetAccuOfflineTime(0, false);
	}
	else
		m_data.SetAccuOfflineTime(dwOffline / 3, false);
}

void CUser::SendOnlineOfflineTime()
{
	DWORD dwOnline = ::TimeGet(TIME_SECOND) - m_dwFatigueStart + m_data.m_Info.dwAccu_online_time * 180 + m_nFatigueOnlineSecs;
	if(dwOnline >= 21600)
		dwOnline = 21600;
	DWORD dwOffline = m_data.m_Info.dwAccu_offline_time * 180 + m_nFatigueOfflineSecs;
	CMsgAction msg;
	IF_OK(msg.Create(this->GetID(), dwOnline, dwOffline, 0, actionOnlineOfflineTime))
		this->SendMsg(&msg);
}

void CUser::SetWarReturnPos(OBJID idMap, int x, int y)
{
	m_idWarRecordMap = idMap;	m_nWarRecordX = x;	m_nWarRecordY = y;
}

void CUser::UseBiteMagic(int nMagicType)
{
	if(!IsAlive())
		return;
	if(QueryStatus(251) || QueryStatus(174) || QueryStatus(164))
		return;
	if(QueryStatus(46))
		DetachStatus(46);
	CGameMap* pMap = GetMap();
	CHECK(pMap);
	if(pMap->GetType() & 0x00200000)
		return;
	if(QueryStatus(251) || QueryStatus(150) || QueryStatus(157))
		return;
	if(m_ucMounted)
		return;
	IMagicData* pMagicData = m_pMagic->FindMagic(nMagicType);
	if(!pMagicData)
		return;
	ClrAttackTarget();
	AttachStatus(164, 0, pMagicData->GetInt(MAGICDATA_STEP), 0, 0, 0, 0);
}
void CUser::BiteUser(CUser* pTarget, int nTimes)
{
	MSGBUF szBuf;
	CHECK(pTarget);
	if(!QueryStatus(164))
		return;

	pTarget->BeBitten(nTimes);

	CMsgName msg;
	IF_OK(msg.CreateHead(NAMEACT_BITE_SUCC, this->GetID()))
	{
		sprintf(szBuf, "%u", pTarget->GetID());
		msg.AppendStr(szBuf);
		this->BroadcastRoomMsg(&msg, true);
	}

	if(pTarget->IsAlive())
	{
		DWORD dwLev = this->GetLevTotal(0);
		if(pTarget->GetLevTotal(0) > dwLev)
		{
			IRole* pRole = this->QuerySelfRole();
			CHECK(pRole);
			int nAdjustAtk = 0, nAdjustDef = 0;
			int nDamage = CBattleSystem::CalcPower(0, pTarget->QueryRole(), pRole, nAdjustAtk, nAdjustDef, false);
			if((DWORD)nDamage >= pRole->GetLife())
				nDamage = pRole->GetLife();
			pRole->AddAttrib(_USERATTRIB_LIFE, -1*nDamage, SYNCHRO_TRUE);
			pRole->BeAttack(false, pTarget->QueryRole(), nDamage, false);

			CMsgName msg;
			IF_OK(msg.CreateHead(NAMEACT_BITE_SHAKE_BACK, pTarget->GetID()))
			{
				sprintf(szBuf, "%u %u %d", this->GetID(), pRole->GetID(), nDamage);
				msg.AppendStr(szBuf);
				this->BroadcastRoomMsg(&msg, true);
			}
			if(!pRole->IsAlive())
				pRole->BeKill(pTarget->QueryRole());
		}
	}
}

void CUser::BeBitten(int nBattleLev)
{
	if(!AddBittenPower(nBattleLev))
		return;
	StartBittenTimer();
	CMsgName msg;
	IF_OK(msg.CreateHead2( NAMEACT_BE_BITTEN, nBattleLev, abs(this->GetBittenBattleLev()) ))
		this->SendMsg(&msg);
}

void CUser::BittenRestore()
{
	if(m_tBitten.IsActive() && m_tBitten.IsTimeOut())
	{
		m_tBitten.Clear();
		RecoverBitten();
		StartBittenTimer();
	}
}

void CUser::StartBittenTimer()
{
	if(m_tBitten.IsActive())
		return;
	IStatus* pStatus = QueryStatus(165);
	if(!pStatus)
		return;
	int nPower = pStatus->GetPower();
	if(nPower >= 0)
		return;
	int nSecs = GetBittenSecs(nPower);
	if(nSecs > 0)
	{
		SendBittenInfo();
		m_tBitten.Startup(nSecs);
	}
}

void CUser::ProcessEudemonKiller(IRole* pKiller)
{
	CHECK(pKiller);
	if(QueryStatus(164) && IsAlive())
	{
		AddAttrib(_USERATTRIB_LIFE, -1*(int)GetLife(), SYNCHRO_TRUE);
		BeKill(pKiller);
	}
}

int CUser::GetBittenBattleLev()
{
	IStatus* pStatus = QueryStatus(165);
	if(pStatus)
		return pStatus->GetPower();
	return 0;
}

bool CUser::AddBittenPower(int nPower)
{
	int nAdd = -nPower;
	IStatus* pStatus = QueryStatus(165);
	if(!pStatus)
		return ((IRole*)this)->AttachStatus(165, nAdd, 86400, 0, 0, 0, 0);
	int nOldPower = pStatus->GetPower();
	if(abs(nOldPower) > 0 && abs(nOldPower) < 10 && abs(nOldPower + nAdd) >= 10)
		m_tBitten.Clear();
	nAdd += pStatus->GetPower();
	if(abs(nAdd) > 109)
		nAdd = -109;
	pStatus->ChangeData(nAdd, 86400, 0, 0, 0);
	return true;
}

bool CUser::RecoverBitten()
{
	IStatus* pStatus = QueryStatus(165);
	if(!pStatus)
		return false;
	int nPower = pStatus->GetPower();
	if(abs(nPower) < 10)
		nPower++;
	else
		nPower += 10;
	pStatus->ChangeData(nPower, 86400, 0, 0, 0);
	if(nPower >= 0)
		((IRole*)this)->DetachStatus(165);
	return true;
}

void CUser::SynchroLookFace()
{
	CMsgUserAttrib msg;
	IF_OK(msg.Create(this->GetID(), _USERATTRIB_LOOKFACE, this->GetLookFace()))
	{
		this->SendMsg(&msg);
		this->BroadcastRoomMsg(&msg, false);
	}
}

void CUser::SendBittenInfo()
{
	int nBattleLev = abs(this->GetBittenBattleLev());
	int nSecs = GetBittenSecs(nBattleLev);
	CMsgName msg;
	IF_OK(msg.CreateHead2(NAMEACT_SYNCHRO_BITTEN_INFO, nSecs, nBattleLev))
		this->SendMsg(&msg);
}

int CUser::GetBittenSecs(int nBattleLev)
{
	int nAbs = abs(nBattleLev);
	switch(nAbs / 10)
	{
	case 1:	case 2:	case 3:
		return 30;
	case 4:	case 5:	case 6:
		return 20;
	case 7:	case 8:	case 9:	case 10:
		return 15;
	}
	if(nAbs % 10 > 0)
		return 30;
	return 0;
}

int CUser::GetBiteUserChance(int nPower165, int nAtkLev, int nTarLev)
{
	int nDiff = nTarLev - nAtkLev;
	int nChance = 0;
	switch(abs(nPower165) / 10)
	{
	case 0:	if(nDiff <= 300)	nChance = 70;	break;
	case 1:	if(nDiff <= 150)	nChance = 60;	break;
	case 2:	if(nDiff <= 50)		nChance = 50;	break;
	case 3:	if(nDiff <= 30)		nChance = 50;	break;
	case 4:	if(nDiff <= 20)		nChance = 50;	break;
	case 5:	case 6:	if(nDiff <= 10)	nChance = 50;	break;
	case 7:	case 8:	if(nDiff <= 5)	nChance = 50;	break;
	case 9:	if(nDiff <= 1)		nChance = 50;	break;
	}
	return nChance;
}

bool CUser::AutoSkillAttack(IRole* pTarget, bool bFlag)
{
	if(QueryStatus(164))
		return false;
	return QueryMagic()->AutoAttackTarget(pTarget, bFlag);
}

void CUser::AddTaskNibble(int idx, int nData)
{
	IF_NOT(idx >= 0 && idx < 7 && nData >= 0 && nData <16)
		return;
	DWORD dwData = (1 << (idx*4)) * nData + m_data.m_Info.dwTodo_list_hex1;
	if(dwData > 0xFFFFFFFF)
		return;
	m_data.SetTodoListHex1(dwData, false);
}

void CUser::SetTaskNibble(int idx, int nData)
{
	IF_NOT(idx >= 0 && idx < 7 && nData >= 0 && nData <16)
		return;
	m_data.SetTodoListHex1(((1 << (idx*4)) * nData) | m_data.m_Info.dwTodo_list_hex1, false);
}

void CUser::ClrTaskNibble(int idx)
{
	IF_NOT(idx >= 0 && idx < 7)
		return;
	m_data.SetTodoListHex1(~(1 << (idx*4)) & m_data.m_Info.dwTodo_list_hex1, false);
}

bool CUser::ChkTaskNibble(int idx, int nData)
{
	IF_NOT(idx >= 0 && idx < 7 && nData >= 0 && nData <16)
		return false;
	return ((m_data.m_Info.dwTodo_list_hex1 >> (idx*4)) & 0x0F) == (DWORD)nData;
}

void CUser::SetTaskBit(int idx)
{
	IF_NOT(idx >= 0 && idx < 32)
		return;
	m_data.SetTodoListMask1(m_data.m_Info.dwTodo_list_mask1 | (1 << idx), false);
}

void CUser::ClrTaskBit(int idx)
{
	IF_NOT(idx >= 0 && idx < 32)
		return;
	m_data.SetTodoListMask1(~(1 << idx) & m_data.m_Info.dwTodo_list_mask1, false);
}

bool CUser::ChkTaskBit(int idx)
{
	IF_NOT(idx >= 0 && idx < 32)
		return false;
	return (m_data.m_Info.dwTodo_list_mask1 & (1 << idx)) != 0;
}

void CUser::AddTaskDigit(int idx, int nData)
{
	IF_NOT(idx >= 0 && idx < 10 && nData >= 0 && nData <= 9)
		return;
	if(idx == 9 && nData > 3)
		return;
	int nPow = (int)pow(10.0, (double)idx);
	DWORD dwData = nPow * nData + m_data.m_Info.dwTodo_list1;
	if(dwData > 0xFFFFFFFF)
		return;
	m_data.SetTodoList1(dwData, false);
}

void CUser::SetTaskDigit(int idx, int nData)
{
	IF_NOT(idx >= 0 && idx < 10 && nData >= 0 && nData <= 9)
		return;
	if(idx == 9 && nData > 3)
		return;
	int nPow = (int)pow(10.0, (double)idx);
	DWORD dwData = m_data.m_Info.dwTodo_list1;
	DWORD dwOld;
	if(idx == 0)
		dwOld = dwData % 10;
	else
		dwOld = ((dwData / nPow) % 10) * nPow;
	m_data.SetTodoList1(nPow * nData - dwOld + dwData, false);
}

void CUser::ClrTaskDigit(int idx)
{
	IF_NOT(idx >= 0 && idx < 10)
		return;
	int nPow = (int)pow(10.0, (double)idx);
	DWORD dwData = m_data.m_Info.dwTodo_list1;
	DWORD dwOld;
	if(idx == 0)
		dwOld = dwData % 10;
	else
		dwOld = ((dwData / nPow) % 10) * nPow;
	m_data.SetTodoList1(dwData - dwOld, false);
}

bool CUser::ChkTaskDigit(int idx, int nData)
{
	IF_NOT(idx >= 0 && idx < 10 && nData >= 0 && nData <= 9)
		return false;
	if(idx == 9 && nData > 3)
		return false;
	DWORD dwData = m_data.m_Info.dwTodo_list1;
	if(idx == 0)
		return dwData % 10 == (DWORD)nData;
	int nPow = (int)pow(10.0, (double)idx);
	return (dwData / nPow) % 10 == (DWORD)nData;
}

int CUser::GetTaskDigit(int idx)
{
	IF_NOT(idx >= 0 && idx < 10)
		return 0;
	int nPow = (int)pow(10.0, (double)idx);
	return (m_data.m_Info.dwTodo_list1 / nPow) % 10;
}

int CUser::GetVipExpPercent()
{
	if(GetLev() < 100)
		return 0;
	switch(m_dwVipLevel)
	{
	case 1:	case 2:	case 3:
		return 100;
	case 4:	case 5:
		return 200;
	case 6:
		return 300;
	}
	return 0;
}

bool CUser::SpendCoach(int nCoach, bool bSynchro)
{
	USHORT usCoach = GetCoach();
	if(nCoach > usCoach / 100)
		return false;
	m_data.SetCoach(usCoach - nCoach*100, false);
	if(bSynchro)
		SendTaskDataAttrib(56, true);
	return true;
}

int CUser::GetCoachCost()
{
	int nLev = GetLev();
	if(nLev < 40)
		return 600;
	if(nLev >= 90)
		return 1350;
	return 900;
}

int CUser::GetMagicFieldAmountLimit()
{
	int nLimit = 1;
	CMagic* pMgc = QueryMagic();
	CHECKF(pMgc);
	IMagicData* pData = pMgc->FindMagic(100);
	if(pData)
	{
		CMagicTypeData* pType = CMagic::FindMagicType(pData->GetInt(MAGICDATA_TYPE), pData->GetInt(MAGICDATA_LEVEL));
		if(pType)
			nLimit = pType->GetInt(MAGICTYPEDATA_POWER);
	}
	return nLimit;
}

void CUser::ProcessNobilityAction()	{ if(GetNobilityRank())	GameAction()->ProcessAction(1000175, this, NULL, NULL, NULL, 0); }

int CUser::GetSynWarBeKill()
{
	return m_nSynWarBeKilled;
}

int CUser::AddSynWarBeKill(int nAdd)
{
	m_nSynWarBeKilled += nAdd;
	return m_nSynWarBeKilled;
}

void CUser::SetSynWarBeKill(int nBeKill)
{
	m_nSynWarBeKilled = nBeKill;
}

int CUser::GetSynWarKill()
{
	return m_nSynWarKill;
}

int CUser::AddSynWarKill(int nAdd)
{
	m_nSynWarKill += nAdd;
	return m_nSynWarKill;
}

void CUser::SetSynWarKill(int nKill)
{
	m_nSynWarKill = nKill;
}

void CUser::LogSynWarKill()
{
	::MyLogSave("gmlog/synwarkill", "synwarkill [userid:%u] [username:%s] [kill:%d]", GetID(), GetName(), GetSynWarKill());
}

void CUser::LogSynWarBeKill()
{
	::MyLogSave("gmlog/synwarbekill", "synwarbekill [userid:%u] [username:%s] [bekill:%d]", GetID(), GetName(), GetSynWarBeKill());
}

void CUser::RebornAllEudemons()
{
	CEudemonPackage* pPackage = QueryEudemonPackage();
	if(!pPackage)
		return;
	int nAmount = pPackage->Size();
	for(int i = 0; i < nAmount; i++)
	{
		CEudemon* pEudemon = pPackage->QueryEudemonByIndex(i);
		if(pEudemon && !pEudemon->IsAlive())
			pEudemon->Reborn(true);
	}
}

bool CUser::IsSynWarMapOwner()
{
	OBJID idSyn = GetSynID();
	if(!idSyn)
		return false;
	return MapGroup(PID)->GetSynWarMgr()->GetSynMapOccupySynID() == idSyn;
}

void CUser::SetQuizAward(int nUplevtime, bool bShowAward)
{
	if(m_nUplevtimeInQuiz > 0)
	{
		int nOldLev = GetLev();
		__int64 i64OldExp = GetExp();
		MK_UPLEV_INFO stUserAdjust;
		IF_OK(this->CalcExpPointAdjust(m_nUplevtimeInQuiz*UPLEVTIME_TO_POINT, &stUserAdjust))
			ApplyUplevInfo(&stUserAdjust);
		m_nUplevtimeInQuiz = 0;
		if(m_bQuizShowAward)
		{
			__int64 i64Exp = GetExpGainedSince(nOldLev, i64OldExp);
			this->SendSysMsg("Congratulations, correct answer! You got %d points and %I64d Exp.", QuizManager()->GetPointPerAnswer(), i64Exp);
		}
	}
	m_bQuizShowAward = bShowAward;
	m_nUplevtimeInQuiz = nUplevtime;
}

__int64 CUser::GetExpGainedSince(int nOldLev, __int64 i64OldExp)
{
	int nLev = GetLev();
	__int64 i64Exp = GetExp();
	for(int i = nOldLev; i < nLev; i++)
	{
		CLevExpData* pData = LevExpSet()->QueryLevExp(GetEudemonQueryA(), i);
		IF_NOT(pData)
			return 0;
		i64Exp += pData->GetInt64(LEVEXPDATA_USRUPLEVEXP);
	}
	i64Exp -= i64OldExp;
	if(i64Exp > 0)
		return i64Exp;
	return 0;
}

void CUser::ResetQuizNotice()
{
	int nMsgType;
	if(m_nQuizType == 1)
		nMsgType = 4;
	else if(m_nQuizType == 2)
		nMsgType = 5;
	else
		return;
	char	szBuf[1024];
	sprintf(szBuf, "%d %d", m_nQuizPart105, m_nQuizPart106);
	CMsgQuiz	msg;
	IF_OK(msg.CreateHead(nMsgType, m_nQuizTotalScore))
	{
		IF_OK(msg.AppendStr(szBuf, 1))
			this->SendMsg(&msg);
	}
	m_nQuizType = 0;
}

void CUser::SetQuizResult(int nType, int nTotalScore, int nSec, int nSort)
{	m_nQuizType = nType;	m_nQuizTotalScore = nTotalScore;	m_nQuizPart105 = nSec;	m_nQuizPart106 = nSort;	}
bool CUser::CanGodTranslate(int* pnMaxTimes, int* pnBattle, int* pnIndex)
{
	if(!IsAlive())
		return false;
	if(QueryStatus(157))
		return false;

	int nTimes		= GetTaskDigit(0);
	int nMaxTimes	= 0;
	UCHAR ucNobility = GetNobilityRank();
	if(ucNobility > 0 && ucNobility <= 3)
		nMaxTimes = 1;

	int nData1 = 0, nData2 = 0;
	DynaSortMgr()->GetSuperiorData(&nData1, &nData2);
	int nBattle = GetLevTotal(15);
	CDynaSort* pSort = DynaSortMgr()->QuerySort(DSTYPE_SUPERIOR);
	if(pSort && nBattle >= 300)
	{
		int nIndex	= pSort->GetIndexByUser(GetID()) + 1;
		int nAmount	= pSort->GetAmount();
		if(nAmount == 0 || (nIndex > 0 && nIndex <= 10) || nBattle >= nData1)
			nMaxTimes += 2;
		else if((nIndex > 10 && nIndex <= 50) || nBattle >= nData2)
			nMaxTimes += 1;
		if(nAmount == 0)
			*pnIndex = -1;
		else
			*pnIndex = nIndex;
	}
	*pnMaxTimes	= nMaxTimes;
	*pnBattle	= nBattle;
	return nTimes < nMaxTimes;
}

void CUser::UseGodTranslate(int nTimes)
{
	AddTaskDigit(0, nTimes);
	SendTaskDataAttrib(55, true);
}

void CUser::SetGodTranslatePos(MK_GODTRANSLATE_POS pos)
{
	m_idGodTranslateMap	= pos.idMap;
	m_nGodTranslateX	= pos.nPosX;
	m_nGodTranslateY	= pos.nPosY;
}
bool CUser::CreateShortcutKey()
{
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s WHERE player_id = %u LIMIT 1", "cq_shortcut_key", GetID());
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);

	m_pShortcutKeyData = CShortcutKeyData::CreateNew();
	IF_NOT(m_pShortcutKeyData)
		return false;

	if(pRes && pRes->RecordCount() > 0)
	{
		IF_OK(m_pShortcutKeyData->Create(pRes))
			return true;
	}
	else
	{

		IF_OK(m_pShortcutKeyData->Create(Database(), ID_NONE))
		{
			m_pShortcutKeyData->SetInt(SHORTCUTKEYDATA_PLAYERID, GetID());
			m_pShortcutKeyData->InsertRecord();
			return true;
		}
	}

	SAFE_RELEASE(m_pShortcutKeyData);
	return false;
}
void CUser::SetShortcutKey(int nIdx, const char* lpcszInfo, bool bUpdate)
{
	CHECK(lpcszInfo && m_pShortcutKeyData);

	if(strlen(lpcszInfo) != 0 && !::QuoteCheck(lpcszInfo))
		return;
	switch(nIdx)
	{
	case SHORTCUT_KEY_ITEM:
		m_pShortcutKeyData->SetStr(SHORTCUT_KEY_ITEM, lpcszInfo, 255);
		break;
	case SHORTCUT_KEY_MAGIC:
		m_pShortcutKeyData->SetStr(SHORTCUT_KEY_MAGIC, lpcszInfo, 255);
		break;
	}
	if(bUpdate)
		m_pShortcutKeyData->Update();
}
void CUser::SaveShortcutKey()
{
	CHECK(m_pShortcutKeyData);
	m_pShortcutKeyData->Update();
}
void CUser::SendShortcutKey()
{
	CHECK(m_pShortcutKeyData);

	CMsgName msg;
	IF_OK(msg.Create(NAMEACT_QUERY_SHORTCUT_KET, m_pShortcutKeyData->GetStr(SHORTCUT_KEY_ITEM)))
	{
		IF_OK(msg.AppendStr(m_pShortcutKeyData->GetStr(SHORTCUT_KEY_MAGIC)))
			SendMsg(&msg);
	}
}
void CUser::SetPkMode(int nMode)
{
	m_data.m_Info.ucPkMode = nMode;
	CMsgAction msg;
	if(msg.Create(GetID(), 0, 0, 0, actionSetPkMode, nMode))
		SendMsg(&msg);
}

void CUser::SendLoginTimeIp()
{
	time_t tLogin = m_data.GetLoginTime();
	tm* pTm = localtime(&tLogin);
	int nDate = (pTm->tm_year + 1900) * 10000 + (pTm->tm_mon + 1) * 100 + pTm->tm_mday;
	int nTime = pTm->tm_hour * 10000 + pTm->tm_min * 100 + pTm->tm_sec;
	int nIp = m_data.GetLoginIp();
	m_data.SetLoginInfo(::TimeGet(TIME_SECOND), GetIPAddress(), true);
	if(nIp)
	{
		long lData[3] = { nDate, nTime, nIp };
		CMsgDataArray msg;
		IF_OK(msg.Create(_DATAARRAY_USER_LOGIN_TIME_IP, 3, lData))
			SendMsg(&msg);
	}
}
static bool IsJumpRegionPass(CUser* pUser, int nPosX, int nPosY, int nTargetX, int nTargetY);
void CUser::Jump(int nTargetPosX, int nTargetPosY)
{
	if(GetPosX() == nTargetPosX && GetPosY() == nTargetPosY)
		return;
	if(QueryStatus(171) || QueryStatus(STATUS_LOCK) || QueryStatus(150) || QueryStatus(184))
		return;
	CGameMap* pMap = GetMap();
	if(!pMap)
		return;
	if(!pMap->IsStandEnable(nTargetPosX, nTargetPosY) || !pMap->IsValidPoint(nTargetPosX, nTargetPosY))
	{
		KickBack();
		return;
	}
	int nDistance = GetDistance(nTargetPosX, nTargetPosY);
	if(nDistance >= CELLS_PER_BLOCK)
		return;
	if(!IsJumpPass(nTargetPosX, nTargetPosY, IsWing() ? FLY_ALT : JUMP_ALT))
	{
		KickBack();
		return;
	}

	if(QueryStatus(STATUS_XPFULL) && GetXpMagicType() == 2005)
	{
		if(!IsJumpRegionPass(this, GetPosX(), GetPosY(), nTargetPosX, nTargetPosY))
			return;
	}
	else
	{
		CEudemonOfficial* pOfficial = QueryEudemonOfficial();
		if(!QueryStatus(164))
		{
			if(!pOfficial)
				return;
			if(!pOfficial->CanJump(nTargetPosX, nTargetPosY))
				return;
		}
		int nCostEnergy		= 30;
		int nMaxDistance	= 16;
		CConfigData* pConfig = ConfigSet()->QueryConfig(6004);
		if(pConfig)
		{
			nCostEnergy		= pConfig->GetInt(CONFIGDATA_DATA1);
			nMaxDistance	= pConfig->GetInt(CONFIGDATA_DATA2);
		}
		bool bOfficialJump = false;
		if(pOfficial && !QueryStatus(164))
		{
			bOfficialJump = true;
			OFFICIALEUD_JUMPDATA* pJumpData = pOfficial->QueryJumpData();
			if(pJumpData)
				nCostEnergy = pJumpData->usData0;
		}
		if((int)GetInfoWord14A() < nCostEnergy)
			return;
		if(nDistance > nMaxDistance)
			return;
		if(!AddAttrib(_USERATTRIB_ENERGY, -nCostEnergy, SYNCHRO_TRUE))
			return;
		if(bOfficialJump && pOfficial)
			pOfficial->AddJumpCount(true);
	}

	CMsgAction msgJump;
	IF_OK(msgJump.Create( this->GetID(), this->GetPosX(), this->GetPosY(), this->GetDir(), actionJump, nTargetPosX, nTargetPosY))
	{
		BroadcastRoomMsg(&msgJump, INCLUDE_SELF);
		ProcessOnMove(MOVEMODE_JUMP);
		JumpPos(nTargetPosX, nTargetPosY);
	}
}
static bool IsJumpRegionPass(CUser* pUser, int nPosX, int nPosY, int nTargetX, int nTargetY)
{
	CGameMap* pMap = pUser->GetMap();
	if(!pMap)	return false;
	if(pMap->IsInRegionType(0x80, nTargetX, nTargetY) && !pMap->IsInRegionType(0x80, nPosX, nPosY))	return false;
	return true;
}
bool CUser::UpdateDonationSort(int nDonation)	{ return MapGroup(PID)->GetDonationSortMgr()->AddDonation(this, nDonation); }
bool CUser::CreateEudStorageSet()
{
	CHECKF(!m_pEudStorageSet);
	m_pEudStorageSet = CEudStorageSet::CreateNew();

	CHECKF(m_pEudStorageSet);

	IF_OK(m_pEudStorageSet->Create(this))
		return true;
	return false;
}
void CUser::ProcessPkGame()
{
	if(MapGroup(PID)->GetPKGameMgr()->IsInTopGroup(GetID()))
	{
		int nRank = MapGroup(PID)->GetPKGameMgr()->GetTopGroupAmount();
		if(nRank <= 5 && nRank > 0)
			MapGroup(PID)->GetPKGameMgr()->RewardRank(this, nRank);
		MapGroup(PID)->GetPKGameMgr()->RemoveTopGroupUser(GetID());
	}
}
bool CUser::AddShadinessMoney(__int64 i64Money, bool bUpdate)
{
	m_data.SetShadinessMoney(m_data.GetShadinessMoney() + i64Money, bUpdate);
	return true;
}
bool CUser::SpendShadinessMoney(__int64 i64Money, bool bUpdate)
{
	I64 i64Shadiness = m_data.GetShadinessMoney();
	if(i64Shadiness == 0)
		return false;
	if((unsigned __int64)i64Money > (unsigned __int64)i64Shadiness)
		i64Shadiness = 0;
	else
		i64Shadiness -= i64Money;
	m_data.SetShadinessMoney(i64Shadiness, bUpdate);
	return true;
}
bool CUser::AddShadinessEmoney(DWORD dwEmoney, bool bUpdate)
{
	DWORD dwShadiness = m_data.GetShadinessEmoney() + dwEmoney;
	if(dwShadiness > 0xFFFFFFFF)
		dwShadiness = 0xFFFFFFFF;
	m_data.SetShadinessEmoney(dwShadiness, bUpdate);
	return true;
}
bool CUser::SpendShadinessEmoney(DWORD dwEmoney, bool bUpdate)
{
	DWORD dwShadiness = m_data.GetShadinessEmoney();
	if(dwEmoney > dwShadiness)
		return false;
	m_data.SetShadinessEmoney(dwShadiness - dwEmoney, bUpdate);
	return true;
}
bool CUser::AddShadinessEmoneyByItem(CItem* pItem)
{
	if(!pItem)
		return false;
	if(!CItem::IsType(pItem->GetInt(ITEMDATA_TYPE), ITEMTYPE_kind40))
		return false;
	int nEmoney = pItem->GetInt(ITEMDATA_DATA) * 10 / 1000000;
	if(pItem->GetInt(ITEMDATA_DATA) * 10 - nEmoney * 1000000 > 0)
		nEmoney++;
	AddShadinessEmoney(nEmoney, false);
	return false;
}
void CUser::SendMagicCoolDowns()
{
	DWORD dwNow = ::TimeGet(TIME_SECOND);
	char szMagicType[32];
	int nRemainSec = VariableSet()->GetCoolDown(GetID(), 11) - dwNow;
	if(nRemainSec > 0)
	{
		sprintf(szMagicType, "%d", 70);
		CMsgName msgDelay;
		IF_OK(msgDelay.Create(NAMEACT_GET_MAGIC_REMAIN_DELAY_SEC, szMagicType, nRemainSec))
			SendMsg(&msgDelay);
	}
	nRemainSec = VariableSet()->GetCoolDown(GetID(), 10) - dwNow;
	if(nRemainSec > 0)
	{
		sprintf(szMagicType, "%d", 28);
		CMsgName msgDelay;
		IF_OK(msgDelay.Create(NAMEACT_GET_MAGIC_REMAIN_DELAY_SEC, szMagicType, nRemainSec))
			SendMsg(&msgDelay);
	}
	nRemainSec = VariableSet()->GetCoolDown(GetID(), 12) - dwNow;
	if(nRemainSec > 0)
	{
		sprintf(szMagicType, "%d", 71);
		CMsgName msgDelay;
		IF_OK(msgDelay.Create(NAMEACT_GET_MAGIC_REMAIN_DELAY_SEC, szMagicType, nRemainSec))
			SendMsg(&msgDelay);
	}
	nRemainSec = VariableSet()->GetCoolDown(GetID(), 75) - dwNow;
	if(nRemainSec > 0)
	{
		sprintf(szMagicType, "%d", 75);
		CMsgName msgDelay;
		IF_OK(msgDelay.Create(NAMEACT_GET_MAGIC_REMAIN_DELAY_SEC, szMagicType, nRemainSec))
			SendMsg(&msgDelay);
	}
	nRemainSec = VariableSet()->GetCoolDown(GetID(), 76) - dwNow;
	if(nRemainSec > 0)
	{
		sprintf(szMagicType, "%d", 76);
		CMsgName msgDelay;
		IF_OK(msgDelay.Create(NAMEACT_GET_MAGIC_REMAIN_DELAY_SEC, szMagicType, nRemainSec))
			SendMsg(&msgDelay);
	}
}
void CUser::SendBusinessFirstLogin()
{
	if(m_data.m_Info.dwLast_logout == 0)
	{
		CMsgName msgBusiness;
		IF_OK(msgBusiness.CreateHead(NAMEACT_APPLY_BUSINESS_FIRST_LOGIN, 0))
			SendMsg(&msgBusiness);
	}
}
bool CUser::NewTrainEnter()
{
	if(!IsAlive())
		return false;
	CGameMap* pMap = GetMap();
	if(!pMap)
		return false;
	if(pMap->IsSynMap())
		return false;
	if(pMap->IsRecordDisable() && !pMap->IsBoothEnable()
			&& pMap->IsInRegionType(0x100, GetPosX(), GetPosY()) && !pMap->IsInRegionType(0x80, GetPosX(), GetPosY()))
		return false;
	CConfigData* pConfig = ConfigSet()->QueryConfig(8010);
	if(!pConfig)
		return false;
	m_idNewTrainBackMap = GetMapID();	m_nNewTrainBackX = GetPosX();	m_nNewTrainBackY = GetPosY();
	FlyMap(pConfig->GetInt(CONFIGDATA_DATA1), pConfig->GetInt(CONFIGDATA_DATA2), pConfig->GetInt(CONFIGDATA_DATA3));
	if(GetMapID() != pConfig->GetInt(CONFIGDATA_DATA1))
	{
		m_idNewTrainBackMap = ID_NONE;	m_nNewTrainBackX = 0;	m_nNewTrainBackY = 0;
		return false;
	}
	m_bNewTrain			= false;
	m_dwNewTrainStamp	= ::TimeGet(TIME_MILLISECOND);
	CMsgName msgSucc;
	IF_OK(msgSucc.CreateHead(NAMEACT_NEWTRAIN_ENTER, 1))
		SendMsg(&msgSucc);
	return true;
}
void CUser::NewTrainLeave()
{
	CConfigData* pConfig = ConfigSet()->QueryConfig(8010);
	if(!pConfig)
		return;
	if(GetMapID() != pConfig->GetInt(CONFIGDATA_DATA1) || !m_idNewTrainBackMap)
		return;
	FlyMap(m_idNewTrainBackMap, m_nNewTrainBackX, m_nNewTrainBackY);
	if(GetMapID() == pConfig->GetInt(CONFIGDATA_DATA1))
		return;
	m_idNewTrainBackMap = ID_NONE;	m_nNewTrainBackX = 0;	m_nNewTrainBackY = 0;
	CMsgName msgSucc;
	IF_OK(msgSucc.CreateHead(NAMEACT_NEWTRAIN_LEAVE, 1))
		SendMsg(&msgSucc);
}
void CUser::BuySkillUplevTime(OBJID idMagic)
{
	if(!m_pMagic)
		return;
	if(!m_pMagic->FindMagic(idMagic))
		return;
	const int nCostEmoney = 29;
	if(GetEmoney() < (DWORD)nCostEmoney)
		return;
	if(GetTaskDigit(6) >= 9)
		return;
	if(!m_pMagic->AwardSkillUplevtime(idMagic, 600))
		return;
	IF_OK(this->AddAttrib( _USERATTRIB_EMONEY, -1*nCostEmoney, SYNCHRO_TRUE ))
		::EmoneyTraceLog(38, GetID(), idMagic, nCostEmoney);
	AddTaskDigit(6, 1);
	SendTaskDataAttrib(55, true);
}
void CUser::SendVisShopItemUse()
{
	int nData = 0;
	int* pData = VarDataSet()->QueryData(GetID(), 1);
	if(pData)
		nData = *pData;
	CMsgName msgVis;
	IF_OK(msgVis.CreateHead(NAMEACT_VIS_SHOP_ITEM_USE, nData))
		SendMsg(&msgVis);
}
DWORD CUser::GetStatusMask()
{
	CUser* pMainUser = GetMainUser();
	CHECKF(pMainUser);
	DWORD dwMask = 0;
	CSuspicion* pSuspicion = pMainUser->QuerySuspicion();
	if(pSuspicion)
		dwMask = pSuspicion->GetStatusMask();
	for(int i = 0; i < GetSubUserAmount(); i++)
	{
		SUBUSER_INFO* pInfo = GetSubUserByIndex(i);
		if(!pInfo)
			continue;
		CUser* pUser = UserManager()->GetUser(pInfo->id);
		if(pUser && pUser->QuerySuspicion())
			dwMask |= pUser->QuerySuspicion()->GetStatusMask();
	}
	return dwMask;
}

void MkUserViewsFree(void* pApplyFriend, void* pVarStr, void* pVarData)
{
	MkStlVecFree(pApplyFriend);
	MK_STLVEC<MK_STLSTR>& setVarStr = *(MK_STLVEC<MK_STLSTR>*)pVarStr;
	for(int i = 0; i < setVarStr.size(); i++)
		setVarStr.pFirst[i].release();
	MkStlVecFree(pVarStr);
	MkStlVecFree(pVarData);
}

void CUser::SendAllMagicInfo()
{
	m_pMagic->SendInfoToClient();
}

#include <string>
#include "MsgRelationRecord.h"
void CUser::SendFriendRecord()
{
	MK_RELATION_RECORD rec;
	rec.idRole	= this->GetID();
	rec.nData	= (BYTE)this->GetNobilityRank();
	rec.nType	= 0;
	m_setFriendRecordPart121.push_back(rec);
	this->RefreshRelationRecord();
}

void CUser::RefreshRelationRecord()
{
	for(UINT i = 0; i < m_setFriendRecordPart121.size(); i++)
	{
		MK_RELATION_RECORD rec = m_setFriendRecordPart121[i];
		this->OnRelationRecord(rec);
	}

	OBJID	idRole	= m_dwPart90[0];
	int		nData	= m_dwPart90[1];
	int		nType	= m_dwPart90[2];
	int		nPart91	= m_nDiscountPart91;
	std::string	strName = "null";
	if(nType == 0)
		strName = this->GetName();
	else if(nType == 1)
		strName = this->GetMate();
	else if(nType == 2)
	{
		CFriend* pFriend = this->GetFriend(idRole);
		if(pFriend)
			strName = pFriend->GetFriendName();
	}
	else if(nType == 3)
	{
		CTeam* pTeam = this->GetTeam();
		if(pTeam)
		{
			for(int i = 0; i < pTeam->GetMemberAmount(); i++)
			{
				OBJID idMember = pTeam->GetMemberByIndex(i);
				if(idMember && idMember == idRole)
				{
					CUser* pMember = UserManager()->GetUser(idMember);
					if(pMember)
					{
						strName = pMember->GetName();
						break;
					}
				}
			}
		}
	}

	if(strName != "null")
	{
		CMsgRelationRecord msg;
		if(msg.Create(0, nType, nData, nPart91, strName.c_str()))
			this->SendMsg(&msg);
	}
}

void CUser::AddRelationRecord(OBJID idRole, int nData, int nType)
{
	MK_RELATION_RECORD rec;
	rec.idRole	= idRole;
	rec.nData	= nData;
	rec.nType	= nType;
	std::vector<MK_RELATION_RECORD>::iterator it = m_setFriendRecordPart121.begin();
	for(; it != m_setFriendRecordPart121.end(); it++)
	{
		if(it->idRole == idRole && it->nType == nType)
		{
			it->nData = nData;
			break;
		}
	}
	if(it == m_setFriendRecordPart121.end())
		m_setFriendRecordPart121.push_back(rec);
	this->OnRelationRecord(rec);
}

void CUser::DelRelationRecord(OBJID idRole, int nType)
{
	if(!m_setFriendRecordPart121.empty())
	{
		std::vector<MK_RELATION_RECORD>::iterator it = m_setFriendRecordPart121.begin();
		for(; it != m_setFriendRecordPart121.end(); it++)
		{
			if(nType == 1 && it->nType == 1)
				break;
			if(it->idRole == idRole && it->nType == nType)
				break;
		}
		if(it != m_setFriendRecordPart121.end())
			m_setFriendRecordPart121.erase(it);
	}
	this->RefreshRelationRecord();
}

void CUser::OnRelationRecord(const MK_RELATION_RECORD& rec)
{
}

void CUser::BroadcastNobilityRank()
{
	if(this->IsMarried())
	{
		CUser* pMate = UserManager()->GetUser(this->GetMate());
		if(pMate)
			pMate->AddRelationRecord(this->GetID(), (BYTE)this->GetNobilityRank(), 1);
	}
	for(UINT i = 0; i < m_setFriend.size(); i++)
	{
		CFriend* pFriend = m_setFriend[i];
		if(pFriend)
		{
			CUser* pFriendUser = UserManager()->GetUser(pFriend->GetFriendID());
			if(pFriendUser)
				pFriendUser->AddRelationRecord(this->GetID(), (BYTE)this->GetNobilityRank(), 2);
		}
	}
	CTeam* pTeam = this->GetTeam();
	if(pTeam)
	{
		for(int i = 0; i < pTeam->GetMemberAmount(); i++)
		{
			CUser* pMember = pTeam->GetMember(i);
			if(pMember)
				pMember->AddRelationRecord(this->GetID(), (BYTE)this->GetNobilityRank(), 3);
		}
	}
}
