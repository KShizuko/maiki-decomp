#include "basefunc.h"
#include "3DGameMap.h"
#include "GameMsg.h"
#include "Hero.h"
#include <math.h>
#include "../Chat/IChatInfoManager.h"
#include "GamePlayerSet.h"
#include "GameDataSet.h"
#include "AllMsg.h"
#include "ImgNumCounter.h"
#include "3DRoleData.h"
#include "Pet.h"
#include "nd_bitmap.h"
#include "NDsound.h"
#include <algorithm>
#include <time.h>
#include "FeatureHub.h"
#include "MonsterFace.h"
#include "PkGame.h"
#include "SynTotem.h"
#include "Quiz.h"
#include "Nobility.h"
#include "SynPrompt.h"
#include "Instruct.h"
#include "Counsellor.h"
#include "MateInTeam.h"
#include "DefShare.h"
#include "PotencyShare.h"
#include "SysTip.h"
#include "RecordMap.h"
#include "AutoRun.h"
#include "CorpsWar.h"
#include "BoothRecord.h"
#include "BitIdSet.h"
#include "CharmRank.h"
#include "Realm.h"
#include "CastleManager.h"
#include "MyGameDataImp.h"
#include "3DRoleDataEx.h"
#include "NetCmd.h"
extern UINT g_uStatus;

CHero g_objHero;
static int s_nLinkedPet = 0;
const __int64	USERSTATUS_DATA62	=0x4000000000000000;	const __int64	USERSTATUS_DATA56	=0x0100000000000000;
static CRoleStatus HeroStatusLow(__int64 i64Low)
{
	CRoleStatus status;
	status.i64Low = i64Low;
	return status;
}
static DWORD s_dwXpEndTime = 0;
static DWORD s_dwXpFullShowTime = 0;
static int s_nKoPower = 0;
const __int64 USERSTATUS_XP2 = 0x0200000000000000i64;

CHero::CHero()
{
	for (int nEffect = 0; nEffect < 4; nEffect++)
		m_objKoEffect[nEffect] = ::Game3DEffectCreate(NULL);
	m_pPackageNormal	=	IItemPackage::CreateNew();
	m_pPackagePet	=	IItemPackage::CreateNew();
	m_pPackageSoul	=	IItemPackage::CreateNew();
	m_pPackageEgg	=	IItemPackage::CreateNew();
	this->CreateLevelExp();
	this->LoadTask();
	CItem::s_setPetDescribe.clear();
	m_dwXpTimeLimit = 60000;
	m_dwData63A4 = 0;
	m_dwData63A8 = ::GetCurrentProcessId();
	int nOffset = 0;
	if (::IniDataGet("ini/common.ini", "RoleOption", "NameOffset", nOffset))
		g_nNameOffset = nOffset;
	nOffset = 0;
	if (::IniDataGet("ini/common.ini", "RoleOption", "FlyOffset", nOffset))
		g_nFlyOffset = nOffset;
	nOffset = 0;
	if (::IniDataGet("ini/common.ini", "RoleOption", "FlyOffsetAdjust", nOffset))
		g_nFlyOffsetAdjust = nOffset;
	nOffset = 0;
	if (::IniDataGet("ini/common.ini", "RoleOption", "EvocatorFlyOffset", nOffset))
		g_nEvocatorFlyOffset = nOffset;
	nOffset = 0;
	if (::IniDataGet("ini/common.ini", "RoleOption", "EvocatorFlyAdjust", nOffset))
		g_nEvocatorFlyAdjust = nOffset;
	this->Init();
}

CHero::~CHero()
{
	m_setLevelExp.clear();
	this->DestroyTask();
		CItem::PetDescribeInfo info;
		for (int i = 0; i < CItem::s_setPetDescribe.size(); i++)
		{
			info = CItem::s_setPetDescribe[i];
			for (int j = 0; j < info.setLine.size(); j++)
			{
				if (info.setLine[j])
				{
					delete info.setLine[j];
					info.setLine[j] = NULL;
				}
			}
		}
		CItem::s_setPetDescribe.clear();
	SAFE_DELETE(m_pPackageNormal);
	SAFE_DELETE(m_pPackagePet);
	SAFE_DELETE(m_pPackageSoul);
	SAFE_DELETE(m_pPackageEgg);
	for (int i = 0; i < 4; i++)
	{
		if (m_objKoEffect[i])
			m_objKoEffect[i]->Release();
		m_objKoEffect[i] = NULL;
	}
	m_objLifeSkill.Destroy();
	int nLevelEffect = (int)m_setLevelEffect.size();
	for (int nLevel = 0; nLevel < nLevelEffect; nLevel++)
		SAFE_DELETE(m_setLevelEffect[nLevel]);
	m_setLevelEffect.clear();
	SAFE_DELETE(m_pAuctionItem);
	for (int i = 0; i < m_setData2650.size(); i++)
	{
		if (m_setData2650[i])
			delete m_setData2650[i];
		m_setData2650[i] = NULL;
	}
	m_setData2650.clear();
	for (int i = 0; i < m_setData2640.size(); i++)
	{
		if (m_setData2640[i])
			delete m_setData2640[i];
		m_setData2640[i] = NULL;
	}
	m_setData2640.clear();
	SAFE_DELETE(m_pData6714);
}

void CHero::Init(void)
{
	this->SetData63EC(0);
	this->SetData1428(0);
	this->SetData1BF4(0);
	m_dwData5E10 = 0;
	this->DelItem1BF8();
	this->DelItem1BFC();
	this->DelItem1C00();
	this->ClearDataDD8();
	FeatureHubQuery()->SetData1C();
	m_nType = MAP_HERO;
	m_dwData5E28 = 0;
	m_dataMoney.SetValue(0);
	m_timeDie		=0;
	m_timeGhost		=0;
	m_idAccount		=ID_NONE;
	m_bData502C = 0;
	m_posAlign.x	=-1;
	m_posAlign.y	=-1;
	m_dwData1D70 = 0;
	m_nPkMode = PKMODE_MONSTERONLY;
	m_setFriend.clear();
	m_setFriend1.clear();
	m_nHeightCanJump = 200;
	m_Info.iZoomPercent = 100;
	m_setPetItem.clear();
	this->ClearPet();
	this->DestroyPetRole(0);
	m_objPackage3.Reset();
	this->DestroyPetRole(1);
	m_setSynKickDoc.clear();
	this->ClearRecord149C();
	m_bXpSkillEnable = false;
	m_bTeamSkillEnable = false;
	m_dwXpFullTime = 0;
	m_dwXpStartTime = 0;
	m_dwXp2Time = 0;
	m_dwXp2Start = 0;
	m_dwKoCount = 0;
	CPlayer::m_dwKoScale = 0;
	m_bData1268 = 0;
	memset(m_pEquipment, 0, sizeof(m_pEquipment));
	memset(m_szServerName, 0, sizeof(m_szServerName));
	m_szCryOut = "";
	m_setSingleHandWeaponSkill.clear();
	m_setDoubleHandWeaponSkill.clear();
	m_setOtherWeaponSkill.clear();
	m_setChatFriend.clear();
	m_setChatCur.clear();
	m_bMagicAttackBusy = false;
	this->ResetFriendInfo();
	memset(m_szSyndicateAnnounce, 0L, sizeof(m_szSyndicateAnnounce));
	memset(m_szSyndicateAnnounceTime, 0L, sizeof(m_szSyndicateAnnounceTime));
	memset(m_szLastSynAllyName, 0L, sizeof(m_szLastSynAllyName));
	memset(m_szData533C, 0L, sizeof(m_szData533C));
	this->SetRoleType(_ROLE_HERO);
	m_dwTimeSynWarReportLastFlash = ::TimeGet();
	m_bShowAbortTransformDialog = false;
	memset(m_szWanted, 0L, sizeof(m_szWanted));
	memset(m_szPoliceWanted, 0L, sizeof(m_szPoliceWanted));
	this->SetData(CPlayer::_PLAYER_CURRENTLIFE, 0);
	m_idWhoAttackMe	=	ID_NONE;
	m_idMyTarget	=	ID_NONE;
	m_idSpecialTarget	=	ID_NONE;
	m_idLastTeacherApply = ID_NONE;
	m_idLastStudentApply = ID_NONE;
	memset(m_szActionMessage, 0L, sizeof(m_szActionMessage));
	memset(m_szLastTeacherApply, 0L, sizeof(m_szLastTeacherApply));
	memset(m_szLastStudentApply, 0L, sizeof(m_szLastStudentApply));
	m_dataSpeedRate.SetValue(100);
	m_strCurrentMusic = "";
	m_strCurrentMusicPlay = "";
	m_dwLastChangeMusicTimer = 0;
	memset(m_szAuctionName, 0L, sizeof(m_szAuctionName));
	memset(m_szAuctionOwner, 0L, sizeof(m_szAuctionOwner));
	m_dwTimeWhoAttackMe = 0;
	m_idAuctionItem = ID_NONE;
	m_dwAuctionMoney = 0;
	m_pAuctionItem = new (std::nothrow) CItem;
	m_dwPingDelay = 0;
	m_dwPingSendTime = 0;
	m_dwMaxPetCall = 0;
	m_dwData4CD4 = 0;
	m_idCurTask = 0;
	int nRadarMark = (int)m_setRadarMark.size();
	for (int i = 0; i < nRadarMark; i++)
		SAFE_DELETE(m_setRadarMark[i]);
	m_setRadarMark.clear();
	for (int nEffect = 0; nEffect < 4; nEffect++)
		m_objKoEffect[nEffect]->Clear();
	int nLevelEffect = (int)m_setLevelEffect.size();
	for (int nLevel = 0; nLevel < nLevelEffect; nLevel++)
		SAFE_DELETE(m_setLevelEffect[nLevel]);
	m_setLevelEffect.clear();
	m_dwLevelShow = 0;
	m_dataEmoney.SetValue(0);
	m_bAutoInvite = 0;
	m_bAutoJoin = 0;
	QueryMonsterFace()->Reset();
	QueryMonsterFace()->ClearCount();
	QueryPkGame()->Reset();
	QuerySynTotem()->ResetRank();
	QuerySynTotem()->Reset();
	QueryQuiz()->Reset();
	QueryNobility()->Reset();
	QueryAntiAddiction()->Reset();
	QueryInstruct()->ResetData08();
	m_dwData11D8 = 0;
	m_dwData12CC = 0;
	m_dwData11E0 = 0;
	m_dwData13B0 = 0;
	m_dwData52DC = 0;
	m_dwData52E0 = 0;
	m_nMirrorLook = 0;
	m_dwData5320[0] = 0;
	m_dwData5320[1] = 0;
	m_dwData5320[2] = 0;
	m_dwData5320[3] = 0;
	m_dwData5338 = 0;
	m_dwData5330 = 0;
	m_dwData5334 = 0;
	m_dwData6000 = 0;
	m_dwData6004 = 0;
	this->ClearMap1248();
	m_bData12BC = 0;
	m_dwData537C = 0;
	m_dwData5380 = 0;
	m_objLifeSkill.Destroy();
	for (int nStr = 0; nStr < 3; nStr++)
	{
		m_strData540C[nStr] = "";
		m_strData53DC[nStr] = "";
	}
	m_dwData54A0 = 0;
	m_bVisible = true;
	m_dwData126C = 0;
	m_objCombatRegion.Clear();
	g_objGameMap.SetPathRect(NULL);
	m_dwCheckWord = 0xA3C9F;
	m_dwData52A8 = 0;
	for (int i = 0; i < 5; i++)
		m_dwCmdKey[i] = 0x21;
	m_nStepCount = 0;
	m_setStepTime.clear();
	m_dwTimeQueryWeaponSkill = 0;
	ChaterInfoMgrQuery()->Destroy();
	FeatureHubQuery()->Reset();
	CounsellorQuery()->Init();
	g_objBitIdSet.ClearAll();
	m_setData1630.clear();
	m_setData1660.clear();
	m_setData1600.clear();
	this->ResetTalkRecord();
	QueryPkGame()->Reset();
	QueryPkGame()->End();
	QueryMateInTeam()->Reset();
	QueryDefShare()->Reset();
	QueryPotencyShare()->Reset();
	QuerySysTip()->Reset();
	QueryStateFlag()->Reset();
	QueryRecordMap()->Clear();
	QueryAutoRun()->Init();
	QueryEntryMap()->Clear();
	CRealmSet* pRealmSet = FeatureHubQuery()->GetRealmSet();
	if (pRealmSet)
		pRealmSet->Reset();
	this->SetNobilityRank(0, false);
	if (m_pDataDF4)
		m_pDataDF4->Clear();
	m_setData6288.clear();
	m_dwBeginUseTransformMagicTime = ::TimeGet();
	m_dwTransformBegin = ::TimeGet();
	m_dwTransformDuration = 0;
	m_dwLastBump = 0;
	m_nSynListIndex = 0;
	m_dwData1288 = 0;
	m_bChargeUp = false;
	m_dwLastTalk = 0;
	*(DWORD*)(m_gap178C + 0) = 0;
	m_idLastSynAlly = ID_NONE;
	*(DWORD*)(m_gap178C + 4) = 1;
	m_dwData17F8 = 0;
	m_bQuerySchoolMember = false;
	m_setSecSchoolMember.clear();
	m_dwData5190 = 0;
	m_dwData5194 = 0;
	m_ucTeamExpFlags = 0;
	m_gap5E39[0] = 0;
	m_bTableRequested = false;
	m_dwData5288 = ::TimeGet();
	m_dwCheckWordCopy = 0;
	m_dwData52F8 = 0;
	m_dwData52FC = 0;
	m_dwData5300 = 0;
	m_dwData5304 = 0;
	m_dwData5308 = 0;
	m_dwData530C = 0;
	m_wData5310 = 0;
	m_dwData5314 = 0;
	m_dwData5318 = 0;
	m_wData5FAC = 0;
	m_idData531C = ID_NONE;
	m_dwData5FB4 = 0;
	m_dwData5FB8 = 0;
	m_str52E8 = "";
	m_strData5FD4 = "";
	m_wData5FD0 = 0;
	if (m_pszData1560)
		delete[] m_pszData1560;
	m_pszData1560 = NULL;
	m_dwData1470 = 0;
	m_dwData4F9C = 0;
	m_dwData5E14 = 0;
	m_dwData5E1C = 0;
	m_dwData6230 = 0;
	memset(&m_info62A0, 0L, sizeof(m_info62A0));
	m_dwData62BC = 0;
	m_dwData62C0 = 0;
	m_dwData1834 = 0;
	m_wData1838 = 0;
	m_dwData183C = 0;
	m_wData1840 = 0;
	m_strData1844 = "";
	g_pViewPlayer = NULL;
	g_objImgNumCounter.End();
	m_dwData62CC = 0;
	m_setData2640.clear();
	m_setData2650.clear();
	m_dwData2660 = 0;
	m_dwData2768[0] = 0;
	m_dwData2768[1] = 0;
	m_dwData5F48 = 0;
	m_dwData17C4 = 0;
	m_dwData2768[2] = 0;
	m_dwData2768[3] = 0;
	m_dwData2768[4] = 0;
	m_dwData5E24 = 0;
	m_dwData2768[5] = 0;
	m_dwData2768[6] = 0;
	m_dwData62D4 = 0;
	m_dwData62D8 = 0;
	m_dwData62DC = 0;
	m_dwData62E0 = 0;
	m_dwOtherProfferEmoney = 0;
	m_dwData62E8 = 0;
	m_dwData1440 = 0;
	m_dwData1444 = 0;
	m_strData142C = "";
	m_dwData143C = 0;
	m_dwData62EC = 0;
	m_dwData62F0 = 0;
	m_dwData6308 = 0;
	m_dwData6304 = 0;
	memset(&m_info1510, 0L, sizeof(m_info1510));
	m_dwData6314 = 0;
	m_dwData6318 = 0;
	m_dwData631C = 0;
	m_setData62F4.clear();
	m_dwData630C = 0;
	m_dwData62D0 = 0;
	m_dwData6310 = 0;
	this->ClearMount();
	if (m_pEffect6320)
		::operator delete(m_pEffect6320);
	m_pEffect6320 = NULL;
	if (m_pEffect6324)
		::operator delete(m_pEffect6324);
	m_pEffect6324 = NULL;
	memset(&m_objSynInfo6328, 0L, sizeof(m_objSynInfo6328));
	m_idData6360 = ID_NONE;
	m_ucData6364 = 0;
	m_setData636C.clear();
	m_setData637C.clear();
	m_dwData6368 = 0;
	m_ucData6394 = 0;
	m_dwData638C = 0;
	m_dwData6390 = 0;
	m_dData6398 = 0;
	m_dwData63A0 = 0;
	CBoothRecord* pRecord = BoothRecordQuery();
	pRecord->Clear();
	pRecord->Release();
	m_dwData63BC = 0;
	m_dwData63C0 = 0;
	m_setData63AC.clear();
	m_ucData63E8 = 0;
	m_dwData6460 = 0;
	m_wData6464 = 0;
	m_dwData649C = 0;
	m_setData64B0.clear();
	m_dwData64C0 = 0;
	m_dwData5A44 = 0;
	m_dwData5A3C = 0;
	memset(m_szData64C4, 0L, sizeof(m_szData64C4));
	this->ClearSynAttr6604();
	this->ClearData6468();
	this->ClearRankList();
	QuerySynPrompt()->Reset();
	this->SetData63C4(0);
	QueryEntryMap()->SetData14(false);
	CorpsWarQuery()->Reset();
	m_dataData664C.SetValue(0);
	m_dwData56F4 = 0;
	QueryInstruct()->Reset();
	m_idData1A30[0] = ID_NONE;
	m_idData1A30[1] = ID_NONE;
	m_idData1A30[2] = ID_NONE;
	this->ClearSchoolMemberList2();
	m_idContactQuery = 0;
	m_dwContactBeginQuery = 0;
	m_bContactQueryBusy = 0;
	m_bContactQueryReturn = 0;
	m_strContactApplyName = "";
	m_nData6710 = -1;
	SAFE_DELETE(m_pData6714);
	m_pItem1C00 = NULL;
	m_dwDataE24[0] = 0;
	m_dwDataE34[3] = 0;
	m_dwDataE34[2] = 0;
	m_dwDataE24[3] = (DWORD)-1;
	m_dwDataE24[2] = 0;
	this->SetFlyOffset(0);
	this->SetFlyOffsetGoal(0);
	this->ResetStatus();
	FeatureHubQuery()->SetData30C(0);
	::PostCmd(CMD_NORMAL + 921, 0);
	m_ucDayYear = 0;
	m_ucDayMonth = 0;
	m_ucDayDay = 0;
	m_ucDayData6677 = 0;
	m_i64SunRise = 0;
	m_i64SunSet = 0;
	m_i64DayStart = 0;
	m_bSceneColorDirty = 0;
	m_dwData11E4[0] = 0;
	m_dwData676C = 1;
	m_bLunarTask = 0;
	m_bLunarTold = 0;
	m_nTerrainLast = 0;
	m_nTerrainNow = 0;
	m_nData6778 = 0;
}

void CHero::Reset()
{
	this->DestroyMirror();
	this->ClearSchoolMemberList();
	this->ClearPlayerTaskList();
	this->ClearMercenaryData();
	this->ClearFriendList(0);
	this->ClearEnemyList();
	this->DestroyWeaponSkill();
	this->ClearItem();
	this->ClearChatFriend();
	this->ClearChatCur();
	this->DestroyMagicSet();
	this->ClearCombieSkill();
	this->ClearSynWarReport();
	this->ClearHelpTip();
	this->ClearTips();
	this->DestroyLifeSkill();
	g_objPlayerSet.DestroySyndicateInfo();
	g_objPlayerSet.DelAllPlayer();
	m_objTeam.Destroy();
	SAFE_DELETE(m_pAuctionItem);
	SAFE_DELETE(g_pViewPlayer);
	SAFE_DELETE(m_pData6714);
	this->ClearContactList();
	this->Init();
	this->ResetInfo();
	const DWORD MaxPhysicalForce = 100;
	m_infoPlayer.dwMaxPhysicalForce = MaxPhysicalForce;
	this->ClearSynMember();
	this->m_objEffect.Clear();
	this->m_objDiceManager.Close(false);
	::PostCmd(CMD_RESET);
	m_objCheck.Reset();
	m_objDummy.ClearEquipment();
	m_Info.usHair = ID_NONE;
	m_Info.usFace = ID_NONE;
	m_Info.idLWeaponType = ID_NONE;
	m_Info.idRWeaponType = ID_NONE;
	m_Info.idArmorType = ID_NONE;
	m_Info.idArmetType = ID_NONE;
	m_Info.idMountType = ID_NONE;
	m_pPackageNormal->Clear();
	m_pPackageEgg->Clear();
	m_pPackagePet->Clear();
	m_pPackageSoul->Clear();
	this->SetRoleLock(false);
	::DXSetSoundVolume(0);
	::DXSetMusicVolume(0);
	g_objHero.SetMusicVolume(0);
	m_idCurTask = 0;
	m_bData11C0 = 0;
	m_bData11C1 = 0;
	m_dwGainAmount = 0;
	m_idGainItemType = 0;
	m_idGainEudemonType = 0;
	m_dwGainItemTime = 0;
	m_dwGainEudemonTime = 0;
	m_bLunarTask = 0;
	m_bLunarTold = 0;
	m_nTerrainLast = 0;
	m_nTerrainNow = 0;
	RoleDataQueryEx()->GetCompatible("10007", &m_nData6778);
}

void CHero::DestroyPetRole(int nSource)
{
	if (nSource == 0)
	{
	int nAmount = m_setPet.size();
	for (int i = 0; i < nAmount; i++)
	{
		CPet* pPet = m_setPet[i]; SAFE_DELETE(pPet);
	}
	m_setPet.clear();
	}
	else if (nSource == 1)
	{
		int nAmount = (int)m_setPet2.size();
		for (int i = 0; i < nAmount; i++)
		{
			CPet* pPet = m_setPet2[i]; SAFE_DELETE(pPet);
		}
		m_setPet2.clear();
	}
}

void CHero::Walk(int nPosX, int nPosY)
{
	if(this->IsRoleLock())
		return;
	if(this->TestStatus(USERSTATUS_CANNOTMOVE))
		return;
	if(QueryInstruct()->GetData71())
		return;
	this->StopChargeUp();
	int nCommandType = this->GetCommandType();
	if(nCommandType == _COMMAND_ATTACK ||
		nCommandType == _COMMAND_ACTION ||
		nCommandType == _COMMAND_WOUND ||
		nCommandType == _COMMAND_DEFEND)
		this->ResetActionData();
	if(m_objBoothManager.IsActive())
		return;
	extern UINT	g_uStatus;
	if (_STATUS_NORMAL != g_uStatus)
		return;

	this->AbortIntone();
	if (this->IsDead() && !this->TestStatus(USERSTATUS_GHOST))
		return;

	CCommand* pcmdNow	=this->GetCommand();
	if(_COMMAND_WALK == pcmdNow->iType)
	{
		if(nPosX ==  pcmdNow->posTarget.x &&
				nPosY ==  pcmdNow->posTarget .y)
			return;
	}

	{
		CMyPos posHero;
		this->GetPos(posHero);
		if (posHero.x == nPosX && posHero.y == nPosY)
			return;
		if (this->GetCommandType() == _COMMAND_EMOTION)
			this->ResetActionData();
	}

	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(nPosX, nPosY);
	if ((pPlayer && !pPlayer->IsDead()))
		return;

	if (_COMMAND_FASTRUN == pcmdNow->iType)
		return;

	CCommand cmd;
	cmd.iType			=_COMMAND_WALK;
	cmd.iStatus			=_CMDSTATUS_BEGIN;
	cmd.posTarget.x		=nPosX;
	cmd.posTarget.y		=nPosY;

	this->SetCommand(&cmd);
}

void CHero::Run(int nPosX, int nPosY, BOOL bData)
{
	if (m_bMagicAttackBusy)
		return;
	if(this->IsRoleLock())
		return;
	if(this->TestStatus(USERSTATUS_CANNOTMOVE))
		return;
	if(QueryInstruct()->GetData71())
		return;
	this->StopChargeUp();
	int nCommandType = this->GetCommandType();
	if(nCommandType == _COMMAND_ATTACK ||
		nCommandType == _COMMAND_ACTION ||
		nCommandType == _COMMAND_WOUND ||
		nCommandType == _COMMAND_DEFEND)
		this->ResetActionData();
	if(this->IsFlying())
		this->ResetActionData();
	if(m_objBoothManager.IsActive())
		return;
	extern UINT	g_uStatus;
	if (_STATUS_NORMAL != g_uStatus)
		return;

	if (this->TestStatus(HeroStatusLow(0x20)))
	{
		int nScrX = 0, nScrY = 0;
		g_objGameMap.Cell2Screen(nPosX, nPosY, nScrX, nScrY);
		nScrY += g_nEvocatorFlyAdjust;
		g_objGameMap.Screen2Cell(nScrX, nScrY, nPosX, nPosY);
	}

	this->AbortIntone();
	if (this->IsDead())
	{
		if (this->TestStatus(USERSTATUS_GHOST))
			this->Walk(nPosX, nPosY);

		return;
	}

	CCommand* pcmdNow	=this->GetCommand();
	CAutoRun* pAutoRun = QueryAutoRun();
	if(_COMMAND_RUN == pcmdNow->iType && !pAutoRun->IsRunning())
	{
		if(nPosX ==  pcmdNow->posTarget.x &&
				nPosY ==  pcmdNow->posTarget .y)
			return;
	}

	{
		CMyPos posHero;
		this->GetPos(posHero);
		if (posHero.x == nPosX && posHero.y == nPosY)
			return;
		if (this->GetCommandType() == _COMMAND_EMOTION)
			this->ResetActionData();
	}

	if (!QueryAutoRun()->IsRunning())
	{
		CPlayer* pPlayer = g_objPlayerSet.GetPlayer(nPosX, nPosY);
		if (pPlayer && !pPlayer->IsDead())
			return;
	}

	if (_COMMAND_FASTRUN == pcmdNow->iType)
		return;

	CCommand cmd;
	cmd.iType			=_COMMAND_RUN;
	cmd.iStatus			=_CMDSTATUS_BEGIN;
	cmd.posTarget.x		=nPosX;
	cmd.posTarget.y		=nPosY;
	cmd.bData			=bData;

	this->SetCommand(&cmd);
}

void CHero::Jump(int nPosX, int nPosY)
{
	if (!this->TestStatus(USERSTATUS_DATA62) && !CounsellorQuery()->GetActiveByKind(2))
		return;
	if (this->TestStatus(USERSTATUS_TEAM_EXP))
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(161472));
		return;
	}
	if (this->TestStatus(USERSTATUS_DATA62))
	{
		int nLeft = 0;
		HeroMapValue* pTime = g_objHero.FindMap1238(USERSTATUS_DATA62);
		if (pTime)
		{
			DWORD dwNow = ::TimeGet();
			if (pTime->dwData0 > dwNow)
				nLeft = pTime->dwData0 - dwNow;
		}
		int nForceNeed = 30;
		GlobalVariableInfo* pVar = RoleDataQuery()->GetGlobalVariable(0, 6004);
		if (pVar)
			nForceNeed = pVar->nData[1];
		if (this->GetPhysicalForce() < (DWORD)nForceNeed)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100118));
			return;
		}
		if (nLeft < 3000)
			return;
	}
	int nCommandType = this->GetCommandType();
	if(nCommandType == _COMMAND_ATTACK ||
		nCommandType == _COMMAND_ACTION ||
		nCommandType == _COMMAND_EMOTION ||
		nCommandType == _COMMAND_WOUND ||
		nCommandType == _COMMAND_DEFEND)
		this->ResetActionData();
	extern UINT	g_uStatus;
	if (_STATUS_NORMAL != g_uStatus)
		return;
	if (this->IsDead())
		return;

	CCommand* pcmdNow	=this->GetCommand();
	if(_COMMAND_JUMP == pcmdNow->iType &&
			nPosX ==  pcmdNow->posTarget.x &&
			nPosY ==  pcmdNow->posTarget.y)
		return;

	CMyPos posHero;
	this->GetPos(posHero);
	if (CGameMap::GetDistance(posHero.x, posHero.y, nPosX, nPosY) > 16)
		return;
	if (!this->CanJump(nPosX, nPosY))
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100022));
		return;
	}
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(nPosX, nPosY);
	if (1 == g_objGameMap.GetGroundMask(nPosX, nPosY)
			|| (pPlayer && !pPlayer->IsDead()))
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100023));
		return;
	}
	if (posHero.x == nPosX && posHero.y == nPosY)
		return;

	CCommand cmd;
	cmd.iType			=_COMMAND_JUMP;
	cmd.iStatus			=_CMDSTATUS_BEGIN;
	cmd.posTarget.x		=nPosX;
	cmd.posTarget.y		=nPosY;
	cmd.dwData			=::TimeGet();
	this->SetCommand(&cmd);
}

BOOL CHero::JumpToward(int nDistance, int& nPosX, int& nPosY)
{
	if(m_Info.iActType == _ACTION_JUMP2)
		return false;
	int nCommandType = this->GetCommandType();
	if(nCommandType == _COMMAND_ATTACK ||
		nCommandType == _COMMAND_ACTION ||
		nCommandType == _COMMAND_EMOTION ||
		nCommandType == _COMMAND_WOUND ||
		nCommandType == _COMMAND_DEFEND)
		this->ResetActionData();
	extern UINT	g_uStatus;
	if (_STATUS_NORMAL != g_uStatus)
		return false;
	if (this->IsDead())
		return false;

	CMyPos posHero;
	this->GetPos(posHero);
	int nDir = CGameMap::GetDirection(posHero.x, posHero.y, nPosX, nPosY);
	int nStepY[8] = {1, 0, -1, -1, -1, 0, 1, 1};
	int nStepX[8] = {-1, -1, -1, 0, 1, 1, 1, 0};
	int nSteps = 0;
	switch (nDir)
	{
	case 1:
	case 3:
	case 5:
	case 7:
		nSteps = nDistance;
		break;
	default:
		nSteps = (int)sqrt((double)(nDistance * nDistance / 2));
		break;
	}
	int nX = 0, nY = 0;
	int i = nSteps - 1;
	for (; i >= 0; i--)
	{
		nX = posHero.x + nStepX[nDir] * i;
		nY = posHero.y + nStepY[nDir] * i;
		if (this->CanJump(nX, nY))
			break;
	}
	if (i < 0)
		return false;
	if (_COMMAND_JUMP == m_Info.cmdProc.iType &&
			nPosX == m_Info.cmdProc.posTarget.x &&
			nPosY == m_Info.cmdProc.posTarget.y)
		return false;
	if (posHero.x == nPosX && posHero.y == nPosY)
		return false;
	nPosX = nX;
	nPosY = nY;

	CCommand cmd;
	cmd.iType			=_COMMAND_JUMP;
	cmd.iStatus			=_CMDSTATUS_BEGIN;
	cmd.posTarget.x		=nX;
	cmd.posTarget.y		=nY;
	cmd.dwData			=::TimeGet();
	this->SetCommand(&cmd);
	return true;
}

void CHero::Direction(int nPosX, int nPosY)
{
	if(m_objBoothManager.IsActive())
		return;
	if (this->IsDead() && !this->TestStatus(USERSTATUS_GHOST))
		return;

	CMyPos posTarget;
	posTarget.x	=nPosX;
	posTarget.y	=nPosY;

	int nDir	=this->GetDir(posTarget);
	this->SetDir(nDir);

	CMyPos posHero;
	this->GetPos(posHero);

	CMsgAction msg;
	if (msg.Create(this->GetID(), posHero.x, posHero.y, nDir, actionChgDir))
		msg.Send();
}

void CHero::Reject(int nType)
{
	char szMsg[64]="ERROR";
	char szName[64]="ERROR";

	switch(nType)
	{
	case REJECT_FRIEND:
		strcpy(szMsg, "a");
		strcpy(szName, this->GetNameFriendLastApply(0));
		break;
	case REJECT_TRADE:
		strcpy(szMsg, "b");
		strcpy(szName, this->m_objTrade.GetLastApplyPlayerName());
		break;
	case REJECT_TEAM:
		strcpy(szMsg, "c");
		strcpy(szName, this->GetTeamApplyerName());
		break;
	case REJECT_TEACHER:
		strcpy(szMsg, "d");
		strcpy(szName, this->GetLastTeacherApply());
		break;
	case REJECT_STUDENT:
		strcpy(szMsg, "e");
		strcpy(szName, this->GetLastStudentApply());
		break;
	case REJECT_FRIEND1:
		{
			CMsg2059 msg;
			msg.Create(3, m_idFriendLastApply1);
			msg.Send();
		}
		break;
	default:
		return;
	}
	if(strlen(szName) >= _MAX_NAMESIZE)
		return;
	this->Talk(szName, szMsg, NULL, 0xffffffff, _TXTATR_REJECT);
}

void CHero::Talk(const char* pszTarget, const char* pszWords, const char* pszEmotion,
				 DWORD dwColor, unsigned short unAttribute, unsigned short unStyle)
{
	if (!pszTarget || !pszWords)
		return;

	if (this->IsGhost() && unAttribute == _TXTATR_TALK)
		unAttribute = _TXTATR_GHOST;

	BOOL bHylink = (strstr(pszWords, "HYLINK") != NULL);

	if (pszWords[0] == '/')
	{
		const char* pszCmdLine = pszWords+1;

		char szCmd[256] = "";

		if (1 == sscanf(pszCmdLine, "%s", szCmd))
		{
			if (0 == stricmp(szCmd, "reloaddata"))
			{
				RoleDataQuery()->Reload();
				RoleDataQueryEx()->Reload();
				MyGameDataImpQuery()->Reload();
				return;
			}
			if(0 == stricmp(szCmd, "addeffect"))
			{
				char szIndex[256];
				if (2 == sscanf(pszCmdLine, "%s %s", szCmd, szIndex))
				{
					g_objHero.m_objEffect.Add(szIndex, true, this->GetDir());
				}
			}
			if(0 == stricmp(szCmd, "setmantle"))
			{
				DWORD dwMantle;
				if (2 == sscanf(pszCmdLine, "%s %d", szCmd, &dwMantle))
					g_objHero.SetMantle(dwMantle);
			}
			if (0 == stricmp(szCmd, "setrweapon"))
			{
				DWORD dwRWeapon;
				if (2 == sscanf(pszCmdLine, "%s %u", szCmd, &dwRWeapon))
				{
					g_objHero.SetRWeapon(dwRWeapon);
				}
			}
			if (0 == stricmp(szCmd, "Action"))
			{
				DWORD dwAction;
				if (2 == sscanf(pszCmdLine, "%s %u", szCmd, &dwAction))
				{
					this->SetIntoneCmd(dwAction);
					return;
				}
			}
			if (0 == strcmp(szCmd, "armor"))
			{
				int nLevel;
				if (2 == sscanf(pszCmdLine, "%s %d", szCmd, &nLevel))
				{
					g_objHero.SetArmor(nLevel);
				}
			}
			if (0 == stricmp(szCmd, "scale"))
			{
				DWORD dwScale = 10000;
				if (2 == sscanf(pszCmdLine, "%s %u", szCmd, &dwScale))
					g_objGameMap.SetScale(dwScale, false);
			}
			if (0 == stricmp(szCmd, "BaseScale"))
			{
				float fBaseScale;
				if (2 == sscanf(pszCmdLine, "%s %f", szCmd, &fBaseScale))
				{
					g_fBaseScale = fBaseScale;
					return;
				}
			}
			if (0 == stricmp(szCmd, "setlweapon"))
			{
				DWORD dwLWeapon;
				if (2 == sscanf(pszCmdLine, "%s %u", szCmd, &dwLWeapon))
					g_objHero.SetLWeapon(dwLWeapon);
			}
			if (0 == stricmp(szCmd, "setmount"))
			{
				if (strstr(g_objHero.GetName(), "[PM]"))
				{
					DWORD dwMount;
					DWORD dwLevel = 0;
					if (3 == sscanf(pszCmdLine, "%s %u %d", szCmd, &dwMount, &dwLevel))
					{
						int idData = 0, nData = 0;
						if (RoleDataQueryEx()->GetMountType(dwMount, dwLevel, &idData, &nData))
						{
							g_objHero.SetHeroMount(idData);
							g_objHero.m_Info.iZoomPercent = nData;
						}
					}
				}
			}
			if (0 == stricmp(szCmd, "unmount"))
			{
				if (strstr(g_objHero.GetName(), "[PM]"))
				{
					g_objHero.SetHeroMount(0);
					g_objHero.m_Info.iZoomPercent = 100;
				}
			}
			if (0 == stricmp(szCmd, "Emotion"))
			{
				int nEmotion;
				if (2 == sscanf(pszCmdLine, "%s %d", szCmd, &nEmotion))
					g_objHero.Emotion(nEmotion);
			}
			if (0 == stricmp(szCmd, "transform"))
			{
				DWORD dwLook;
				if (2 == sscanf(pszCmdLine, "%s %u", szCmd, &dwLook))
					g_objHero.Transform(dwLook);
			}
			if (0 == stricmp(szCmd, "ShowCell"))
			{
				int nShowCell;
				if (2 == sscanf(pszCmdLine, "%s %d", szCmd, &nShowCell))
					g_objGameMap.m_bShowCell = nShowCell;
			}
			if (0 == strcmp(szCmd, "misc"))
			{
				int nMisc;
				if (2 == sscanf(pszCmdLine, "%s %d", szCmd, &nMisc))
					g_objHero.SetMisc(nMisc);
			}
			if (0 == strcmp(szCmd, "DisID"))
			{
				int nData;
				if (2 == sscanf(pszCmdLine, "%s %d", szCmd, &nData))
					QueryInstruct()->SetData74(nData);
			}
		}

	}
	this->RecordTalk(pszWords, pszTarget);
	FeatureHubQuery()->MaskMutedWord((char*)pszWords);
	char szWords[260] = "";
	char szSend[260] = "";
	OBJID nData = 0;
	this->CopyTalkWords(pszWords, szWords, szSend, 256, nData);
	if (this->TestTalkMark())
		nData = (OBJID)-2;

	if (_TXTATR_ACTION == unAttribute)
	{
		CONST DWORD INTERVAL_TALK = 5000;

		DWORD dwTimeNow = ::TimeGet();
		if (dwTimeNow - m_dwLastTalk > INTERVAL_TALK)
		{
			m_dwLastTalk = dwTimeNow;

			CMsgTalk msg;
			if (msg.Create((char*)this->GetName(), (char*)pszTarget, szSend, (char*)pszEmotion, dwColor, _TXTATR_ACTION, unStyle, nData))
				msg.Send();
		}
	}
	else if (_TXTATR_FAMILY != unAttribute || this->GetDataDD8()->idLink)
	{
		CMsgTalk msg;
		if (msg.Create((char*)this->GetName(), (char*)pszTarget, szSend, (char*)pszEmotion, dwColor, unAttribute, unStyle, nData))
			msg.Send();
	}

	g_objGameMsg.AddMsg((char*)this->GetName(), (char*)pszTarget, (char*)pszEmotion, szWords, dwColor, unStyle, unAttribute, ::SysTimeGet(), true);

	m_strData63C8 = pszWords;
	m_strData63D8 = pszTarget;

	if (!bHylink &&
			unAttribute != _TXTATR_ACTION &&
			unAttribute != _TXTATR_PRIVATE &&
			unAttribute != _TXTATR_REJECT)
		this->Say(pszWords);
}

void CHero::Talk(CPlayer* pTarget, const char* pszWords, const char* pszEmotion,
				 DWORD dwColor, unsigned short unAttribute, unsigned short unStyle)
{
	if (!pszWords)
		return;

    char szSender[256];
	strcpy (szSender, this->GetName());

	char szTarget[256];
	const OBJID idEveryOne = 100026;
	if (!pTarget)
        strcpy(szTarget, GameDataSetQuery()->GetStr(idEveryOne));
	else
		strcpy(szTarget, pTarget->GetName());

	this->Talk(szTarget, pszWords, pszEmotion, dwColor, unAttribute, unStyle);
}

BOOL CHero::CanPk(CPlayer* pTarget, BOOL bAlways)
{
	if (!pTarget || pTarget->IsMyPet())
		return false;

	const OBJID idCanNotPk			= 100027;
	const OBJID idCanNotPkFriendly	= 100165;
	const OBJID idCanNotPkInnocent	= 100164;
	const OBJID idCanNotPkSyndicate	= 100126;
	switch(m_nPkMode)
	{
		case PKMODE_SYNDICATE:
			{
				if ((pTarget->GetID() > 999999 && pTarget->GetID() < 4001000000u) &&
						(bAlways || this->GetDistance(pTarget) == 1) &&
						this->GetSydicateID() != ID_NONE &&
						pTarget->GetSydicateID() == this->GetSydicateID())
				{
					g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idCanNotPk));
					return false;
				}
			}
			break;
		case PKMODE_ARRESTMENT:
			{
				if ((pTarget->GetID() > 999999 && pTarget->GetID() < 4001000000u) && !pTarget->IsBaddy())
				{
					if (bAlways || this->GetDistance(pTarget) == 1)
						g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idCanNotPkInnocent));
					return false;
				}
				if (pTarget->GetID() >= 2000000000 && pTarget->GetID() <= 3999999999u && !pTarget->IsBaddy())
				{
					if (bAlways || this->GetDistance(pTarget) == 1)
						g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idCanNotPkInnocent));
					return false;
				}
			}
			break;
		case PKMODE_MONSTERONLY:
			{
				if ((pTarget->GetID() > 999999 && pTarget->GetID() < 4001000000u))
				{
					if (bAlways || this->GetDistance(pTarget) == 1)
						g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idCanNotPk));
					return false;
				}
			}
			break;

		case PKMODE_TMEXCLUDE:
			{
				if (this->IsTeamMember(pTarget->GetID()))
				{
					if (bAlways || this->GetDistance(pTarget) == 1)
						g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idCanNotPkFriendly));
					return false;
				}

				if ((pTarget->GetID() > 999999 && pTarget->GetID() < 4001000000u) &&
						(bAlways || this->GetDistance(pTarget) == 1) &&
						this->GetSydicateID() != ID_NONE)
				{
					if (pTarget->GetSydicateID() == this->GetSydicateID())
					{
						g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idCanNotPkSyndicate));
						return false;
					}
					if (pTarget->GetSydicateID() != ID_NONE &&
							0 == g_objPlayerSet.GetSyndicateStatus(pTarget->GetSydicateID()))
					{
						g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idCanNotPkFriendly));
						return false;
					}
				}

				if (0 == strcmp(this->GetMate(), pTarget->GetName()))
					return false;
			}
			break;

		default:
			break;
	}

	return true;
}

void CHero::TeamFollow()
{
	this->AbortIntone();
	TeamMemberInfo* pInfo = this->GetTeamMemberInfo(0);
	if(!pInfo)
		return;
	if(pInfo->id == this->GetID())
		return;
	CPlayer* pTarget = g_objPlayerSet.GetPlayer(pInfo->id);
	if(!pTarget)
		return;
	CCommand cmd;
	cmd.iType		=_COMMAND_TEAMFOLLOW;
	cmd.iStatus		=_CMDSTATUS_BEGIN;
	cmd.idTarget	=pTarget->GetID();
	int nAmount = this->GetTeamMemberAmount();
	for(int i = 0; i < nAmount; i ++)
	{
		TeamMemberInfo* pInfo = this->GetTeamMemberInfo(i);
		if(pInfo && pInfo->id == this->GetID())
		{
			cmd.dwData = i;
			break;
		}
	}

	CMyPos posTarget;
	pTarget->GetPos(posTarget);
	cmd.posTarget.x = m_Info.posMap.x - posTarget.x;
	cmd.posTarget.y = m_Info.posMap.y - posTarget.y;

	cmd.nDir	=this->GetDir(posTarget);

	this->SetCommand(&cmd);
	g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(61171));
}
void CHero::LockAttack (CPlayer* pTarget, BOOL bForced, BOOL bMove, BOOL bData)
{
	if (RoleDataQuery()->IsTqLocal())
		g_objHero.Talk("CHECK", "Hero Call FollowAttack", NULL, 0xffffff, _TXTATR_NORMAL, 0);
	if (this->TestStatus(USERSTATUS_CANNOTMOVE))
		return;
	if (this->IsFlying())
		return;
	if (QueryInstruct()->GetData71())
		return;
	if (this->IsRoleLock())
		return;
	if (!pTarget)
		return;

	OBJID idTarget = pTarget->GetID();
	BOOL bPlayerId = idTarget >= 1000000 && idTarget <= 1999999999;
	if (bPlayerId && !g_objGameMap.IsPkRegion())
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100157));
		return;
	}
	if (g_objGameMap.IsRegionFlag80())
		return;
	if (g_objGameMap.IsRegionFlag2000() && bPlayerId)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(110017));
		return;
	}
	if (this->TestStatus(USERSTATUS_SORB_REFLECT))
	{
		BOOL bPetId = idTarget >= 2000000000 && idTarget <= 3999999999u;
		if (!bPetId && m_dwData54D4 != idTarget)
			return;
		if (bPetId && pTarget->GetPetOwnerId() != m_dwData54D4)
			return;
	}
	this->AbortIntone();

	if (this->IsDead() || pTarget->IsDead())
		return;
	if (pTarget->TestStatus(USERSTATUS_PK_PROTECT))
		return;
	bool bCanAttack = this->CanAttackPlayer(pTarget);
	if (!bCanAttack)
		return;

	if (!this->CanPk(pTarget))
	{
		CMyPos posTarget;
		pTarget->GetPos(posTarget);

		int nDir = this->GetDir(posTarget);
		posTarget.x -= _DELTA_X[nDir];
		posTarget.y -= _DELTA_Y[nDir];

		this->Walk(posTarget.x, posTarget.y);
		return;
	}

	if (pTarget->IsGuard())
	{
		if (!(bForced && PKMODE_FREE == this->GetPkMode()))
		{
			const OBJID idCanNotPkGuard = 100029;
			g_objGameMsg.AddMsg(_TXTATR_SYSTEM, GameDataSetQuery()->GetStr(idCanNotPkGuard));
			return;
		}
	}

	if (bPlayerId &&
			this->GetSydicateID() != ID_NONE &&
				pTarget->GetSydicateID() == this->GetSydicateID() &&
					!bForced)
	{
		OBJID idStr = 100126;
		g_objGameMsg.AddMsg(_TXTATR_SYSTEM, GameDataSetQuery()->GetStr(idStr));
		return;
	}
	this->SetIDMyTarget(idTarget);
	if (this->HaveBow() && this->GetLWeapon() == ID_NONE)
	{
		const OBJID idStr = 100140;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idStr));
		return;
	}
	{
		CCommand cmd;
		cmd.iType		=_COMMAND_LOCKATK;
		cmd.iStatus		=_CMDSTATUS_BEGIN;
		cmd.idTarget	=idTarget;
		this->SetCommand(&cmd);

		m_bFirstAtk = true;
	}
}
void  CHero::LockBooth(CPlayer* pTarget)
{
	if (this->IsRoleLock())
		return;
	if (!pTarget)
		return;
	CCommand cmd;
	cmd.iType		=_COMMAND_LOCKBOOTH;
	cmd.iStatus		=_CMDSTATUS_BEGIN;
	cmd.idTarget	=pTarget->GetID();
	cmd.nDir		=pTarget->GetDir();
	this->SetCommand(&cmd);
}
BOOL CHero::CanBooth(CPlayer* pTarget)
{
	if(this->m_objBoothManager.IsActive())
		return false;
	if(!pTarget)
		return false;
	CMyPos posTarget;
	pTarget->GetPos(posTarget);
	pTarget->m_pIRoleView->GetVariable(_VAR_DIR);
	BOOL bCanBooth = true;
	for (int nOffsetX = -2; nOffsetX <= 2; nOffsetX++)
	{
		for (int nOffsetY = -2; nOffsetY <= 2; nOffsetY++)
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(posTarget.x + nOffsetX, posTarget.y + nOffsetY);
			if (pPlayer && (pPlayer->GetRoleType() == _ROLE_BOOTH_NPC || pPlayer->GetRoleType() == 34))
			{
				bCanBooth = false;
				break;
			}
		}
	}
	return bCanBooth;
}

void CHero::Emotion	(int nEmotionType, CPlayer* pTarget)
{
	if (this->IsDead() || this->IsFlying())
		return;

	this->AbortIntone();

	CCommand cmd;
	cmd.iType		=_COMMAND_EMOTION;
	cmd.iStatus		=_CMDSTATUS_BEGIN;
	cmd.nData		=nEmotionType;

	if (pTarget)
	{
		CMyPos posTarget;
		pTarget->GetPos(posTarget);

		cmd.nDir	=this->GetDir(posTarget);
	}
	else
		cmd.nDir	=this->GetDir();

	this->SetCommand(&cmd);

	if (_ACTION_COOLPOSE == nEmotionType)
	{
		if (this->IsAllEquipmentNonsuch())
			this->AddProfessionalCoolposEffect(this->GetProfession(), true);
		else
		{
			if ((this->GetArmor()%10) == 9)
				this->AddProfessionalCoolposEffect(this->GetProfession(), false);
		}
	}

	for (DWORD i = 0; i < m_setPetInfo.size(); i++)
	{
		CPet* pPet = (CPet*)g_objPlayerSet.GetPlayer(m_setPetInfo[i]);
		if (pPet)
			pPet->SocialAction(nEmotionType, this->GetDir());
	}
}

void CHero::Stop(void)
{
	CCommand cmd;
	cmd.iType		=_COMMAND_STOP;
	cmd.iStatus		=_CMDSTATUS_BEGIN;
	this->SetCommand(&cmd);
}

DWORD CHero::SetCommand(CCommand* pCommand)
{
	if (!pCommand)
		return false;

	if (_COMMAND_RUN != pCommand->iType)
		QueryAutoRun()->Interrupt();

	if (_COMMAND_LOCKATK == pCommand->iType || _COMMAND_RUN == pCommand->iType)
	{
		if (_COMMAND_RUN == pCommand->iType && RoleDataQuery()->IsTqLocal())
			g_objHero.Talk("CHECK", "CMD CALL RUN!", NULL, 0xffffff, _TXTATR_NORMAL, 0);
		if (_COMMAND_LOCKATK == pCommand->iType && RoleDataQuery()->IsTqLocal())
			g_objHero.Talk("CHECK", "CMD CALL LOCKATK!", NULL, 0xffffff, _TXTATR_NORMAL, 0);
	}

	m_dwCommandIndex++;
	pCommand->dwIndex = m_dwCommandIndex;

	deque<CCommand>& setCmd = m_infoPlayer.setCmd;
	if (_COMMAND_LOCKATK == pCommand->iType ||
		_COMMAND_WALK == pCommand->iType ||
		_COMMAND_RUN == pCommand->iType ||
		_COMMAND_JUMP == pCommand->iType)
	{
		for (DWORD i = 0; i < setCmd.size(); i++)
		{
			if (_COMMAND_LOCKATK == setCmd[i].iType ||
				_COMMAND_WALK == setCmd[i].iType ||
				_COMMAND_RUN == setCmd[i].iType ||
				_COMMAND_JUMP == setCmd[i].iType)
			{
				setCmd.erase(setCmd.begin() + i);
			}
		}
	}

	if (_COMMAND_FASTRUN == pCommand->iType)
	{
		for (DWORD i = 0; i < setCmd.size(); i++)
		{
			if (_COMMAND_FASTRUN == setCmd[i].iType)
				return 0;
		}
	}

	if (_COMMAND_ACTION == pCommand->iType &&
		(311 == pCommand->nData || 321 == pCommand->nData) &&
		setCmd.size() != 0)
		return 0;

	if (_COMMAND_INTONE == pCommand->iType && !pCommand->bAddUp && setCmd.size() != 0)
	{
		if (321 == pCommand->nData || 311 == pCommand->nData)
			return 0;
		for (DWORD i = 0; i < setCmd.size(); i++)
		{
			if (_COMMAND_STOP == setCmd[i].iType)
				setCmd.erase(setCmd.begin() + i);
		}
	}

	if (_COMMAND_EMOTION != pCommand->iType)
		setCmd.push_back(*pCommand);

	if (this->IsMoving() && _COMMAND_ATTACK == pCommand->iType)
		return m_dwCommandIndex;

	if ((_COMMAND_INTONE == pCommand->iType || _COMMAND_EMOTION == pCommand->iType || _COMMAND_ACTION == pCommand->iType) &&
		(321 == pCommand->nData || 311 == pCommand->nData) &&
		_COMMAND_EMOTION == m_Info.cmdProc.iType &&
		(390 == m_Info.cmdProc.nData || 391 == m_Info.cmdProc.nData))
		return m_dwCommandIndex;

	if (_COMMAND_STANDBY != pCommand->iType)
	{
		int nNow = m_Info.cmdProc.iType;
		if ((_COMMAND_ATTACK == nNow || _COMMAND_SHOOT == nNow || _COMMAND_WOUND == nNow || _COMMAND_DEFEND == nNow || _COMMAND_ACTION == nNow) &&
			(_COMMAND_WALK == pCommand->iType || _COMMAND_RUN == pCommand->iType || _COMMAND_JUMP == pCommand->iType))
			this->ResetActionData();
		nNow = m_Info.cmdProc.iType;
		if (_COMMAND_STANDBY == nNow || _COMMAND_EMOTION == nNow || _COMMAND_INTONE == nNow)
			this->ResetActionData();
		if (_CMDSTATUS_ACCOMPLISH == m_Info.cmdProc.iStatus)
		{
			int nAction = m_Info.iActType;
			if (100 == nAction || 340 == nAction || 101 == nAction || 102 == nAction || 103 == nAction)
				this->ResetActionData();
		}
		if (_COMMAND_DIE == pCommand->iType)
			this->ResetActionData();
	}

	m_dwCmdKey[0] = (DWORD)pCommand->nFrameInterval ^ 0x12345678;
	m_dwCmdKey[1] = (DWORD)pCommand->nFrameInterval ^ 0x254AFC45;
	m_dwCmdKey[2] = (DWORD)pCommand->nFrameInterval ^ 0x6789CED3;
	m_dwCmdKey[3] = (DWORD)pCommand->nFrameInterval ^ 0x576CEF65;
	m_dwCmdKey[4] = (DWORD)pCommand->nFrameInterval ^ 0x78FCEAB6;
	memcpy(&m_Info.cmdProc, pCommand, sizeof(CCommand));
	return m_dwCommandIndex;
}

BOOL CHero::ProcessCommand(void)
{
	int iPosX, iPosY;
	this->GetPos(iPosX, iPosY);
	if(_COMMAND_JUMP == m_Info.cmdProc.iType)
	{
		if(_CMDSTATUS_BEGIN == m_Info.cmdProc.iStatus)
		{
			if (CGameMap::GetDistance(iPosX, iPosY, m_Info.cmdProc.posTarget.x, m_Info.cmdProc.posTarget.y) > 16)
			{
				this->StandBy();
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100032));
				return false;
			}
			CMsgAction msg;
			if(msg.Create(this->GetID(), iPosX, iPosY, m_Info.cmdProc.nDir, actionJump, m_Info.cmdProc.posTarget.x, m_Info.cmdProc.posTarget.y, m_Info.cmdProc.dwData))
 				msg.Send();
		}
	}

	if(_COMMAND_EMOTION == m_Info.cmdProc.iType)
	{
		if(_CMDSTATUS_BEGIN == m_Info.cmdProc.iStatus)
		{
			CMsgAction	msg;
			if(msg.Create(this->GetID(), iPosX, iPosY, m_Info.cmdProc.nDir, actionEmotion, m_Info.cmdProc.nData))
				msg.Send();
		}
	}

	if(_COMMAND_ATTACK == m_Info.cmdProc.iType)
	{
		if(_CMDSTATUS_BEGIN == m_Info.cmdProc.iStatus)
		{
			CMsgInteract msg;
			if(msg.Create(INTERACT_ATTACK, this->GetID(), m_Info.cmdProc.idTarget, iPosX, iPosY))
				msg.Send();
		}
	}

	if(_COMMAND_SHOOT == m_Info.cmdProc.iType)
	{
		if(_CMDSTATUS_BEGIN == m_Info.cmdProc.iStatus)
		{
			m_Info.cmdProc.iType = _COMMAND_ATTACK;
			CMsgInteract msg;
			if(msg.Create(INTERACT_SHOOT, this->GetID(), m_Info.cmdProc.idTarget, m_Info.cmdProc.dwData))
			{
				msg.Send();
				CMagicEffect* pEffect = CMagicEffect::CreateNewArrow(this->GetID(), m_Info.cmdProc.idTarget, m_Info.cmdProc.nData);
				g_objGameMap.AddMagicEffect(pEffect);
			}
		}
	}

	if(_COMMAND_RUSHATK == m_Info.cmdProc.iType)
	{
		if(_CMDSTATUS_BEGIN == m_Info.cmdProc.iStatus)
		{
			CMsgInteract msg;
			if(msg.Create(INTERACT_RUSHATK, this->GetID(), m_Info.cmdProc.idTarget, iPosX, iPosY, m_Info.cmdProc.posTarget.x, m_Info.cmdProc.posTarget.y, m_Info.cmdProc.idTarget))
				msg.Send();
		}
	}

	bool bNewFastRun = (_COMMAND_FASTRUN == m_Info.cmdProc.iType && _CMDSTATUS_BEGIN == m_Info.cmdProc.iStatus);
	BOOL bAcomplished	=CRole::ProcessCommand();
	if (_COMMAND_FASTRUN == m_Info.cmdProc.iType && bNewFastRun && bAcomplished)
	{
		GlobalVariableInfo* pVar = RoleDataQuery()->GetGlobalVariable(0, 1);
		if (pVar)
		{
			DWORD dwForce = this->GetPhysicalForce();
			if ((DWORD)m_Info.objPath.GetStepAmount() * (DWORD)pVar->nData[1] > dwForce * 100)
			{
				this->ResetActionData();
				return bAcomplished;
			}
		}
		CMsgPath msg;
		int nAmount = m_Info.objPath.GetStepAmount();
		char* pStep = new char[nAmount];
		for (int i = 0; i < m_Info.objPath.GetStepAmount(); i++)
			pStep[i] = m_Info.objPath.GetStepDir(i);
		if (msg.Create(this->GetID(), iPosX, iPosY, m_Info.objPath.GetStepAmount(), 0, pStep))
			msg.Send();
		delete[] pStep;
		CRole::ProcessCommand();
	}
	this->GetPos(iPosX, iPosY);

	switch(this->GetActionType())
	{
	case _ACTION_PICKUP:
		{
			::PostCmd(0x4BB, 2);
			CMsgMapItem msg;
			msg.Create(m_Info.cmdProc.idTarget ^ 0x2537, iPosX, iPosY);
		}
		break;

	case _ACTION_BUMP:
		{
			CONST int MAGIC_BUMP = 1051;
			CMagic* pMagic = this->GetMagic(MAGIC_BUMP);
			if (pMagic)
			{
				int nDir = this->GetDir();
				CMsgInteract msg;
				OBJID idUser = this->GetID();
				unsigned short usMagicType = MAGIC_BUMP;
				OBJID idTarget = 0;
				int nPosX = iPosX;
				int nPosY = iPosY;

				ENCODE_MAGICATTACK(idUser, usMagicType, nDir, nPosX, nPosY)

				IF_SUC (msg.Create( INTERACT_MAGICATTACK,
									idUser,
									nDir,
									nPosX,
									nPosY,
									usMagicType,
									pMagic->m_infoMagicType.dwLevel,
									nDir))
					msg.Send();
			}
		}
		break;

	case _ACTION_WALKL:
	case _ACTION_WALKR:
		{
			if (_COMMAND_FASTRUN == m_Info.cmdProc.iType)
				break;
			if (m_Info.posActionBegin.x == m_Info.posActionEnd.x && m_Info.posActionBegin.y == m_Info.posActionEnd.y)
				break;
			CMyPos posHero;
			this->GetPos(posHero);
			CMsgWalkEx msg;
			if(msg.Create(this->GetID(),posHero.x,posHero.y,this->GetDir()+8*::RandGet(31)))
				msg.Send();
		}
		break;

	case _ACTION_RUNL:
	case _ACTION_RUNR:
		{
			if (_COMMAND_FASTRUN == m_Info.cmdProc.iType)
				break;
			CMyPos posHero;
			this->GetPos(posHero);
			CMsgWalkEx msg;
			if(msg.Create(this->GetID(),posHero.x,posHero.y,this->GetDir()+8*::RandGet(31),m_Info.nNextStep))
				msg.Send();
		}
		break;
	}

	if (this->GetLastCommand() == _COMMAND_LOCKBOOTH &&
			this->GetCommandStatus() == _CMDSTATUS_ACCOMPLISH)
	{
		CMyPos posHero;
		this->GetPos(posHero);
		this->m_objBoothManager.Open();
		CMsgAction msg;
		if (msg.Create(this->GetID(), posHero.x, posHero.y, this->GetDir(), actionChgDir))
			msg.Send();
	}
	if (this->GetLastCommand() == _COMMAND_LOCKATK &&
			this->GetCommandStatus() == _CMDSTATUS_ACCOMPLISH)
	{
		if(!this->HaveBow())
		{
			CPlayer* pTarget = g_objPlayerSet.GetPlayer(m_Info.cmdProc.idTarget);
			CMsgInteract msg;
			if (pTarget && 0x1F == pTarget->GetRoleType())
			{
				if (msg.Create(INTERACT_MINE, this->GetID(), m_Info.cmdProc.idTarget, iPosX, iPosY))
					msg.Send();
			}
			else
			{
				m_dwData631C = ::TimeGet();
				if (msg.Create(INTERACT_ATTACK, this->GetID(), m_Info.cmdProc.idTarget, iPosX, iPosY))
					msg.Send();
			}
		}
		else
		{
			CMsgInteract msg;
			if(msg.Create(INTERACT_SHOOT, this->GetID(), m_Info.cmdProc.idTarget, m_Info.cmdProc.dwData))
				msg.Send();
		}
	}

	if (!this->IsMoving())
	{
		g_objHero.DelMapEffect6718();
	}
	return bAcomplished;
}

void CHero::SetAlignPos(int nPosX, int nPosY, BOOL bAfter)
{
	if (!bAfter)
	{
		m_posAlign.x	=nPosX;
		m_posAlign.y	=nPosY;
		g_objPlayerSet.ProcessManager(g_objHero.m_posAlign.x, g_objHero.m_posAlign.y);
		g_objGameMap.ProcessManager();
	}
	else
	{
		g_objPlayerSet.ProcessManager(g_objHero.m_posAlign.x, g_objHero.m_posAlign.y);
		g_objGameMap.ProcessManager();
		m_posAlign.x	=nPosX;
		m_posAlign.y	=nPosY;
	}
	g_objGameMap.ProcessRegion(m_posAlign);

	if (this->GetLev() < 2 && g_objGameMap.TestRegionType(m_posAlign, 0x40000))
		::PostCmd(0x48D);

	int nHeroX, nHeroY;
	this->GetPos(nHeroX, nHeroY);
	int nDir = g_objHero.GetDir();
	#define PET_DIR(n)	(((nDir+(n)) % 8))
	CMyPos posPet[3];
	memset(posPet, 0, sizeof(posPet));
	if (20 == m_infoPlayer.dwProfession)
	{
		posPet[0].x = nHeroX + _DELTA_X[PET_DIR(4)]*4;
		posPet[0].y = nHeroY + _DELTA_Y[PET_DIR(4)]*4;
		posPet[1].x = nHeroX + _DELTA_X[PET_DIR(3)]*4;
		posPet[1].y = nHeroY + _DELTA_Y[PET_DIR(3)]*4;
		posPet[2].x = nHeroX + _DELTA_X[PET_DIR(5)]*4;
		posPet[2].y = nHeroY + _DELTA_Y[PET_DIR(5)]*4;
	}
	else if (10 == m_infoPlayer.dwProfession || 30 == m_infoPlayer.dwProfession)
	{
		posPet[0].x = nHeroX + _DELTA_X[PET_DIR(1)]*4;
		posPet[0].y = nHeroY + _DELTA_Y[PET_DIR(1)]*4;
		posPet[1].x = nHeroX + _DELTA_X[PET_DIR(7)]*4;
		posPet[1].y = nHeroY + _DELTA_Y[PET_DIR(7)]*4;
	}

	s_nLinkedPet = 0;
	if (g_objHero.IsFlying())
	{
		for (DWORD i = 0; i < m_setPetInfo.size(); i++)
		{
			CPet* pPet = this->GetPetByIndex(i);
			if (pPet && pPet->IsFlying())
				s_nLinkedPet++;
		}
	}

	int nLinked = 0;
	for (DWORD i = 0; i < m_setPetInfo.size() && nLinked < 3; i++)
	{
		CPet* pPet = this->GetPetByIndex(i);
		if (!pPet)
			continue;
		if (g_objHero.IsFlying() && pPet->IsFlying())
		{
			if (1 == s_nLinkedPet)
			{
				posPet[nLinked].x = nHeroX + _DELTA_X[PET_DIR(4)]*4;
				posPet[nLinked].y = nHeroY + _DELTA_Y[PET_DIR(4)]*4;
			}
			else if (2 == s_nLinkedPet)
			{
				int nStep = 0 == nLinked ? 3 : 5;
				posPet[nLinked].x = nHeroX + _DELTA_X[PET_DIR(nStep)]*4;
				posPet[nLinked].y = nHeroY + _DELTA_Y[PET_DIR(nStep)]*4;
			}
			else if (3 == s_nLinkedPet)
			{
				if (0 == nLinked)
				{
					posPet[0].x = nHeroX + _DELTA_X[PET_DIR(4)]*4;
					posPet[0].y = nHeroY + _DELTA_Y[PET_DIR(4)]*4;
				}
				else
				{
					int nStep = 1 == nLinked ? 3 : 5;
					posPet[nLinked].x = nHeroX + _DELTA_X[PET_DIR(nStep)]*5;
					posPet[nLinked].y = nHeroY + _DELTA_Y[PET_DIR(nStep)]*5;
				}
			}
		}
		pPet->SetAlignPos(posPet[nLinked].x, posPet[nLinked].y);
		nLinked++;
	}
	#undef PET_DIR
}

DWORD CHero::GetMaxAtk()
{
	float fAtk = 0.0f;
	switch(this->GetProfessionSort())
	{
	case 1:
		fAtk = (__int64)this->GetForce() * 0.5f;
		break;
	case 2:
		fAtk = (float)(__int64)this->GetForce();
		break;
	case 3:
		fAtk = (__int64)this->GetSpeed() * 0.5f;
		break;
	}
	int nAttack = (int)(fAtk + 0.5f);

	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		if(m_pEquipment[i])
			nAttack += (unsigned short)m_pEquipment[i]->GetMaxAttack() + m_pEquipment[i]->GetAdditionAttackMax();
	}

	return __max(0, nAttack);
}

DWORD CHero::GetMinAtk()
{
	int nAttack = this->GetForce();

	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		if(m_pEquipment[i])
		{
			int nItemAttack = (unsigned short)m_pEquipment[i]->GetMinAttack();
			if (i + 1 == ITEMPOSITION_WEAPONL)
				nItemAttack /= 2;
			nAttack += nItemAttack;
		}
	}

	return __max(0, nAttack);
}

DWORD	CHero::GetDef()
{
	float fDef = 0.0f;

	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		if(m_pEquipment[i])
			fDef += (int)(m_pEquipment[i]->GetDefense() + m_pEquipment[i]->GetAdditionDefense());
	}

	return (DWORD)(int)fDef;
}

DWORD	CHero::GetMagicDef()
{
	float fDef = 0.0f;

	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		if(m_pEquipment[i])
			fDef = (int)((m_pEquipment[i]->GetMagicDefence() & 0xFFFF) + m_pEquipment[i]->GetAdditionMDef()) + fDef;
	}

	return (DWORD)(int)(fDef + 0.5f);
}

DWORD	CHero::GetMaxMagicAtk()
{
	float fAtk = (float)(__int64)this->CPlayer::GetSoul();

	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		if(m_pEquipment[i])
			fAtk += (int)((unsigned short)m_pEquipment[i]->GetMaxMagicAttack() + m_pEquipment[i]->GetAdditionMAttackMax());
	}

	int nAtk = (int)(fAtk + 0.5f);
	return __max(0, nAtk);
}

DWORD	CHero::GetDex()
{
	int nDex = this->GetSpeed();

	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		if(m_pEquipment[i])
			nDex += m_pEquipment[i]->GetDodge();
	}

	return __max(0, nDex);
}

DWORD CHero::GetMaxLife()
{
	int nLife = m_infoPlayer.dwMaxLife;

	for (int i=0; i<_MAX_EQUIPMENT; i++)
	{
		if(m_pEquipment[i])
			nLife += m_pEquipment[i]->GetLife();
	}

	if (nLife < 1)
		nLife = 1;
	return nLife;
}

DWORD CHero::GetMaxXP()
{
	return 100;
}
DWORD CHero::GetMaxMana()
{
	return m_dwData13B4;
}
BOOL CHero::CanJump(int nPosX, int nPosY)
{
	if (this->TestStatus(USERSTATUS_TEAM_EXP))
		return false;
	int nCanJumpHeight =  m_nHeightCanJump;
	if(this->IsFlying())
		nCanJumpHeight = 100;
	CMyPos posStart, posEnd;
	posEnd.x = nPosX;
	posEnd.y = nPosY;

	DEQUE_CELL setCell;
	this->GetPos(posStart);

	CMyPos posHighest = {0, 0};
	g_objGameMap.Sampling(setCell, posHighest, posStart, posEnd, 32);

	if(!g_objGameMap.GetCell(posHighest.x, posHighest.y))
		return false;
	if(!g_objGameMap.GetCell(posStart.x, posStart.y))
		return false;
	if(g_objGameMap.GetGroundMask(nPosX, nPosY))
		return false;

	int nStartAltitude = g_objGameMap.GetGroundAltitude(posStart.x, posStart.y);
	if(g_objGameMap.GetGroundAltitude(posHighest.x, posHighest.y) - nStartAltitude > nCanJumpHeight)
		return false;

	return true;
}

BOOL CHero::ReBorn(DWORD dwData)
{
	if (this->IsMoving())
	{
		const OBJID idCanNotReBorn = 100034;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idCanNotReBorn));
		return false;
	}

	if (!this->TestStatus(USERSTATUS_GHOST))
		return false;

	CMsgAction msg;
	USHORT usAction = actionReborn;
	if (1 == dwData)
		usAction = actionMotionCheck;
	else if (2 == dwData)
		usAction = 0x2683;
	if (msg.Create(this->GetID(), 0, 0, 0, usAction))
		msg.Send();
	return true;
}

BOOL CHero::ProcessChgMap(void)
{
	if (this->IsDead() || this->IsGhost())
		return false;

	if (_CMDSTATUS_ACCOMPLISH != this->GetCommandStatus())
		return false;
	int nActionType = this->GetActionType();
	if(_ACTION_STANDBY != nActionType &&
		_ACTION_REST1 != nActionType &&
		_ACTION_REST2 != nActionType &&
		_ACTION_REST3 != nActionType &&
		_ACTION_STANDBY_I != nActionType &&
		_ACTION_FLY_STANDBY != nActionType &&
		_ACTION_FLY_ALERT != nActionType)
		return false;

	CMyPos posHero;
	this->GetPos(posHero);

	int nX[9]={0,1,-1,1,0,1,-1,-1,0};
	int nY[9]={0,1,-1,0,1,-1,1,0,-1};

	for(int i = 0; i < 9; i ++)
	{
		CMyPos posTest;
		posTest.x = posHero.x + nX[i];
		posTest.y = posHero.y + nY[i];

		int nExit = g_objGameMap.GetExitIndex(posTest);
		if (nExit >= 0)
		{
			if (-1 != m_nData6710 && (m_nData6710 < 0 || m_nData6710 == nExit))
				return false;
			m_nData6710 = nExit;
			if (g_objHero.m_byB94[0] && !g_objHero.TestStatus(USERSTATUS_TEAMLEADER))
			{
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(61172));
				return false;
			}
			CMsgAction msg;
			IF_SUC (msg.Create (this->GetID(), posHero.x, posHero.y, this->GetDir(), actionChgMap, posTest.x, posTest.y))
			{
				msg.Send();

				QueryInstruct()->SetData71(1);
				return true;
			}
		}
	}

	m_nData6710 = -1;
	return false;
}

void CHero::ProcessReborn(void)
{
	if (this->IsGhost() && m_timeGhost != 0 && ::TimeGet()-m_timeGhost >= 50*1000 && (g_objGameMap.GetType() & 0x1000))
	{
		CMsgAction msg;
		if (msg.Create(this->GetID(), 0, 0, 0, actionReborn))
			msg.Send();
		m_timeGhost = 0;
	}

	if (this->IsDead() && m_timeDie != 0 && ::TimeGet()-m_timeDie >= 3000)
	{
		m_timeDie = 0;

		CMsgAction msg;
		if (msg.Create(this->GetID(), 0, 0, 0, actionGhost))
			msg.Send();
	}
}

void CHero::ProcessLevelShow()
{
	int nLevel = this->GetLevTotal();
	FeatureHubQuery()->CheckData38(nLevel);
	if ((int)m_dwLevelShow == nLevel)
		return;
	BOOL bUp = true;
	if ((int)m_dwLevelShow > nLevel)
		bUp = false;
	char szNumber[16] = "";
	int nDelta = (int)m_dwLevelShow - nLevel;
	if (nDelta < 0)
		nDelta = -nDelta;
	sprintf(szNumber, "%d", nDelta);
	int nMissing = (int)strlen(szNumber) - (int)m_setLevelEffect.size();
	for (int i = 0; i < nMissing; i++)
	{
		LevelEffect* pEffect = new (std::nothrow) LevelEffect;
		if (pEffect)
			pEffect->pEffect = ::Game3DEffectCreate(NULL);
		m_setLevelEffect.push_back(pEffect);
	}
	vector<LevelEffect*>::iterator it = m_setLevelEffect.begin();
	for (DWORD j = 0; it != m_setLevelEffect.end() && j < strlen(szNumber); ++it, j++)
	{
		char szEffect[64] = "";
		int nDigit = (int)((double)nDelta / pow(10.0, (double)(__int64)(strlen(szNumber) - j - 1))) % 10;
		sprintf(szEffect, bUp ? "upnumeber%d" : "downnumber%d", nDigit);
		(*it)->pEffect->Clear();
		(*it)->pEffect->Add(szEffect, true);
	}
	m_objEffect.Add(bUp ? "upword" : "downword");
	for (; it != m_setLevelEffect.end(); ++it)
		(*it)->pEffect->Clear();
	m_dwLevelShow = (DWORD)nLevel;
}
void CHero::ShowLevelShow()
{
	CMyPos posWorld;
	this->GetWorldPos(posWorld);
	for (vector<LevelEffect*>::iterator it = m_setLevelEffect.begin(); it != m_setLevelEffect.end(); ++it)
	{
		posWorld.x += 25;
		CMyPos posShow;
		g_objGameMap.World2Bg(posWorld.x, posWorld.y, posShow.x, posShow.y);
		posShow.y -= this->GetOffsetY() + this->GetFlyOffset();
		(*it)->pEffect->Process();
		(*it)->pEffect->Show(posShow, -1);
	}
}
void CHero::ProcessTargetAge()
{
	if (::TimeGet() - m_dwTimeWhoAttackMe > 30*1000)
		m_idWhoAttackMe = ID_NONE;
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_idMyTarget, false);
	if (!pPlayer || pPlayer->IsDead())
		this->SetIDMyTarget(ID_NONE);
}
void CHero::ProcessPetCoolDown()
{
	for (DWORD i = 0; i < m_setPet.size(); i++)
	{
		CPet* pPet = g_objHero.GetPetRoleByIndex(i, 0);
		if (!pPet)
			continue;
		CItem* pItem = g_objHero.GetItem(pPet->GetItemID(), true);
		if (!pItem)
			continue;
		if (!g_objHero.GetPetByItemID(pItem->GetID()) && !g_objHero.HasPetItem(pItem->GetID()))
			continue;
		const UCHAR ucTalent[5] = {pItem->GetMagic1(), pItem->GetLucky(), pItem->GetAddition(), pItem->GetData2B4(), pItem->GetData2B5()};
		for (int j = 0; j < 5; j++)
		{
			UCHAR ucType = ucTalent[j];
			if (ucType == 0 || ucType == 0xFF)
				continue;
			TalentInfo* pInfo = RoleDataQuery()->GetTalentInfo(ucType);
			if (!pInfo)
				continue;
			if (pPet->GetCoolDownTime(ucType) == 0)
				continue;
			DWORD dwEnd = pPet->GetCoolDownTime(ucType) + (WORD)pInfo->nData2[8];
			if (dwEnd <= ::TimeGet())
				pPet->SetCoolDown(ucType, 0, 0);
		}
	}
}
void CHero::AutoUseManaItem(BOOL bNow)
{
	if (this->GetProfession() == 20)
		return;
	if (bNow != 1)
	{
		if (m_dwAutoManaTime >= ::TimeGet())
			return;
		DWORD dwLast = m_dwAutoManaValue;
		m_dwAutoManaTime = ::TimeGet() + 3000;
		if (dwLast != this->GetCurMana())
		{
			m_dwAutoManaValue = this->GetCurMana();
			return;
		}
		if ((int)dwLast > (int)this->GetMaxMana() / 2)
			return;
	}
	for (int i = 0; i < this->GetItemAmount(); i++)
	{
		CItem* pItem = this->GetItemByIndex(i);
		if (pItem && pItem->IsMagicWafer() && (int)pItem->GetData318() > 0)
		{
			this->UseItem(pItem->GetID());
			return;
		}
	}
}
void CHero::Process(void* pInfo)
{
	QueryQuiz()->Process();
	QuerySynTotem()->Process();
	this->AutoUseManaItem(false);
	this->ProcessPetCoolDown();
	this->ProcessTargetAge();
	this->ProcessMusic();
	if (this->GetPhysicalForce() == 0)
		m_Info.bAdjustRun = true;
	else
		m_Info.bAdjustRun = false;

	m_objCheck.Process();
	CPlayer::Process(pInfo);

	m_objTeam.Process();
	m_objDummy.ProcessDummy();
	m_objPlayerDummy.ProcessDummy();
	this->ProcessAutoTried();
	this->ProcessAutoJoin();
	this->ProcessAutoInvite();
	this->ProcessPackage2Time();
	this->ProcessMagicBusy();
	this->ProcessReborn();
	this->ProcessXp();
	this->ProcessChgMap();
	this->ProcessFriend();
	this->ProcessEnemy();
	this->ProcessContact();
	this->ProcessMousePlayer();
	this->ProcessMagic();
	this->ProcessAbortTransformDialog();
	this->ProcessLifeForeCast();
	this->ProcessRiseStar();
	QueryMonsterFace()->Process();
	m_objDiceManager.Process();
	this->ProcessLevelShow();
	this->ShowChatTip();
	this->ProcessQueryWeaponSkill();
	this->ProcessMountItem();
	CastleManagerQuery()->ProcessEffect();
	CorpsWarQuery()->Process();
	FeatureHubQuery()->Process();
	QueryInstruct()->Process();

	static BOOL s_bMagicLock = false;
	static BOOL s_nMagicLock = 0;
	if (!s_bMagicLock)
	{
		s_bMagicLock = true;
		s_nMagicLock = m_bMagicLock;
	}
	if (s_nMagicLock && !m_bMagicLock)
	{
		if (m_setCmd.empty() && m_setLife.empty())
		{
			CMsgAction msg;
			if (msg.Create(this->GetID(), action263B))
				msg.Send();
			s_nMagicLock = 0;
		}
	}
	else
		s_nMagicLock = m_bMagicLock;

	int nLife = this->GetData(CPlayer::_PLAYER_LIFE);
	int nCurLife = this->GetData(CPlayer::_PLAYER_CURRENTLIFE);
	int nMaxLife = this->GetMaxLife();
	if(nCurLife < nLife)
	{
		if(nMaxLife >= 80)
			nCurLife += nMaxLife/80;
		else
			nCurLife ++;
	}
	if(nCurLife > nLife)
		nCurLife = nLife;
	this->SetData(CPlayer::_PLAYER_CURRENTLIFE, nCurLife);

	this->SetCurLife(::RandGet(INT_MAX));

	int nMana = this->GetData(CPlayer::_PLAYER_MANA);
	int nCurMana = this->GetCurMana();
	int nMaxMana = this->GetMaxMana();
	if(nCurMana < nMana)
	{
		if(nMaxMana >= 80)
			nCurMana += nMaxMana/80;
		else
			nCurMana ++;
	}
	if(nCurMana > nMana)
		nCurMana = nMana;
	this->SetCurMana(nCurMana);
	this->SetMana(nMana);
}

void CHero::AddListRecord(ListRecord infoRecord, int nList)
{
	if (nList == 0)
		m_setListRecord.push_back(infoRecord);
	else
		m_setData1600.push_back(infoRecord);
}
CHero::ListRecord* CHero::GetListRecordByIndex(int nIndex, int nList)
{
	if (nList == 0)
	{
		if (m_setListRecord.size() == 0 || (DWORD)nIndex >= m_setListRecord.size() || nIndex < 0)
			return NULL;
		return &m_setListRecord[nIndex];
	}
	if (m_setData1600.size() == 0 || (DWORD)nIndex >= m_setData1600.size() || nIndex < 0)
		return NULL;
	return &m_setData1600[nIndex];
}
DWORD CHero::GetListRecordAmount(int nList)
{
	if (nList == 0)
		return (DWORD)m_setListRecord.size();
	return (DWORD)m_setData1600.size();
}
void CHero::ClearListRecord(int nList)
{
	if (nList == 0)
		m_setListRecord.clear();
	else
		m_setData1600.clear();
}
void CHero::SendListRecordAction(WORD wIndex, WORD wData)
{
	ListRecord* pRecord = g_objHero.GetListRecordByIndex(wIndex, 0);
	if (!pRecord)
		return;
	CMsgAction msg;
	if (msg.Create(1, pRecord->dwID, wData / 15, action25E1))
		msg.Send();
}
void CHero::SendAction25E2(WORD wData)
{
	CMsgAction msg;
	if (msg.Create(1, 1, wData, action25E2))
		msg.Send();
}
void CHero::SendListRecordRemove(WORD wIndex)
{
	ListRecord* pRecord = g_objHero.GetListRecordByIndex(wIndex, 0);
	if (!pRecord)
		return;
	CMsgAction msg;
	if (msg.Create(1, 1, pRecord->dwID, action25E4))
		msg.Send();
}
void CHero::SendAction25E3(WORD wData)
{
	CMsgAction msg;
	if (msg.Create(1, 1, wData, action25E3))
		msg.Send();
}
void CHero::AddHornRecord(ListRecord infoRecord)
{
	m_setData1630.push_front(infoRecord);
}
void CHero::AddOwnHornRecord(ListRecord infoRecord)
{
	m_setData1660.push_front(infoRecord);
}
void CHero::ShowHornPage(int nPage, BOOL bOwn)
{
	int nStart = 0;
	if (nPage >= 1)
		nStart = nPage - 1;
	deque<ListRecord>& setSource = bOwn ? m_setData1660 : m_setData1630;
	int nAmount = (int)setSource.size();
	if (nAmount == 0)
		m_setData1600.erase(m_setData1600.begin(), m_setData1600.end());
	int i = nStart * 10;
	if (i >= nAmount)
		return;
	m_setData1600.erase(m_setData1600.begin(), m_setData1600.end());
	for (; i < nAmount; i++)
	{
		ListRecord infoRecord = setSource[i];
		infoRecord.wData4 = (WORD)(i + 1);
		m_setData1600.push_back(infoRecord);
	}
	::PostCmd(0x4CB, nPage);
}
void CHero::ClearKoEffect()
{
	for (int i = 0; i < 4; i++)
		m_objKoEffect[i]->Clear();
}

void CHero::DoLevelUp()
{
	OBJID idLevelUp = 100035;
	g_objGameMsg.AddMsg(_TXTATR_SYSTEM, GameDataSetQuery()->GetStr(idLevelUp));

	CPlayer::DoLevelUp();
	::PostCmd(CMD_LEVELUP);
}

void CHero::Show(void* pInfo)
{
	CPlayer::Show(pInfo);
	this->ShowChargeUp();
	this->ShowLevelShow();
	CastleManagerQuery()->ShowEffect();
}

DWORD CHero::Ping(BOOL bSend)
{
	if (!(BYTE)bSend)
		return m_dwPingDelay;
	CMsg1123 msg;
	if (msg.Create(0))
	{
		m_dwPingSendTime = ::TimeGetSecond();
		msg.Send();
	}
	return 0;
}

void CHero::SetPing(DWORD dwServerTime)
{
	m_dwPingDelay = (::TimeGetSecond() - m_dwPingSendTime) / 2 - dwServerTime + m_dwPingSendTime;
}

void CHero::ShowXp(void)
{
	if (!g_objHero.TestStatus(USERSTATUS_XPFULL) && !g_objHero.TestStatus(USERSTATUS_DIE) && s_dwXpEndTime == 0)
		QueryMonsterFace()->Show();
	this->ShowFly();
	this->ShowTransform();

	BOOL bShow = false;
	if (s_dwXpEndTime != 0)
	{
		if (s_dwXpEndTime + 3000 < ::TimeGet())
		{
			m_dwXpStartTime = 0;
			m_dwKoCount = 0;
			m_infoPlayer.dwKoAmount = 0;
			m_dwKoScale = 100;
			m_dwXpFullTime = 0;
			for (int i = 0; i < 4; i++)
				m_objKoEffect[i]->Clear();
			s_dwXpEndTime = 0;
		}
		else
			bShow = true;
	}
	if (!bShow && this->TestStatus(USERSTATUS_XPFULL) && m_infoPlayer.dwXP == this->GetMaxXP() && s_dwXpFullShowTime < ::TimeGet())
		bShow = true;
	if (bShow)
	{
		m_dwXpFullTime = m_dwXpStartTime - ::TimeGet() + m_dwXpTimeLimit;
		if (m_dwXpFullTime > 0 && m_dwXpFullTime <= m_dwXpTimeLimit)
		{
			int x2 = (int)((__int64)m_dwXpFullTime / (double)(int)m_dwXpTimeLimit * 895.52240f + 54.0f);
			CMyBitmap::ShowBlock(0x36, 0x2C7, x2, 0x2CB, 0xFFB61F11, 0xFFB61F11, 0xFFB13DD5, 0xFFB13DD5);
		}
		else
		{
			this->SetData63EC(0);
		}

		char szInfo[256] = "";
		sprintf(szInfo, "%02u", m_dwKoCount);
		if (m_dwKoScale == 200)
		{
			for (int i = 0; i < (int)strlen(szInfo) && i < 3; i++)
			{
				m_objKoEffect[i]->Clear();
				int nBase = m_dwKoCount < 50 ? 0x84 : (m_dwKoCount < 100 ? 0x98 : 0xA2);
				char szEffect[64] = "";
				sprintf(szEffect, "interface%03d", this->GetKoDigit(szInfo, i) + nBase);
				if (!m_objKoEffect[i]->TestEffect(szEffect))
					m_objKoEffect[i]->Add(szEffect, true);
			}
			char szEffect[64] = "";
			sprintf(szEffect, "%s", RoleDataQuery()->GetKoEffect(m_dwKoCount));
			if (_strnicmp(szInfo, "NULL", 4) != 0 && !m_objKoEffect[3]->TestEffect(szEffect))
				m_objKoEffect[3]->Add(szEffect, true);
			if (s_nKoPower > 0)
			{
				char szPower[64] = "";
				sprintf(szPower, "%s", RoleDataQuery()->GetKoPowerEffect(s_nKoPower));
				if (_strnicmp(szPower, "NULL", 4) != 0 && !m_objKoEffect[3]->TestEffect(szPower))
				{
					m_objKoEffect[3]->Clear();
					m_objKoEffect[3]->Add(szPower, true);
				}
				s_nKoPower = 0;
			}
		}
		else
		{
			for (int i = 0; i < (int)strlen(szInfo) && i < 3; i++)
			{
				int nBase = 0xA2, nBase2 = 0x7A;
				if (m_dwKoCount < 50)
				{
					nBase = 0x84;
					nBase2 = 0x5C;
				}
				else if (m_dwKoCount < 100)
				{
					nBase = 0x98;
					nBase2 = 0x70;
				}
				int nDigit = this->GetKoDigit(szInfo, i);
				char szEffect[64] = "", szEffect2[64] = "";
				sprintf(szEffect, "interface%03d", nDigit + nBase);
				sprintf(szEffect2, "interface%03d", nDigit + nBase2);
				if (!m_objKoEffect[i]->TestEffect(szEffect) && !m_objKoEffect[i]->TestEffect(szEffect2))
				{
					m_objKoEffect[i]->Add(szEffect2, true);
					m_objKoEffect[i]->EverPlay(-1);
				}
			}
		}
		if (m_dwKoScale > 100)
			m_dwKoScale -= 10;

		CMyPos posShow;
		posShow = this->KoScreen2Show(0x38E, 0x262);
		m_objKoEffect[3]->Show(posShow, -1);
		int nX = 0x3A2;
		for (int k = 0, nStep = 10; k < (int)strlen(szInfo) && nStep < 40; k++, nStep += 10)
		{
			switch (strlen(szInfo) - k - 1)
			{
			case 0:	nX = 0x3B2;	break;
			case 1:	nX = 0x396;	break;
			case 2:	nX = 0x37A;	break;
			}
			if (m_dwKoCount >= 50)
				nX += nStep;
			posShow = this->KoScreen2Show(nX, 0x276);
			m_objKoEffect[k]->Show(posShow, -1);
		}

		IAni* pAni = GameDataSetQuery()->GetDataAni("ani/common.ani", "Ko", EXIGENCE_IMMEDIATE, 30000);
		if (pAni)
		{
			CMyBitmap* pBmp = pAni->GetFrame(0);
			if (pBmp)
			{
				CMySize sizeKO;
				pBmp->GetSize(sizeKO.iWidth, sizeKO.iHeight);
				sizeKO.iWidth = (DWORD)(sizeKO.iWidth * m_dwKoScale) / 100;
				sizeKO.iHeight = (DWORD)(sizeKO.iHeight * m_dwKoScale) / 100;
				CMyPos posKo;
				posKo.x = 0x3B6 - sizeKO.iWidth*4/3 - (int)strlen(szInfo)*16;
				posKo.y = 0x280 - sizeKO.iHeight/2;
				pBmp->ShowEx(posKo.x, posKo.y, NULL, sizeKO.iWidth, sizeKO.iHeight);
			}
		}
	}

	if (m_tmNameAlert.IsActive() && !m_tmNameAlert.TimeOver())
	{
		if (!(CPlayer::s_bShowName || g_objGameMap.GetShowMapObjInfoFlag() || this->IsDead()))
			this->ShowName();
	}

	if (g_objHero.IsDead())
	{
		CMyPos posCounter;
		posCounter.x = CMyBitmap::GetScreenWidth() - 80;
		posCounter.y = CMyBitmap::GetScreenHeight() - 130;
		g_objImgNumCounter.SetShowPos(posCounter);
		g_objImgNumCounter.Show();
		BOOL bPkGame = false;
		if ((int)g_objHero.GetData6298()->GetData() >= 5 && QueryPkGame()->IsActive())
		{
			bPkGame = true;
			if (g_objHero.IsMap2249())
				bPkGame = false;
		}
		if (bPkGame)
		{
			if (g_objHero.GetData11D8() && !(g_objGameMap.GetType() & 0x80))
			{
				posCounter.x = CMyBitmap::GetScreenWidth() - 180;
				posCounter.y = CMyBitmap::GetScreenHeight() - 130;
				g_objImgNumCounter.SetShowPos(posCounter);
				g_objImgNumCounter.Show();
			}
			posCounter.x = CMyBitmap::GetScreenWidth() - 130;
			posCounter.y = CMyBitmap::GetScreenHeight() - 130;
			g_objImgNumCounter.SetShowPos(posCounter);
			g_objImgNumCounter.Show();
		}
		else if (g_objHero.GetData11D8() && !(g_objGameMap.GetType() & 0x80))
		{
			posCounter.x = CMyBitmap::GetScreenWidth() - 130;
			posCounter.y = CMyBitmap::GetScreenHeight() - 130;
			g_objImgNumCounter.SetShowPos(posCounter);
			g_objImgNumCounter.Show();
		}
	}
	if (this->TestStatus(USERSTATUS_PK_PROTECT))
	{
		CMyPos posCounter;
		posCounter.x = CMyBitmap::GetScreenWidth() - 80;
		posCounter.y = CMyBitmap::GetScreenHeight() - 130;
		g_objImgNumCounter.SetShowPos(posCounter);
		g_objImgNumCounter.Show();
	}
}
int CHero::GetKoDigit(const char* pszInfo, int nIndex)
{
	DWORD dwValue = m_dwKoCount;
	switch (strlen(pszInfo) - nIndex - 1)
	{
	case 1:	dwValue /= 10;	break;
	case 2:	dwValue /= 100;	break;
	}
	return dwValue % 10;
}
CMyPos CHero::KoScreen2Show(int nX, int nY)
{
	CMyPos posWorld, posShow;
	g_objGameMap.Screen2World(nX, nY, posWorld.x, posWorld.y);
	g_objGameMap.World2Bg(posWorld.x, posWorld.y, posShow.x, posShow.y);
	return posShow;
}

void CHero::SendMsg1119Action1()
{
	CMsg1119 msg;
	if (msg.Create(this->GetID(), 1, 0, m_dwData12B4))
		msg.Send();
}
void CHero::SendMsg1119Action2()
{
	CMsg1119 msg;
	if (msg.Create(this->GetID(), 2, 0, m_dwData12B4))
		msg.Send();
}
void CHero::SendBurstXp()
{
	CMsgAction msg;
	if (msg.Create(this->GetID(), 0, 0, 0, actionBurstXp, m_dwData671C))
		msg.Send();
}
void CHero::BurstXp(DWORD dwData)
{
	if (this->IsDead())
		return;
	this->SetData671C(dwData);
	if (this->GetXP() >= this->GetMaxXP())
	{
		if (this->GetProfession() == 30 && dwData == 2005)
			this->ProcessDataE24();
		else
			this->SendBurstXp();
	}
}
void CHero::SendMsg1032Action83()
{
	CMsg1032 msg;
	if (msg.Create(0x83, 0, 0))	msg.Send();
}
void CHero::ProcessXp(void)
{
	if (this->IsDead())
		return;
	if (this->TestStatus(USERSTATUS_XPFULL))
	{
		for (int i = 0; i < 4; i++)
			m_objKoEffect[i]->Process();
	}
}
void CHero::AddKoCount()
{
	if (this->TestStatus(USERSTATUS_XPFULL) || (m_bData502C && m_infoPlayer.dwUnknownStat >= this->GetMaxXP()))
	{
		m_dwKoCount ++;
		SetKoAmount(m_dwKoCount);
		m_dwKoScale = 200;
	}
}
BOOL CHero::IsGhostTimeOut()
{
	if (!this->IsGhost())
		return false;
	DWORD dwDelay = this->GetGhostDelay() * 1000;
	if (::TimeGet() - m_timeGhost > dwDelay)
		return true;
	return false;
}
int CHero::GetGhostDelay()
{
	if (CorpsWarQuery()->GetState() == 0 && (g_objGameMap.GetType() & 0x80))
		return 90;
	return 20;
}
void CHero::ReplaceStatus(CRoleStatus status)
{
	if (!this->TestStatus(USERSTATUS_PELT))
	{
		if((status&USERSTATUS_PELT) != CRoleStatus())
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100169), _TXTATR_SYSTEM, 0xFF0000, 0, 0);
			this->ClearCmdRepeat();
		}
	}
	else
	{
		if((status&USERSTATUS_PELT) == CRoleStatus())
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(100170), _TXTATR_SYSTEM, 0xFF0000, 0, 0);
		}
	}

	if (!this->TestStatus(USERSTATUS_DEFENCE3) && (status&USERSTATUS_DEFENCE3) != CRoleStatus())
		this->AnnouncePetKey(0x21, 110004);
	if (!this->TestStatus(USERSTATUS_DEFENCE2) && (status&USERSTATUS_DEFENCE2) != CRoleStatus())
		this->AnnouncePetKey(0x20, 110005);
	if (FeatureHubQuery()->GetData30C())
	{
		if (!this->TestStatus(USERSTATUS_DARKRED) && (status&USERSTATUS_DARKRED) != CRoleStatus())
			::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(8), 0);
	}
	if (FeatureHubQuery()->GetData30C())
	{
		if (!this->TestStatus(USERSTATUS_CRIME) && (status&USERSTATUS_CRIME) != CRoleStatus())
			::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(0x400), 0);
	}

	if (!this->TestStatus(USERSTATUS_SORB_REFLECT))
	{
		if ((status&USERSTATUS_SORB_REFLECT) != CRoleStatus())
			m_dwData62D0 = m_Info.dwData90;
	}
	else
	{
		if ((status&USERSTATUS_SORB_REFLECT) == CRoleStatus() && m_dwData62D0 != 0)
		{
			this->UseMountItem(m_dwData62D0);
			m_dwData62D0 = 0;
		}
	}

	if (!this->TestStatus(USERSTATUS_XPFULL))
	{
		if ((status&USERSTATUS_XPFULL) != CRoleStatus())
		{
			if (g_objHero.m_dwCheckWordCopy != 0xA3C9F)
				g_objHero.m_dwCheckWord = 0x95B3D;
			g_objHero.m_dwCheckWordCopy = 0x95B3D;
			m_dwKoCount = 0;
			SetKoAmount(m_dwKoCount);
			m_dwXpTimeLimit = this->GetData63EC() > 0 ? this->GetData63EC() : 60000;
			int nAmount = g_objHero.GetCallPetAmount();
			for (int i = 0; i < nAmount; i++)
			{
				CPet* pPet = g_objHero.GetPetByIndex(i);
				if (pPet && !pPet->IsDead() && pPet->TestKeyDeque(0x22))
				{
					m_dwXpTimeLimit += 15000;
					break;
				}
			}
			m_dwXpFullTime = m_dwXpTimeLimit;
			m_dwXpStartTime = ::TimeGet();
			s_dwXpFullShowTime = (DWORD)(::TimeGet() + 700.0);
			if (m_objTeam.GetMemberInfoAmount())
			{
				QueryDefShare()->Activate();
				::PostCmd(0x4B8);
				m_objTeam.SetExp(0, 0);
			}
		}
	}
	else
	{
		if ((status&USERSTATUS_XPFULL)==CRoleStatus())
		{
			QueryDefShare()->Reset();
			s_dwXpEndTime = ::TimeGet();
		}
	}

	if (!this->TestStatus(HeroStatusLow(1)))
	{
		if ((status&HeroStatusLow(1)) != CRoleStatus())
			::DXPlaySound("sound/20050_2.wav", 0, 0, 0, 999999, 100);
	}
	else
	{
		if ((status&HeroStatusLow(1)) == CRoleStatus())
			::DXCloseSound("sound/20050_2.wav", 0, 0);
	}

	if (!this->TestStatus(USERSTATUS_XP2))
	{
		if ((status&USERSTATUS_XP2) != CRoleStatus())
		{
			m_dwKoCount = 0;
			SetKoAmount(m_dwKoCount);
			m_dwXp2Time = 120000;
			m_dwXp2Start = ::TimeGet();
		}
	}
	else
	{
		if ((status&USERSTATUS_XP2) == CRoleStatus())
		{
			m_dwXp2Start = 0;
			m_dwKoCount = 0;
			SetKoAmount(m_dwKoCount);
			m_dwXp2Time = 0;
		}
	}

	if (!this->TestStatus(HeroStatusLow(0x20)))
	{
		if ((status&HeroStatusLow(0x20)) != CRoleStatus())
			::PostCmd(CMD_NORMAL + 2402, 77);
	}

	if (!this->TestStatus(USERSTATUS_SLOWDOWN2) && (status&USERSTATUS_SLOWDOWN2) != CRoleStatus())
	{
		for (int i = 0; i < (int)m_setPetInfo.size(); i++)
		{
			CPet* pPet = this->GetPetByIndex(i);
			if (!pPet)
				continue;
			for (int j = 0; j < pPet->GetMagicAmount(0); j++)
			{
				CMagic* pMagic = pPet->GetMagicByIndex(j, 0);
				if (pMagic && (pMagic->m_infoMagicType.dwFlags & 1))
				{
					CMyPos posPet;
					pPet->GetPos(posPet);
					CMagicEffect* pEffect = CMagicEffect::CreateNew(this->GetID(), pPet->GetID(), 99999, 0, 0, 0);
					if (pEffect)
						g_objGameMap.AddMagicEffect(pEffect);
					break;
				}
			}
		}
	}

	if (!this->TestStatus(USERSTATUS_GHOST))
	{
		if ((status&USERSTATUS_GHOST) != CRoleStatus())
		{
			this->SetRoleLock(false);
			this->ReplaceStatus(this->GetStatus() & ~USERSTATUS_CANNOTMOVE);
			m_timeGhost = ::TimeGet();

			int nDelay = this->GetGhostDelay();
			g_objImgNumCounter.Start(nDelay, -1, 1000, 0);
			if (g_objGameMap.GetType() & 0x80)
			{
				if (CorpsWarQuery()->GetState() == 0)
					CorpsWarQuery()->SetData04(false);
			}

			CMyPos posShow;
			posShow.x = CMyBitmap::GetScreenWidth()-80;
			posShow.y = CMyBitmap::GetScreenHeight()-130;
			g_objImgNumCounter.SetShowPos(posShow);
			OBJID idHowtoReborn = 100036;
			char szMsg[256];
			sprintf(szMsg, GameDataSetQuery()->GetStr(idHowtoReborn), nDelay);
			g_objGameMsg.AddMsg(_TXTATR_SYSTEM, szMsg);

			::PostCmd(CMD_GHOST_BEGIN);
		}
	}
	else
	{
		if ((status&USERSTATUS_GHOST) == CRoleStatus())
		{
			::PostCmd(CMD_REBORN);
			::PostCmd(CMD_GHOST_END);
			g_objImgNumCounter.End();
			if (CorpsWarQuery()->GetState() == 0 && (g_objGameMap.GetType() & 0x80))
				CorpsWarQuery()->ResetRevive();
		}
	}

	if (this->TestStatus(USERSTATUS_PK_PROTECT))
	{
		if ((status&USERSTATUS_PK_PROTECT) == CRoleStatus())
		{
			if (!g_objImgNumCounter.IsData5CZero())
			{
				g_objImgNumCounter.End();
				::PostCmd(CMD_NORMAL + 608, 0);
			}
		}
	}

	if (this->TestStatus(USERSTATUS_DIE))
	{
		if ((status&USERSTATUS_DIE) == CRoleStatus())
		{
			this->StandBy();
		}
	}
	else
	{
		if ((status&USERSTATUS_DIE) != CRoleStatus())
		{
			if (QueryAutoRun()->IsRunning())
				QueryAutoRun()->Stop();
			m_timeDie = ::TimeGet();
			this->QuitTrade();
			this->CloseTrade(false);
			g_objHero.SetIDMyTarget(ID_NONE);
			g_objHero.SetIDWhoAttackMe(ID_NONE);
			g_objHero.ClearPetTargets(0);
		}
	}

	if (this->TestStatus(USERSTATUS_DATA62))
	{
		if ((status&USERSTATUS_DATA62) == CRoleStatus())
			::PostCmd(CMD_NORMAL + 876, 0);
	}
	if (!this->TestStatus(USERSTATUS_DATA62))
	{
		if ((status&USERSTATUS_DATA62) != CRoleStatus())
			::PostCmd(CMD_NORMAL + 876, 1);
	}

	CPlayer::ReplaceStatus(status);
}
void CHero::AnnouncePetKey(int nKey, OBJID idStr)
{
	int nAmount = g_objHero.GetCallPetAmount();
	for (int i = 0; i < nAmount; i++)
	{
		CPet* pPet = g_objHero.GetPetByIndex(i);
		if (pPet && !pPet->IsDead() && pPet->TestKeyDeque(nKey))
		{
			char szMsg[256];
			sprintf(szMsg, GameDataSetQuery()->GetStr(idStr), pPet->GetName());
			g_objGameMsg.AddMsg(szMsg, _TXTATR_SYSTEM, 0xFF0000, 0, 0);
			break;
		}
	}
}
CHero::HeroMapValue* CHero::FindMap1238(CRoleStatus statusKey)
{
	MAP_DATA128::iterator it = m_mapData1238.find(statusKey);
	return it == m_mapData1238.end() ? NULL : &it->second;
}
void CHero::SetMap1238(CRoleStatus statusKey, const HeroMapValue& value)
{
	m_mapData1238[statusKey] = value;
}
CHero::HeroMapValue* CHero::FindMap1248(__int64 i64Key)
{
	MAP_DATA64::iterator it = m_mapData1248.find(i64Key);
	return it == m_mapData1248.end() ? NULL : &it->second;
}
void CHero::SetMap1248(__int64 i64Key, const HeroMapValue& value)
{
	m_mapData1248[i64Key] = value;
}
void CHero::EraseMap1248(__int64 i64Key)
{
	m_mapData1248.erase(i64Key);
}
void CHero::ClearMap1248()
{
	m_mapData1248.clear();
}
void CHero::SetKoPower(int nPower)
{
	s_nKoPower = nPower;
}
void CHero::SetData126C(DWORD dwTime)
{
	if (dwTime == 0)
	{
		m_dwData126C = 0;
		return;
	}
	DWORD dwSeconds = ((dwTime / 100) * 60 + dwTime % 100 + 3) * 60;
	m_dwData126C = (dwSeconds / 3600 % 24) * 100 + (dwSeconds % 3600) / 60;
}
void CHero::CreateLevelExp()
{
	char szDataFile[] = "ini/LevelExp.dat";
	char szKey[] = "★就这样被你蒸熟★";
	FILE* fp = fopen(szDataFile, "rb");
	MYASSERT(fp);
	m_setLevelExp.clear();
	int nAmount = 0;
	fread(&nAmount, 4, 1, fp);
	for(int i = 0; i < nAmount; i++)
	{
		LevelExpInfo info;
		fread(&info, sizeof(LevelExpInfo), 1, fp);
		info.nLevel	^= (int)szKey[(UINT)i%strlen(szKey)];
		info.i64Exp	^= (__int64)szKey[(UINT)i%strlen(szKey)];
		info.nType	^= (int)szKey[(UINT)i%strlen(szKey)];
		info.nData14	^= (int)szKey[(UINT)i%strlen(szKey)];
		info.nData18	^= (int)szKey[(UINT)i%strlen(szKey)];
		m_setLevelExp.push_back(info);
	}
	fclose(fp);
}
__int64 CHero::GetNextLevelExp(int nType, int nLevel)
{
	if(nLevel < 1)
		return 0;
	static int s_nLevelAmount0 = 0, s_nLevelAmount1 = 0;
	if (s_nLevelAmount0 == 0 || s_nLevelAmount1 == 0)
	{
		int nAmount0 = 0, nAmount1 = 0;
		for (UINT i = 0; i < m_setLevelExp.size(); i++)
		{
			if (m_setLevelExp[i].nType == 0)
				nAmount0++;
			if (m_setLevelExp[i].nType == 1)
				nAmount1++;
		}
		s_nLevelAmount0 = nAmount0;
		s_nLevelAmount1 = nAmount1;
		if (s_nLevelAmount0 == 0)
			s_nLevelAmount0 = -1;
		if (s_nLevelAmount1 == 0)
			s_nLevelAmount1 = -1;
	}
	if (nType == 0)
	{
		if (nLevel > s_nLevelAmount0)
			return 0;
	}
	else if (nLevel > s_nLevelAmount1)
		return 0;
	int nIndex;
	if (nType == 0)
		nIndex = nLevel - 1;
	else
		nIndex = (s_nLevelAmount1 < 0 ? 0 : s_nLevelAmount1) * (nType - 1) + nLevel + (s_nLevelAmount0 < 0 ? 0 : s_nLevelAmount0) - 1;
	if (nIndex < 0 || m_setLevelExp.empty() || (UINT)nIndex >= m_setLevelExp.size())
		return 0;
	LevelExpInfo info = m_setLevelExp[nIndex];
	if (info.nType == nType && info.nLevel == nLevel)
		return m_setLevelExp[nIndex].i64Exp;
	for(UINT i = 0; i < m_setLevelExp.size(); i++)
	{
		info = m_setLevelExp[i];
		if(info.nType == nType && info.nLevel == nLevel)
			return m_setLevelExp[i].i64Exp;
	}
	return 0;
}
BOOL CHero::HasLevelData14(int nLevel)
{
	for (UINT i = 0; i < m_setLevelExp.size(); i++)
	{
		LevelExpInfo info = m_setLevelExp[i];
		if (info.nType == 0 && info.nLevel == nLevel)
			return m_setLevelExp[i].nData14 > 0;
	}
	return false;
}
int CHero::GetLevelExpAmount(int nType)
{
	int nAmount = 0;
	for (UINT i = 0; i < m_setLevelExp.size(); i++)
	{
		if (m_setLevelExp[i].nType == nType)
			nAmount++;
	}
	return nAmount;
}
LevelExpInfo* CHero::GetLevelExpInfo(int nType, int nLevel)
{
	for (UINT i = 0; i < m_setLevelExp.size(); i++)
	{
		LevelExpInfo info = m_setLevelExp[i];
		if (info.nType == nType && info.nLevel == nLevel)
			return &m_setLevelExp[i];
	}
	return NULL;
}
CPet* CHero::GetPetByIndex(int nIndex)
{
	if(nIndex >= (int)m_setPetInfo.size())
		return NULL;
	return (CPet*)g_objPlayerSet.GetPlayer(m_setPetInfo[nIndex], false);
}
CPet* CHero::GetPetByIndex2(int nIndex)
{
	if (nIndex > (int)m_setPetInfo.size() - 1 || nIndex < 0)
		return NULL;
	return (CPet*)g_objPlayerSet.GetPlayer(m_setPetInfo[nIndex], false);
}

CPlayer* CHero::GetPetRole(OBJID idPet)
{
	int nAmount = m_setPetInfo.size();
	for(int i = 0; i < nAmount; i++)
	{
		if(m_setPetInfo[i] == idPet)
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_setPetInfo[i], false);
			if(pPlayer)
				return pPlayer;
		}
	}
	return NULL;
}
void CHero::LoadMusicInfo()
{
	m_setMusicInfo.setRangeMusicInfo.clear();
	m_setMusicInfo.strBgMusic = "";
	char pszIniFile[] = "ini/bgmusic.ini";
	char szTitle[256];
	sprintf(szTitle, "Map%d", g_objGameMap.GetIDDoc());
	char szStr[1024] = "";
	if(::IniStrGet(pszIniFile, szTitle, "Bgmusic", szStr))
		m_setMusicInfo.strBgMusic = szStr;
	int nAmount = 0;
	if(::IniDataGet(pszIniFile, szTitle, "RangMusicAmount", nAmount))
	{
		int nX = 0, nY = 0, nCx = 0, nCy = 0;
		for(int i = 0; i < nAmount; i ++)
		{
			char szSubtitle[64];
			sprintf(szSubtitle, "x%d", i);
			::IniDataGet(pszIniFile, szTitle, szSubtitle, nX);
			sprintf(szSubtitle, "y%d", i);
			::IniDataGet(pszIniFile, szTitle, szSubtitle, nY);
			sprintf(szSubtitle, "cx%d", i);
			::IniDataGet(pszIniFile, szTitle, szSubtitle, nCx);
			sprintf(szSubtitle, "cy%d", i);
			::IniDataGet(pszIniFile, szTitle, szSubtitle, nCy);
			sprintf(szSubtitle, "RangMusic%d", i);
			::IniStrGet(pszIniFile, szTitle, szSubtitle, szStr);
			RangeMusicInfo infoMusic;
			infoMusic.x = nX;
			infoMusic.y = nY;
			infoMusic.cx = nCx;
			infoMusic.cy = nCy;
			infoMusic.strMusic = szStr;
			m_setMusicInfo.setRangeMusicInfo.push_back(infoMusic);
		}
	}
	m_dwLastChangeMusicTimer = 0;
}
void CHero::DeleteRole()
{
	CMyPos posHero;
	this->GetPos(posHero);
	if (m_dwData62CC == 1)
	{
		::PostCmd(CMD_NORMAL + 1002, 0);
		return;
	}

	CMsgAction msg;
	if (msg.Create(this->GetID(), posHero.x, posHero.y, this->GetDir(), actionDelRole))
		msg.Send();
}

char* CHero::GetProfessionalName(DWORD dwIndex)
{
	return m_objProfessional.GetProfessionalName(dwIndex);
}
void CHero::SetPkMode(int nPkMode, BOOL bSubmit)
{
	if(bSubmit)
	{
		if (m_dwData62CC == 1 && nPkMode != 1)
		{
			::PostCmd(CMD_NORMAL + 1002, 0);
			m_nPkMode = 1;
			::PostCmd(CMD_CHANGEPKMODE);
			return;
		}
		CMsgAction msg;
		if(msg.Create(g_objHero.GetID(), 0, 0, 0, actionSetPkMode, nPkMode))
			msg.Send();
	}
	else
	{
		m_nPkMode = nPkMode;
		::PostCmd(CMD_CHANGEPKMODE);
	}
}
void CHero::AbortIntone()
{
	return;
	if(this->GetCommandType() == _COMMAND_INTONE)
	{
		if(this->GetCommandFlag())
			this->ResetActionData();
		CMsgInteract msg;
		if(msg.Create(INTERACT_ABORTMAGIC, this->GetID(), ID_NONE, 0, 0))
			msg.Send();
	}
}
void CHero::SetSyndicateRank(USHORT dwRank)
{
	if(this->GetSyndicateRank() != dwRank)
		::PostCmd(CMD_FLASH_SYNDICATE);
	this->CPlayer::SetSyndicateRank(dwRank);
}
BOOL CHero::CanPlaceMousePlayer()
{
	CASTLE_TASK* pTask = CastleManagerQuery()->GetTask(m_idData56F8);
	if (!pTask)
		return false;
	int nKind = CastleManagerQuery()->GetKind(pTask->idType);
	BOOL bOk = true;
	if (g_objGameMap.CanPlaceCastleMapObj())
	{
		if (m_dwData56F0 == 1 && pTask->dwAction == 1)
		{
			int nAmount = (WORD)CastleManagerQuery()->GetUnitAmount();
			if (nAmount >= CastleManagerQuery()->GetLevelValue())
			{
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(145571), _TXTATR_SYSTEM, 0xFF0000, 0, 0);
				return false;
			}
		}
	}
	else if (m_dwData56F0 == 1)
	{
		if (pTask->dwAction == 4 && nKind == 4)
			return bOk;
		const char* pszName = CastleManagerQuery()->GetUnitTypeName(pTask->idType);
		if (pszName)
		{
			char szMsg[256];
			sprintf(szMsg, GameDataSetQuery()->GetStr(145570), pszName);
			g_objGameMsg.AddMsg(szMsg, _TXTATR_SYSTEM, 0xFF0000, 0, 0);
		}
		bOk = false;
		m_dwData56F4 = ::TimeGet();
	}
	return bOk;
}
void CHero::ProcessMousePlayer()
{
	if(!n_bMousePlayerTerrain)
	{
		CPlayer* pPlayer = g_objPlayerSet.GetPlayer(MOUSE_PLAYER_ID);
		if(pPlayer)
		{
			pPlayer->Process(NULL);
			if(!m_bMousePlayerFixed)
			{
				CMyPos posMouseCell, posMouseScr, posMouseWorld;
				::MouseCheck(posMouseScr.x, posMouseScr.y);
				g_objGameMap.Mouse2Cell(posMouseScr.x, posMouseScr.y, posMouseCell.x, posMouseCell.y);
				pPlayer->SetPos(posMouseCell);

				if (m_dwData56F0 == 0)
				{
					g_objGameMap.Cell2World(posMouseCell.x, posMouseCell.y, posMouseWorld.x, posMouseWorld.y);
					pPlayer->SetWorldPos(posMouseWorld);
				}
				else if (m_dwData56F0 == 1)
				{
					g_objGameMap.SetCastleMapObjPos(MOUSE_PLAYER_ID, posMouseCell.x, posMouseCell.y);
				}
			}
		}
	}
	else
	{
		if(!m_bMousePlayerFixed)
		{
			CMyPos posMouseCell, posMouseScr;
			::MouseCheck(posMouseScr.x, posMouseScr.y);
			g_objGameMap.Mouse2Cell(posMouseScr.x, posMouseScr.y, posMouseCell.x, posMouseCell.y);
			if (m_dwData56F0 == 0)
			{
				g_objGameMap.SetTerrainNpcPos(MOUSE_PLAYER_ID, posMouseCell);
			}
			else if (m_dwData56F0 == 1)
			{
				g_objGameMap.SetCastleMapObjPos(MOUSE_PLAYER_ID, posMouseCell.x, posMouseCell.y);
			}
		}
	}
}
void CHero::ShowMousePlayerTip()
{
	if (::TimeGet() - m_dwData56F4 >= 3000)
		return;
	CMyPos posMouse, posCell, posScreen;
	::MouseCheck(posMouse.x, posMouse.y);
	g_objGameMap.Mouse2Cell(posMouse.x, posMouse.y, posCell.x, posCell.y);
	g_objGameMap.Cell2Screen(posCell.x, posCell.y, posScreen.x, posScreen.y);
	const char* pszTip = GameDataSetQuery()->GetStr(145572);
	::ShowTipText(pszTip, posScreen.x, posScreen.y, (UINT)strlen(pszTip) / 2, 0xFFFF0000, 0);
}
BOOL CHero::FixMousePlayer()
{
	m_dwData56F4 = 0;
	m_bMousePlayerFixed = true;
	::PostCmd(CMD_OPEN_PLACE_NPC_MODIFY_DIALOG);
	return true;
}
bool CHero::MoveCastleTask(OBJID id, const CMyPos* pPosCell)
{
	CASTLE_TASK* pTask = CastleManagerQuery()->GetTask(id);
	if (!pTask)
		return false;
	this->CreateMouseCastleObj(pTask);
	CastleManagerQuery()->CancelTask(id);
	m_bMousePlayerFixed = true;
	::PostCmd(CMD_OPEN_PLACE_NPC_MODIFY_DIALOG);
	::PostCmd(CMD_NORMAL + 1201, 0);
	return true;
}
BOOL CHero::IsMouseCastleTask(OBJID id)
{
	return m_idData56F8 == id;
}
void CHero::CreateMouseCastleObj(const CASTLE_TASK* pTask)
{
	if (!pTask)
		return;
	m_bMousePlayerFixed = false;
	m_dwData56F0 = 1;
	m_idData56F8 = pTask->id;
	m_dwData56FC = pTask->dwAction;
	g_objGameMap.DelCastleMapObj(MOUSE_PLAYER_ID);
	CMyPos posMouse, posCell;
	::MouseCheck(posMouse.x, posMouse.y);
	g_objGameMap.Screen2Cell(posMouse.x, posMouse.y, posCell.x, posCell.y);
	int nKind = CastleManagerQuery()->GetKind(pTask->idType);
	switch (nKind)
	{
	case 0:
		n_bMousePlayerTerrain = true;
		g_objGameMap.AddCastleMapObj(pTask->idType / 10, pTask->idType % 10, MOUSE_PLAYER_ID, pTask->nPosX, pTask->nPosY, 2);
		break;
	case 1:
		n_bMousePlayerTerrain = true;
		g_objGameMap.AddCastleMapObj(pTask->idType / 10, pTask->idType % 10, MOUSE_PLAYER_ID, pTask->nPosX, pTask->nPosY, 3);
		break;
	case 2:
		n_bMousePlayerTerrain = true;
		g_objGameMap.AddCastleMapObj(pTask->idType, pTask->idType, MOUSE_PLAYER_ID, pTask->nPosX, pTask->nPosY, 1);
		break;
	case 3:
	case 4:
		{
			CPlayer* pPlayer = new CPlayer;
			MYASSERT (pPlayer);
			const CastleUnitNameInfo* pInfo = MyGameDataImpQuery()->GetNpcInfo((pTask->idType / 10) % 1000);
			if (!pInfo)
				return;
			pPlayer->SetName(pInfo->strName.c_str());
			CMyPos posTask;
			posTask.x = pTask->nPosX;
			posTask.y = pTask->nPosY;
			pPlayer->SetPos(posTask);
			pPlayer->SetID(MOUSE_PLAYER_ID);
			pPlayer->Create(pInfo->dwLook, _ROLE_VIEW_ROLE);
			pPlayer->Disappear(0);
			pPlayer->SetRoleType(_ROLE_MOUSE_NPC);
			pPlayer->SetDir(pTask->idType % 10);
			g_objPlayerSet.AddPlayer(pPlayer);
			n_bMousePlayerTerrain = false;
			g_objGameMap.AddCastleRole(pPlayer, MOUSE_PLAYER_ID, pTask->idType, pTask->nPosX, pTask->nPosY, (nKind != 3) + 4);
		}
		break;
	}
	::PostCmd(CMD_OPEN_PLACE_NPC_INFO_DIALOG);
}
void CHero::CreateMousePlayer(int nLookType, BOOL bTerrain)
{
	m_dwData56F0 = 0;
	n_bMousePlayerTerrain = bTerrain;
	m_bMousePlayerFixed = false;

	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(MOUSE_PLAYER_ID);
	if(pPlayer)
		g_objPlayerSet.DelPlayer(MOUSE_PLAYER_ID);
	g_objGameMap.DeleteTerrainNpc(MOUSE_PLAYER_ID);
	if(!bTerrain)
	{
		pPlayer	=new CPlayer;
		MYASSERT (pPlayer);
		pPlayer->SetID(MOUSE_PLAYER_ID);
		pPlayer->SetName("");
		pPlayer->Create(nLookType, _ROLE_VIEW_TASKNPC);

		pPlayer->SetRoleType(_ROLE_MOUSE_NPC);
		NpcTypeInfo* pInfo = RoleDataQuery()->GetNpcTypeInfo(nLookType/10);
		MYASSERT(pInfo);
		pPlayer->SetDir(nLookType%10);
		pPlayer->m_objEffect.Add(pInfo->szEffectIndex, false, 0, pPlayer->GetLook());
		this->ProcessMousePlayer();
		g_objPlayerSet.AddPlayer(pPlayer);
	}
	else
	{
		CMyPos posCell;
		CMyPos posMouse;
		::MouseCheck(posMouse.x, posMouse.y);
		g_objGameMap.Screen2Cell(posMouse.x, posMouse.y, posCell.x, posCell.y);
		g_objGameMap.AddTerrainNpc(nLookType/10, nLookType%10, MOUSE_PLAYER_ID, posCell);
	}
	::PostCmd(CMD_OPEN_PLACE_NPC_INFO_DIALOG);
}
int CHero::GetMousePlayerDir(int nUnused)
{
	if (!n_bMousePlayerTerrain)
	{
		CPlayer* pPlayer = g_objPlayerSet.GetPlayer(MOUSE_PLAYER_ID);
		if (pPlayer)
			return pPlayer->GetDir();
		return 0;
	}
	if (m_dwData56F0 == 0)
		return g_objGameMap.GetTerrainNpcDir(MOUSE_PLAYER_ID);
	return g_objGameMap.GetCastleMapObjDir(MOUSE_PLAYER_ID);
}
int CHero::SetMousePlayerDir(int nDir)
{
	if (!n_bMousePlayerTerrain)
	{
		if (nDir < 0)
			nDir = 7;
		nDir = nDir % 8;
		CPlayer* pPlayer = g_objPlayerSet.GetPlayer(MOUSE_PLAYER_ID);
		if (pPlayer)
			pPlayer->SetDir(nDir);
		return nDir;
	}
	if (m_dwData56F0 == 0)
		return g_objGameMap.SetTerrainNpcDir(MOUSE_PLAYER_ID, nDir);
	return g_objGameMap.SetCastleMapObjDir(MOUSE_PLAYER_ID, nDir);
}
void CHero::PutMousePlayer()
{
	if (m_dwData56F0 == 0)
	{
		if (!n_bMousePlayerTerrain)
		{
			CPlayer* pPlayer = g_objPlayerSet.GetPlayer(MOUSE_PLAYER_ID);
			if (pPlayer)
			{
				CMsgNpcInfo msg;
				CMyPos posNpc;
				pPlayer->GetPos(posNpc);
				if (msg.Create(posNpc, (int)pPlayer->m_pIRoleView->GetVariable(_VAR_LOOK)))
					msg.Send();
				this->DelMousePlayer();
			}
		}
		else
		{
			CMyPos posCell;
			g_objGameMap.GetTerrainNpcPos(MOUSE_PLAYER_ID, posCell);
			g_objGameMap.GetTerrainNpcLook(MOUSE_PLAYER_ID);
		}
	}
	else if (m_dwData56F0 == 1)
	{
		int nLevel = g_objGameMap.GetCastleMapObjDir(MOUSE_PLAYER_ID);
		CMyPos posCell;
		g_objGameMap.GetCastleMapObjPos(MOUSE_PLAYER_ID, posCell);
		if (CastleManagerQuery()->GetTask(m_idData56F8))
		{
			switch (m_dwData56FC)
			{
			case 1:
				CastleManagerQuery()->ApplyBuild(m_idData56F8, (BYTE)nLevel, (WORD)posCell.x, (WORD)posCell.y);
				break;
			case 2:
			case 3:
				CastleManagerQuery()->ApplyChange(m_idData56F8, (BYTE)nLevel, (WORD)posCell.x, (WORD)posCell.y);
				break;
			case 4:
				CastleManagerQuery()->ApplyLevel(m_idData56F8, (BYTE)nLevel);
				break;
			}
		}
		this->DelMousePlayer();
	}
}
void CHero::DelMousePlayer()
{
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(MOUSE_PLAYER_ID);
	if(pPlayer)
		g_objPlayerSet.DelPlayer(MOUSE_PLAYER_ID);
	g_objGameMap.DeleteTerrainNpc(MOUSE_PLAYER_ID);
	g_objGameMap.DelCastleMapObj(MOUSE_PLAYER_ID);
	m_bMousePlayerFixed = true;
	m_idData56F8 = ID_NONE;
}
bool CHero::HasMousePlayer()
{
	return g_objPlayerSet.GetPlayer(MOUSE_PLAYER_ID) != NULL;
}
void CHero::DelNpc(OBJID idNpc)
{
	CMsgNpc msg;
	if(msg.Create(EVENT_DELNPC, idNpc))
		msg.Send();
}
BOOL CHero::IsTransform()
{
	if(!m_pIRoleView)
		return false;
	return m_pIRoleView->GetVariable(_VAR_LOOKCLONE);
}
void CHero::BeginTransForm(DWORD dwMagicType, DWORD dwLevel)
{
	MagicTypeInfo infoMagic;
	if(!CMagic::s_objMagicData.GetMagicTypeInfo(dwMagicType, dwLevel, infoMagic))
		return;
	if(infoMagic.dwActionSort != MAGICSORT_TRANSFORM)
		return;
	m_dwTransformDuration = infoMagic.dwDuration*1000;
	m_dwTransformBegin = ::TimeGet();
}
void  CHero::BeginFly(DWORD dwMagicType, DWORD dwLevel)
{
	MagicTypeInfo infoMagic;
	if(!CMagic::s_objMagicData.GetMagicTypeInfo(dwMagicType, dwLevel, infoMagic))
		return;
	if((infoMagic.dwFlags & 1) == 0)
		return;
	m_dwFlyDuration = infoMagic.dwDuration*1000;
	m_dwFlyBegin = ::TimeGet();
}
void	CHero::ShowFly()
{
}

void CHero::ShowTransform()
{
	if(!this->IsTransform())
	{
		m_dwTransformDuration = 0;
		return;
	}
	else
	{
		DWORD dwTimePass = ::TimeGet()-m_dwTransformBegin;
		if(dwTimePass > m_dwTransformDuration)
			return;
		CMyPos posTF;
		posTF.x = CMyBitmap::GetScreenWidth()-200;
		posTF.y = CMyBitmap::GetScreenHeight()-220;
		m_objImgNumber.SetShowPos(posTF);

		char szInfo[256] = "";
		if(m_dwTransformDuration/1000 > 100)
			sprintf(szInfo, "%03u", (m_dwTransformDuration - dwTimePass)/1000);
		else
			sprintf(szInfo, "%02u", (m_dwTransformDuration - dwTimePass)/1000);
		m_objImgNumber.SetString(szInfo);

		m_objImgNumber.SetScalePercent(130);
		if((m_dwTransformDuration - dwTimePass)/1000 < 10)
			m_objImgNumber.SetColor(_COLOR_RED, 0x99);
		else
			m_objImgNumber.SetColor(_COLOR_YELLOW, 0x77);
		m_objImgNumber.Show();
	}
}
void CHero::ProcessAbortTransformDialog()
{
	BOOL bShow = true;

	if(! this->IsTransform() || m_pIRoleView->GetVariable(_VAR_LOOKCLONE) == 98 || m_pIRoleView->GetVariable(_VAR_LOOKCLONE) == 99)
		bShow = false;
	if(this->IsDead())
		bShow = false;
	DWORD dwTimePass = ::TimeGet()-m_dwTransformBegin;
	const DWORD dwShowDelay = 30*1000;
	if(dwTimePass < dwShowDelay)
		bShow = false;
	if(m_bShowAbortTransformDialog != bShow)
	{
		m_bShowAbortTransformDialog = bShow;
		if(!bShow)
		{
			::PostCmd(CMD_CLOSE_ABORT_TRANSFORM_DLG);
		}
		else
		{
			::PostCmd(CMD_OPEN_ABORT_TRANSFORM_DLG);
		}
	}
}

void CHero::ApplyLanding()
{
}
void CHero::SendAction2624(DWORD dwData)
{
	CMsgAction msg;
	if (msg.CreateData(1, this->GetID(), dwData, action2624))
		msg.Send();
}
void CHero::SendAction2624Ex(DWORD dwData)
{
	CMsgAction msg;
	if (msg.CreateData(1, 1, dwData, action2624))
		msg.Send();
}

void CHero::ShowArrow(int nOffset)
{
	if(!this->HaveBow())
		return;
	int nArrowAmount = 0;
	CItem* pItem = this->GetEquipment(ITEMPOSITION_WEAPONL);
	if(pItem && pItem->GetTypeID()/10000 == 105)
	{
		nArrowAmount = pItem->GetAmount();
	}
	IAni* pAni = GameDataSetQuery()->GetDataAni("ani/common.ani", "NoArrow");

	if(pAni)
	{
		CMyPos posShow;
		posShow.x = 135;
		posShow.y = CMyBitmap::GetScreenHeight() - 126;
		pAni->Show(0, posShow.x, posShow.y);
		char szAmount[64];
		sprintf(szAmount, "%d", nArrowAmount);
		CMyBitmap::ShowString(posShow.x-1, posShow.y-1, 0xff000000, szAmount);
		CMyBitmap::ShowString(posShow.x, posShow.y, 0xffffffff, szAmount);
	}
}
OBJID	CHero::GetSpecialTarget()
{
	return m_idSpecialTarget;
}
CPet* CHero::GetPetByItemID(OBJID idItem)
{
	int nAmount = m_setPetInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CPet* pPet = (CPet*)g_objPlayerSet.GetPlayer(m_setPetInfo[i]);
		if(pPet && pPet->GetItemID() == idItem)
			return pPet;
	}
	return NULL;
}
CPet* CHero::GetPet(OBJID idPet, int nSource)
{
	if (nSource == 1)
	{
		int nAmount = (int)m_setPet2.size();
		for (int i = 0; i < nAmount; i++)
		{
			if (m_setPet2[i]->GetID() == idPet)
				return m_setPet2[i];
		}
		return NULL;
	}
	if (nSource != 0)
		return NULL;
	int nAmount = m_setPet.size();
	for(int i = 0; i < nAmount; i ++)
	{
		if(m_setPet[i]->GetID() == idPet)
			return m_setPet[i];
	}
	return NULL;
}
CPet* CHero::GetPetByItem(OBJID idItem, int nSource)
{
	if (nSource == 1)
	{
		int nAmount = (int)m_setPet2.size();
		for (int i = 0; i < nAmount; i++)
		{
			CPet* pPet = m_setPet2[i];
			if (pPet && pPet->GetItemID() == idItem)
				return pPet;
		}
		return NULL;
	}
	if (nSource != 0)
		return NULL;
	int nAmount = m_setPet.size();
	for(int i = 0; i < nAmount; i ++)
	{
		if(m_setPet[i] && m_setPet[i]->GetItemID() == idItem)
			return m_setPet[i];
	}
	return NULL;
}
void	CHero::AddPet(OBJID idPet)
{
	int nAmount = m_setPetInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		if(m_setPetInfo[i] == idPet)
			return;
	}
	m_idData5BB8 = idPet;
	m_setPetInfo.push_back(idPet);
	::PostCmd(0x46B, 1);
}
void	CHero::DelPet(OBJID idPet)
{
	int nAmount = m_setPetInfo.size();
	for(int i = nAmount-1; i >= 0; i --)
	{
		if(m_setPetInfo[i] == idPet)
		{
			m_setPetInfo.erase(m_setPetInfo.begin() + i);
			::PostCmd(0x46B, 2);
			return;
		}
	}
}
void	CHero::ClearPet()
{
	m_setPetInfo.clear();
}
BOOL	CHero::CheckPet(OBJID idPet)
{
	int nAmount = m_setPetInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		OBJID idMyPet = m_setPetInfo[i];
		if(idMyPet == idPet)
			return true;
	}
	return false;
}
void CHero::SetActionMessage(const char* pszStr)
{
	if(!pszStr)
		return;
	if(strlen(pszStr) >= _MAX_STRING)
		return;
	strcpy(m_szActionMessage, pszStr);
	for (UINT i = 0; i < strlen(m_szActionMessage); i++)
	{
		if (m_szActionMessage[i] == '~')
			m_szActionMessage[i] = ' ';
	}
}
char* CHero::GetActionMessage()
{
	return m_szActionMessage;
}
void CHero::ProcessLifeForeCast()
{
	if(m_dwLifeForeCast != this->GetData(CPlayer::_PLAYER_LIFE) && (::TimeGet() - m_dwLastLifeSync > 3000))
		m_dwLifeForeCast = this->GetData(CPlayer::_PLAYER_LIFE);
}
void CHero::SetData(DWORD dwDataType, DWORD dwData)
{
	if(dwDataType == CPlayer::_PLAYER_LIFE)
	{
		DWORD dwOldLife = this->GetData(CPlayer::_PLAYER_LIFE);
		if(dwOldLife < dwData)
			m_dwLastLifeSync = ::TimeGet();
		if(dwOldLife > dwData)
			m_dwLifeForeCast -= (dwOldLife - dwData);
	}
	CPlayer::SetData(dwDataType, dwData);
}
void CHero::EvolveEudemon(OBJID idPetItem, int nMode)
{
	CMsgItem msg;
	if(msg.Create(idPetItem, nMode, 0x1C))
		msg.Send();
}
void CHero::SendDialogAction(DWORD dwData0, DWORD dwData1, int nMode)
{
	CMsgAction msg;
	switch(nMode)
	{
	case 0:
		if(msg.CreateData(m_dwData1680, dwData0, dwData1, action260E))
			msg.Send();
		break;
	case 1:
		if(msg.CreateData(m_dwData1680, dwData0, dwData1, action2611))
			msg.Send();
		break;
	case 2:
		if(msg.CreateData(m_dwData1680, dwData0, dwData1, action2612))
			msg.Send();
		break;
	case 3:
		if(msg.CreateData(m_dwData1680, dwData0, dwData1, actionProbeResult))
			msg.Send();
		break;
	case 4:
		if(msg.CreateData(m_dwData1680, dwData0, dwData1, action2622))
			msg.Send();
		break;
	case 6:
		if(msg.Create(dwData0, this->GetID(), (USHORT)0x261C))
			msg.Send();
		break;
	}
}
void CHero::ReboneEudemon(OBJID idPetItem, OBJID idGem)
{
	CMsgItem msg;
	if(msg.Create(idPetItem, idGem, 0x1D))
		msg.Send();
}
void CHero::EnhanceEudemon(OBJID idPetItem, OBJID idGem)
{
	CMsgItem msg;
	if(msg.Create(idPetItem, idGem, 0x1E))
		msg.Send();
}
void CHero::CallEudenmon(OBJID idPetItem, int nSource)
{
	this->SendPetAction263C(idPetItem);
	CPet* pPet = this->GetPetByItem(idPetItem, 0);
	if (!pPet)
		return;
	if(this->TestStatus(USERSTATUS_SORB_REFLECT) && pPet->m_bFlag1224)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(142257));
		return;
	}
	if (nSource == 0)
	{
		CItem* pItem = g_objHero.GetItem(idPetItem, true);
		if (pItem && pItem->IsListedType())
		{
			int nCount = 0;
			for (int i = 0; i < (int)g_objHero.m_setPetInfo.size(); i++)
			{
				CPet* pCalled = g_objHero.GetPetByIndex(i);
				if (!pCalled)
					continue;
				CItem* pCalledItem = g_objHero.GetItem(pCalled->GetItemID(), true);
				if (pCalledItem && pCalledItem->IsListedType())
					nCount++;
			}
			for (int j = 0; j < g_objHero.GetPetItemAmount(); j++)
			{
				CItem* pKeptItem = g_objHero.GetItem(g_objHero.GetPetItemID(j), true);
				if (pKeptItem && pKeptItem->IsListedType())
					nCount++;
			}
			if (nCount >= 2)
			{
				g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(160490));
				return;
			}
		}
	}
	CMsgItem msg;
	if(msg.Create(idPetItem, 0x1F))
		msg.Send();
}
void CHero::RenameEudenmon(OBJID idPetItem, char* petName)
{
	CMsgName msg;
	if(msg.Create(NAMEACT_CHANGE_EUDEMON_NAME, petName, idPetItem))
		msg.Send();
}
void CHero::KillEudenmon(OBJID idPetItem)
{
	CMsgItem msg;
	if(msg.Create(idPetItem, 0x20))
		msg.Send();
}
void CHero::AttachEudemon(OBJID idPetItem)
{
	CMsgItem msg;
	if(msg.Create(idPetItem, 0x23))
		msg.Send();
	this->SendPetAction263C(idPetItem);
}
void CHero::UnAttachEudemon(OBJID idPetItem)
{
	CMsgItem msg;
	if(msg.Create(idPetItem, 0x24))
		msg.Send();
}
void CHero::CollectRes(OBJID idRes)
{
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idRes);
	if(this->IsMoving())
		return;
	OBJID idItem = this->GetRWeapon();
	if(idItem/1000 != 470)
	{
		const OBJID idStr = 100167;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(idStr));
		return;
	}
	m_Info.cmdProc.idTarget = idRes;
	if(pPlayer)
		this->LockAttack(pPlayer, false, true, true);
}
void CHero::ProcessMusic()
{
	std::string strMusic = "";
	int nAmount = m_setMusicInfo.setRangeMusicInfo.size();
	int i;
	for(i = 0; i < nAmount; i ++)
	{
		RangeMusicInfo infoMusic = m_setMusicInfo.setRangeMusicInfo[i];
		CMyPos posHero;
		this->GetPos(posHero);
		if(posHero.x > infoMusic.x && posHero.y > infoMusic.y
			&& posHero.x < (infoMusic.x + infoMusic.cx)
			&& posHero.y < (infoMusic.y + infoMusic.cy))
		{
			strMusic = infoMusic.strMusic;
			break;
		}
	}
	if(i >= nAmount)
		strMusic = m_setMusicInfo.strBgMusic;
	if(strMusic != m_strCurrentMusic)
	{
		if(m_dwLastChangeMusicTimer != 0)
			m_dwLastChangeMusicTimer = ::TimeGet();
		else
			m_dwLastChangeMusicTimer = 1;
		m_strCurrentMusic = strMusic;
	}
	if(!m_dwData4F9C)
		return;

	if(::TimeGet() - m_dwLastChangeMusicTimer > 1000*4)
	{
		if(m_strCurrentMusicPlay != m_strCurrentMusic)
		{
			::DXCloseAllMedia();
			m_strCurrentMusicPlay = m_strCurrentMusic;
			if(m_strCurrentMusic != "")
			{
				::DXPlayMedia((char*)m_strCurrentMusic.c_str(), 99999999);
				::DXSetMusicVolume(m_nMusicVolume);
			}
		}
		else
		{
			DWORD dwRest = ::TimeGet() - m_dwLastChangeMusicTimer-1000*4;
			if(dwRest > 2000)
				return;
			if(dwRest >= 1000)
				::DXSetMusicVolume(m_nMusicVolume);
			else
				::DXSetMusicVolume((DWORD)m_nMusicVolume*dwRest/1000);
		}
	}
	else if(::TimeGet() - m_dwLastChangeMusicTimer > 1000*3)
	{
		if(m_nMusicVolume <= 0)
			return;
		DWORD dwRest = ::TimeGet() - m_dwLastChangeMusicTimer-1000*3;
		if(dwRest >= 1000)
			::DXSetMusicVolume(0);
		else
			::DXSetMusicVolume((1000-dwRest)*(DWORD)m_nMusicVolume/1000);
	}
}
void CHero::SetIDWhoAttackMe(OBJID id)
{
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(id);
	if (id && pPlayer)
	{
		OBJID idPlayer = pPlayer->GetID();
		if ((idPlayer >= 1000000 && idPlayer <= 1999999999) || (idPlayer >= 2000000000 && idPlayer <= 3999999999u))
			::PostCmd(CMD_NORMAL + 420, 0);
	}
	m_idWhoAttackMe = id;
	m_dwTimeWhoAttackMe = ::TimeGet();
}
void CHero::SetIDMyTarget(OBJID id)
{
	m_idMyTarget = id;
	int nAmount = m_setPetInfo.size();
	for(int i = 0; i < nAmount; i ++)
	{
		CPet* pPet = (CPet*)g_objPlayerSet.GetPlayer(m_setPetInfo[i]);
		if(pPet)
			pPet->SetHeroTarget(m_idMyTarget);
	}
}
void CHero::SendAction259C()
{
	CMyPos posHero;
	this->GetPos(posHero);
	CMsgAction msg;
	if(msg.Create(this->GetID(), posHero.x, posHero.y, this->GetDir(), (USHORT)0x259C))
		msg.Send();
}
void CHero::SendAction261A(DWORD dwData, BOOL bSelf, DWORD dwFirst)
{
	CMsgAction msg;
	if(bSelf)
	{
		if(msg.CreateData(dwFirst, this->GetID(), dwData, action261A))
			msg.Send();
	}
	else
	{
		if(msg.CreateData(1, this->GetID(), dwData, (USHORT)0x2610))
			msg.Send();
	}
}
void CHero::SendPackage78Action4(DWORD dwData, DWORD dwData0A)
{
	CMsgEudPackage msg;
	if (msg.Create(4, 0x78, this->GetData1C60(), dwData, dwData0A))
		msg.Send();
	g_objHero.QueryData5E10(1);
}
void CHero::SendPackage78ActionB(DWORD dwData)
{
	CMsgEudPackage msg;
	if (msg.Create(0x0B, 0x78, 1, 1, dwData))
		msg.Send();
}
DWORD* CHero::GetMsg2050Data(OBJID idItem)
{
	if (idItem == ID_NONE)
		return g_dwMsg2050Data;
	CPet* pPet = g_objHero.GetPetByItem(idItem, 1);
	if (pPet)
		return (DWORD*)pPet->GetRecord145C();
	return NULL;
}
void CHero::SendAction259D()
{
	CMsgAction msg;
	if(msg.Create(this->GetID(), action259D))
		msg.Send();
}
void CHero::SendAction259E()
{
	CMsgAction msg;
	if(msg.Create(this->GetID(), action259E))
		msg.Send();
}
void CHero::AddRadarMark(OBJID idMap, int nType, DWORD dwData, int nPosX, int nPosY)
{
	for(int i = (int)m_setRadarMark.size() - 1; i >= 0; i --)
	{
		if(m_setRadarMark[i]->dwData == dwData)
			m_setRadarMark.erase(m_setRadarMark.begin() + i);
	}
	RadarMarkInfo* pMark = new RadarMarkInfo;
	pMark->nType = nType;
	pMark->dwData = dwData;
	pMark->nPosX = nPosX;
	pMark->nPosY = nPosY;
	pMark->idMap = idMap;
	m_setRadarMark.push_back(pMark);
}
void CHero::DelRadarMark(DWORD dwData)
{
	int nAmount = (int)m_setRadarMark.size();
	for(int i = 0; i < nAmount; i ++)
	{
		RadarMarkInfo* pMark = m_setRadarMark[i];
		if(pMark && pMark->dwData == dwData)
		{
			delete pMark;
			m_setRadarMark.erase(m_setRadarMark.begin() + i);
			return;
		}
	}
}
static const int s_nGemPosition[6] = {1, 2, 3, 4, 7, 8};
static void GemPoints(unsigned char ucGem, int& nPoint, int& nLow, int& nSuper, int& nGem)
{
	static const unsigned char s_ucCase[15] = {0, 1, 2, 4, 4, 3, 4, 4, 3, 4, 4, 3, 4, 4, 3};
	if(ucGem == 0 || ucGem == 0xFF)
		return;
	int nCase = 4;
	if((unsigned int)ucGem - 0x10 <= 14)
		nCase = s_ucCase[ucGem - 0x10];
	switch(nCase)
	{
	case 0:
		nPoint += 1;
		nLow ++;
		break;
	case 1:
		nPoint += 3;
		nLow ++;
		break;
	case 2:
		nPoint += 5;
		nLow ++;
		nSuper ++;
		break;
	case 3:
		nSuper ++;
		break;
	}
	nGem ++;
}
int CHero::GetEquipGemPoints(int* pGem, int* pSuper, int* pLow)
{
	*pSuper = 0;
	*pLow = 0;
	int nPoint = 0;
	*pGem = 0;
	for(int i = 0; i < 6; i ++)
	{
		CItem* pItem = this->GetEquipment(s_nGemPosition[i]);
		if(!pItem)
			continue;
		int nItemPoint = 0, nItemLow = 0, nItemSuper = 0, nItemGem = 0;
		GemPoints(pItem->GetGem1(), nItemPoint, nItemLow, nItemSuper, nItemGem);
		GemPoints(pItem->GetGem2(), nItemPoint, nItemLow, nItemSuper, nItemGem);
		if(pItem->GetAmount() > 0)
		{
			nPoint += nItemPoint;
			*pSuper += nItemSuper;
			*pLow += nItemLow;
		}
		*pGem += nItemGem;
	}
	return nPoint;
}
int CHero::GetEquipSetBonus(int* pQuality, int* pLevelShort, int* pAddition, int* pGem, int* pFull)
{
	int nQuality = 0, nLevelShort = 0, nGem = 0;
	BOOL bFull = true;
	int nAddition = 0xFF;
	for(int i = 0; i < 6; i ++)
	{
		CItem* pItem = this->GetEquipment(s_nGemPosition[i]);
		if(!pItem)
		{
			bFull = false;
			nAddition = 0;
			continue;
		}
		switch(pItem->GetQuality())
		{
		case 1:	nQuality += 1;	break;
		case 2:	nQuality += 2;	break;
		case 3:	nQuality += 3;	break;
		case 4:	nQuality += 4;	break;
		}
		if((int)pItem->GetAddition() < nAddition)
			nAddition = pItem->GetAddition();
		if(pItem->GetGem1() != 0)
			nGem ++;
		if(pItem->GetGem2() != 0)
			nGem ++;
		DWORD dwType = pItem->GetTypeID();
		ItemTypeInfo infoItem;
		if(!CItem::s_ItemData.GetItemTypeInfo(dwType + 10, infoItem) || (DWORD)infoItem.ucRequiredLevel > this->GetLev())
			nLevelShort ++;
	}
	*pFull = bFull;
	*pLevelShort = nLevelShort;
	*pGem = nGem;
	*pQuality = nQuality;
	*pAddition = nAddition;
	return *pQuality + *pLevelShort + *pGem + nAddition;
}
int CHero::GetPetPackageBonus()
{
	int nBonus = 0;
	int nAmount = g_objHero.GetPetPackageAmount();
	for(int i = 0; i < nAmount; i ++)
	{
		CItem* pItem = g_objHero.GetPetPackageItem(i);
		BOOL bGrown = (int)pItem->GetData274() > 0 || pItem->GetTypeID()%10 != 0;
		if(!bGrown)
			continue;
		if(!g_objHero.GetPetByItemID(pItem->GetID()) && !g_objHero.HasPetItem(pItem->GetID()))
			continue;
		if(pItem->TestStatus(2) || pItem->TestStatus(4) || pItem->IsMonsterDie())
		{
			int nData = (int)pItem->GetData2B0() / 100 - 2;
			nBonus += nData >= 0 ? nData : 0;
		}
		else
		{
			int nData = (int)pItem->GetData2B0() / 100;
			if(nData >= 0)
				nBonus += nData;
		}
	}
	return nBonus;
}
int CHero::GetLevTotal()
{
	int nLev = (int)this->GetLev() + this->GetLevelBonus() + this->GetNobilityPenalty();
	return nLev > 0 ? nLev : 0;
}
int CHero::GetRealmEffectValue()
{
	CRealmSet* pRealmSet = FeatureHubQuery()->GetRealmSet();
	if(pRealmSet)
		return pRealmSet->GetEffectValue();
	return 0;
}
const __int64	USERSTATUS_DATA63	=(__int64)0x8000000000000000;
int CHero::GetNobilityPenalty()
{
	if(!this->TestStatus(USERSTATUS_DATA63))
		return 0;
	return -(int)QueryNobility()->GetBattleInfo()->dwBattle;
}
int CHero::GetLevelBonus()
{
	int nGem = 0, nSuper = 0, nLow = 0;
	int nGemPoint = this->GetEquipGemPoints(&nGem, &nSuper, &nLow);
	int nQuality = 0, nLevelShort = 0, nAddition = 0, nSetGem = 0, nFull = 0;
	int nBonus = this->GetEquipSetBonus(&nQuality, &nLevelShort, &nAddition, &nSetGem, &nFull) + nGemPoint + nSuper;
	nBonus += this->GetPetRankBonus();
	nBonus += (int)QueryPotencyShare()->GetPotency();
	nBonus += this->GetPetPackageBonus();
	nBonus += this->GetSynTotemBonus();
	nBonus += (int)this->GetData5E28();
	nBonus += (int)QueryNobility()->GetData08();
	nBonus += this->GetRealmEffectValue();
	int nDataA0 = 0;
	if(FeatureHubQuery()->GetDataA0() >= 0)
		nDataA0 = FeatureHubQuery()->GetDataA0();
	nBonus += CounsellorQuery()->GetPotency() + nDataA0;
	return (int)FeatureHubQuery()->GetData1B8() + nBonus;
}
int CHero::GetSynTotemBonus()
{
	if(!this->GetSydicateID())
		return 0;
	IRoleDataEx* pRoleDataEx = RoleDataQueryEx();
	int nPower = (int)pRoleDataEx->GetTotemPower((USHORT)this->GetSyndicateRank());
	return QuerySynTotem()->GetData94() * nPower / 100;
}
DWORD CHero::GetData5E28()
{
	if(!this->TestStatus(USERSTATUS_FRENZY2))
		m_dwData5E28 = 0;
	return m_dwData5E28;
}
void CHero::SendItemAction(DWORD dwData, OBJID id, int nMode, BOOL bTeam)
{
	CMsgItem msg;
	if(nMode == 0)
	{
		if(msg.Create(id, dwData, 0x32))
			msg.Send();
	}
	else if(nMode == 1)
	{
		m_ucTeamExpFlags |= 4;
		if(bTeam)
		{
			if(msg.CreateEx(id, 1, 0x3F, dwData))
				msg.Send();
		}
		else
		{
			if(msg.CreateEx(id, m_dwData1680, 0x33, dwData))
				msg.Send();
		}
	}
	else
	{
		if(msg.Create(id, dwData, 0x3E))
			msg.Send();
	}
}
void CHero::SendAction2615(DWORD dwFirst, DWORD dwData)
{
	CMsgAction msg;
	if(msg.CreateData(dwFirst, this->GetID(), dwData, action2615))
		msg.Send();
}
void CHero::SendAction2613(DWORD dwFirst, DWORD dwData)
{
	CMsgAction msg;
	if(msg.CreateDir(this->GetID(), dwFirst, dwData, 0, action2613))
		msg.Send();
}
void CHero::SendAction2614(USHORT usDir)
{
	CMsgAction msg;
	if(msg.CreateDir(this->GetID(), m_dwData5248, 1, usDir, action2614))
		msg.Send();
}
void CHero::SendItemAction38(OBJID id)
{
	if(m_dwData62CC == 1)
	{
		::PostCmd(CMD_NORMAL + 1002, 0);
		return;
	}
	CMsgItem msg;
	if(msg.CreateEx(id, 0, 0x38, m_dwData1680))
		msg.Send();
}
void CHero::SendItemAction36(int nMode, OBJID id, DWORD dwData)
{
	CMsgItem msg;
	if(nMode == 1)
	{
		if(msg.CreateEx(id, 0, 0x36, dwData))
			msg.Send();
	}
	else if(nMode == 2)
	{
		if(msg.CreateEx(id, 1, 0x36, dwData))
			msg.Send();
	}
}
static BOOL IsListEudemonItem(CItem* pItem)
{
	return pItem->GetTypeID() % 10000000 / 10000 == 107;
}
CItem* CHero::GetListItem(int nIndex, int nList)
{
	switch(nList)
	{
	case 0:
		return this->GetPetPackageItem(nIndex);
	case 1:
		return this->GetItem4628ByIndex(nIndex);
	case 2:
		return this->GetPackageItemByIndex(nIndex);
	case 3:
		return this->GetPackageItemByIndex(nIndex);
	case 4:
		{
			int nAmount = (int)m_objBooth.GetItemAmount();
			int nCount = 0;
			for(int i = 0; i < nAmount; i ++)
			{
				CItem* pItem = m_objBooth.GetItemByIndex(i);
				if(pItem && IsListEudemonItem(pItem))
				{
					if(nCount == nIndex)
						return pItem;
					nCount ++;
				}
			}
		}
		return NULL;
	case 5:
		{
			int nAmount = m_objTrade.GetPlayerItemAmount();
			int nCount = 0;
			for(int i = 0; i < nAmount; i ++)
			{
				CItem* pItem = m_objTrade.GetPlayerItemByIndex(i);
				if(pItem && IsListEudemonItem(pItem))
				{
					if(nCount == nIndex)
						return pItem;
					nCount ++;
				}
			}
		}
		return NULL;
	case 6:
		{
			int nAmount = (int)m_objBooth2.GetItemAmount();
			for(int i = 0; i < nAmount; i ++)
			{
				CItem* pItem = m_objBooth2.GetItemByIndex(i);
				if(pItem && IsListEudemonItem(pItem) && i == nIndex)
					return pItem;
			}
		}
		return NULL;
	}
	return NULL;
}
CItem* CHero::GetItemBySource(OBJID idItem, int nSource)
{
	if(nSource == 0)
		return this->GetItem(idItem, false);
	if(nSource == 1)
		return this->GetItem4628(idItem);
	if(nSource == 2)
		return this->GetPackageItem(idItem);
	if(nSource == 3)
		return this->GetPackageItem(idItem);
	if(nSource == 4)
		return m_objBooth.GetItem(idItem);
	if(nSource == 5)
		return m_objTrade.GetPlayerItem(idItem);
	if(nSource == 6)
		return m_objBooth2.GetItem(idItem);
	return NULL;
}
int CHero::GetListItemAmount(int nList)
{
	if(nList == 0)
		return g_objHero.GetPetPackageAmount();
	if(nList == 1)
		return g_objHero.GetItem4628Amount();
	if(nList == 2)
	{
		if(g_objHero.GetPackageType() != 0x32 && g_objHero.GetPackageType() != 0x6E)
			return 0;
		return g_objHero.GetPackageItemAmount();
	}
	if(nList == 3)
		return g_objHero.GetPackageItemAmount();
	int nCount = 0;
	if(nList == 4)
	{
		int nAmount = (int)m_objBooth.GetItemAmount();
		for(int i = 0; i < nAmount; i ++)
		{
			CItem* pItem = m_objBooth.GetItemByIndex(i);
			if(pItem && IsListEudemonItem(pItem))
				nCount ++;
		}
	}
	else if(nList == 5)
	{
		int nAmount = m_objTrade.GetPlayerItemAmount();
		for(int i = 0; i < nAmount; i ++)
		{
			CItem* pItem = m_objTrade.GetPlayerItemByIndex(i);
			if(pItem && IsListEudemonItem(pItem))
				nCount ++;
		}
	}
	else if(nList == 6)
	{
		int nAmount = (int)m_objBooth2.GetItemAmount();
		for(int i = 0; i < nAmount; i ++)
		{
			CItem* pItem = m_objBooth2.GetItemByIndex(i);
			if(pItem && IsListEudemonItem(pItem))
				nCount ++;
		}
	}
	return nCount;
}
void CHero::SendAction2620(DWORD dwData0, DWORD dwData1)
{
	CMsgAction msg;
	if(msg.Create(m_dwData1680, dwData0, dwData1, action2620))
		msg.Send();
}
static bool PetOrderLess(const CHero::PetOrderInfo& a, const CHero::PetOrderInfo& b)
{
	return a.fValue < b.fValue;
}
void CHero::ProcessPetOrder()
{
	if(!m_bData528C)
		return;
	int nAmount = this->GetPetItemAmount();
	if(::TimeGet() - m_dwData5288 <= 5000 && (int)m_setPetOrder.size() == nAmount)
		return;
	if(m_bData5284)
	{
		if(this->GetPetItemAmount() == 0)
			return;
		m_dwData5288 = ::TimeGet();
		m_bData5284 = 0;
	}
	int nLev = g_objPlayerSet.GetMaxMonsterLevel();
	if(nLev < 0)
		nLev = this->GetLev();
	if(m_nData5290 == nLev && (int)m_setPetOrder.size() == nAmount)
		return;
	m_nData5290 = nLev;
	m_setPetOrder.clear();
	for(int i = 0; i < nAmount; i ++)
	{
		CItem* pItem = g_objHero.GetItem(this->GetPetItemID(i), true);
		if(!pItem)
			continue;
		int nDelta = nLev - pItem->GetAmountLimit() - this->GetLevelBonus();
		int nDisdain = 0;
		RoleDataQuery()->GetDisdain(nDelta, &nDisdain);
		int nValue;
		if(pItem->GetTypeID()%10 == 0 && pItem->GetData274() == 0)
			nValue = pItem->GetData2C0()/100%100;
		else
			nValue = pItem->GetDefense();
		PetOrderInfo info;
		info.dwData = 0;
		info.fValue = (float)nValue / (nDisdain + 100);
		info.idItem = pItem->GetID();
		m_setPetOrder.push_back(info);
	}
	std::sort(m_setPetOrder.begin(), m_setPetOrder.end(), PetOrderLess);

	BOOL bSame = true;
	nAmount = this->GetPetItemAmount();
	for(int j = 0; j < nAmount; j ++)
	{
		if(j >= (int)m_setPetOrder.size() || this->GetPetItemID(j) != m_setPetOrder[j].idItem)
			bSame = false;
	}
	if(bSame)
		return;
	DWORD k;
	for(k = 0; k < m_setPetOrder.size(); k ++)
		g_objHero.UnAttachEudemon(m_setPetOrder[k].idItem);
	for(k = 0; k < m_setPetOrder.size(); k ++)
	{
		g_objHero.CallEudenmon(m_setPetOrder[k].idItem, 1);
		g_objHero.AttachEudemon(m_setPetOrder[k].idItem);
	}
}
int CHero::GetPetOrder(OBJID idItem)
{
	int nIndex = 0;
	for(DWORD i = 0; i < m_setPetOrder.size(); i ++, nIndex ++)
	{
		if(m_setPetOrder[i].idItem == idItem)
			break;
	}
	int nRest = (int)m_setPetOrder.size() - nIndex;
	if(nRest != 0)
		return nRest;
	int nAmount = this->GetPetItemAmount();
	for(int j = 0; j < nAmount; j ++, nRest ++)
	{
		if(this->GetPetItemID(j) == idItem)
			break;
	}
	return nAmount - nRest;
}
void CHero::SetData5F48(DWORD dwData)
{
	m_dwData5F48 = dwData;
}
DWORD CHero::GetData5F48()
{
	return m_dwData5F48;
}
void CHero::ShowScrollText(const char* pszText, int nPosX, int nPosY, int nWidth, DWORD dwColor, DWORD dwRectColor)
{
	if(QueryNobility()->GetDataD8())
		return;
	nPosY += m_dwData5F48;
	int nLength = (int)strlen(pszText);
	int nChars = nWidth/12/2*2;
	static DWORD s_dwTime = ::TimeGet();
	float fPosX = (float)nPosX;
	DWORD dwElapsed = ::TimeGet() - s_dwTime;
	int nShowX = (int)((double)fPosX - (double)(__int64)dwElapsed * (nWidth/20) * (double)0.002f);
	static const char* s_pszText = pszText;
	static int s_nScrolled = 0;
	int nStep = ::IsDBCSLeadByte(s_pszText, 0) ? 2 : 1;
	if(nPosX - nShowX >= nStep*12/2)
	{
		s_nScrolled += nStep;
		if(s_nScrolled <= nLength)
			s_pszText += nStep;
		nShowX = nPosX;
		s_dwTime = ::TimeGet();
	}
	if(s_nScrolled >= nStep + nLength)
	{
		s_nScrolled = 0;
		s_pszText = pszText;
		s_dwTime = ::TimeGet();
	}
	if(strlen(s_pszText) < (DWORD)nChars)
		nChars = (int)strlen(s_pszText);
	if(nChars >= 255)
		nChars = 255;
	char szBuffer[256];
	memset(szBuffer, 0, 255);
	memcpy(szBuffer, s_pszText, nChars);
	CMyBitmap::ShowBlock(nShowX - 1, nPosY - 1, nShowX + nChars*12/2, nPosY + 12, dwRectColor);
	CMyBitmap::ShowString(nShowX, nPosY, dwColor, szBuffer);
}
void CHero::SendAction2626(DWORD dwData)
{
	CMsgAction msg;
	if(msg.Create(this->GetID(), this->GetID(), dwData, (USHORT)0x2626))
		msg.Send();
}
void CHero::SendAction2627(DWORD dwData)
{
	CMsgAction msg;
	if(msg.Create(this->GetID(), this->GetID(), dwData, (USHORT)0x2627))
		msg.Send();
}
void CHero::RequestTable(DWORD dwData)
{
	CMsgAction msg;
	if (msg.Create(this->GetID(), this->GetID(), dwData, actionTableRequest))
		msg.Send();
	if (dwData == 1)
		m_bTableRequested = true;
}
void CHero::ActTable(DWORD dwAction, DWORD dwData)
{
	CMsgAction msg;
	if (msg.Create(dwAction, this->GetID(), dwData, actionTableAct))
		msg.Send();
	if (dwAction == 3)
		this->ClearTableRecords();
}
void CHero::ClearTableRecords()
{
	for (MAP_TABLE::iterator it = m_mapTable.begin(); it != m_mapTable.end(); ++it)
		it->second.clear();
	m_mapTable.clear();
}
TableRecord* CHero::FindTableRecord(int nTable, int nIndex, BOOL bByIndex)
{
	MAP_TABLE::iterator it = m_mapTable.find(nTable);
	if (it == m_mapTable.end())
		return NULL;
	MAP_TABLERECORD& mapRecord = it->second;
	MAP_TABLERECORD::iterator itRecord;
	if (!bByIndex)
		itRecord = mapRecord.find(_TABLERECORD_NONE);
	else
		itRecord = mapRecord.find(nIndex);
	if (itRecord == mapRecord.end())
		return NULL;
	return &itRecord->second;
}
void CHero::AddTableRecord(int nTable, int nValue, int nData, int nIndex, BOOL bByIndex)
{
	MAP_TABLERECORD& mapRecord = m_mapTable[nTable];
	TableRecord record;
	record.nIndex = bByIndex ? nIndex : _TABLERECORD_NONE;
	record.fValue = (float)nValue;
	record.nData = nData;
	mapRecord[record.nIndex] = record;
}
DWORD	CHero::GetMonsterNameColor(int nMonsterLevel)
{
	int nPlayerLevel = g_objHero.GetLevTotal();
	int nDeltaLev = nPlayerLevel - nMonsterLevel;

	if (nDeltaLev >= 3)
		return _COLOR_GREEN;
	else if (nDeltaLev >= 0)
		return _COLOR_WHITE;
	else if (nDeltaLev >= -5)
		return _COLOR_RED;
	else
		return _COLOR_BLACK;
}

void CHero::AnswerMotionCheck()
{
	if (m_dwData52A8 == 0)
		return;

	int nData = 0;
	I3DMotion* pMotion = GameDataSetQuery()->Get3DMotion("body", m_dwData52A8, 1, 0);
	if (pMotion)
	{
		DWORD dwKeyFrame = pMotion->GetKeyFrameAmount(0) >> 1;
		FLOAT fMatrix[16];
		memcpy(fMatrix, pMotion->GetKeyFrameMatrix(0, dwKeyFrame), sizeof(fMatrix));
		nData = (int)fMatrix[12 + (g_objHero.GetID() ^ 0x4B4)%3];
	}

	CMsgAction msg;
	DWORD dwFirst = g_objHero.GetData1C60();
	if (dwFirst == 0)
		dwFirst = 0x9752;
	if (msg.CreateData(dwFirst, (OBJID)actionMotionCheck, (DWORD)nData, (USHORT)actionMotionCheck))
		msg.Send();
	m_dwData52A8 = 0;
}

void CHero::ProcessTeamFollow(OBJID idPlayer, int nDir)
{
	int nIndex = this->FindTeamApply(this->GetID());
	if (0 == nIndex)
		return;
	if (this->TestStatus(USERSTATUS_TEAMLEADER))
		return;
	TeamMemberInfo* pInfo = g_objHero.GetTeamMemberInfo(0);
	if (!pInfo)
		return;
	CPlayer* pLeader = g_objPlayerSet.GetPlayer(pInfo->id);
	if (!pLeader || pLeader->GetID() != idPlayer)
		return;
	m_dwData125C = ::TimeGet() + 5000;
	CMyPos posLeader;
	pLeader->GetPos(posLeader);
	nIndex = g_objHero.FindTeamApply(this->GetID());
	int nTurn = 0;
	switch (m_objTeam.GetApplyAmount())
	{
	case 1:
		if (0 == nIndex || nIndex > 1)
			break;
		nTurn = 4;
		break;
	case 2:
		if (0 == nIndex || nIndex > 2)
			break;
		nTurn = 1 == nIndex ? 6 : 2;
		break;
	case 3:
		if (0 == nIndex || nIndex > 3)
			break;
		nTurn = 1 == nIndex ? 6 : (2 == nIndex ? 4 : 2);
		break;
	case 4:
		if (0 == nIndex || nIndex > 4)
			break;
		nTurn = 1 == nIndex ? 6 : (2 == nIndex ? 5 : (3 == nIndex ? 3 : 2));
		break;
	default:
		return;
	}
	int nStand = nDir;
	if (nTurn)
		nStand = (nDir + nTurn) % 8;
	this->Run(posLeader.x + _DELTA_X[nStand]*2, posLeader.y + _DELTA_Y[nStand]*2, false);
}

void CHero::ShowChatTip()
{
	if (m_dwData12CC < ::TimeGet())
	{
		m_dwData12CC = ::TimeGet() + 300000;
		int nIndex = ::RandGet(RoleDataQuery()->GetChatTipAmount());
		if (strcmp(GameDataSetQuery()->GetVersionInfo(), "English") == 0)
			g_objGameMsg.AddMsg(RoleDataQuery()->GetChatTip(nIndex), _TXTATR_NORMAL, 0xFF008FFF, 0x10, 0, 0);
		else
			g_objGameMsg.AddMsg(RoleDataQuery()->GetChatTip(nIndex), _TXTATR_NORMAL, 0xFF0000FF, 0x10, 0, 0);
	}
}

void CHero::SendAction259F()
{
	m_Info.dwDataD4 = m_Info.idMountType;
	if (m_Info.idMountType)
		this->SetMount(0);
	CMsgAction msg;
	if (msg.Create(this->GetID(), (USHORT)0x259F))
		msg.Send();
}
void CHero::SendAction25A0()
{
	this->RestoreMount();
	CMsgAction msg;
	if (msg.Create(this->GetID(), (USHORT)0x25A0))
		msg.Send();
}
void CHero::SendMountAction84()
{
	this->RestoreMount();
	CMsg1032 msg;
	if (msg.Create(0x84, 0, this->GetID()))	msg.Send();
}

void CHero::ProcessPetLink()
{
	if (m_dwData1274 < ::TimeGet())
		return;
	m_dwData1274 = ::TimeGet() + 10000;
	for (int i = 0; i < (int)m_setPetInfo.size(); i++)
	{
		CPet* pPet = this->GetPetByIndex(i);
		if (pPet && pPet->IsFlying())
		{
			CMyPos posPet;
			pPet->GetPos(posPet);
			CMagicEffect* pEffect = CMagicEffect::CreateNew(this->GetID(), pPet->GetID(), 99999, 0, 0, 0);
			if (pEffect)
				g_objGameMap.AddMagicEffect(pEffect);
		}
	}
}

void CHero::ProcessAutoInvite()
{
	if (!m_bAutoInvite || m_tmAutoInvite > ::TimeGet())
		return;
	if (g_objGameMap.IsRegionFlag80() || g_objGameMap.IsRegionFlag2000())
		return;
	if (this->GetTeamMemberInfoByID(this->GetID()))
	{
		g_objGameMsg.AddMsg(_TXTATR_TALK, GameDataSetQuery()->GetStr(61173));
		m_bAutoInvite = false;
		::PostCmd(0x49B, 20);
		return;
	}
	m_tmAutoInvite = ::TimeGet() + 1000;
	for (int i = 0; i < g_objPlayerSet.GetPlayerAmount(); i++)
	{
		CPlayer* pPlayer = g_objPlayerSet.GetPlayerByIndex(i);
		if (!pPlayer)
			continue;
		OBJID id = pPlayer->GetID();
		if (id < 1000000 || id > 1999999999)
			continue;
		if (!pPlayer->TestStatus(USERSTATUS_TEAMLEADER) || pPlayer->m_byB8C[0])
			continue;
		for (DWORD j = 0; j < m_setAutoTried.size(); j++)
		{
			if (m_setAutoTried[j].id == id)
				return;
		}
		AutoTriedInfo info;
		info.id = id;
		info.dwEnd = m_tmAutoInvite + 900000;
		m_setAutoTried.push_back(info);
		pPlayer->m_byB8C[0] = 1;
		g_objGameMsg.AddMsg(_TXTATR_SYSTEM, GameDataSetQuery()->GetStr(61174), pPlayer->GetName());
		this->TeamApplyJion(id);
		return;
	}
}

void CHero::ProcessAutoTried()
{
	DWORD dwNow = ::TimeGet();
	for (DWORD i = 0; i < m_setAutoTried.size(); i++)
	{
		if (m_setAutoTried[0].dwEnd > dwNow)
			break;
		m_setAutoTried.erase(m_setAutoTried.begin());
	}
}

void CHero::ProcessAutoJoin()
{
	if (!m_bAutoJoin || m_tmAutoJoin > ::TimeGet())
		return;
	if (!this->IsTeamLeader())
		return;
	if (g_objGameMap.IsRegionFlag80() || g_objGameMap.IsRegionFlag2000())
		return;
	if (this->GetTeamMemberAmount() >= 5)
	{
		m_bAutoJoin = false;
		g_objGameMsg.AddMsg(_TXTATR_TALK, GameDataSetQuery()->GetStr(61175));
		::PostCmd(0x49B, 10);
		return;
	}
	m_tmAutoJoin = ::TimeGet() + 1000;
	for (int i = 0; i < g_objPlayerSet.GetPlayerAmount(); i++)
	{
		CPlayer* pPlayer = g_objPlayerSet.GetPlayerByIndex(i);
		if (!pPlayer)
			continue;
		OBJID id = pPlayer->GetID();
		if (id < 1000000 || id > 1999999999 || pPlayer->m_byB8C[1] || (pPlayer->GetF7C() & 2))
			continue;
		for (DWORD j = 0; j < m_setAutoTried.size(); j++)
		{
			if (m_setAutoTried[j].id == id)
				return;
		}
		AutoTriedInfo info;
		info.id = id;
		info.dwEnd = m_tmAutoJoin + 900000;
		m_setAutoTried.push_back(info);
		pPlayer->m_byB8C[1] = 1;
		g_objGameMsg.AddMsg(_TXTATR_SYSTEM, GameDataSetQuery()->GetStr(61176), pPlayer->GetName());
		this->TeamInvite(id);
	}
}

void CHero::SendItemAction3B(OBJID id, DWORD dwData)
{
	CMsgItem msg;
	if (msg.Create(id, dwData, 0x3B))
		msg.Send();
}
void CHero::SendAction25A1(DWORD dwData)
{
	CMsgAction msg;
	if (msg.Create(dwData, this->GetID(), (USHORT)0x25A1))
		msg.Send();
}
void CHero::SendItemAction3D(OBJID id, DWORD dwData, BOOL bPackage)
{
	if (bPackage)
	{
		CMsgEudPackage msg;
		if (msg.Create(5, 0x78, this->GetData1C60(), id, 0))
			msg.Send();
		return;
	}
	CMsgItem msg;
	if (msg.CreateEx(id, dwData, 0x3D, this->GetData1C60()))
		msg.Send();
}
void CHero::SendItemAction3C(OBJID id, DWORD dwData)
{
	CMsgItem msg;
	if (msg.CreateEx(id, dwData, 0x3C, this->GetData1C60()))
		msg.Send();
}
void CHero::SetCheckData(DWORD dwData, int nType)
{
	MYASSERT(nType>=0 && nType< CP_END_CHK);
	m_dwCheckData[nType] = dwData;
}
DWORD CHero::GetCheckData(int nType)
{
	MYASSERT(nType>=0 && nType< CP_END_CHK);
	return m_dwCheckData[nType];
}
void CHero::QueryRole25EB()
{
	m_dwData5318 = 1;
	m_idData531C = m_dwData1680;
	CMsgAction msg;
	if (msg.CreateStamp(m_dwData1680, 0, 0, 1, (USHORT)0x25EB, 0))
		msg.Send();
}
void CHero::QueryRole0x22(OBJID idRole)
{
	m_dwData5318 = 0;
	m_idData531C = idRole;
	CMsgAction msg;
	if (msg.CreateStamp(idRole, 0, 0, 0, (USHORT)0x25EB, 0))
		msg.Send();
}
void CHero::SendAction25EC(int nPosX, int nPosY)
{
	CMsgAction msg;
	if (msg.CreateStamp(m_idData531C, nPosX, nPosY, (USHORT)m_dwData5318, (USHORT)0x25EC, 0))
		msg.Send();
}
void CHero::SendAction25ED(int nPosX)
{
	CMsgAction msg;
	if (msg.CreateStamp(m_idData531C, nPosX, 0, (USHORT)m_dwData5318, (USHORT)0x25ED, 0))
		msg.Send();
}
void CHero::SendAction25EE(int nPosX)
{
	CMsgAction msg;
	if (msg.CreateStamp(m_idData531C, nPosX, 0, (USHORT)m_dwData5318, (USHORT)0x25EE, 0))
		msg.Send();
}
void CHero::SendAction25EF(int nPosX, DWORD dwData, int nPosY)
{
	CMsgAction msg;
	if (msg.CreateStamp(m_idData531C, nPosX, nPosY, (USHORT)m_dwData5318, (USHORT)0x25EF, dwData))
		msg.Send();
}
void CHero::SendAction25F0(int nPosX, DWORD dwData)
{
	CMsgAction msg;
	if (msg.CreateStamp(m_idData531C, nPosX, 0, (USHORT)m_dwData5318, (USHORT)0x25F0, dwData))
		msg.Send();
}
void CHero::SendAction25F1()
{
	CMsgAction msg;
	if (msg.CreateStamp(m_idData531C, 0, 0, (USHORT)m_dwData5318, (USHORT)0x25F1, 0))
		msg.Send();
}
void CHero::SendAction25F2(int nPosX)
{
	CMsgAction msg;
	if (msg.CreateStamp(m_idData531C, nPosX, 0, (USHORT)m_dwData5318, (USHORT)0x25F2, 0))
		msg.Send();
}
void CHero::SetData5320(DWORD dw0, DWORD dw1, DWORD dw2, DWORD dw3)
{
	m_dwData5320[0] = dw0;
	m_dwData5320[1] = dw1;
	m_dwData5320[2] = dw2;
	m_dwData5320[3] = dw3;
}
void CHero::GetData5320(DWORD* pdw0, DWORD* pdw1)
{
	pdw0[0] = m_dwData5320[0];
	pdw0[1] = m_dwData5320[1];
	pdw1[0] = m_dwData5320[2];
	pdw1[1] = m_dwData5320[3];
}
void CHero::SendAction262E(DWORD dwData)
{
	CMsgAction msg;
	if (msg.Create(dwData, this->GetID(), (USHORT)0x262E))
		msg.Send();
}
void CHero::SetItemTypeName533C(OBJID idType)
{
	ItemTypeInfo infoItemType;
	if (CItem::s_ItemData.GetItemTypeInfo(idType, infoItemType))
	{
		memset(m_szData533C, 0, sizeof(m_szData533C));
		strcpy(m_szData533C, infoItemType.szName.GetString());
	}
}
void CHero::SendAction25F3()
{
	CMsgAction msg;
	if (msg.Create(this->GetID(), (USHORT)0x25F3))
		msg.Send();
}
BOOL CHero::SendAction2663(OBJID id)
{
	CMsgAction msg;
	if (msg.Create(id, (USHORT)0x2663))
		msg.Send();
	return true;
}
void CHero::GetRankText(int nType, char* pszText)
{
	if (!pszText)
		return;
	pszText[0] = 0;
	switch (nType)
	{
	case 0:
		{
			int nRank = (int)m_dwData5380;
			char szRank[256] = "";
			int nAmount = 0, nBonus = 0;
			if (nRank == 1000)
			{
				strcpy(szRank, GameDataSetQuery()->GetStr(110060));
				nAmount = 10000;
				nBonus = 270000;
			}
			else if (nRank == 2000)
			{
				strcpy(szRank, GameDataSetQuery()->GetStr(110061));
				nAmount = 3000;
				nBonus = 81000;
			}
			else if (nRank == 3001)
			{
				strcpy(szRank, GameDataSetQuery()->GetStr(110062));
				nAmount = 500;
				nBonus = 13500;
			}
			else if (nRank == 3002)
			{
				strcpy(szRank, GameDataSetQuery()->GetStr(110063));
				nAmount = 200;
				nBonus = 5400;
			}
			else if (nRank == 3003)
			{
				strcpy(szRank, GameDataSetQuery()->GetStr(110064));
				nAmount = 100;
				nBonus = 2700;
			}
			else if (nRank >= 3004 && nRank <= 3010)
			{
				sprintf(szRank, GameDataSetQuery()->GetStr(110065), nRank % 1000);
				nAmount = 50;
				nBonus = 1350;
			}
			else if (nRank >= 3011 && nRank <= 3020)
			{
				sprintf(szRank, GameDataSetQuery()->GetStr(110065), nRank % 1000);
				nAmount = 30;
				nBonus = 810;
			}
			else if (nRank >= 3021 && nRank <= 3100)
			{
				sprintf(szRank, GameDataSetQuery()->GetStr(110065), nRank % 1000);
				nAmount = 20;
				nBonus = 540;
			}
			sprintf(pszText, GameDataSetQuery()->GetStr(110048), szRank, nAmount, nBonus);
		}
		break;
	case 1:
		strcpy(pszText, GameDataSetQuery()->GetStr(110049));
		break;
	case 2:
		{
			DWORD dwDate = m_dwData537C;
			sprintf(pszText, GameDataSetQuery()->GetStr(110050), dwDate / 1000000, dwDate % 1000000 / 10000);
		}
		break;
	}
}
void CHero::SendRecordAction2631(WORD wIndex, WORD wData, USHORT usDir, DWORD dwFirst)
{
	ListRecord* pRecord = g_objHero.GetRecord543CByIndex(wIndex);
	if (!pRecord)
		return;
	CMsgAction msg;
	if (msg.CreateDir(pRecord->dwID, dwFirst, wData / 20 + 1, usDir, (USHORT)0x2631))
		msg.Send();
}
void CHero::SendAction2632(WORD wData, DWORD dwFirst)
{
	CMsgAction msg;
	if (msg.Create(dwFirst, 1, wData, (USHORT)0x2632))
		msg.Send();
}
void CHero::SendAction2633(WORD wData, DWORD dwFirst)
{
	CMsgAction msg;
	if (msg.Create(dwFirst, 1, wData, (USHORT)0x2633))
		msg.Send();
}
void CHero::SendRecordAction2634(WORD wIndex, DWORD dwFirst, OBJID idRecord)
{
	OBJID id = 0;
	if (idRecord == 0)
	{
		ListRecord* pRecord = g_objHero.GetRecord543CByIndex(wIndex);
		if (pRecord)
			id = pRecord->dwID;
	}
	else
		id = idRecord;
	CMsgAction msg;
	if (msg.Create(dwFirst, 1, id, (USHORT)0x2634))
		msg.Send();
}
void CHero::AddRecord543C(ListRecord infoRecord)
{
	m_setRecord543C.push_back(infoRecord);
}
void CHero::AddRecord546C(ListRecord infoRecord)
{
	m_setRecord546C.push_back(infoRecord);
}
void CHero::ClearRecord543C()
{
	m_setRecord543C.clear();
}
void CHero::ClearRecord546C()
{
	m_setRecord546C.clear();
}
CHero::ListRecord* CHero::GetRecord543CByIndex(int nIndex)
{
	if (m_setRecord543C.size() == 0 || (DWORD)nIndex >= m_setRecord543C.size() || nIndex < 0)
		return NULL;
	return &m_setRecord543C[nIndex];
}
CHero::ListRecord* CHero::GetRecord546CByIndex(int nIndex)
{
	if (m_setRecord546C.size() == 0 || (DWORD)nIndex >= m_setRecord546C.size() || nIndex < 0)
		return NULL;
	return &m_setRecord546C[nIndex];
}
void CHero::SendName1D(const char* pszName, DWORD dwData)
{
	CMsgName msg;
	if (msg.Create(0x1D, pszName, dwData))
		msg.Send();
}
const char* CHero::GetString540C(int nIndex)
{
	if (nIndex < 0 || nIndex >= 3)
		return NULL;
	return m_strData540C[nIndex].c_str();
}
void CHero::SetString540C(int nIndex, const char* pszString)
{
	if (nIndex < 0 || nIndex >= 3)
		return;
	m_strData540C[nIndex] = pszString;
}
const char* CHero::GetString53DC(int nIndex)
{
	if (nIndex < 0 || nIndex >= 3)
		return NULL;
	return m_strData53DC[nIndex].c_str();
}
void CHero::SetString53DC(int nIndex, const char* pszString)
{
	if (nIndex < 0 || nIndex >= 3)
		return;
	m_strData53DC[nIndex] = pszString;
}
BOOL CHero::SampleStep()
{
	BOOL bOdd = false;
	if (m_setStepTime.size() >= 20)
		m_setStepTime.pop_front();
	m_setStepTime.push_back(::TimeGet());
	DWORD dwWord = 0xA3C9F;
	if ((DWORD)m_dataSpeedRate.GetValue() > 0xFF)
	{
		bOdd = true;
		dwWord = 0x17C8CA;
	}
	else
	{
		int nRate1 = m_dataSpeedRate.GetValue();
		int nRate2 = m_dataSpeedRate.GetValue();
		if (nRate2 != nRate1)
		{
			bOdd = true;
			dwWord = 0x17C8CA;
		}
	}
	if (m_setStepTime.size() >= 20 && (int)(m_setStepTime[19] - m_setStepTime[0]) < 2000)
		m_dwCheckWord = 0x14BFF3;
	else if (bOdd)
		m_dwCheckWord = dwWord;
	m_nStepCount++;
	return (m_nStepCount % 5) == 0;
}
int CHero::GetStepInterval()
{
	if (m_setStepTime.size() < 20)
		return 0;
	return (int)(m_setStepTime[19] - m_setStepTime[0]);
}
void CHero::SetData54BC(OBJID idRole)
{
	m_idData54BC = idRole;
	CPlayer* pRole = g_objPlayerSet.GetPlayer(idRole);
	if (!pRole)
		return;
	m_strData54AC = pRole->GetName();
	m_dwData54C0 = pRole->GetLev();
	if (pRole->GetProfession() == 10)
		m_strData54C4 = GameDataSetQuery()->GetStr(61119);
	else if (pRole->GetProfession() == 20)
		m_strData54C4 = GameDataSetQuery()->GetStr(61120);
}
void CHero::ClearPetTargets(OBJID idTarget)
{
	int nAmount = this->GetPetRoleAmount(0);
	for (int i = 0; i < nAmount; i++)
	{
		CPet* pPet = this->GetPetRoleByIndex(i, 0);
		if (pPet)
		{
			OBJID idWhoAttackMe = pPet->GetIDWhoAttackMe();
			pPet->m_bFlag1224 = false;
			BOOL bOwner = false;
			CPlayer* pRole = g_objPlayerSet.GetPlayer(idWhoAttackMe, false);
			if (pRole && pRole->IsPet() && pRole->GetPetOwnerId() == idTarget)
				bOwner = true;
			if (idTarget == ID_NONE || idTarget == idWhoAttackMe || bOwner)
				pPet->SetIDWhoAttackMe(ID_NONE);

			OBJID idPetTarget = pPet->m_idTarget;
			bOwner = false;
			pRole = g_objPlayerSet.GetPlayer(idPetTarget, false);
			if (pRole && pRole->IsPet() && pRole->GetPetOwnerId() == idTarget)
				bOwner = true;
			if (idTarget == ID_NONE || idTarget == idPetTarget || bOwner)
				pPet->ClearTarget();
		}
	}
	int nPets = (int)m_setPetInfo.size();
	for (int j = 0; j < nPets; j++)
	{
		CPet* pPet = (CPet*)g_objPlayerSet.GetPlayer(m_setPetInfo[j], false);
		if (pPet)
		{
			OBJID idWhoAttackMe = pPet->GetIDWhoAttackMe();
			pPet->m_bFlag1224 = false;
			BOOL bOwner = false;
			CPlayer* pRole = g_objPlayerSet.GetPlayer(idWhoAttackMe, false);
			if (pRole && pRole->IsPet() && pRole->GetPetOwnerId() == idTarget)
				bOwner = true;
			if (idTarget == ID_NONE || idTarget == idWhoAttackMe || bOwner)
				pPet->SetIDWhoAttackMe(ID_NONE);

			OBJID idPetTarget = pPet->m_idTarget;
			bOwner = false;
			pRole = g_objPlayerSet.GetPlayer(idPetTarget, false);
			if (pRole && pRole->IsPet() && pRole->GetPetOwnerId() == idTarget)
				bOwner = true;
			if (idTarget == ID_NONE || idTarget == idPetTarget || bOwner)
				pPet->ClearTarget();
			pPet->ResetActionData();
		}
	}
}
void CHero::SendCombat(DWORD dwData)
{
	CMsgCombat msg;
	if (msg.Create(this->GetID(), dwData, 1))
		msg.Send();
}
void CHero::SendCombat(DWORD dwData, BOOL bFlag)
{
	CMsgCombat msg;
	if (msg.Create(this->GetID(), dwData, bFlag ? 2 : 3))
		msg.Send();
}
void CHero::SendCombat5(DWORD dwData)
{
	CMsgCombat msg;
	if (msg.Create(this->GetID(), dwData, 5))
		msg.Send();
}
void CHero::SetData4F9C(DWORD dwData)
{
	m_dwData4F9C = dwData;
	if (dwData == 0)
	{
		::DXCloseAllMedia();
		m_strCurrentMusicPlay = "";
	}
}
void CHero::AddRecord149C(const PlayerLinkRec* pRec)
{
	if (!pRec)
		return;
	m_setData149C.push_back(*pRec);
}
PlayerLinkRec* CHero::GetRecord149C(OBJID id, OBJID idQuery)
{
	if (!id)
		return NULL;
	for (vector<PlayerLinkRec>::iterator it = m_setData149C.begin(); it != m_setData149C.end(); it++)
	{
		if (it->id == id)
			return &(*it);
	}
	if (!idQuery)
		return NULL;
	if (m_dwData1470 == id)
		return NULL;
	m_dwData1470 = id;
	CMsg2051 msg;
	if (msg.Create(15, idQuery, id))
		msg.Send();
	return NULL;
}
void CHero::ClearRecord149C()
{
	m_setData149C.erase(m_setData149C.begin(), m_setData149C.end());
}
void CHero::ClearRecord14AC()
{
	m_setData14AC.erase(m_setData14AC.begin(), m_setData14AC.end());
}
void CHero::Send2051Action11()
{
	CMsg2051 msg;
	if (msg.Create(11, this->GetID(), 0))
		msg.Send();
}
void CHero::AddRecord14AC(const HeroRecord14AC* pRec)
{
	if (!pRec)
		return;
	if (pRec->bData18)
		m_setData14AC.push_front(*pRec);
	else
		m_setData14AC.push_back(*pRec);
}
HeroRecord14AC* CHero::GetRecord14AC(OBJID id)
{
	if (!id)
		return NULL;
	for (deque<HeroRecord14AC>::iterator it = m_setData14AC.begin(); it != m_setData14AC.end(); it++)
	{
		if (it->id == id)
			return &(*it);
	}
	return NULL;
}
HeroRecord14AC* CHero::GetRecord14ACByName(const char* pszName)
{
	if (!pszName)
		return NULL;
	for (deque<HeroRecord14AC>::iterator it = m_setData14AC.begin(); it != m_setData14AC.end(); it++)
	{
		if (0 == strcmp(it->szName, pszName))
			return &(*it);
	}
	return NULL;
}
void CHero::Send2051Action7(OBJID id)
{
	if (!g_objHero.GetRecord14AC(id))
		return;
	CMsg2051 msg;
	if (msg.Create(7, id, 0))
		msg.Send();
}
void CHero::Send2051Action21(DWORD dwData)
{
	CMsg2051 msg;
	if (msg.Create(21, dwData, 0))
		msg.Send();
}
HeroRecord14AC* CHero::GetRecord14ACByIndex(int nIndex)
{
	if (nIndex < 0 || (DWORD)nIndex >= m_setData14AC.size())
		return NULL;
	return &m_setData14AC[nIndex];
}
int CHero::GetRecord14ACAmountByData6(DWORD dwData)
{
	if (!dwData)
		return 0;
	int nAmount = 0;
	for (deque<HeroRecord14AC>::iterator it = m_setData14AC.begin(); it != m_setData14AC.end(); it++)
	{
		if (it->usData06 == dwData)
			nAmount++;
	}
	return nAmount;
}
int CHero::GetRecord14ACAmount()
{
	return m_setData14AC.size();
}
static const struct { DWORD dwData; OBJID idStr; } s_setRecordTitle[4] =
{
	{100, 128100},
	{50, 128101},
	{10, 128104},
	{0, 128105},
};
const char* CHero::GetRecordTitle(USHORT usData)
{
	int i;
	for (i = 0; i < 4; i++)
	{
		if (s_setRecordTitle[i].dwData == usData)
			return GameDataSetQuery()->GetStr(s_setRecordTitle[i].idStr);
	}
	for (i = 0; i < 4; i++)
	{
		if (s_setRecordTitle[i].dwData == 0)
			return GameDataSetQuery()->GetStr(s_setRecordTitle[i].idStr);
	}
	return NULL;
}
void CHero::DelRecord14AC(OBJID id)
{
	if (!id)
		return;
	DWORD dwAmount = m_setData14AC.size();
	for (DWORD i = 0; i < dwAmount; i++)
	{
		if (m_setData14AC[i].id == id)
		{
			m_setData14AC.erase(m_setData14AC.begin() + i);
			break;
		}
	}
	::PostCmd(CMD_NORMAL + 402, 0);
}
void CHero::Send2051Action8()
{
	CMsg2051 msg;
	if (msg.Create(8, this->GetID(), 0))
		msg.Send();
}
void CHero::Send2051Action6()
{
	if (g_objHero.GetDataDD8()->usData == 50)
	{
		g_objHero.SetActionMessage(GameDataSetQuery()->GetStr(129202));
		::PostCmd(CMD_NORMAL + 86, 0);
		return;
	}
	CMsg2051 msg;
	if (msg.Create(6, this->GetID(), 0))
		msg.Send();
}
HeroRecord1448* CHero::GetRecord1448()
{
	return &m_rec1448;
}
void CHero::SetRecord1448(const HeroRecord1448* pRec)
{
	if (!pRec)
		return;
	m_rec1448.dwData20 = pRec->dwData20;
	m_rec1448.dwData24 = pRec->dwData24;
	strcpy(m_rec1448.szName, pRec->szName);
	strcpy(m_rec1448.szData10, pRec->szData10);
}
void CHero::SetRecord1474(const HeroRecord1448* pRec)
{
	if (!pRec)
		return;
	m_rec1474.dwData20 = pRec->dwData20;
	m_rec1474.dwData24 = pRec->dwData24;
	strcpy(m_rec1474.szName, pRec->szName);
	strcpy(m_rec1474.szData10, pRec->szData10);
}
HeroRecord1448* CHero::GetRecord1474()
{
	return &m_rec1474;
}
void CHero::Send2051Action5(DWORD dwData)
{
	CMsg2051 msg;
	if (msg.Create(5, m_rec1448.dwData24, dwData))
		msg.Send();
}
void CHero::Send2051Action3(DWORD dwData)
{
	CMsg2051 msg;
	if (msg.Create(3, m_rec1474.dwData24, dwData))
		msg.Send();
}
void CHero::Send2051Action2(DWORD dwData)
{
	CMsg2051 msg;
	if (msg.Create(2, dwData, 0))
		msg.Send();
}
void CHero::Send2051Action4(DWORD dwData)
{
	int nAmount = g_objHero.GetRecord14ACAmountByData6(50);
	if (g_objHero.GetRecord14ACAmount() - nAmount >= 6)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(129110), _TXTATR_SYSTEM, 0xFF0000, 0, false, false);
		return;
	}
	CMsg2051 msg;
	if (msg.Create(4, dwData, 0))
		msg.Send();
}
void CHero::ProcessQueryWeaponSkill()
{
	if (m_dwTimeQueryWeaponSkill == 0 || ::TimeGet() - m_dwTimeQueryWeaponSkill <= 2000)
		return;
	CMsgAction msg;
	MYASSERT(msg.Create(g_objHero.GetID(), 0, 0, 0, actionGetSynAttr));
	msg.Send();
	m_dwTimeQueryWeaponSkill = 0;
}
void CHero::SendPackageItemAction(OBJID id, BOOL bPackage)
{
	if (bPackage)
	{
		CMsgEudPackage msg;
		if (msg.Create(6, 0x78, this->GetData1C60(), id, 0))
			msg.Send();
		return;
	}
	CMsgItem msg;
	if (msg.Create(id, 0, 100))
		msg.Send();
}
void CHero::SendPetAction263C(OBJID idItem)
{
	CPet* pPet = g_objHero.GetPetByItem(idItem, 0);
	if (!pPet)
		return;
	CMsgAction msg;
	if (msg.CreateData(1, 1, pPet->GetID(), (USHORT)0x263C))
		msg.Send();
}
int CHero::GetPetRankBonus()
{
	int nBonus = 0;
	for (int i = 0; i < g_objHero.GetPetRoleAmount(0); i++)
	{
		CPet* pPet = g_objHero.GetPetRoleByIndex(i, 0);
		if (!pPet)
			continue;
		OBJID idItem = pPet->GetItemID();
		if (!g_objHero.GetPetByItemID(idItem) && !g_objHero.HasPetItem(idItem))
			continue;
		CItem* pItem = g_objHero.GetItem(idItem, true);
		if (!pItem)
			continue;
		DWORD dwRank = pItem->GetWord1();
		if (dwRank == 1)
			nBonus += 20;
		else if (dwRank == 2)
			nBonus += 19;
		else if (dwRank == 3)
			nBonus += 18;
		else if (dwRank >= 4 && dwRank <= 10)
			nBonus += 15;
		else if (dwRank >= 11 && dwRank <= 20)
			nBonus += 13;
		else if (dwRank >= 21 && dwRank <= 50)
			nBonus += 12;
		else if (dwRank >= 51 && dwRank <= 80)
			nBonus += 10;
		else if (dwRank >= 81 && dwRank <= 90)
			nBonus += 8;
		else if (dwRank >= 91 && dwRank <= 100)
			nBonus += 5;
		int nTalent = 0;
		const UCHAR ucTalent[5] = {pItem->GetMagic1(), pItem->GetLucky(), pItem->GetAddition(), pItem->GetData2B4(), pItem->GetData2B5()};
		for (int j = 0; j < 5; j++)
		{
			if (ucTalent[j] == 0 || ucTalent[j] == 0xFF)
				continue;
			if (j == 0 ? this->GetTalentValue(pItem, j + 1) >= 0 : nTalent <= this->GetTalentValue(pItem, j + 1))
				nTalent = this->GetTalentValue(pItem, j + 1);
		}
		nBonus += nTalent;
	}
	return nBonus;
}
void CHero::SetMap1884(DWORD dwKey, DWORD dwValue)
{
	m_mapData1884[dwKey] = dwValue;
}
DWORD CHero::GetMap1884ByClass(const char* pszClass)
{
	std::vector<OBJID> setType;
	MyGameDataImpQuery()->ListItemTypeOfClass(pszClass, setType);
	for (DWORD i = 0; i < setType.size(); i++)
	{
		map<DWORD, DWORD>::iterator it = m_mapData1884.find(setType[i]);
		if (it != m_mapData1884.end())
			return it->second;
	}
	return 0;
}
void CHero::SendItemAction40(OBJID id)
{
	CMsgItem msg;
	if (msg.Create(id, 0x40))
		msg.Send();
}
void CHero::SendItemAction41(OBJID id)
{
	CMsgItem msg;
	if (msg.Create(id, 0x41))
		msg.Send();
}
void CHero::SendItemAction42(OBJID id, DWORD dwData)
{
	CMsgItem msg;
	if (msg.Create(id, dwData, 0x42))
		msg.Send();
}
void CHero::SetRecord61E0(DWORD dwData40, DWORD dwData44, DWORD dwData48, DWORD dwData4C, int idArea)
{
	const char* pszName = RoleDataQueryEx()->GetAreaName(idArea);
	if (!pszName)
		return;
	memset(&m_rec61E0, 0, sizeof(m_rec61E0));
	strcpy(m_rec61E0.szName, pszName);
	m_rec61E0.dwData48 = dwData48;
	m_rec61E0.dwData40 = dwData40;
	m_rec61E0.dwData44 = dwData44;
	m_rec61E0.dwData4C = dwData4C;
	::PostCmd(CMD_NORMAL + 601, 0);
}
void CHero::SetData624C(const DWORD* pData)
{
	if (!pData)
		return;
	memcpy(m_dwData624C, pData, sizeof(m_dwData624C));
	::PostCmd(CMD_NORMAL + 409, m_dwData624C[0] ? 2 : 1);
}
void CHero::SendPetAction2638(OBJID idItem)
{
	CPet* pPet = g_objHero.GetPetByItem(idItem, 0);
	if (!pPet)
		return;
	CMsgAction msg;
	if (msg.Create(pPet->GetID(), (USHORT)0x2638))
		msg.Send();
}
DWORD* CHero::GetData624C()
{
	return m_dwData624C;
}
void CHero::SendDataArray63(DWORD dwData1, DWORD dwData0)
{
	CMsgDataArray msg;
	DWORD dwData[2];
	dwData[0] = dwData0;
	dwData[1] = dwData1;
	if (g_objHero.m_dwData62CC == 1)
	{
		::PostCmd(CMD_NORMAL + 1002, 0);
		return;
	}
	if (msg.Create(0x63, 2, dwData))
		msg.Send();
}
void CHero::SendDataArray65()
{
	CMsgDataArray msg;
	DWORD dwData[4];
	dwData[0] = m_dwData624C[0];
	dwData[1] = m_dwData624C[1];
	dwData[2] = m_dwData624C[2];
	dwData[3] = m_dwData624C[3];
	if (m_dwData624C[4] != 1)
	{
		DWORD dwMoney = g_objHero.GetMoney();
		if (0xEE6B2800 - m_dwData624C[5] <= dwMoney)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(129206), _TXTATR_SYSTEM, 0xFF0000, 0, false, false);
			return;
		}
	}
	if (g_objHero.m_dwData62CC == 1)
	{
		::PostCmd(CMD_NORMAL + 1002, 0);
		return;
	}
	if (msg.Create(0x65, 4, dwData))
		msg.Send();
}
void CHero::SetData6264(OBJID id)
{
	m_idData6264 = (m_idData6264 != id) ? id : 0;
}
void CHero::StripTalkMark(char* pszText, int nSize)
{
	char szBuf[1024] = "";
	int nLen = strlen(pszText);
	char* pszDest = szBuf;
	for (int i = 0; i < nLen; )
	{
		if (pszText[i] == '@'
			&& pszText[i+1] >= '0' && pszText[i+1] <= '9'
			&& pszText[i+2] >= '0' && pszText[i+2] <= '9')
		{
			i += 3;
			continue;
		}
		*pszDest++ = pszText[i];
		i++;
	}
	strncpy(pszText, szBuf, nSize);
	pszText[nSize-1] = 0;
}
BOOL CHero::CopyTalkWords(const char* pszWords, char* pszShow, char* pszSend, int nSize, OBJID& idItem)
{
	if (pszSend)
	{
		strncpy(pszSend, pszWords, nSize);
		pszSend[strlen(pszWords) < (DWORD)nSize ? strlen(pszWords) : nSize] = 0;
		this->StripTalkMark(pszSend, nSize);
		TrimRight(pszSend);
	}
	strncpy(pszShow, pszWords, nSize);
	pszShow[strlen(pszWords) < (DWORD)nSize ? strlen(pszWords) : nSize] = 0;
	this->StripTalkMark(pszShow, nSize);
	TrimRight(pszShow);
	if (strlen(pszShow) + 6 > (DWORD)nSize)
		return FALSE;
	int nEffect = 0;
	if (!this->GetChatEffect(nEffect, idItem))
		return FALSE;
	char szMark[16] = "";
	sprintf(szMark, "@%02d", nEffect);
	strcat(pszShow, szMark);
	return TRUE;
}
void CHero::RecordTalk(const char* pszWords, const char* pszTarget)
{
	int nPosX, nPosY;
	g_objHero.GetPos(nPosX, nPosY);
	CMyPos posHero = {nPosX, nPosY};
	g_objGameMap.TestRegionType(posHero, 0x80);
	if (m_dwData626C == 0 && m_dwData6270 == 0)
	{
		m_dwData626C = nPosX;
		m_dwData6270 = nPosY;
		m_dwData6274 = ::TimeGet();
	}
	HeroTalkRecord rec;
	rec.strWords = pszWords;
	rec.strTarget = pszTarget;
	if (m_setData6278.size() >= 5)
		m_setData6278.erase(m_setData6278.begin());
	m_setData6278.push_back(rec);
	if (m_setData6278.size() >= 5
		&& m_setData6278[0].strWords.size() >= 80 && m_setData6278[1].strWords.size() >= 80 && m_setData6278[2].strWords.size() >= 80
		&& m_setData6278[3].strWords.size() >= 80 && m_setData6278[4].strWords.size() >= 80
		&& 0 == m_setData6278[0].strWords.compare(m_setData6278[1].strWords) && 0 == m_setData6278[0].strWords.compare(m_setData6278[2].strWords)
		&& 0 == m_setData6278[0].strWords.compare(m_setData6278[3].strWords) && 0 == m_setData6278[0].strWords.compare(m_setData6278[4].strWords))
	{
		map<std::string, int> setTarget;
		for (vector<HeroTalkRecord>::iterator it = m_setData6278.begin(); it != m_setData6278.end(); it++)
		{
			if (setTarget.find(it->strTarget) == setTarget.end())
				setTarget[it->strTarget] = 0;
		}
		if (setTarget.size() >= 5)
			this->SetTalkMark(TF_DATA0);
	}
	if ((DWORD)nPosX == m_dwData626C && (DWORD)nPosY == m_dwData6270)
	{
		if (::TimeGet() - m_dwData6274 >= 900000)
			this->SetTalkMark(TF_DATA1);
	}
	else
	{
		m_dwData626C = nPosX;
		m_dwData6270 = nPosY;
		((BYTE*)&m_wData6268)[1] = 0;
		((BYTE*)&m_wData6268)[0] = 0;
		m_setData6278.erase(m_setData6278.begin(), m_setData6278.end());
		m_dwData6274 = ::TimeGet();
	}
}
void CHero::SetTalkMark(int nType)
{
	MYASSERT(nType >=0 && nType<TF_MAX);
	((BYTE*)&m_wData6268)[nType] = 1;
}
BOOL CHero::TestTalkMark()
{
	for (int i = 0; i < TF_MAX; i++)
	{
		if (!((BYTE*)&m_wData6268)[i])
			return FALSE;
	}
	return TRUE;
}
void CHero::ResetTalkRecord()
{
	m_wData6268 = 0;
	m_dwData626C = 0;
	m_dwData6270 = 0;
	m_dwData6274 = (DWORD)-1;
	m_setData6278.erase(m_setData6278.begin(), m_setData6278.end());
}
void CHero::SendItemAction67(DWORD dwData2, DWORD dwData)
{
	CMsgItem msg;
	if (msg.CreateEx(1, dwData, 0x67, dwData2))
		msg.Send();
}
void CHero::SendItemAction65(DWORD dwData2, DWORD dwData)
{
	CMsgItem msg;
	if (msg.CreateEx(1, dwData, 0x65, dwData2))
		msg.Send();
}
void CHero::SendItemAction69(OBJID id, DWORD dwData)
{
	CMsgItem msg;
	if (msg.Create(id, dwData, 0x69))
		msg.Send();
}
void CHero::SendItemAction6A(OBJID id, DWORD dwData)
{
	CMsgItem msg;
	if (msg.Create(id, dwData, 0x6A))
		msg.Send();
}
IPkGame* CHero::QueryPkGame()			{ return PkGameQuery(); }
ISynTotem* CHero::QuerySynTotem()		{ return SynTotemQuery(); }
IMonsterFace* CHero::QueryMonsterFace()	{ return MonsterFaceQuery(); }
CDefShare* CHero::QueryDefShare()		{ return DefShareQuery(); }
CMateInTeam* CHero::QueryMateInTeam()	{ return MateInTeamQuery(); }
CHeroData6298* CHero::GetData6298()		{ return &m_objData6298; }
IQuiz* CHero::QueryQuiz()				{ return QuizQuery(); }
CPotencyShare* CHero::QueryPotencyShare()	{ return PotencyShareQuery(); }
CSysTip* CHero::QuerySysTip()			{ return SysTipQuery(); }
CAutoRun* CHero::QueryAutoRun()			{ return AutoRunQuery(); }
CSynPrompt* CHero::QuerySynPrompt()		{ return SynPromptQuery(); }
CAntiAddiction* CHero::QueryAntiAddiction()	{ return AntiAddictionQuery(); }
CStateFlag* CHero::QueryStateFlag()		{ return StateFlagQuery(); }
IRecordMap* CHero::QueryRecordMap()		{ return RecordMapQuery(); }
const char* CHero::GetData5E14Name()
{
	if (m_dwData5E14 == g_objHero.GetID())
		return g_objHero.GetName();
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_dwData5E14);
	if (pPlayer)
		return pPlayer->GetName();
	return NULL;
}
void CHero::SetData1C60(DWORD dwData1C60, DWORD dwData1C64)
{
	m_dwData1680 = dwData1C60;
	m_dwData1C64 = dwData1C64;
}
DWORD CHero::GetData1C60()	{ return m_dwData1680; }
DWORD CHero::GetData1C64()	{ return m_dwData1C64; }
void CHero::SetData1C68(DWORD dwData)	{ m_dwData1C68 = dwData; }
DWORD CHero::GetData1C68()	{ return m_dwData1C68; }
int CHero::SetData5FF8(DWORD dwData5FFC, DWORD dwData5FF8)
{
	DWORD dwOld = m_dwData5330;
	m_dwData5330 = dwData5FF8;
	m_dwData5334 = dwData5FFC;
	return (int)(dwData5FF8 - dwOld);
}
int CHero::SetData6000(DWORD dwData6004, DWORD dwData6000)
{
	DWORD dwOld = m_dwData6000;
	m_dwData6000 = dwData6000;
	m_dwData6004 = dwData6004;
	return (int)(dwData6000 - dwOld);
}
void CHero::SetData5FF8And6000(DWORD dwData5FFC, DWORD dwData5FF8, DWORD dwData6004, DWORD dwData6000)
{
	this->SetData5FF8(dwData5FFC, dwData5FF8);
	this->SetData6000(dwData6004, dwData6000);
}
void CHero::GetData5FF8And6000(DWORD& dwData5FFC, DWORD& dwData5FF8, DWORD& dwData6004, DWORD& dwData6000)
{
	dwData5FF8 = m_dwData5330;
	dwData5FFC = m_dwData5334;
	dwData6000 = m_dwData6000;
	dwData6004 = m_dwData6004;
}
DWORD CHero::GetData600C()	{ return m_dwData600C; }
void CHero::SetData600C(DWORD dwData)	{ m_dwData600C = dwData; }
void CHero::QueryItem6288Count()
{
	if (m_setData6288.size() == 0)
		return;
	for (DWORD i = 0; i < m_setData6288.size(); i++)
	{
		if (!g_objHero.GetItem(m_setData6288[i]->GetID(), true))
			continue;
		IMonsterFace* pFace = this->QueryMonsterFace();
		DWORD dwType = m_setData6288[i]->GetWarGhostExp();
		const CMonsterInfo* pInfo = RoleDataQuery()->GetMonsterInfoByType(dwType);
		if (pInfo)
			pFace->GetCount(pInfo->dwReserved[2], 1);
	}
}
void CHero::AddItem6288(CItem* pItem)
{
	m_setData6288.push_back(pItem);
}
CItem* CHero::GetItem6288(int nIndex)
{
	if (nIndex < 0)
		return NULL;
	if ((DWORD)nIndex >= m_setData6288.size())
		return NULL;
	return m_setData6288[nIndex];
}
void CHero::DelItem6288(OBJID idItem)
{
	for (DWORD i = 0; i < m_setData6288.size(); i++)
	{
		if (m_setData6288[i]->GetID() == idItem)
		{
			m_setData6288.erase(m_setData6288.begin() + i);
			return;
		}
	}
}
int CHero::GetItem6288Amount()	{ return (int)m_setData6288.size(); }
void CHero::SendName30(const char* pszName)
{
	if (!pszName)
		return;
	CMsgName msg;
	if (msg.Create(NAMEACT_30, pszName, 0))
		msg.Send();
}
void CHero::SendAction266B(OBJID idPlayer, USHORT usDir, DWORD dwData)
{
	CMsgAction msg;
	if (msg.Create(idPlayer, 0, 0, usDir, (USHORT)0x266B, dwData))
		msg.Send();
}
void CHero::SendAction266D(DWORD dwData)
{
	CMsgAction msg;
	if (msg.CreateData(0, 1, dwData, (USHORT)0x266D))
		msg.Send();
}
bool CHero::CanAttackPlayer(CPlayer* pTarget)
{
	if (!pTarget)
		return true;
	CPlayer* pPlayer = NULL;
	OBJID idTarget = pTarget->GetID();
	if (idTarget >= 1000000 && idTarget <= 1999999999)
		pPlayer = pTarget;
	else if (idTarget >= 2000000000 && idTarget <= 3999999999u)
	{
		pPlayer = g_objPlayerSet.GetPlayer(pTarget->GetPetOwnerId());
		if (!pPlayer)
			return true;
	}
	else
		return true;
	if (!pPlayer)
		return true;
	if (strcmp(pPlayer->GetName(), g_objHero.GetMate()) != 0)
		return true;
	if (g_objHero.TestStatus(USERSTATUS_SORB_REFLECT) && g_objHero.m_dwData54D4 == pPlayer->GetID())
		return true;
	if (g_objGameMap.GetType() & 0x1000)
		return true;
	g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(142550), _TXTATR_SYSTEM, 0xFF0000, 0, false, false);
	return false;
}
int CHero::GetTalentValue(CItem* pItem, int nTalent)
{
	if (!pItem)
		return 0;
	UCHAR ucTalent = 0;
	switch (nTalent)
	{
	case 1:	ucTalent = pItem->GetMagic1();	break;
	case 2:	ucTalent = pItem->GetLucky();	break;
	case 3:	ucTalent = pItem->GetAddition();	break;
	case 4:	ucTalent = pItem->GetData2B4();	break;
	case 5:	ucTalent = pItem->GetData2B5();	break;
	default:
		return 0;
	}
	TalentInfo* pInfo = RoleDataQuery()->GetTalentInfo(ucTalent);
	if (!pInfo)
		return 0;
	if (pInfo->idType == 0xBE || pInfo->idType == 0xBF || pInfo->idType == 0xC0)
		return pInfo->nData1[5];
	return 0;
}
void CHero::SendItemAction6C(OBJID id, DWORD dwData)
{
	CMsgItem msg;
	if (msg.Create(id, dwData, 0x6C))
		msg.Send();
}
void CHero::SendItemAction77(OBJID id)
{
	CMsgItem msg;
	if (msg.Create(id, 0, 0x77))
		msg.Send();
}
void CHero::SendItemAction6D(OBJID id)
{
	CMsgItem msg;
	if (msg.Create(id, 0, 0x6D))
		msg.Send();
}
void CHero::SendAction266E(DWORD dwFirst, DWORD dwData)
{
	CMsgAction msg;
	if (msg.CreateDir(this->GetID(), dwFirst, dwData, 0, (USHORT)0x266E))
		msg.Send();
}
void CHero::SendName31(CEncryptString* pString)
{
	if (!pString)
		return;
	CMsgName msg;
	char szText[256] = "";
	pString->GetString(szText, 256);
	if (msg.Create(31, szText, 0))
		msg.Send();
}
__int64 CHero::GetData2768Sum()
{
	return SumProffer(m_dwData2768);
}
DWORD CHero::GetData2768()	{ return m_dwData2768[0]; }
void CHero::SetData2768(DWORD dwData)	{ m_dwData2768[0] = dwData; }
DWORD CHero::GetData276C()	{ return m_dwData2768[1]; }
void CHero::SetData276C(DWORD dwData)	{ m_dwData2768[1] = dwData; }
DWORD CHero::GetData2770()	{ return m_dwData2768[2]; }
void CHero::SetData2770(DWORD dwData)	{ m_dwData2768[2] = dwData; }
DWORD CHero::GetData2774()	{ return m_dwData2768[3]; }
void CHero::SetData2774(DWORD dwData)	{ m_dwData2768[3] = dwData; }
DWORD CHero::GetData2778()	{ return m_dwData2768[5]; }
void CHero::SetData2778(DWORD dwData)	{ m_dwData2768[5] = dwData; }
DWORD CHero::GetData277C()	{ return m_dwData2768[6]; }
void CHero::SetData277C(DWORD dwData)	{ m_dwData2768[6] = dwData; }
DWORD CHero::GetProfferEmoney()	{ return m_dwData2768[4]; }
void CHero::SetProfferEmoney(DWORD dwData)	{ m_dwData2768[4] = dwData; }
void CHero::ClearRecord2780()
{
	for (deque<HeroRecord2780*>::iterator it = m_setData2780.begin(); it != m_setData2780.end(); it++)
	{
		if (*it)
			delete *it;
	}
	m_setData2780.erase(m_setData2780.begin(), m_setData2780.end());
}
void CHero::SendName106(DWORD dwPosX, DWORD dwPosY)
{
	CMsgName msg;
	if (msg.CreatePos(NAMEACT_106, (USHORT)dwPosX, (USHORT)dwPosY))
		msg.Send();
}
HeroRecord2780* CHero::GetRecord2780(int nIndex)
{
	if (nIndex < 0 || (DWORD)nIndex >= m_setData2780.size())
		return NULL;
	return m_setData2780[nIndex];
}
USHORT CHero::GetRecord2780Amount()	{ return (USHORT)m_setData2780.size(); }
void CHero::AddRecord2780(const char* pszText)
{
	if (!pszText)
		return;
	char szName[256] = "";
	HeroRecord2780* pRec = new HeroRecord2780;
	memset(pRec, 0, sizeof(HeroRecord2780));
	sscanf(pszText, "%s %d %d %d", szName, (int*)&pRec->wData14, &pRec->dwData10, &pRec->dwData04);
	if (strlen(szName) < 16)
		strcpy(pRec->szName, szName);
	else
		strcpy(pRec->szName, "overflow");
	strcpy(pRec->szText, "...");
	pRec->bData00 = 0;
	pRec->wData18 = 0;
	pRec->bData17 = 0;
	pRec->bData16 = 0;
	m_setData2780.push_back(pRec);
}
void CHero::ClearRecord27B0()
{
	for (deque<HeroRecord27B0*>::iterator it = m_setData27B0.begin(); it != m_setData27B0.end(); it++)
	{
		if (*it)
			delete *it;
	}
	m_setData27B0.erase(m_setData27B0.begin(), m_setData27B0.end());
}
USHORT CHero::GetRecord27B0Amount()	{ return (USHORT)m_setData27B0.size(); }
void CHero::SendName107(DWORD dwData)
{
	this->ClearRecord27B0();
	CMsgName msg;
	if (msg.Create(NAMEACT_107, NULL, dwData))
		msg.Send();
}
void CHero::SetData27E0(USHORT usData)	{ m_wData27E0 = usData; }
USHORT CHero::GetData27E0()	{ return m_wData27E0; }
void CHero::AddRecord27B0(const char* pszText)
{
	if (!pszText)
		return;
	char szName[256] = "";
	HeroRecord27B0* pRec = new HeroRecord27B0;
	memset(pRec, 0, sizeof(HeroRecord27B0));
	sscanf(pszText, "%s %d %d %u", szName, &pRec->nData10, &pRec->nData14, &pRec->dwData18);
	if (strlen(szName) < 16)
		strcpy(pRec->szName, szName);
	else
		strcpy(pRec->szName, "overflow");
	m_setData27B0.push_back(pRec);
}
HeroRecord27B0* CHero::GetRecord27B0(int nIndex)
{
	if (nIndex < 0 || (DWORD)nIndex >= m_setData27B0.size())
		return NULL;
	return m_setData27B0[nIndex];
}
void CHero::SendRecord27B0(int nIndex)
{
	if (nIndex < 0 || (DWORD)nIndex >= m_setData27B0.size())
		return;
	HeroRecord27B0* pRec = m_setData27B0[nIndex];
	if (!pRec)
		return;
	this->QuerySynTotem()->SendDataArrayCC(pRec->dwData18);
}
void CHero::SetHeroMount(OBJID idType)
{
	if (idType == 0)
	{
		this->ClearHeroMount();
	}
	this->SetMount(idType);
}
void CHero::ClearHeroMount()
{
	if (this->IsFlying())
		return;
	m_Info.dwData90 = 0;
	CMsgItem msg;
	if (msg.Create(this->GetID(), 0x6F))
		msg.Send();
}
void CHero::UseMountItem(OBJID idItem)
{
	if (g_objHero.IsXpJump())
		return;
	const char* pszMsg = NULL;
	if (this->TestStatus(USERSTATUS_TEAM_SPIRIT))
		pszMsg = GameDataSetQuery()->GetStr(161473);
	else if (this->TestStatus(USERSTATUS_DATA56))
		pszMsg = GameDataSetQuery()->GetStr(161474);
	else if (this->IsFlying())
		pszMsg = GameDataSetQuery()->GetStr(110145);
	else if (this->TestStatus(USERSTATUS_DATA62))
		pszMsg = GameDataSetQuery()->GetStr(121024);
	else
	{
		CItem* pItem = this->GetItem(idItem, true);
		if (!pItem)
			return;
		int nLev = (int)pItem->GetData2B0() / 100;
		if (!pItem->TestData270(4))
			pszMsg = GameDataSetQuery()->GetStr(143190);
		else if (nLev < 10)
			pszMsg = GameDataSetQuery()->GetStr(143192);
		else if (pItem->IsMonsterDie())
			pszMsg = GameDataSetQuery()->GetStr(143195);
		else if (pItem->GetAmountLimit() > g_objHero.GetLev() + 9)
			pszMsg = GameDataSetQuery()->GetStr(143196);
		else if (pItem->GetAmount() < 100)
			pszMsg = GameDataSetQuery()->GetStr(143197);
		else if (!g_objGameMap.IsRegionFlag40())
			pszMsg = GameDataSetQuery()->GetStr(143191);
		else
		{
			BOOL bRank1 = false;
			CPet* pPet = this->GetPetByItem(idItem, 0);
			if (pPet)
			{
				PetRankInfo* pRank = pPet->GetRankInfo();
				if (pRank && pRank->usLevel == 1)
					bRank1 = true;
			}
			if (!bRank1)
			{
				if (g_objGameMap.IsRegionFlag80() && nLev < 35)
					pszMsg = GameDataSetQuery()->GetStr(143194);
				else if (g_objGameMap.IsRegionFlag1() && nLev < 25)
					pszMsg = GameDataSetQuery()->GetStr(143193);
			}
			if (!pszMsg)
			{
				if (g_objHero.GetPetRole(idItem))
					::PostCmd(CMD_NORMAL + 614, idItem);
				CMsgItem msg;
				if (msg.Create(pItem->GetID(), 0x6E))
					msg.Send();
				return;
			}
		}
	}
	if (pszMsg)
		g_objGameMsg.AddMsg(pszMsg, _TXTATR_SYSTEM, 0xFF0000, 0, false, false);
}
void CHero::SetData1444(DWORD dwData)	{ m_dwData1444 = dwData; }
DWORD CHero::GetData1444()				{ return m_dwData1444; }
void CHero::SetData142C(const char* pszData)
{
	m_strData142C = pszData;
}
const char* CHero::GetData142C()	{ return m_strData142C.c_str(); }
void CHero::SetData1440(DWORD dwData)	{ m_dwData1440 = dwData; }
DWORD CHero::GetData1440()				{ return m_dwData1440; }
void CHero::SetData143C(DWORD dwData)	{ m_dwData143C = dwData; }
DWORD CHero::GetData143C()				{ return m_dwData143C; }
void CHero::Send2051Action24()
{
	if (g_objHero.m_nMirrorLook)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(143241), _TXTATR_SYSTEM, 0xFF0000, 0, false, false);
		return;
	}
	CMsg2051 msg;
	if (msg.Create(24, g_objHero.GetData1440(), 0))
	{
		g_objHero.m_ucData63C4 = 0;
		msg.Send();
	}
}
void CHero::Send2051Action26On()
{
	CMsg2051 msg;
	if (msg.Create(26, this->GetData1440(), 1))
		msg.Send();
}
void CHero::Send2051Action25(DWORD dwData)
{
	this->Ping(true);
	this->SetData1C60(dwData, 0);
	CMsg2051 msg;
	if (msg.Create(25, dwData, 0))
		msg.Send();
}
void CHero::Send2051Action26Off()
{
	CMsg2051 msg;
	if (msg.Create(26, this->GetData1440(), 0))
		msg.Send();
}
void CHero::SendAction2645(DWORD dwData)
{
	CMsgAction msg;
	if (msg.Create(this->GetID(), this->GetID(), dwData, (USHORT)0x2645))
		msg.Send();
}
void CHero::SendAction2646One()
{
	CMsgAction msg;
	if (msg.Create(this->GetID(), this->GetID(), 1, (USHORT)0x2646))
		msg.Send();
}
void CHero::SendAction2646Two(DWORD dwFirst)
{
	CMsgAction msg;
	if (msg.Create(dwFirst, this->GetID(), 2, (USHORT)0x2646))
		msg.Send();
}
void CHero::SendName53(DWORD dwData)
{
	CMsgName msg;
	if (msg.Create(53, NULL, dwData))
		msg.Send();
}
void CHero::SetData62E4(char c0, char c1, char c2)
{
	m_szData62E4[0] = c0;
	m_szData62E4[1] = c1;
	m_szData62E4[2] = c2;
	m_szData62E4[3] = 0;
}
char* CHero::GetData62E4()
{
	m_szData62E4[3] = 0;
	return m_szData62E4;
}
void CHero::SendName51(const int* pData, DWORD dwData)
{
	CMsgName msg;
	char szText[255] = "";
	sprintf(szText, "%d %d %d", pData[0], pData[1], pData[2]);
	if (msg.Create(51, szText, dwData))
		msg.Send();
}
void CHero::SendAction2673(DWORD dwData, USHORT usDir)
{
	CMsgAction msg;
	if (msg.Create(1, 0, 0, usDir, (USHORT)0x2673, dwData))
		msg.Send();
}
DWORD CHero::GetData630C()	{ return m_dwData630C; }
BOOL CHero::TestPwdProtectTip(BOOL bWrite)
{
	char szFile[] = "ini/GameSetUp.ini";
	char szSection[] = "PwdProtectTip";
	char szKeyTime[] = "LastTime";
	char szKeyFlag[] = "Flag";
	char szLastTime[20];
	::GetPrivateProfileString(szSection, szKeyTime, "00000000", szLastTime, 20, szFile);
	SYSTEMTIME st;
	::GetSystemTime(&st);
	char szToday[20];
	_itoa((st.wYear * 100 + st.wMonth) * 100 + st.wDay, szToday, 10);
	char szFlag[10];
	if (strcmp(szToday, szLastTime) != 0)
	{
		if (!bWrite)
			return true;
		::WritePrivateProfileString(szSection, szKeyTime, szToday, szFile);
		_itoa(1, szFlag, 10);
		::WritePrivateProfileString(szSection, szKeyFlag, szFlag, szFile);
		return true;
	}
	::GetPrivateProfileString(szSection, szKeyFlag, "0", szFlag, 10, szFile);
	if (atoi(szFlag) > 0)
		return false;
	if (bWrite)
	{
		_itoa(1, szFlag, 10);
		::WritePrivateProfileString(szSection, szKeyFlag, szFlag, szFile);
	}
	return true;
}
void CHero::ShowPwdProtectTip(int nType)
{
	if (m_dwData630C != 0 || !this->IsPwdTipCompatible())
		return;
	int nTip = -1;
	switch (nType)
	{
	case 0:
		nTip = this->GetPwdTipEquip();
		break;
	case 1:
		nTip = this->GetPwdTipList(&CHero::GetPackageItemAmount, &CHero::GetPackageItemByIndex);
		break;
	case 2:
		nTip = this->GetPwdTipList(&CHero::GetBagItemAmount, &CHero::GetBagItemByIndex);
		break;
	case 3:
		nTip = this->GetPwdTipEudemon();
		break;
	default:
		return;
	}
	if (nTip != -1)
		::PostCmd(CMD_NORMAL + 197, nTip + 143500);
}
CItem* CHero::GetBagItemByIndex(int nIndex)	{ return this->GetItemByIndex(nIndex, 0); }
int CHero::GetBagItemAmount()				{ return this->GetItemAmount(0); }
BOOL CHero::HasDoubleGemEquipment()
{
	int nPosition[5] = {1, 2, 3, 7, 8};
	for (UINT i = 0; i < 5; i++)
	{
		CItem* pItem = this->GetEquipment(nPosition[i]);
		if (pItem && pItem->GetGem1() && pItem->GetGem2())
			return true;
	}
	return false;
}
BOOL CHero::HasGoodEquipment()
{
	int nPosition[5] = {1, 2, 3, 7, 8};
	for (UINT i = 0; i < 5; i++)
	{
		CItem* pItem = this->GetEquipment(nPosition[i]);
		if (pItem)
		{
			int nGem = pItem->GetGem1() ? 1 : 0;
			if (pItem->GetGem2())
				nGem++;
			if (nGem > 0 && pItem->GetQuality() >= 2 && pItem->GetAddition() >= 12)
				return true;
		}
	}
	return false;
}
BOOL CHero::HasEudemonRank15(int nList)
{
	int nAmount = this->GetListItemAmount(nList);
	for (int i = 0; i < nAmount; i++)
	{
		CItem* pItem = g_objHero.GetListItem(i, nList);
		if (pItem && pItem->QueryEudemonInfo() && (int)pItem->GetData2B0() > 0 && (int)pItem->GetData2B0() / 100 >= 15)
			return true;
	}
	return false;
}
BOOL CHero::HasEudemonGem5(int nList)
{
	int nAmount = this->GetListItemAmount(nList);
	for (int i = 0; i < nAmount; i++)
	{
		CItem* pItem = g_objHero.GetListItem(i, nList);
		if (pItem && pItem->QueryEudemonInfo() && (int)pItem->GetData2B0() > 0 && (int)pItem->GetData2B0() / 100 >= 10
				&& pItem->GetGem1() == 5)
			return true;
	}
	return false;
}
int CHero::GetPwdTipEquip()
{
	if (!this->TestPwdProtectTip(false))
		return -1;
	if (this->HasDoubleGemEquipment())
	{
		this->TestPwdProtectTip(true);
		return 2;
	}
	if (this->HasEudemonGem5(0))
	{
		this->TestPwdProtectTip(true);
		return 0;
	}
	if (this->HasGoodEquipment())
	{
		this->TestPwdProtectTip(true);
		return 2;
	}
	if (this->GetEmoney() >= 1000)
	{
		this->TestPwdProtectTip(true);
		return 1;
	}
	if (this->HasEudemonRank15(0))
	{
		this->TestPwdProtectTip(true);
		return 0;
	}
	return -1;
}
int CHero::GetPwdTipList(PWDTIP_AMOUNT pfnAmount, PWDTIP_ITEM pfnItem)
{
	int nTip = -1;
	if (!this->TestPwdProtectTip(false))
		return -1;
	int nAmount = (g_objHero.*pfnAmount)();
	BOOL bMedica = false, bMoonBox = false, bGood = false;
	BOOL bFound = false;
	for (int i = 0; i < nAmount; i++)
	{
		CItem* pItem = (g_objHero.*pfnItem)(i);
		if (!pItem)
			continue;
		if (pItem->IsEquipment() && pItem->GetSort() != 4)
		{
			int nGem = pItem->GetGem1() ? 1 : 0;
			if (pItem->GetGem2())
				nGem++;
			if (nGem >= 2)
			{
				nTip = 2;
				bFound = true;
				break;
			}
			if (nGem > 0 && pItem->GetQuality() >= 2 && pItem->GetAddition() >= 12)
				bGood = true;
		}
		if (pItem->IsMedicaEletric())
			bMedica = true;
		if (pItem->IsMoonBoxEx())
			bMoonBox = true;
	}
	if (!bFound)
	{
		if (bMedica)
			nTip = 3;
		else if (bMoonBox)
			nTip = 3;
		else if (bGood)
			nTip = 2;
		else if (this->GetEmoney() >= 1000)
			nTip = 1;
		else
			return nTip;
	}
	this->TestPwdProtectTip(true);
	return nTip;
}
int CHero::GetPwdTipEudemon()
{
	if (!this->TestPwdProtectTip(false))
		return -1;
	if (this->HasEudemonGem5(2) || this->HasEudemonRank15(2))
	{
		this->TestPwdProtectTip(true);
		return 0;
	}
	return -1;
}
BOOL CHero::IsPwdTipCompatible()
{
	if (m_dwData6310 == 0)
	{
		int nCompatible = 0;
		RoleDataQueryEx()->GetCompatible("10001", &nCompatible);
		m_dwData6310 = (nCompatible != 0) + 1;
	}
	return m_dwData6310 - 1;
}
BOOL CHero::CanUseMountItem(CItem* pItem)
{
	if (!g_objGameMap.IsRegionFlag40())
		return false;
	if (!pItem->TestData270(4))
		return false;
	if (pItem->IsMonsterDie())
		return false;
	if (pItem->GetAmountLimit() > g_objHero.GetLev() + 9)
		return false;
	if (pItem->GetAmount() < 100)
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(143197), _TXTATR_SYSTEM, 0xFF0000, 0, false, false);
		return false;
	}
	int nLev = (int)pItem->GetData2B0() / 100;
	if (nLev < 10)
		return false;
	CPet* pPet = this->GetPetByItem(pItem->GetID(), 0);
	if (pPet)
	{
		PetRankInfo* pRank = pPet->GetRankInfo();
		if (pRank && pRank->usLevel == 1)
			return true;
	}
	if (g_objGameMap.IsRegionFlag80())
		return nLev >= 35;
	if (g_objGameMap.IsRegionFlag1() && nLev < 25)
		return false;
	return true;
}
void CHero::SetData6318(DWORD dwData)
{
	m_dwData6318 = dwData;
	m_dwData631C = ::TimeGet();
}
void CHero::StampData631C()
{
	if (m_dwData6318 == 2)
		m_dwData631C = ::TimeGet();
}
void CHero::ProcessMountItem()
{
	if (m_dwData6318 == 0)
		return;
	if (this->TestStatus(USERSTATUS_SORB_REFLECT))
		return;
	OBJID idItem = m_dwData6314;
	if (idItem == 0)
		return;
	CItem* pItem = this->GetItem(idItem, true);
	if (!pItem)
	{
		m_dwData6314 = 0;
		return;
	}
	if (!this->CanUseMountItem(pItem))
		return;
	if (m_dwData6318 != 1)
	{
		if (m_dwData6318 != 2)
			return;
		if (::TimeGet() - m_dwData631C <= 30000)
			return;
		if (this->GetProfession() == 30)
		{
			if (m_dwDataE34[2] != 0)
				return;
			if (this->TestStatus(HeroStatusLow(1)))
				return;
		}
	}
	this->UseMountItem(idItem);
	m_dwData6318 = 0;
}
void CHero::SendAction2674()
{
	CMsgAction msg;
	if (msg.CreateData(m_dwData62F0, 1, m_dwData62EC, (USHORT)0x2674))
		msg.Send();
}
IEntryMap* CHero::QueryEntryMap()	{ return EntryMapQuery(); }
INobility* CHero::QueryNobility()	{ return NobilityQuery(); }
void CHero::Send2051Action28()
{
	CMsg2051 msg;
	if (msg.Create(28, 0, 0))
		msg.Send();
}
void CHero::Send2051Action29()
{
	CMsg2051 msg;
	if (msg.Create(29, this->GetData1440(), 0))
		msg.Send();
}
void CHero::SendAction2677(DWORD dwFirst, DWORD dwData)
{
	CMsgAction msg;
	if (msg.Create(dwFirst, this->GetID(), dwData, (USHORT)0x2677))
		msg.Send();
}
void CHero::ShowRiseStar(int nStar)
{
	const StarUpInfo* pInfo = RoleDataQueryEx()->GetStarUpInfo(nStar);
	if (!pInfo)
		return;
	if (pInfo->nDigit[0])
	{
		int nTens = nStar / 10;
		int nUnits = nStar % 10;
		if (!m_pEffect6320)
			m_pEffect6320 = ::Game3DEffectCreate(NULL);
		char szIndex[20];
		sprintf(szIndex, "risestar%d", nUnits);
		m_pEffect6320->Add(szIndex, true);
		if (nTens > 0)
		{
			sprintf(szIndex, "risestar%d", nTens);
			if (!m_pEffect6324)
				m_pEffect6324 = ::Game3DEffectCreate(NULL);
			m_pEffect6324->Add(szIndex, true);
		}
		m_pEffect6320->Add("risestar", true);
	}
	if (pInfo->nDigit[1])
		g_objHero.Emotion(180, NULL);
}
#include "TeamSearch.h"
#include "3DMapEffect.h"
void CHero::ProcessRiseStar()
{
	if (m_pEffect6320)
		m_pEffect6320->Process();
	if (m_pEffect6324)
		m_pEffect6324->Process();
}
void CHero::ShowRiseStarEffect()
{
	if (!m_pEffect6320 && !m_pEffect6324)
		return;
	int nBgX = 0, nBgY = 0;
	g_objGameMap.World2Bg(m_Info.posWorld.x, m_Info.posWorld.y, nBgX, nBgY);
	int nPosX = nBgX + 0x50;
	if (m_pEffect6320)
	{
		nPosX -= 0x23;
		CMyPos posShow = {nPosX, nBgY};
		m_pEffect6320->Show(posShow, -1);
	}
	if (m_pEffect6324)
	{
		nPosX -= 0x23;
		CMyPos posShow = {nPosX, nBgY};
		m_pEffect6324->Show(posShow, -1);
	}
}
void CHero::SendAction267C()
{
	CMsgAction msg;
	if (msg.Create(1, 1, 1, 1, (USHORT)0x267C, 0))
		msg.Send();
}
void CHero::SendAction267D()
{
	CMsgAction msg;
	if (msg.Create((OBJID)1, (USHORT)0x267D))
		msg.Send();
}
BOOL CHero::TestFriendData08(OBJID idFriend)
{
	CFriend* pFriend = this->GetFriend(idFriend, 1);
	if (pFriend && pFriend->GetData08() == 0)
		return true;
	return false;
}
void CHero::ClearEudemonData24()
{
	m_dwData5330 = 1;
	for (int i = 0; i < this->GetListItemAmount(0); i++)
	{
		CItem* pItem = this->GetListItem(i, 0);
		if (pItem)
		{
			if (pItem->QueryEudemonInfo() && pItem->QueryEudemonInfo()->m_dwData24 >= 2)
				::PostCmd(CMD_NORMAL + 436, pItem->GetID());
			if (pItem->QueryEudemonInfo())
				pItem->QueryEudemonInfo()->m_dwData24 = 0;
		}
	}
	g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(127249), _TXTATR_SYSTEM, 0xFF0000, 0, false, false);
}
void CHero::SendItemAction70(DWORD dwData)
{
	CMsgItem msg;
	if (msg.Create(1, dwData, 0x70))
		msg.Send();
}
void CHero::SendItemAction71()
{
	if (!g_objGameMap.IsRegionFlag2000())
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(160537), _TXTATR_SYSTEM, 0xFF0000, 0, false, false);
		return;
	}
	CMsgItem msg;
	if (msg.Create(1, 0x71))
		msg.Send();
}
void CHero::SetData1BF4(DWORD dwData)	{ m_dwData1BF4 = dwData; }
DWORD CHero::GetData1BF4()				{ return m_dwData1BF4; }
void CHero::SetData5E10(DWORD dwData)	{ m_dwData5E10 = dwData; }
DWORD CHero::QueryData5E10(BOOL bQuery)
{
	if (!bQuery)
		return m_dwData5E10;
	CMsgEudPackage msg;
	if (msg.Create(8, 0x78, this->GetData1C60(), 0, 0))
		msg.Send();
	return 0;
}
void CHero::SendName121()
{
	CMsgName msg;
	if (msg.Create(121, NULL, m_objPlayerDummy.GetDummyTemplate()))
		msg.Send();
}
void CHero::SendName122()
{
	CMsgName msg;
	if (msg.Create(122, NULL, m_objPlayerDummy.GetDummyTemplate()))
		msg.Send();
}
void CHero::SendAction267F(int nData)
{
	if (nData <= 0)
		return;
	CMsgAction msg;
	if (msg.Create(this->GetID(), 0, 0, (USHORT)nData, (USHORT)0x267F, 0))
		msg.Send();
}
void CHero::SendAction267E(DWORD dwData)
{
	CMsgAction msg;
	if (msg.Create(this->GetID(), this->GetID(), dwData, (USHORT)0x267E))
		msg.Send();
}
void CHero::SendItemAction73()
{
	g_objHero.m_objBooth2.Close();
	CMsgItem msg;
	if (msg.Create(this->GetID(), (DWORD)g_objHero.m_wData5FD0, 0x73))
		msg.Send();
}
void CHero::SendItemAction72(DWORD dwData, bool bAction76)
{
	m_objBooth2.Close();
	CMsgItem msg;
	msg.Create(this->GetID(), dwData, bAction76 ? 0x76 : 0x72);
	msg.Send();
}
void CHero::SetData63C4(BYTE ucData)	{ m_ucData63C4 = ucData; }
BYTE CHero::GetData63C4()				{ return m_ucData63C4; }
DWORD CHero::GetPlayerRelation(CPlayer* pPlayer)
{
	if (!pPlayer)
		return 0;
	DWORD dwMate = 0;
	if (strcmp(pPlayer->GetName(), this->GetMate()) == 0)
		dwMate = 0x20;
	return this->GetRelation(pPlayer->GetID()) | dwMate;
}
DWORD CHero::GetRelation(OBJID idPlayer)
{
	DWORD dwRelation = 0;
	if (this->GetFriend(idPlayer, 0))
		dwRelation = 1;
	if (this->GetFriend(idPlayer, 1))
		dwRelation |= 2;
	CSchoolMember* pMember = this->GetSchoolMember(idPlayer);
	if (pMember)
		dwRelation |= pMember->GetRelation();
	return dwRelation;
}
void CHero::SendNameRank(int nType, DWORD dwData)
{
	CMsgName msg;
	if (nType == 1000)
	{
		if (msg.Create(130, NULL, dwData))
			msg.Send();
	}
	else if (nType == 2000)
	{
		if (msg.Create(131, NULL, dwData))
			msg.Send();
	}
}
void CHero::SetRankList(int nPage, const VEC_NAMERANK& setInfo)
{
	std::map<int, VEC_NAMERANK>::iterator it = m_mapData64A0.find(nPage);
	if (it == m_mapData64A0.end())
		m_mapData64A0.insert(std::map<int, VEC_NAMERANK>::value_type(nPage, setInfo));
}
int CHero::GetRankListAmount(int nPage)
{
	std::map<int, VEC_NAMERANK>::iterator it = m_mapData64A0.find(nPage);
	if (it == m_mapData64A0.end())
		return 0;
	return (int)it->second.size();
}
NameRankInfo* CHero::GetRankListInfo(int nPage, int nIndex)
{
	std::map<int, VEC_NAMERANK>::iterator it = m_mapData64A0.find(nPage);
	if (it == m_mapData64A0.end())
		return NULL;
	if (nIndex < 0)
		return NULL;
	if ((DWORD)nIndex > it->second.size())
		return NULL;
	if (it->second.empty())
		return NULL;
	return &it->second[0] + nIndex;
}
bool CHero::HasRankList(int nPage)
{
	if (nPage < 0)
		return false;
	return m_mapData64A0.find(nPage) != m_mapData64A0.end();
}
void CHero::ClearRankList()
{
	for (std::map<int, VEC_NAMERANK>::iterator it = m_mapData64A0.begin(); it != m_mapData64A0.end(); it++)
		it->second.clear();
	m_mapData64A0.clear();
}
void CHero::AddFlowerRecord(const char* pszName, DWORD dwKind, int nDelta)
{
	if (!pszName)
		return;
	for (std::vector<HeroRecord64B0>::iterator it = m_setData64B0.begin(); it != m_setData64B0.end(); it++)
	{
		if (strcmp(pszName, it->strName.c_str()) == 0)
		{
			if (dwKind == 1000)
				it->nData10 += nDelta;
			else if (dwKind == 2000)
				it->nData14 += nDelta;
			return;
		}
	}
	HeroRecord64B0 infoRecord;
	infoRecord.strName = pszName;
	if (dwKind == 1000)
		infoRecord.nData10 += nDelta;
	else if (dwKind == 2000)
		infoRecord.nData14 += nDelta;
	m_setData64B0.push_back(infoRecord);
}
HeroRecord64B0* CHero::GetFlowerRecord(int nIndex)
{
	if (nIndex < 0)
		return NULL;
	if (m_setData64B0.empty() || (DWORD)nIndex >= m_setData64B0.size())
		return NULL;
	return &m_setData64B0[nIndex];
}
CInstruct* CHero::QueryInstruct()	{ return InstructQuery(); }
bool CHero::IsMap2249()
{
	if (g_objGameMap.GetID() == 0x2249 || g_objGameMap.GetID() == 0x224A || g_objGameMap.GetID() == 0x224B || g_objGameMap.GetID() == 0x224C)
		return true;
	return false;
}
void CHero::SetData63EC(DWORD dwData)	{ m_dwData63EC = dwData; }
DWORD CHero::GetData63EC()				{ return m_dwData63EC; }
bool CHero::TestNotJumping()
{
	if (this->IsJump2())
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(121026), _TXTATR_SYSTEM, 0xFF0000, 0, false, false);
		return false;
	}
	return true;
}
void CHero::SetDayTimes(BYTE ucYear, BYTE ucMonth, BYTE ucDay, BYTE ucData, WORD usSunRise, WORD usSunSet, WORD usPassed)
{
	DWORD dwNow = ::TimeGet();
	m_ucDayYear = ucYear;
	m_ucDayDay = ucDay;
	m_ucDayMonth = ucMonth;
	m_ucDayData6677 = ucData;
	m_i64DayStart = (__int64)dwNow - usPassed * 1000;
	m_i64SunRise = usSunRise * 1000 + m_i64DayStart;
	m_i64SunSet = usSunSet * 1000 + m_i64DayStart;
	if (FeatureHubQuery()->GetData4B0())
		::WriteTimeLog("vt.log", "Result: UlPass: %u, DayStarTick: %I64d, SunRise: %I64d, SunSet: %I64d, Year: %4d, Month: %4d, Day: %4d",
			usPassed, m_i64DayStart, m_i64SunRise, m_i64SunSet, m_ucDayYear, m_ucDayMonth, m_ucDayDay);
}
int CHero::GetDayMonthDay()
{
	char szText[128] = "";
	sprintf(szText, "%02d%02d", m_ucDayMonth, m_ucDayDay);
	return atol(szText);
}
void CHero::ShowLunarHint()
{
	m_bLunarTask = 1;
	if (this->GetProfession() != 30)
		return;
	if (this->GetLev() < 20)
		return;
	std::string strTip = "";
	if (CounsellorQuery()->GetState(11, strTip) != 3)
	{
		::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(0x2000), 0);
		return;
	}
	COUNSELLOR_INFO* pInfo = CounsellorQuery()->GetActiveByKind(11);
	int nAmount = this->GetListItemAmount(0);
	std::vector<CItem*> setItem;
	for (int i = 0; i < nAmount; i++)
	{
		CItem* pItem = this->GetListItem(i, 0);
		if (pItem && pItem->HasRank()
				&& (int)CItem::s_ItemData.GetItemTypeData(pItem->GetTypeID(), 11) / 10 == 11
				&& pItem->GetID() != pInfo->idEudemon)
			setItem.push_back(pItem);
	}
	for (std::vector<CItem*>::iterator it = setItem.begin(); it != setItem.end(); it++)
	{
		CItem::EudemonInfo* pEudemon = (*it)->QueryEudemonInfo();
		if ((pEudemon ? (int)pEudemon->m_dwData2B0 : 0) > pInfo->nStar)
		{
			::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(0x80000), 0);
			break;
		}
	}
}
void CHero::ShowLunarHintItem(OBJID idItem)
{
	if (!m_bLunarTask || this->GetProfession() != 30)
		return;
	CItem* pItem = this->GetItemBySource(idItem, 0);
	if (!pItem || (int)CItem::s_ItemData.GetItemTypeData(pItem->GetTypeID(), 11) / 10 != 11)
		return;
	std::string strTip = "";
	if (CounsellorQuery()->GetState(11, strTip) != 3)
	{
		::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(0x2000), 0);
		return;
	}
	COUNSELLOR_INFO* pInfo = CounsellorQuery()->GetActiveByKind(11);
	CItem::EudemonInfo* pEudemon = pItem->QueryEudemonInfo();
	if ((pEudemon ? (int)pEudemon->m_dwData2B0 : 0) > pInfo->nStar
			&& pItem->GetID() != pInfo->idEudemon)
		::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(0x80000), 0);
}
void CHero::ShowLunarHintPlace(OBJID idItem, DWORD dwIndex)
{
	if (!m_bLunarTask || this->GetProfession() != 30)
		return;
	CItem* pItem = this->GetItemBySource(idItem, 0);
	if (!pItem)
		return;
	CItem::s_ItemData.GetItemTypeData(pItem->GetTypeID(), 11);
	if ((int)CItem::s_ItemData.GetItemTypeData(pItem->GetTypeID(), 11) / 10 != 11)
		return;
	switch (dwIndex)
	{
	case 1:
	case 2:
	case 3:
	case 4:
	case 5:
	case 6:
	case 7:
		{
			MagicTypeInfo infoMagic;
			if (!CMagic::s_objMagicData.GetMagicTypeInfo(2011, dwIndex - 1, infoMagic))
				break;
			CItem::EudemonInfo* pEudemon = pItem->QueryEudemonInfo();
			int nStar = pEudemon ? (int)pEudemon->m_dwData2B0 : 0;
			::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(0x8000), (infoMagic.dwDuration << 16) + nStar / 100);
		}
		break;
	case 8:
		::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(0x10000), 0);
		break;
	case 9:
		::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(0x20000), 0);
		break;
	case 10:
		::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(0x40000), 0);
		break;
	}
}
void CHero::ProcessLunarMagic()
{
	if (this->GetProfession() != 30)
		return;
	m_nTerrainNow = g_objGameMap.IsRegionFlag80() ? 1 : 2;
	if (m_nTerrainLast != 0)
	{
		if (m_nTerrainLast == m_nTerrainNow)
			return;
		if (m_nTerrainLast == 2 && m_nTerrainNow == 1)
		{
			if (g_objHero.GetMagic(2011) && !this->IsFlying() && m_nData6778 == 0)
				this->MagicAttack(2011, this->GetID(), false, 0);
		}
		else if (m_nTerrainLast == 1 && m_nTerrainNow == 2)
		{
			CMagic* pMagic = g_objHero.GetMagic(2011);
			if (pMagic && this->IsFlying())
				pMagic->SetLastUse(::TimeGet());
		}
	}
	m_nTerrainLast = m_nTerrainNow;
}
ITeamSearch* CHero::QueryTeamSearch()	{ return TeamSearchQuery(); }
void CHero::SendName163(DWORD dwData, int nData)
{
	CMsgName msg;
	char szText[256] = "";
	sprintf(szText, "%d", nData);
	if (msg.Create(163, szText, dwData))
		msg.Send();
}
void CHero::SendAction263D(DWORD dwData)
{
	CMsgAction msg;
	if (msg.CreateData(0, this->GetID(), dwData, (USHORT)0x263D))
		msg.Send();
}
void CHero::AddMapEffect6718(int nPosX, int nPosY)
{
	this->DelMapEffect6718();
	CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
	if (!pLayer)
		return;
	CMyPos posWorld = {0, 0};
	g_objGameMap.Cell2World(nPosX, nPosY, posWorld.x, posWorld.y);
	m_pData6718 = C3DMapEffect::CreateNew(posWorld, (char*)"skill405", false, false, false);
	if (!m_pData6718)
		return;
	pLayer->AddMapObj(m_pData6718);
	CMyPos posCell = {nPosX, nPosY};
	m_pData6718->SetPos(posCell);
	m_pData6718->SetRotate((float)((-3 - g_objHero.GetDir()) * 45 * (3.14 / 180)), 0);
}
void CHero::DelMapEffect6718()
{
	if (m_pData6718)
	{
		CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
		if (pLayer)
			pLayer->DelObj(m_pData6718, 1);
		m_pData6718 = NULL;
	}
}
DWORD CHero::GetEmoneyEx(bool bData1958)
{
	if (bData1958)
	{
		DWORD dwData1958 = (DWORD)m_dataData1958.GetValue();
		if ((DWORD)m_dataEmoney.GetValue() > dwData1958)
			return (DWORD)m_dataEmoney.GetValue();
		return m_dataData1958.GetValue();
	}
	return m_dataEmoney.GetValue();
}
int CHero::TestEmoney(DWORD dwAmount, bool bData1958)
{
	if (bData1958)
	{
		if ((DWORD)m_dataData1958.GetValue() >= dwAmount)
			return 2;
		return (DWORD)m_dataEmoney.GetValue() >= dwAmount;
	}
	return (DWORD)m_dataEmoney.GetValue() >= dwAmount;
}
void CHero::AddPetRole(CPet* pPet, int nSource)
{
	if (nSource == 1)
	{
		if (!pPet)
			return;
		if (this->GetPet(pPet->GetID(), 1))
			return;
		CItem* pItem = this->GetPackageItem(pPet->GetItemID());
		if (pItem)
		{
			pPet->SetLife(pItem->GetWarGhostExp());
			pPet->SetMaxLife(pItem->GetOriginalAmountLimit());
		}
		m_setPet2.push_back(pPet);
		return;
	}
	if (nSource != 0)
		return;
	if (!pPet)
		return;
	if (this->GetPet(pPet->GetID(), 0))
		this->DelPetRole(pPet->GetID(), 0);
	CItem* pItem = this->GetItem(pPet->GetItemID(), true);
	if (pItem)
	{
		pPet->SetLife(pItem->GetWarGhostExp());
		pPet->SetMaxLife(pItem->GetOriginalAmountLimit());
	}
	m_setPet.push_back(pPet);
}
void CHero::DelPetRole(OBJID idPet, int nSource)
{
	if (nSource == 1)
	{
		for (int i = (int)m_setPet2.size() - 1; i >= 0; i--)
		{
			CPet* pPet = m_setPet2[i];
			if (pPet && pPet->GetID() == idPet)
			{
				SAFE_DELETE(pPet);
				m_setPet2.erase(m_setPet2.begin() + i);
				return;
			}
		}
		return;
	}
	if (nSource != 0)
		return;
	for (int i = (int)m_setPet.size() - 1; i >= 0; i--)
	{
		CPet* pPet = m_setPet[i];
		if (pPet && pPet->GetID() == idPet)
		{
			SAFE_DELETE(pPet);
			m_setPet.erase(m_setPet.begin() + i);
			return;
		}
	}
}
void CHero::AddPetKept(CPet* pPet)
{
	for (int i = (int)m_setPetKept.size() - 1; i >= 0; i--)
	{
		CPet* pOld = m_setPetKept[i];
		if (pOld && pPet->GetID() == pOld->GetID())
		{
			SAFE_DELETE(pOld);
			m_setPetKept.erase(m_setPetKept.begin() + i);
			return;
		}
	}
	m_setPetKept.push_back(pPet);
	::PostCmd(CMD_NORMAL + 180);
}
void CHero::AddItem4628(CItem* pItem)
{
	for (int i = (int)m_setItem4628.size() - 1; i >= 0; i--)
	{
		CItem* pOld = m_setItem4628[i];
		if (pOld && pOld->GetID() == pItem->GetID())
		{
			SAFE_DELETE(pOld);
			m_setItem4628.erase(m_setItem4628.begin() + i);
			return;
		}
	}
	m_setItem4628.push_back(pItem);
}
CPet* CHero::GetPetKeptByItemID(OBJID idItem)
{
	for (int i = (int)m_setPetKept.size() - 1; i >= 0; i--)
	{
		CPet* pPet = m_setPetKept[i];
		if (pPet && idItem == pPet->GetItemID())
			return pPet;
	}
	return NULL;
}
CPet* CHero::GetPetKeptByIndex(UINT uIndex)
{
	if (uIndex >= m_setPetKept.size())
		return NULL;
	return m_setPetKept[uIndex];
}
CPet* CHero::GetPetKept(OBJID idPet)
{
	for (int i = (int)m_setPetKept.size() - 1; i >= 0; i--)
	{
		CPet* pPet = m_setPetKept[i];
		if (pPet && idPet == pPet->GetID())
			return pPet;
	}
	return NULL;
}
CItem* CHero::GetItem4628ByIndex(int nIndex)
{
	if (nIndex < 0 || nIndex >= (int)m_setItem4628.size())
		return NULL;
	return m_setItem4628[nIndex];
}
int CHero::GetItem4628Amount()
{
	int nAmount = 0;
	for (int i = (int)m_setItem4628.size() - 1; i >= 0; i--)
	{
		if (m_setItem4628[i])
			nAmount++;
	}
	return nAmount;
}
CItem* CHero::GetItem4628(OBJID idItem)
{
	for (int i = (int)m_setItem4628.size() - 1; i >= 0; i--)
	{
		CItem* pItem = m_setItem4628[i];
		if (pItem && idItem == pItem->GetID())
			return pItem;
	}
	return NULL;
}
void CHero::ReCallPetItem2()
{
	int nAmount = (int)m_setPetItem2.size();
	if (nAmount == 0)
		return;
	for (int i = 0; i < nAmount; i++)
		this->CallEudenmon(m_setPetItem2[i], 0);
	m_setPetItem2.clear();
}
CPet* CHero::GetPetRoleByIndex(int nIndex, int nSource)
{
	if (nSource == 1)
	{
		int nAmount = (int)m_setPet2.size();
		for (int i = 0; i < nAmount; i++)
		{
			if (m_setPet2[i] && i == nIndex)
				return m_setPet2[i];
		}
		return NULL;
	}
	if (nSource != 0)
		return NULL;
	int nAmount = (int)m_setPet.size();
	for (int i = 0; i < nAmount; i++)
	{
		if (m_setPet[i] && i == nIndex)
			return m_setPet[i];
	}
	return NULL;
}
bool CHero::TestPetTalent(OBJID idItem, int nTalent)
{
	CPet* pPet = this->GetPetByItemID(idItem);
	if (!pPet)
	{
		if (!this->HasPetItem(idItem))
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(127030));
			return false;
		}
		pPet = this->GetPetByItem(idItem, 0);
		if (!pPet)
			return true;
	}
	if (pPet->IsGhost())
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(127031));
		return false;
	}
	CItem* pItem = this->GetItem(idItem, true);
	if (!pItem || !pItem->TestSlot((unsigned short)nTalent))
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(127032));
		return false;
	}
	CPet* pPetRole = this->GetPetByItem(idItem, 0);
	TalentInfo* pInfo = RoleDataQuery()->GetTalentInfo(nTalent);
	if (!pInfo)
		return true;
	if (!pPetRole)
		return false;
	if (*(WORD*)&pInfo->nData3[7] != 1)
		return false;
	if (pPetRole->GetCoolDownFlag((USHORT)nTalent))
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(127033));
		return false;
	}
	if (nTalent == 0x36)
	{
		if (this->GetMoney() >= (DWORD)pInfo->nData3[3] + 100)
			return true;
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(127650));
		pPetRole->SetCoolDown(0x36, ::TimeGet(), 1);
		return false;
	}
	if ((DWORD)pInfo->nData3[3] > this->GetMoney())
	{
		g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(127034));
		return false;
	}
	return true;
}
void CHero::SendPetTalent(OBJID idItem, int nTalent, int nUnused)
{
	if (!this->TestPetTalent(idItem, nTalent))
		return;
	const RealmRecord* pRecord = MyGameDataImpQuery()->GetMagicField(nTalent); CRealmSet* pRealmSet = pRecord ? FeatureHubQuery()->GetRealmSet() : NULL;
	if (pRealmSet && !pRealmSet->CanCreate(pRecord))	return;
	if (nTalent == 0x37)
	{
		FeatureHubQuery()->SetData22C(idItem); FeatureHubQuery()->SetData230(nTalent);
		::PostCmd(CMD_NORMAL + 478, 0);
		return;
	}
	if (nTalent == 0x36)
	{
		FeatureHubQuery()->SetData22C(idItem); FeatureHubQuery()->SetData230(nTalent);
		::PostCmd(CMD_NORMAL + 479, 0);
		return;
	}
	bool bAsked = FeatureHubQuery()->SendDataArrayE3(idItem, nTalent, 0, 0, 0);
	if (!bAsked)
		return;
	CPet* pPet = this->GetPetByItem(idItem, 0);
	if (pPet)
		pPet->SetCoolDown((USHORT)nTalent, ::TimeGet(), 1);
}
void CHero::AttachPetMagic(OBJID idItem)
{
	CPet* pPet = g_objHero.GetPetByItem(idItem, 0);
	if (!pPet)
		return;
	int nAmount = pPet->GetMagicAmount(0);
	for (int i = 0; i < nAmount; i++)
	{
		CMagic* pMagic = pPet->GetMagicByIndex(i, 0);
		if (!pMagic)
			continue;
		if (g_objHero.GetMagic(pMagic->GetIDType()))
			continue;
		if (pMagic->TestTarget(8))
			continue;
		if (pMagic->m_infoMagicType.dwXp == 1)
			continue;
		CMagic* pNew = CMagic::CreateNew(pMagic->GetIDType(), pMagic->GetLevel(), pMagic->GetExp());
		m_setMagic2.push_back(pNew);
	}
}
void CHero::ResetPetMagic(OBJID idUnused)
{
	this->DestroyMagicSet2();
	int nAmount = (int)m_setPetItem.size();
	for (int i = 0; i < nAmount; i++)
		this->AttachPetMagic(m_setPetItem[i]);
}
void CHero::SendPetAction260C(DWORD dwFirst, OBJID idItem)
{
	if (!dwFirst)
		return;
	if (!g_objHero.GetItem(idItem, true))
		return;
	CPet* pPet = g_objHero.GetPetByItem(idItem, 0);
	if (!pPet)
		return;
	CMsgAction msg;
	if (msg.Create(dwFirst, pPet->GetID(), (USHORT)0x260C))
		msg.Send();
}
void CHero::SendPetAction260A(DWORD dwFirst, OBJID idItem, int nMagic)
{
	if (!dwFirst)
		return;
	if (!g_objHero.GetItem(idItem, true))
		return;
	CItem* pItem = g_objHero.GetItem(idItem, true);
	if (!pItem)
		return;
	CPet* pPet = g_objHero.GetPetByItem(idItem, 0);
	if (!pPet)
		return;
	int nSlot = -1;
	if (pItem->GetMagic1() == nMagic)
		nSlot = 1;
	else if (pItem->GetMagic2() == nMagic)
		nSlot = 2;
	else if (pItem->GetMagic3() == nMagic)
		nSlot = 3;
	CMsgAction msg;
	if (msg.CreateData(dwFirst, pPet->GetID(), (DWORD)nSlot, (USHORT)0x260A))
		msg.Send();
}
void CHero::SendPetAction260B(DWORD dwFirst, OBJID idItem, DWORD dwData)
{
	if (!dwFirst)
		return;
	if (!g_objHero.GetItem(idItem, true))
		return;
	CPet* pPet = g_objHero.GetPetByItem(idItem, 0);
	if (!pPet)
		return;
	CMsgAction msg;
	if (msg.CreateData(dwFirst, pPet->GetID(), dwData, (USHORT)0x260B))
		msg.Send();
}
void CHero::SendPetAction260E(DWORD dwFirst, OBJID idItem, int nPosX, int nPosY)
{
	if (!dwFirst)
		return;
	if (!g_objHero.GetItem(idItem, true))
		return;
	CPet* pPet = g_objHero.GetPetByItem(idItem, 0);
	if (!pPet)
		return;
	CMsgAction msg;
	if (msg.CreatePos(dwFirst, pPet->GetID(), nPosX, nPosY, action260E))
		msg.Send();
}
void CHero::GetData4CD8(int nIndex, DWORD* pData0, DWORD* pData1, DWORD* pData2)
{
	if (nIndex < 0 || nIndex > 2)
		return;
	*pData0 = m_dwData4CD8[nIndex*3];
	*pData1 = m_dwData4CD8[nIndex*3+1];
	*pData2 = m_dwData4CD8[nIndex*3+2];
}
void CHero::SendPetAction260D(DWORD dwFirst, OBJID idItem)
{
	if (!idItem)
		return;
	if (!g_objHero.GetItem(idItem, true))
		return;
	CPet* pPet = g_objHero.GetPetByItem(idItem, 0);
	if (!pPet)
		return;
	CMsgAction msg;
	if (msg.Create(dwFirst, pPet->GetID(), (USHORT)0x260D))
		msg.Send();
}
void CHero::SendPetItemAction29(OBJID idItem, OBJID idMagic)
{
	if (!idItem || !idMagic)
		return;
	if (!g_objHero.GetItem(idItem, true))
		return;
	CPet* pPet = g_objHero.GetPetByItem(idItem, 0);
	if (!pPet)
		return;
	if (!pPet->GetMagic(idMagic))
		return;
	CMsgItem msg;
	if (msg.Create(idItem, idMagic, 0x29))
		msg.Send();
}
void CHero::ClearPetKept()
{
	int nAmount = (int)m_setPetKept.size();
	for (int i = 0; i < nAmount; i++)
	{
		if (m_setPetKept[i])
			delete m_setPetKept[i];
	}
	m_setPetKept.clear();
	nAmount = (int)m_setItem4628.size();
	for (int j = 0; j < nAmount; j++)
	{
		if (m_setItem4628[j])
			delete m_setItem4628[j];
	}
	m_setItem4628.clear();
}
void CHero::QueryPlayer260F(OBJID idPlayer)
{
	if (!idPlayer)
		return;
	CMsgAction msg;
	if (msg.Create(g_objHero.GetID(), 0, 0, 0, (USHORT)0x260F, idPlayer))
	{
		this->ClearPetKept();
		msg.Send();
	}
}
void CHero::KeepPetItem2AndKillPets()
{
	int nAmount = (int)m_setPetInfo.size();
	if (nAmount == 0)
		return;
	m_setPetItem2.clear();
	for (int i = 0; i < nAmount; i++)
	{
		CPet* pPet = this->GetPetByIndex(i);
		if (!pPet)
			continue;
		m_setPetItem2.push_back(pPet->GetItemID());
		this->KillEudenmon(pPet->GetItemID());
	}
}
void CHero::SendMercenaryAction1(int nData)
{
	CMsgMercenary msg;
	if(msg.Create(1, this->GetData1C60(), nData))
		msg.Send();
}
void CHero::SendMercenaryAction5()
{
	CMsgMercenary msg;
	if(msg.Create(5, this->GetData1C60(), 0))
		msg.Send();
}
void CHero::OpenPackage2(OBJID id, int nData)
{
	if (id == g_objHero.GetID())
	{
		m_objPackage2.SetType(nData);
		m_objPackage2.SetMaxItemAmount(g_objHero.m_dwData4CD4);
		m_objPackage2.Reset();
		m_objPackage2.SetId(id);
	}
	this->QueryPackage2();
}
void CHero::QueryPackage2()
{
	CMsgEudPackage msg;
	OBJID idPackage = m_objPackage2.GetId();
	int nType = m_objPackage2.GetType();
	if (msg.Create(0, (UCHAR)nType, idPackage, 0))
		msg.Send();
}
void CHero::SendMsg2046Action1()
{
	CMsg2046 msg;
	if (msg.Create(1, 0))
		msg.Send();
}
void CHero::SendTaskAction3()
{
	CMsg2046 msg;
	if (msg.Create(3, 0))
		msg.Send();
}
void CHero::SendTaskAction5(DWORD dwData)
{
	CMsg2046 msg;
	if (msg.Create(5, dwData))
		msg.Send();
}
void CHero::SendTaskAction7(DWORD dwData)
{
	CMsg2046 msg;
	if (msg.Create(7, dwData))
		msg.Send();
}
BOOL CHero::DestroyTask()
{
	for (int i = 0; i < m_infoTaskFile.nAmount; i++)
	{
		for (int j = 0; j < m_setTask[i]->head.nAmountA; j++)
		{
			if (m_setTask[i]->setA[j])
				SAFE_DELETE(m_setTask[i]->setA[j]);
		}
		for (int k = 0; k < m_setTask[i]->head.nAmountB; k++)
		{
			if (m_setTask[i]->setB[k])
				SAFE_DELETE(m_setTask[i]->setB[k]);
		}
		if (m_setTask[i]) delete m_setTask[i]; m_setTask[i] = NULL;
	}
	m_setTask.clear();
	for (DWORD n = 0; n < m_setTaskState.size(); n++)
	{
		if (m_setTaskState[n]) delete m_setTaskState[n];
		m_setTaskState[n] = NULL;
	}
	m_setTaskState.clear();
	return true;
}
BOOL CHero::LoadTask()
{
	char szFile[] = "Ini/TaskLog.dat";
	FILE* fp = fopen(szFile, "r");
	if (!fp)
	{
		::ErrorMsg("Open file %s error", szFile);
		return false;
	}
	fread(&m_infoTaskFile, sizeof(TaskFileHead), 1, fp);
	char szBuf[1024];
	memset(szBuf, 0, sizeof(szBuf));
	for (int i = 0; i < m_infoTaskFile.nAmount; i++)
	{
		TaskInfo* pInfo = new TaskInfo;
		fread(&pInfo->head, sizeof(TaskHead), 1, fp);
		fread(szBuf, pInfo->head.dwLenName, 1, fp);
		pInfo->str28 = szBuf;
		fread(&pInfo->text.head, sizeof(TaskHead2), 1, fp);
		fread(szBuf, pInfo->text.head.dwLenText, 1, fp);
		pInfo->text.strText = szBuf;
		for (int j = 0; j < pInfo->head.nAmountA; j++)
		{
			TaskItemA* pItem = new TaskItemA;
			fread(&pItem->dwData0, 8, 1, fp);
			fread(szBuf, pItem->dwLen, 1, fp);
			pItem->str = szBuf;
			pInfo->setA.push_back(pItem);
		}
		for (int k = 0; k < pInfo->head.nAmountB; k++)
		{
			TaskItemB* pItem = new TaskItemB;
			fread(&pItem->dwData0, 0x0C, 1, fp);
			fread(szBuf, pItem->dwLen1, 1, fp);
			pItem->str1 = szBuf;
			fread(szBuf, pItem->dwLen2, 1, fp);
			pItem->str2 = szBuf;
			pInfo->setB.push_back(pItem);
		}
		m_setTask.push_back(pInfo);
	}
	fclose(fp);
	return true;
}
void CHero::AddTaskState(OBJID id, DWORD dwData)
{
	TaskState* pState = new TaskState;
	pState->id = id;
	pState->dwData = dwData;
	m_setTaskState.push_back(pState);
}
void CHero::ClearTaskState()
{
	for (DWORD i = 0; i < m_setTaskState.size(); i++)
	{
		if (m_setTaskState[i]) delete m_setTaskState[i];
		m_setTaskState[i] = NULL;
	}
	m_setTaskState.clear();
}
void CHero::DelTaskState(OBJID id)
{
	for (DWORD i = 0; i < m_setTaskState.size(); i++)
	{
		if (m_setTaskState[i]->id == id)
		{
			if (m_setTaskState[i]) delete m_setTaskState[i];
			m_setTaskState[i] = NULL;
			m_setTaskState.erase(m_setTaskState.begin() + i);
			::PostCmd(CMD_NORMAL + 174);
			return;
		}
	}
}
void CHero::SetTaskState(OBJID id, DWORD dwData)
{
	int nAmount = (int)m_setTaskState.size();
	for (int i = 0; i < nAmount; i++)
	{
		if (m_setTaskState[i]->id == id)
		{
			m_setTaskState[i]->dwData = dwData;
			::PostCmd(CMD_NORMAL + 174, i);
			return;
		}
	}
}
void CHero::SelectTask(OBJID id)
{
	for (DWORD i = 0; i < m_setTask.size(); i++)
	{
		if (m_setTask[i]->head.id == id)
		{
			m_dwCurTaskData50C8 = m_setTask[i]->text.head.dwData3C;
			m_idCurTask = id;
			m_dwCurTaskData = m_setTask[i]->head.dwData0C;
			m_strCurTask = m_setTask[i]->str28;
			return;
		}
	}
}
CHero::TaskInfo* CHero::GetTaskByStateIndex(int nIndex)
{
	if (nIndex < 0)
		return NULL;
	for (DWORD i = 0; i < m_setTask.size(); i++)
	{
		if (m_setTaskState[nIndex]->id == m_setTask[i]->head.id)
			return m_setTask[i];
	}
	return NULL;
}
CHero::TaskInfo* CHero::GetTaskByIdIndex(int nIndex)
{
	if (nIndex < 0)
		return NULL;
	for (DWORD i = 0; i < m_setTask.size(); i++)
	{
		if (m_setTaskId[nIndex] == m_setTask[i]->head.id)
			return m_setTask[i];
	}
	return NULL;
}
CHero::TaskInfo* CHero::GetTask(OBJID id)
{
	if (id == ID_NONE)
		return NULL;
	for (DWORD i = 0; i < m_setTask.size(); i++)
	{
		if (m_setTask[i]->head.id == id)
			return m_setTask[i];
	}
	return NULL;
}
void CHero::SendDataArray4D(DWORD dw0, DWORD dw1, DWORD dw2)
{
	CMsgDataArray msg;
	DWORD dwData[3] = {dw0, dw1, dw2};
	if (msg.Create(_DATAARRAY_ACTION_SEND4D, 3, dwData))
		msg.Send();
}
void CHero::SendDataArray4C(DWORD dw0, DWORD dw1, DWORD dw2)
{
	CMsgDataArray msg;
	DWORD dwData[3] = {dw0, dw1, dw2};
	if (msg.Create(_DATAARRAY_ACTION_SEND4C, 3, dwData))
		msg.Send();
}
void CHero::SendDataArray60(DWORD dw0, DWORD dw1, DWORD dw2, DWORD dw3, DWORD dw4, DWORD dw5)
{
	DWORD dwData[6] = {dw0, dw1, dw2, dw3, dw4, dw5};
	if (g_objHero.m_dwData62CC == 1)
	{
		::PostCmd(CMD_NORMAL + 1002, 0);
		return;
	}
	CMsgDataArray msg;
	if (msg.Create(_DATAARRAY_ACTION_SEND60, 6, dwData))
		msg.Send();
}
void CHero::SendData11E4(OBJID idItem)
{
	CItem* pItem = g_objHero.GetItem(idItem, true);
	if (!pItem)
	{
		pItem = g_objHero.GetPackageItem(idItem);
		if (!pItem)
			return;
	}
	if (!pItem->GetRecord0A8())
		return;
	if (((DWORD*)pItem->GetRecord0A8())[4] != 1)
	{
		DWORD dwMoney = g_objHero.GetMoney();
		if (0xEE6B2800 - ((DWORD*)pItem->GetRecord0A8())[4] <= dwMoney)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(129206), _TXTATR_SYSTEM, 0xFF0000, 0, false, false);
			return;
		}
	}
	DWORD dwData[4];
	dwData[0] = ((DWORD*)pItem->GetRecord0A8())[0];
	dwData[1] = ((DWORD*)pItem->GetRecord0A8())[1];
	dwData[2] = pItem->GetID();
	dwData[3] = ((DWORD*)pItem->GetRecord0A8())[3];
	if (g_objHero.m_dwData62CC == 1)
	{
		::PostCmd(CMD_NORMAL + 1002, 0);
		return;
	}
	CMsgDataArray msg;
	if (msg.Create(_DATAARRAY_ACTION_SEND62, 4, dwData))
		msg.Send();
}
void CHero::SetData4CD8(DWORD dw0, DWORD dw1, DWORD dw2)
{
	m_dwData4CD8[0] = (dw0 >> 16) & 0xFF;
	m_dwData4CD8[2] = dw0 & 0xFF;
	m_dwData4CD8[1] = (dw0 >> 8) & 0xFF;
	m_dwData4CD8[3] = (dw1 >> 16) & 0xFF;
	m_dwData4CD8[5] = dw1 & 0xFF;
	m_dwData4CD8[4] = (dw1 >> 8) & 0xFF;
	m_dwData4CD8[6] = (dw2 >> 16) & 0xFF;
	m_dwData4CD8[7] = (dw2 >> 8) & 0xFF;
	m_dwData4CD8[8] = dw2 & 0xFF;
	::PostCmd(CMD_NORMAL + 173);
}