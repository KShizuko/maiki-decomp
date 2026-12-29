#include "AllMsg.h"
#include "mapgroup.h"
#include "transformation.h"
#include "Agent.h"
#include "MercenaryTask.h"
#include "User.h"
#include "MsgFamily.h"

CMsgAction::CMsgAction()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgAction::~CMsgAction()
{

}
#include "FamilyFightMgr.h"
#include "UserManager.h"
#include "MapManager.h"
#include "Npc.h"
#include "LeaveWord.h"
#include "Eudemon.h"
#include "EudemonFunc.h"
#include "UserEudPackage.h"
#include "EudemonOfficial.h"
#include "SynManager.h"
#include "SynWarMgr.h"
#include "TotemGroup.h"
#include "ContactPerson.h"
#include "Family.h"
#include "FamilyAttr.h"
#include "DonationDynaSortMgr.h"
#include "CastleMgr.h"
#include "MagicFieldMgr.h"
#include "CounterMgr.h"
#include "EmoneyTrace.h"
#include "QuizManager.h"
#include "DynaSort.h"
#include "PKItemMgr.h"
#include "PKBonusData.h"
#include "VariableSet.h"
#include "VirtualTime.h"
#include "BegTradeMgr.h"
#include "Business.h"
#include "HungGame.h"
#include "FlowerMgr.h"
#include "Skill.h"
#include "LevExp.h"
#include "AttribSynchroObj.h"
#include "GameLogicFunc.h"
#include "MsgFriendInfo.h"
#include "MsgAI_Player.h"
#include "MsgSynInfo.h"
#include "Msg2050.h"
#define		SynWarMgr()		(MapGroup(PID)->GetSynWarMgr())
extern IIntraMsg*	g_pMapGroupMsg;
#include "BoothMgr.h"
BOOL CMsgAction::Create(OBJID idPlayer, int nPosX, int nPosY, USHORT usDir, USHORT usAction, DWORD dwData)
{
	DEBUG_CREATEMSG("ACTION",idPlayer,usAction,"",usDir,0);
	CHECKF(usAction != ID_NONE);
	if (idPlayer == ID_NONE)
		return false;

	this->Init();

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_ACTION;
	m_pInfo->dwTimeStamp=::TimeGet();	

	m_pInfo->idUser		=idPlayer;
	m_pInfo->unPosX		=(USHORT)nPosX;
	m_pInfo->unPosY		=(USHORT)nPosY;
	m_pInfo->unDir		=usDir;
	m_pInfo->dwData		=dwData;
	m_pInfo->usAction	=usAction+9527;
	return true;
}

BOOL CMsgAction::CreateD(OBJID idPlayer, OBJID idTarget, DWORD dwData, USHORT usAction)
{
	DEBUG_CREATEMSG("ACTION",idPlayer,usAction,"",0,0);
	CHECKF(usAction != ID_NONE);
	if (idPlayer == ID_NONE)
		return false;

	this->Init();

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_ACTION;

	m_pInfo->idUser		=idPlayer;
	m_pInfo->idTarget	=idTarget;
	m_pInfo->dwData		=dwData;
	m_pInfo->usAction	=usAction+9527;
	return true;
}

BOOL CMsgAction::CreateWithTime(OBJID idPlayer, int nPosX, int nPosY, USHORT usDir, USHORT usAction, DWORD dwData, DWORD dwTimeStamp)
{
	DEBUG_CREATEMSG("ACTION",idPlayer,usAction,"",usDir,0);
	CHECKF(usAction != ID_NONE);
	if (idPlayer == ID_NONE)
		return false;

	this->Init();

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_ACTION;
	m_pInfo->dwTimeStamp=dwTimeStamp;

	m_pInfo->idUser		=idPlayer;
	m_pInfo->unPosX		=(USHORT)nPosX;
	m_pInfo->unPosY		=(USHORT)nPosY;
	m_pInfo->unDir		=usDir;
	m_pInfo->dwData		=dwData;
	m_pInfo->usAction	=usAction+9527;
	return true;
}

BOOL CMsgAction::CreateB(OBJID idPlayer, DWORD dwTimeStamp, int nPosX, int nPosY, USHORT usDir, USHORT usAction, DWORD dwData)
{
	DEBUG_CREATEMSG("ACTION",idPlayer,usAction,"",usDir,0);
	CHECKF(usAction != ID_NONE);
	if (idPlayer == ID_NONE)
		return false;

	this->Init();

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_ACTION;

	m_pInfo->idUser		=idPlayer;
	m_pInfo->dwTimeStamp=dwTimeStamp;
	m_pInfo->unPosX		=(USHORT)nPosX;
	m_pInfo->unPosY		=(USHORT)nPosY;
	m_pInfo->unDir		=usDir;
	m_pInfo->dwData		=dwData;
	m_pInfo->usAction	=usAction+9527;
	return true;
}

BOOL CMsgAction::CreateA(OBJID idPlayer, DWORD dwTimeStamp, DWORD dwData, USHORT usAction, USHORT usDir)
{
	DEBUG_CREATEMSG("ACTION",idPlayer,usAction,"",usDir,0);
	CHECKF(usAction != ID_NONE);
	if (idPlayer == ID_NONE)
		return false;

	this->Init();

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_ACTION;
	m_pInfo->dwTimeStamp=::TimeGet();	

	m_pInfo->idUser		=idPlayer;
	m_pInfo->dwTimeStamp=dwTimeStamp;
	m_pInfo->dwData		=dwData;
	m_pInfo->unDir		=usDir;
	m_pInfo->usAction	=usAction+9527;
	return true;
}

BOOL CMsgAction::Create(OBJID idPlayer, int nPosX, int nPosY, USHORT usDir, USHORT usAction, USHORT usTargetPosX, USHORT usTargetPosY)
{
	DEBUG_CREATEMSG("ACTION",idPlayer,usAction,"",usDir,0);
	CHECKF(usAction != ID_NONE);
	if (idPlayer == ID_NONE)
		return false;

	this->Init();

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_ACTION;
	m_pInfo->dwTimeStamp=::TimeGet();	

	m_pInfo->idUser		=idPlayer;
	m_pInfo->unPosX		=(USHORT)nPosX;
	m_pInfo->unPosY		=(USHORT)nPosY;
	m_pInfo->unDir		=usDir;
	m_pInfo->usAction	=usAction+9527;

	m_pInfo->usTargetPosX	=usTargetPosX;
	m_pInfo->usTargetPosY	=usTargetPosY;

	return true;
}

BOOL CMsgAction::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_ACTION != this->GetType())
		return false;

	return true;
}
#include "EudStorageSet.h"
#include "RemoteBoothMgr.h"
#include "EudemonPrizeDataSet.h"
#include "Announce.h"
#include "AnnounceData.h"
#include "MsgEudemonChart.h"
#include "CharmSort.h"
#include "AdvertManager.h"
#include "MessagePublish.h"
#include "GameAction.h"
void CMsgAction::Process(void *pInfo)
{
#ifdef _MSGDEBUG
	::LogMsg("Process CMsgAction, idUser:%u, data:%u",
					m_pInfo->idUser,
					m_pInfo->dwData);
#endif

	IRole* pRole	= RoleManager()->QueryRole(this, m_pInfo->idUser);
	if (!pRole)
	{
		if(IsNpcMsg())
		{
			if(m_pInfo->usAction - 9527 == actionQueryAIPlayer)
			{
				IRole* pTarget = RoleManager()->QueryRole(m_pInfo->idTarget);
				if(!pTarget)
					return;
				CMsgAI_Player	msg;
				if(msg.Create(pTarget))
					g_pMapGroupMsg->SendNpcMsg(ID_NONE, &msg);
			}
			return;
		}

		switch((DWORD)m_pInfo->usAction - 9527)
		{
		case actionQueryFriendInfo:
			{
				CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
				if(pTarget)
				{
					CMsgFriendInfo	msg;
					IF_OK(msg.Create(_FRIEND_INFO, pTarget->GetID(), pTarget->GetLookFace(), pTarget->GetLev(), pTarget->GetProfession(), pTarget->GetPk(), pTarget->GetSynID(), pTarget->GetSynRankShow(), pTarget->GetMate(), pTarget->GetNobilityRank(), pTarget->GetMemberTitle()))
						SendMsg(&msg);
				}
			}
			break;
		case actionQueryEnemyInfo:
			{
				CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
				if(pTarget)
				{
					CMsgFriendInfo	msg;
					IF_OK(msg.Create(_ENEMY_INFO, pTarget->GetID(), pTarget->GetLookFace(), pTarget->GetLev(), pTarget->GetProfession(), pTarget->GetPk(), pTarget->GetSynID(), pTarget->GetSynRankShow(), pTarget->GetMate(), pTarget->GetNobilityRank(), pTarget->GetMemberTitle()))
						SendMsg(&msg);
				}
			}
			break;
		case actionQueryStudentsOfStudent:
			{
				CUser* pStudent = UserManager()->GetUser(m_pInfo->idTarget);
				if (pStudent)
				{
					CMsgSchoolMember	msg;
					msg.Create(MESSAGEBOARD_ADDMEMBER, NULL, 0);

					for (int i=0; i<pStudent->GetStudentAmount(); i++)
					{
						CTutor* pTutor = pStudent->GetStudentByIndex(i);
						if (pTutor)
						{
							CUser* pTarget = UserManager()->GetUser(pTutor->GetUserID());
							if (pTarget)
								msg.Append(RELATION_STUDENTOFSTUDENT, MEMBERSTATUS_ONLINE, pTarget, pTutor->GetInfo());
							else
								msg.AppendStudent(RELATION_STUDENTOFSTUDENT, MEMBERSTATUS_OFFLINE, pTutor->GetInfo());
						}
					}
					if (pStudent->GetStudentAmount() > 0)
						SendMsg(&msg);
				}
			}
			break;
		case actionEudemonPrize:
		case actionDynaSortPay:
			{
				CUser* pUser = UserManager()->GetUser(this);
				if(pUser)
					pRole = pUser->QueryRole();
			}
			break;
		}
		if(!pRole)
			return;
	}

	CUser* pUser = NULL;
	pRole->QueryObj(OBJ_USER, IPP_OF(pUser));

	USHORT usAction = m_pInfo->usAction - 9527;

	switch(usAction)
	{
	case actionXpCLear:
	case actionCheckClientBody:
	case actionPromoteMessage:
	case actionReBuildMain:
	case actionReBuildVice:
	case actionEudLuckCompose:
	case actionEudRebuildMainLuck:
	case actionBoardMoveUp:
	case actionEudemonPrize:
	case actionDynaSortPay:
	case actionSnoopSynApply:
	case actionSnoopSynQuery:
		break;
	default:
		m_pInfo->idUser	= pRole->GetID();
		break;
	}

	if(((usAction >= actionBoothBusinessApply && usAction <= actionBoothFetchDeposit) || usAction == actionBoothQueryDeposit) && pUser && m_pInfo->unDir == 0)
	{
		CBooth* pBooth = NULL;
		if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_BOOTH, m_pInfo->dwTimeStamp, IPP_OF(pBooth)))
			return;
		m_pInfo->dwTimeStamp	= pBooth->GetNpcID();
	}

	switch(usAction)
	{
	case actionQueryFriendInfo:
	case actionQueryEnemyInfo:
	case actionQueryLeaveWord:
	case actionQueryPlayer:
	case actionXpCLear:
	case actionQueryCryOut:
	case actionQueryTeamMember:
	case actionQueryEquipment:
	case actionQuerySynInfo:
	case actionTraceEnemy:
	case actionQuerySysLeaveWord:
		break;

	default:
		pRole->ClrAttackTarget();
		break;
	}

	DEBUG_TRY
	switch(usAction)
	{
	case actionSynClearSnoop:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if(!pUser)
				break;
			SynManager()->ClearSnoop(pUser->GetID());
		}
		break;
	case actionExchangeCoat:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if(!pUser)
				break;
			pUser->ExchangeCoat(m_pInfo->dwTimeStamp, m_pInfo->dwData);
		}
		break;
	case actionSynBattleAdd:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if(!pUser)
				break;
			CSyndicate* pSyn = pUser->GetSyndicate();
			if(!pSyn)
				break;
			pSyn->BattleAdd(pUser, m_pInfo->dwTimeStamp, m_pInfo->dwData);
		}
		break;
	case actionEudTrainRewardExp:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if(!pUser)
				break;
			pUser->ClaimEudTrainReward(m_pInfo->dwData, m_pInfo->unDir);
		}
		break;
	case actionSynOpenPole:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if(!pUser)
				break;
			CSyndicate* pSyn = pUser->GetSyndicate();
			if(!pSyn)
				break;
			pSyn->OpenPoleByUser(pUser, m_pInfo->dwData);
		}
		break;
	case actionQuerySynProffer:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if(!pUser)
				break;
			CSynAttr* pSynAttr = pUser->QuerySynAttr();
			if(pSynAttr && pSynAttr->GetSynID() != ID_NONE)
				pSynAttr->SendProfferAttrib(5, NULL);
		}
		break;
	case actionQueryTotemBattleList:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if(!pUser)
				break;
			CSyndicate* pSyn = pUser->GetSyndicate();
			if(!pSyn || !pSyn->QueryTotemGroup())
				break;
			pSyn->QueryTotemGroup()->SendBattleList(pUser, m_pInfo->dwTimeStamp, m_pInfo->dwData);
		}
		break;
	case actionQueryTotemMemberList:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if(!pUser)
				break;
			CSyndicate* pSyn = pUser->GetSyndicate();
			if(!pSyn || !pSyn->QueryTotemGroup())
				break;
			pSyn->QueryTotemGroup()->SendMemberList(pUser, m_pInfo->dwTimeStamp, m_pInfo->dwData);
		}
		break;
	case actionSnoopSynApply:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if(!pUser)
				break;
			SNOOP_INFO stuSnoopInfo;
			memset(&stuSnoopInfo, 0, sizeof(SNOOP_INFO));
			stuSnoopInfo.nSnoopType	= 2;
			stuSnoopInfo.idSyn		= m_pInfo->idUser;
			stuSnoopInfo.nPage		= m_pInfo->dwTimeStamp;
			SynManager()->Snoop(pUser, stuSnoopInfo, m_pInfo->dwData);
		}
		break;
	case actionSnoopSynQuery:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if(!pUser)
				break;
			SNOOP_INFO stuSnoopInfo;
			memset(&stuSnoopInfo, 0, sizeof(SNOOP_INFO));
			stuSnoopInfo.nSnoopType	= 3;
			stuSnoopInfo.idSyn		= m_pInfo->idUser;
			stuSnoopInfo.nType		= m_pInfo->dwData;
			stuSnoopInfo.nPage		= m_pInfo->dwTimeStamp;
			SynManager()->Snoop(pUser, stuSnoopInfo, m_pInfo->unPosX);
		}
		break;
	case actionLearnSkillPay:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if(!pUser)
				break;
			pUser->LearnSkillPay(m_pInfo->dwData, m_pInfo->dwTimeStamp);
		}
		break;
	case actionReBuildVice:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if(!pUser)
				break;
			OBJID idNpc = m_pInfo->dwTimeStamp;
			OBJID idEudemon = m_pInfo->idUser;
			OBJID idSacrifice = m_pInfo->dwData;
			if(!pUser->GetMap()->QueryRole(pUser->GetPosX(), pUser->GetPosY(), idNpc))
				break;
			CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemon(idEudemon);
			CEudemon* pSacrifice = pUser->QueryEudemonPackage()->QueryEudemon(idSacrifice);
			IF_NOT(pEudemon && pSacrifice)
				return;
			pEudemon->RebuildVice(pSacrifice);
		}
		break;
	case actionQueryEudScorePay:
		{
			if(!pUser)
				break;
			CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemon(m_pInfo->dwData);
			if(!pEudemon)
				break;
			if(!pEudemon->IsRebornOrEvolved())
				break;
			if(!pUser->SpendMoney(10000, SYNCHRO_TRUE))
				break;

			CMsgEudemonAttrib	msg;
			if(msg.Create(pEudemon->GetItemID(), 0x24, pEudemon->GetInt(EUD_LIFE_GROW_RATE), EUDATTRI_QUERY_SELF))
			{
				msg.Append(0x25, pEudemon->GetInt(EUD_PHYATK_GROW_RATE));
				msg.Append(0x26, pEudemon->GetInt(EUD_PHYATK_GROW_RATE_MAX));
				msg.Append(0x27, pEudemon->GetInt(EUD_MAGICATK_GROW_RATE));
				msg.Append(0x28, pEudemon->GetInt(EUD_MAGICATK_GROW_RATE_MAX));
				msg.Append(0x29, pEudemon->GetInt(EUD_PHYDEF_GROW_RATE));
				msg.Append(0x2A, pEudemon->GetInt(EUD_MAGICDEF_GROW_RATE));
				pUser->SendMsg(&msg);
			}

			SCORE_INFO info;
			memset(&info, 0, sizeof(SCORE_INFO));
			pEudemon->CalcStarLev(&info, false);
			CMsg2050	msgScore;
			msgScore.Create(pEudemon->GetID(), &info);
			pUser->SendMsg(&msgScore);
			pUser->SendSysMsg("Deducted %d gold", 10000);
		}
		break;
	case actionQueryEudScoreSpell:
		{
			if(!pUser)
				break;
			pUser->QueryEudemonScore(m_pInfo->dwData, 1, m_pInfo->dwTimeStamp);
		}
		break;
	case actionQueryTeamMember:
		{
			if (pUser)
			{
				CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
				if (pTarget && pTarget->GetMapID() == pUser->GetMapID())
				{
					CMsgAction msg;
					IF_OK (msg.Create(m_pInfo->idUser, pTarget->GetPosX(), pTarget->GetPosY(), 0, actionQueryTeamMember, m_pInfo->idTarget))
						pUser->SendMsg(&msg);
				}
			}
		}
		break;

	case actionQueryPlayer:
		{
			if (pUser)
			{
				IRole* pRole = pUser->FindAroundRole(m_pInfo->idTarget);
				if (pRole)
				{
					if (pRole->GetDistance(pUser->GetPosX(), pUser->GetPosY()) <= CELLS_PER_VIEW)
					{
						pRole->QueryMapThing()->SendShow(pUser->QueryRole());
					}
				}
			}
		}
		break;

	case actionChangeFace:
		{
			if (pUser)
			{
				if (!pUser->SpendMoney(500, true))
				{
					pUser->SendSysMsg(STR_NOT_SO_MUCH_MONEY);
					return;
				}

				pUser->SetFace(m_pInfo->dwData);

				pUser->BroadcastRoomMsg(this, true);

				CTeam* pTeam = pUser->GetTeam();
				if (pTeam)
					pTeam->BroadcastTeamMsg(this, pUser);
			}
		}
		break;
	case actionChgDir:
		{
			pRole->SetDir(m_pInfo->unDir);
			pRole->BroadcastRoomMsg(this, EXCLUDE_SELF);
		}
		break;
	case actionFireworks:
		{
			pRole->BroadcastRoomMsg(this, EXCLUDE_SELF);
		}
		break;
	case actionPosition:
		{
		}
		break;
	case actionEmotion:
		{
			if (pUser)
			{
				pRole->SetPose(m_pInfo->dwData);

				if (_ACTION_COOL == m_pInfo->dwData)
				{
					if (::TimeGet()-pUser->m_dwLastCoolShow > 3000)
					{
						if (pUser->IsAllNonsuchEquip())
							m_pInfo->dwData	|= (pUser->GetProfession()*0x00010000 + 0x01000000);
						else if ((pUser->GetArmorTypeID()%10) == 9)
							m_pInfo->dwData |= pUser->GetProfession()*0x010000;

						pUser->m_dwLastCoolShow = ::TimeGet();
					}
				}
#if	defined(PALED_DEBUG)
				if(m_pInfo->dwData >= 1 && m_pInfo->dwData <= 10)
					pUser->GetMap()->BroadcastDance(pUser, m_pInfo->dwData);
				else
#endif
				pRole->BroadcastRoomMsg(this, INCLUDE_SELF);
			}
		}
		break;
	case actionBroadcastPos:
		{
		}
		break;
	case actionDivorce:
		{
			ASSERT(!"仅下传此消息");
		}
		break;
	case actionChgMap:
		{
			if (pUser && !pUser->IsAlive())
			{
					pUser->SendSysMsg(STR_DIE);
					return;
			}

			if(!pUser)
				break;
			pRole->ProcessOnMove(MOVEMODE_CHGMAP);
			pUser->ChangeMap();
		}
		break;
	case actionFlyMap:
		{
			if (pUser && !pUser->IsAlive())
			{
					pUser->SendSysMsg(STR_DIE);
					return;
			}

			ASSERT(!"actionFlyMap");
			return ;

			if(!pUser)
				break;
			pRole->ProcessOnMove(MOVEMODE_CHGMAP);
			OBJID idMap = m_pInfo->idTarget;
			pUser->FlyMap(idMap, m_pInfo->unPosX, m_pInfo->unPosY);
		}
		break;
	case actionChgWeather:
		{
			ASSERT(!"仅下传此消息");
		}
		break;
	case actionDie:
		{
			CMonster* pMonster;
			if(pRole->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
			{
				if(!pMonster->IsDeleted())
				{
					pMonster->DelMonster();
				}
			}
			else if(pUser)
			{
				pUser->AddAttrib(_USERATTRIB_LIFE, -1*pUser->GetLife(), SYNCHRO_FALSE);
				pUser->AddAttrib(_USERATTRIB_MANA, -1*(pUser->GetMana()/2), SYNCHRO_TRUE);
				pUser->BroadcastRoomMsg(this, EXCLUDE_SELF);

				UserManager()->KickOutSocket(this->GetSocketID(), "player suicide");
			}
		}
		break;
	case actionQuitSyn:
		{
		}
		break;
	case actionWalk:
	case actionRun:
		{
		}
		break;
	case actionEnterMap:
		{
			if(pUser)
			{
				OBJID idMapDoc = ID_NONE;
				CGameMap* pMap = MapManager()->QueryMap(pUser->GetMapID());
				IF_OK (pMap)
				{
					idMapDoc = pMap->GetDocID();

					CMsgAction	msg;
					if(msg.Create(pUser->GetMapID(), pUser->GetPosX(), pUser->GetPosY(), pUser->GetDir(), actionEnterMap, idMapDoc))
						SendMsg(&msg);

					pUser->EnterMap();
					pUser->QueryBusiness()->ResumeBusiness();
					if(!pUser->IsAgent())
						MapGroup(PID)->QueryIntraMsg()->QueryFee(pUser->GetAccountID(), 0);
					BegTradeMgr()->SendAutoTradeEnable(pUser);
					pUser->SendLoginTimeIp();
					VirtualTime()->SendTime(pUser);
					::MyLogSave("syslog/track_login", "3 actionEnterMap User:%s idSocket:%u idAccount:%u", pUser->GetName(), pUser->GetSocketID(), pUser->GetAccountID());
				}
				else
				{
					LOGERROR("Error: invalid map id[%u] of user:%u", pUser->GetMapID(), pUser->GetID());
				}
				CheckActionCheat(pUser, 0, m_pInfo->dwData);
			}
		}
		break;
	case actionGetItemSet:
		{
			if(!pUser)
				break;
			CheckActionCheat(pUser, 1, m_pInfo->dwData);
			pUser->SendItemSet();

			pUser->SendBonusInfo();
			pUser->SendAllEudemonInfo();

			CMsgAction	msg;
			if(msg.Create(pUser->GetID(), 0, 0, 0, actionGetItemSet, 0, 0))
				SendMsg(&msg);

			pUser->QueryEudemonOfficial()->SendOfficialList();
			if(pUser->GetGodStatus())
			{
				pUser->SetGodStatus(pUser->GetGodStatus(), false);
				if(pUser->QueryStatus(152))
				{
					CMsgAction	msgActionLight;
					IF_OK(msgActionLight.Create(pUser->GetID(),0,0,0,actionGodBlessLight))
						pUser->SendMsg(&msgActionLight);
				}
			}
			pUser->ResendSpecialStatus();
			pUser->QueryFlowerMgr()->SendFlowerInfo();
			pUser->SendLostItemAmount();
			if(pUser->QueryStatus(174))
				pUser->SetAttrib(_USERATTRIB_LOOKFACE, pUser->GetLookFace(), SYNCHRO_BROADCAST);
		}
		break;
	case actionGetGoodFriend:
		{
			if(!pUser)
				break;
			CheckActionCheat(pUser, 2, m_pInfo->dwData);
			CMsgAction	msg;
			if(msg.Create(pUser->GetID(), 0, 0, 0, actionGetGoodFriend, 0, 0))
				SendMsg(&msg);

			pUser->SendGoodFriend();
			pUser->QueryEnemy()->SendToClient();

			CBizPartner* pBizPartner = pUser->QueryBizPartner();
			if(pBizPartner)
			{
				pBizPartner->SendAll(pUser);
				pBizPartner->BroadcastOnline(true);
			}
			CContactPerson* pContactPerson = pUser->QueryContactPerson();
			if(pContactPerson)
			{
				pContactPerson->SendList(1);
				pContactPerson->SendList(2);
				pContactPerson->SendList(3);
				pContactPerson->SendList(4);
			}

			LeaveWord()->ShowWords(pUser, 1);
			LeaveWord()->ShowSysWords(pUser);
			pUser->SendVisShopItemUse();
		}
		break;
	case actionGetWeaponSkillSet:
		{
			if(!pUser)
				break;
			CheckActionCheat(pUser, 3, m_pInfo->dwData);
			CMsgAction	msg;
			if(msg.Create(pUser->GetID(), 0, 0, 0, actionGetWeaponSkillSet, 0, 0))
				SendMsg(&msg);

			pUser->SendAllWeaponSkillInfo();
			pUser->SendMainUserInfo();
			pUser->SendSubUserInfo();
		}
		break;
	case actionGetMagicSet:
		{
			if(!pUser)
				break;
			CheckActionCheat(pUser, 4, m_pInfo->dwData);
			CMsgAction	msg;
			if(msg.Create(pUser->GetID(), 0, 0, 0, actionGetMagicSet, 0, 0))
				SendMsg(&msg);

			pUser->SendAllMagicInfo();
			pUser->QuerySupermanSecs();
			pUser->SendMagicCoolDowns();
			QuizManager()->SendAnswerNum(pUser);
		}
		break;
	case actionGetSynAttr:
		{
			if(!pUser)
				break;
			CheckActionCheat(pUser, 5, m_pInfo->dwData);
			CMsgAction	msg;
			if(msg.Create(pUser->GetID(), 0, 0, 0, actionGetSynAttr, 0, 0))
				SendMsg(&msg);

			pUser->QuerySynAttr()->SendInfoToClient(false);

			CSynPtr pSyn = SynManager()->QuerySyndicate(pUser->GetSynID());
			if(pSyn)
			{
				pSyn = pSyn->GetMasterSyn();
				pSyn->SendInfoToClient(pUser);
				pSyn->SendPostLowest(pUser);
			}

			if(pSyn && pSyn->GetInt64(SYNDATA_MONEY) <= 0)
				pUser->SendSysMsg(_TXTATR_SYNDICATE, STR_DESTROY_SYNDICATE_SOON);

			OBJID idSyn = MapGroup(PID)->GetSynManager()->GetMapSynID(WHITE_SYN_MAP_ID);
			if(idSyn != ID_NONE)
			{
				CMsgSyndicate	msg;
				IF_OK(msg.Create(SET_WHITE_SYN, idSyn))
					pUser->SendMsg(&msg);
			}
			 idSyn = MapGroup(PID)->GetSynManager()->GetMapSynID(BLACK_SYN_MAP_ID);
			if(idSyn != ID_NONE)
			{
				CMsgSyndicate	msg;
				IF_OK(msg.Create(SET_BLACK_SYN, idSyn))
					pUser->SendMsg(&msg);
			}

			if(pSyn)
			{
				if(pUser->QuerySynAttr() && pSyn->IsOfficialRank(pUser->GetSynRank()))
				{
					DWORD dwEmployTime = pUser->QuerySynAttr()->GetEmployTime();
					DWORD dwNow = ::TimeGet(TIME_MINUTE) / 100;
					if(dwEmployTime > dwNow)
					{
						int nHours = ::HourStampDiff(dwEmployTime, dwNow);
						if(nHours <= 24 && nHours > 0)
						{
							int nYear	= dwEmployTime / 1000000 + 2000;
							int nMonth	= (dwEmployTime / 10000) % 100;
							int nDay	= (dwEmployTime / 100) % 100;
							pUser->SendSysMsg("Your term will end on %d-%d-%d!", nYear, nMonth, nDay);
							CUser* pLeader = UserManager()->GetUser(pSyn->GetInt(SYNDATA_LEADERID));
							if(pLeader)
								pLeader->SendSysMsg("%s's term as %s will end on %d-%d-%d!", pUser->GetName(), pUser->QuerySynAttr()->GetRankTitle(pUser->GetSynRank()), nYear, nMonth, nDay);
						}
					}
				}
				pSyn->SendSynLevelInfo(pUser);
				pSyn->SendRankInfo(pUser);
			}
			CMsgName	msgSynMapOwner;
			IF_OK(msgSynMapOwner.CreateHead(NAMEACT_SYNWAR_IS_MAPOWNERSYNMEMBER, SynWarMgr()->GetSynMapOccupySynID()))
				pUser->SendMsg(&msgSynMapOwner);
		}
		break;
	case actionQuerySchoolMember:
		{
			if (!pUser)
				break;
			CheckActionCheat(pUser, 6, m_pInfo->dwData);
			pUser->SendTutorInfo();

			pUser->NotifyTutorStatus(MEMBERSTATUS_ONLINE);
			if(pUser->GetAdultAccountType() == 1)
			{
				CMsgAction	msg2;
				IF_OK(msg2.Create(pUser->GetID(), 0, 0, 0, actionAdultAccountType, pUser->GetAdultAccountType()))
					SendMsg(&msg2);
				pUser->AccumulateOffline();
				pUser->SendOnlineOfflineTime();
			}
			pUser->QueryHungGame()->CheckHungMap();

			int nCoachTime = pUser->GetCoachTime();
			if(nCoachTime > 0)
			{
				int nMinutes = (::TimeGet(TIME_SECOND) - pUser->GetLastLogout()) / 60 / 10 * 20;
				if(nMinutes >= nCoachTime)
					nMinutes = nCoachTime;
				if(nMinutes > 0)
				{
					pUser->SetCoachTime(nCoachTime - nMinutes, false);
					int nLev = pUser->GetLev();
					CLevExpData* pData = LevExpSet()->QueryLevExp(pUser->GetEudemonQueryA(), nLev);
					IF_NOT(pData)
						return;
					__int64 i64LevExp = pData->GetInt64(LEVEXPDATA_USRUPLEVEXP);
					__int64 i64Exp = pUser->GetExp();
					float fOldLev = (float)(i64Exp / (double)i64LevExp + pUser->GetLev());
					MK_UPLEV_INFO info;
					if(pUser->CalcExpPointAdjust(nMinutes*10, &info, true))
						pUser->ApplyUplevInfo(&info);
					double dLevAdd = info.dExpRate * 0.00001 + pUser->GetLev() - fOldLev;
					pUser->SendSysMsg("Taught by others, you gained %I64u teaching Exp while offline. Level up: %.3f", info.i64Exp, dLevAdd);
				}
			}
			for(int i = 0; i < pUser->GetEudemonAmount(); i++)
			{
				CEudemon* pEudemon = pUser->QueryEudemonByIndex(i);
				if(pEudemon)
					pEudemon->SendChartInfo(NULL, false);
			}
			CMsgAction	msg;
			if(msg.Create(pUser->GetID(), 0, 0, 0, actionQuerySchoolMember, 0, 0))
				SendMsg(&msg);
			CAttribSynchroObj	objSynchro;
			objSynchro.Add(0x36);
			objSynchro.Add(0x37);
			objSynchro.Add(0x3B);
			objSynchro.Add(0x38);
			objSynchro.Add(0x39);
			objSynchro.Add(0x3A);
			objSynchro.Add(0x3C);
			pUser->SynchroAttrib(&objSynchro, true);
		}
		break;
	case actionCheckCarryStatus:
		{
			if(!pUser)
				break;
			CheckActionCheat(pUser, 7, m_pInfo->dwData);
			CMsgAction	msg;
			if(msg.Create(pUser->GetID(), 0, 0, 0, actionCheckCarryStatus, 0, 0))
				pUser->SendMsg(&msg);
			if(pUser->QueryStatus(165))
				pUser->SendBittenInfo();
			if(!pUser->QueryMagic()->FindMagic(1013))
				pUser->QueryMagic()->LearnMagic(1013, 0, true, true);
			if(MapGroup(PID)->GetSynWarMgr()->IsWarTime() && pUser->GetMap()->IsSynMap())
			{
				pUser->SetSynWarKill(VariableSet()->GetCoolDown(pUser->GetID(), 6));
				pUser->SetSynWarBeKill(VariableSet()->GetCoolDown(pUser->GetID(), 7));
			}
			MapGroup(PID)->GetSynWarMgr()->SendStart(pUser);
			CSyndicate* pSyn = pUser->GetSyndicate();
			if(pSyn)
				pSyn->SendCoachList(pUser);
			QuizManager()->SendHistoryScore(pUser);
			DynaSortMgr()->SendSuperiorSort(pUser);
			PKItemMgr()->NotifyLogin(pUser);
		}
		break;
	case actionQuerySkillSet:
		{
			if(!pUser)
				break;
			CheckActionCheat(pUser, 8, m_pInfo->dwData);
			CMsgAction	msg;
			if(msg.Create(pUser->GetID(), 0, 0, 0, actionQuerySkillSet, 0, 0))
				SendMsg(&msg);
			if(pUser->QuerySkill())
				pUser->QuerySkill()->SendInfo();
		}
		break;
	case actionGetFamilyAttr:
		{
			if(!pUser)
				break;
			CheckActionCheat(pUser, 9, m_pInfo->dwData);
			CMsgAction	msg;
			IF_OK(msg.Create( pUser->GetID(), 0, 0, 0, actionGetFamilyAttr, 0, 0 ))
				SendMsg(&msg);
			CFamilyAttr* pAttr = pUser->QueryFamilyAttr();
			CHECK(pAttr);
			pAttr->SendFamilyInfo();
			CFamily* pFamily = pAttr->QueryFamily();
			if(pFamily)
			{
				CMsgFamily	msgFamily;
				IF_OK(msgFamily.Create( actionFamilyNameSet, pUser->GetID(), pUser->GetFamilyID(), pUser->GetFamilyMemberRank(), pFamily->GetStr(FAMILYDATA_family_name) ))
					pUser->SendMsg(&msgFamily);
				pFamily->SyncMapID(pUser);
			}
			MapGroup(PID)->GetFamilyFightMgr()->SendFightInfo(pUser);
		}
		break;
	case actionQueryPwdState:
		{
			CheckActionCheat(pUser, 10, m_pInfo->dwData);
			int nState = 0;
			if(pUser->GetPasswordId())
				nState = 1;
			else if(pUser->GetPasswordCardId())
			{
				nState = 2;
				CMsgAction	msgCard;
				if(msgCard.Create(pUser->GetID(), 0, 0, 0, actionPasswordCardCheck, 0))
					pUser->SendMsg(&msgCard);
			}
			CMsgAction	msg;
			IF_OK(msg.Create( pUser->GetID(), 0, 0, 0, actionQueryPwdState, nState ))
				SendMsg(&msg);
			pUser->SendAccProtectState();
			MapGroup(PID)->GetBoothMgr()->SendBoothInfo(pUser);
			pUser->QueryContactPerson()->BroadcastOnline(true);
		}
		break;
	case actionQueryCard:
		{
			CheckActionCheat(pUser, 11, m_pInfo->dwData);
			CMsgAction	msg;
			IF_OK(msg.Create( pUser->GetID(), 0, 0, 0, actionQueryCard, DWORD(pUser->IsCardCheckOutAble()) ))
				pUser->SendMsg(&msg);
			pUser->CreateOK();
			if(PKBonusDataSet()->QueryByHunter(pUser->GetID()))
			{
				CMsgName	msg;
				IF_OK(msg.CreateHead(NAMEACT_TONPCPLACE_GET_PK_BONUS, 0))
					pUser->SendMsg(&msg);
			}
		}
		break;
	case actionPasswordCardCheck:
		{
			if(m_pInfo->dwData == pUser->GetPasswordCardId())
			{
				pUser->SendPasswordCardQuestion(2);
				break;
			}
			CMsgAction	msg;
			if(msg.Create(pUser->GetID(), 0, 0, 0, actionPasswordCardCheck, 1))
				pUser->SendMsg(&msg);
		}
		break;
	case actionPasswordCardCancel:
		{
			if(pUser->GetStatusMask() & 6)
				break;
			if(m_pInfo->dwData == 1)
			{
				if(!pUser->GetPasswordCardId())
					break;
				pUser->EraseCard3(1);
				CMsgAction	msg;
				if(msg.Create(pUser->GetID(), 0, 0, 0, actionPasswordCardCancel, 2))
					pUser->SendMsg(&msg);
				break;
			}
			DWORD dwPasswordId = pUser->GetPasswordId();
			if(dwPasswordId > 0)
			{
				if(dwPasswordId == m_pInfo->dwTimeStamp)
				{
					pUser->SetPasswordCardId(0);
					pUser->SetPasswordId(0, true);
					if(this->Create(pUser->GetID(), 0, 0, 0, actionPasswordCardCancel, 1))
						pUser->SendMsg(this);
				}
				else
				{
					if(this->Create(pUser->GetID(), 0, 0, 0, actionPasswordCardCancel, 3))
						pUser->SendMsg(this);
				}
			}
			else
				pUser->SendSysMsg("Sorry, you have not applied for login password protection. Unable to cancel it.");
		}
		break;
	case actionJump:
		{
			if(pRole->IsObjType(OBJ_EUDEMON|OBJ_MONSTER))
			{
				if(pRole->GetPosX() == m_pInfo->usTargetPosX && pRole->GetPosY() == m_pInfo->usTargetPosY)
					break;
				pRole->BroadcastRoomMsg(this, INCLUDE_SELF);
				if(pRole->GetDistance(m_pInfo->usTargetPosX, m_pInfo->usTargetPosY) >= CELLS_PER_BLOCK)
				{
					pRole->ProcessOnMove(MOVEMODE_TRANS);
					ASSERT(pRole->GetMap()->IsValidPoint(m_pInfo->usTargetPosX, m_pInfo->usTargetPosY));
					pRole->TransPos(m_pInfo->usTargetPosX, m_pInfo->usTargetPosY);
				}
				else
				{
					pRole->ProcessOnMove(MOVEMODE_JUMP);
					pRole->JumpPos(m_pInfo->usTargetPosX, m_pInfo->usTargetPosY);
				}
				break;
			}

			if (pUser)
			{
				CGameMap* pMap = pUser->GetMap();
				if(!pMap)
					break;
				if(pMap->GetType() & 0x80000000)
					break;
				if(pMap->IsInRegionType(0x800000, pUser->GetPosX(), pUser->GetPosY()))
					break;

				pUser->m_dwLastJump = m_pInfo->dwTimeStamp;

				if (!pUser->IsAlive())
				{
					pUser->SendSysMsg(STR_DIE);
					return;
				}

				if (!pUser->IsGM() && pUser->GetDistance(m_pInfo->usTargetPosX, m_pInfo->usTargetPosY) >= 2*CELLS_PER_BLOCK)
				{
					pUser->SendSysMsg(STR_INVALID_MSG);
					UserManager()->KickOutSocket(m_idSocket, "Jump too far");
					return;
				}
				if (pUser->QueryTransformation() && !pUser->QueryTransformation()->IsJumpEnable())
				{
					UserManager()->KickOutSocket(m_idSocket, "Can't jump!");
					return;
				}
				pUser->Jump(m_pInfo->usTargetPosX, m_pInfo->usTargetPosY);
			}
		}
		break;
	case actionSynchro:
		{
			if (pUser && pUser->IsAlive())
			{
				if(pUser->IsSynchro())
				{
					LOGERROR("*Receive synchro msg when no flag!!![%s]", pUser->GetName());
					return;
				}
				pUser->SetSynchro(true);
			}

			if (pRole->GetPosX() != m_pInfo->usTargetPosX || pRole->GetPosY() != m_pInfo->usTargetPosY)
			{
				pRole->BroadcastRoomMsg(this, EXCLUDE_SELF);

				if(pRole->GetDistance(m_pInfo->usTargetPosX, m_pInfo->usTargetPosY) >= CELLS_PER_BLOCK)
					break;
				CGameMap* pMap = pRole->GetMap();
				if(!pMap)
					break;
				if(pRole->IsObjType(OBJ_USER))
				{
					if(pMap->GetType() & 0x80000000)
						break;
					if(pMap->IsInRegionType(0x800000, pRole->GetPosX(), pRole->GetPosY()))
						break;
				}
				pRole->ProcessOnMove(MOVEMODE_SYNCHRO);
				pRole->JumpPos(m_pInfo->usTargetPosX, m_pInfo->usTargetPosY);
			}
		}
		break;
	case actionXpCLear:
		{
			if(!pUser)
				break;

			if(m_pInfo->idUser == 809834)
			{
				OBJID	idCheatKind = m_pInfo->unDir;
				DWORD	dwCheatMark	= m_pInfo->dwData;
				pUser->SetCheatMark(idCheatKind, dwCheatMark);
	
				::MyLogSave("gmlog/cheat", "client cheater found: name=%s, type=%u", pUser->GetName(), m_pInfo->unDir);
				break;
			}
			
			pUser->ClsXpVal();
		}
		break;
	case actionStopTeamXP:
		{
			CTeam* pTeam = pUser->GetTeam();
			if(pTeam)
				pTeam->StopTeamXP(m_pInfo->idUser);
		}
		break;
	case actionRebornVip:
		{
			if(pUser && !pUser->IsAlive())
			{
				pUser->Reborn(true, true, 0);
			}
		}
		break;

	case actionReborn:
		{
			if(pUser && !pUser->IsAlive())
			{
				pUser->Reborn(true, false, 0);
			}
		}
		break;
	case actionCheckClientBody:
		{
			if(m_pInfo->idUser == 9687)
			{
				pUser->CheckAuthCode(m_pInfo->dwData);
				break;
			}
			if(pUser && !pUser->IsAlive() && pUser->QueryStatus(152) && !(pUser->GetMap()->GetType() & 0x40000))
				pUser->Reborn(false, false, 0);
		}
		break;
	case actionGhost:
		{
			if(pUser && !pUser->IsAlive())
			{
				pUser->TransformGhost();
			}
		}
		break;

	case actionFarewellFriends:
		{
			if(!pUser)
				break;
			if(pUser->GetStatusMask() & 6)
			{
				CMsgTalk msg;
				IF_OK(msg.Create(_TXTATR_MESSAGEBOX, STR_PROTECTED_ACCOUNT_OPERATE_DISABLE))
					pUser->SendMsg(&msg);
				return;
			}
			CLeaveWord* pLeaveWord = MapGroup(PID)->GetLeaveWord();
			int nLoop = 0;
			for(int i = 0; i < pUser->GetFriendAmount(); i++)
			{
				if(++nLoop > 100){ ASSERT(!"DEAD_LOCK_BREAK"); break; }
				CFriend* pFriend = pUser->GetFriendByIndex(i);
				IF_OK(pFriend)
				{
					CUser* pTarget = UserManager()->GetUser(pFriend->GetFriendID());
					if(pTarget)
						pTarget->SendSysMsg("Your friend %s, heartbroken and weary of all things, wishes to leave the mortal world!", pUser->GetName());
					else if(pLeaveWord)
					{
						char szWords[256];
						sprintf(szWords, "Your friend %s, heartbroken and weary of all things, wishes to leave the mortal world!", pUser->GetName());
						pLeaveWord->InsertWords(pUser->GetName(), pFriend->GetFriendName(), szWords, 0);
					}
				}
			}
		}
		break;
	case actionDelRole:
		{
			if (pUser)
			{
				if(pUser->HasSubUser())
					break;
				if(pUser->GetStatusMask() & 6)
				{
					CMsgTalk msg;
					IF_OK(msg.Create(_TXTATR_MESSAGEBOX, STR_PROTECTED_ACCOUNT_OPERATE_DISABLE))
						pUser->SendMsg(&msg);
					return;
				}
				if(!pUser->CheckSecondPassword())
					break;

				SQLBUF szSQL;
				sprintf(szSQL, "SELECT COUNT(*) FROM cq_deluser WHERE id=%u", pUser->GetID());
				CAutoPtr<IRecordset> pRes(Database()->CreateNewRecordset(szSQL, true));
				if(!pRes || pRes->GetInt(0) > 0)
				{
					::SysLogSave("deluser", "delete user failed. cq_deluser id:%u is exisit.", pUser->GetID());
					break;
				}

				if(pUser->GetType() > 0)
				{
					SUBUSER_INFO* pMainInfo = pUser->QueryMainUserInfo();
					if(pMainInfo)
					{
						CUser* pMain = UserManager()->GetUser(pMainInfo->id);
						if(pMain)
						{
							SUBUSER_INFO* pInfo = pMain->FindSubUser(pUser->GetID());
							if(pInfo)
							{
								pInfo->bDel		= true;
								pInfo->bOnline	= false;
								pMain->AddDelSubUser(pInfo);
								pMain->DelSubUser(pUser->GetID());
							}
						}
					}
				}

				pUser->SaveInfo();

				if(pUser->QueryContactPerson())
					pUser->QueryContactPerson()->BeforeDelRole();
				if(pUser->QueryBizPartner())
					pUser->QueryBizPartner()->BeforeDelRole();
				MapGroup(PID)->GetDonationSortMgr()->DelRoleProc(pUser);
				CastleMgr()->OnDelRole(pUser);
				MgcFieldMgr()->DelFieldByUser(pUser, 2, NULL);
				CounterMgr()->UserLeave(pUser->GetLev());

				if(pUser->GetSynID())
					pUser->QuerySynAttr()->LeaveSyn(false, DELRECORD_FALSE, SYNCHRO_TRUE, true);

				CFamily* pFamily = pUser->QueryFamily();
				if(pFamily)
				{
					pFamily->MemberLeaveWithMate(pUser->GetID(), pUser->GetMate(), false);
					if(pUser->QueryFamilyAttr())
						pUser->QueryFamilyAttr()->LeaveFamily(false, true);
				}

				if (pUser->IsMarried())
				{
					CUser* pMate = UserManager()->GetUser(pUser->GetMate());
					if (pMate)
					{
						pMate->UpdateMate(NOMATE_NAME, true);
					}
					else
					{
						SQLBUF szSQL = "";
						sprintf(szSQL, "UPDATE %s SET mate='%s' WHERE name='%s' LIMIT 1",
								_TBL_USER,
								NOMATE_NAME,
								pUser->GetMate());

						Database()->ExecuteSQL(szSQL);
					}
					pUser->UpdateMate(NOMATE_NAME, false);
				}

				int nEmoney = pUser->GetEmoney();
				if(nEmoney > 0)
					EmoneyTrace()->AddDelUserEmoney(50, nEmoney);

				SQLBUF szInsertSQL;
				sprintf(szInsertSQL, "INSERT INTO %s SELECT * FROM %s WHERE id=%u", _TBL_DELUSER, _TBL_USER, pUser->GetID());
				Database()->ExecuteSQL(szInsertSQL);

				SQLBUF szDeleteSQL;
				sprintf(szDeleteSQL, "DELETE FROM %s WHERE id=%u", _TBL_USER, pUser->GetID());
				Database()->ExecuteSQL(szDeleteSQL);

				UserManager()->KickOutSocket(m_idSocket, "player deletes the character");
			}
		}
		break;

	case actionSetPkMode:
		{
			if(pUser)
			{
				int	nMode = m_pInfo->dwData;
				if(nMode != PKMODE_SAFE && !pUser->CheckSecondPassword())
				{
					m_pInfo->dwData	= pUser->GetPkMode();
					pUser->SendMsg(this);
					return;
				}
				char* pMsg = NULL;
				switch(nMode)
				{
				case	PKMODE_FREE:
					pMsg = STR_FREE_PK_MODE;
					break;
				case	PKMODE_SAFE:
					pMsg = STR_SAFE_PK_MODE;
					break;
				case	PKMODE_TEAM:
					pMsg = STR_TEAM_PK_MODE;
					break;
				case	PKMODE_SYNDICATE:
					pMsg = "Legion PK mode. You cannot attack your own Legion's members; you can attack all others, allied Legions' members included.";
					break;
				case	PKMODE_ARRESTMENT:
					pMsg = STR_ARRESTMENT_PK_MODE;
					break;
				default:
					ASSERT(!"switch pk mode");
					return ;
				}

				pUser->SetPkMode(nMode);
				pUser->SendSysMsg(pMsg);
			}
		}
		break;

	case actionQueryFriendInfo:
		{
			if(!pUser)
				break;
			if(!pUser->GetFriend(m_pInfo->idTarget))
				break;

			CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(pTarget)
			{
				int nSendStatus = 0;
				if(pTarget->QueryStatus(152))
					nSendStatus = 1;
				CMsgFriendInfo	msg;
				IF_OK(msg.Create(_FRIEND_INFO, pTarget->GetID(), pTarget->GetLookFace(), pTarget->GetLev(), pTarget->GetProfession(), pTarget->GetPk(), pTarget->GetSynID(), pTarget->GetSynRankShow(), pTarget->GetMate(), pTarget->GetNobilityRank(), pTarget->GetMemberTitle(), nSendStatus))
					pUser->SendMsg(&msg);
			}
			else
			{
				MapGroup(PID)->QueryIntraMsg()->TransmitMsg(this, GetSocketID(), GetNpcID());
			}
		}
		break;
	case actionTraceEnemy:
		{
			if(!pUser)
				break;
			if(!pUser->QueryStatus(152))
			{
				pUser->SendSysMsg("You can only trace your enemy with God's Blessing.");
				return;
			}
			CUser* pTarget = UserManager()->GetUser(m_pInfo->dwTimeStamp);
			if(!pTarget)
			{
				pUser->SendSysMsg("Your enemy is offline. Unable to trace!");
				return;
			}
			if(pTarget->QueryStatus(152))
			{
				pUser->SendSysMsg("Your enemy is protected by the gods. Unable to trace their position.");
				pTarget->SendSysMsg("God's Blessing worked. Your position was not revealed to your enemy!");
				return;
			}
			CMsgAction	msgAction;
			IF_OK(msgAction.CreateB(pUser->GetID(), pTarget->GetMapID(), pTarget->GetPosX(), pTarget->GetPosY(), 0, actionQueryEnemyPos, pTarget->GetID()));
			pUser->SendMsg(&msgAction);
		}
		break;
	case actionQueryEnemyInfo:
		{
			if(!pUser)
				break;
			if(!pUser->QueryEnemy()->GetName(m_pInfo->idTarget))
				break;

			CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(pTarget)
			{
				int nSendStatus = 0;
				if(pTarget->QueryStatus(152))
					nSendStatus = 1;
				CMsgFriendInfo	msg;
				IF_OK(msg.Create(_ENEMY_INFO, pTarget->GetID(), pTarget->GetLookFace(), pTarget->GetLev(), pTarget->GetProfession(), pTarget->GetPk(), pTarget->GetSynID(), pTarget->GetSynRankShow(), pTarget->GetMate(), pTarget->GetNobilityRank(), pTarget->GetMemberTitle(),nSendStatus))
					pUser->SendMsg(&msg);
				pTarget->SendSysMsg("%s, who has a grudge against you, is checking your info. Be careful.", pUser->GetName());
			}
			else
			{
				MapGroup(PID)->QueryIntraMsg()->TransmitMsg(this, GetSocketID(), GetNpcID());
			}
		}
		break;
	case actionQueryLeaveWord:
		{
			if(pUser)
			{
				if(pUser->IsMoreLeaveWord())
				{
					LeaveWord()->ShowWords(pUser, 1);
				}
			}
		}
		break;
	case actionQuerySysLeaveWord:
		{
			if(pUser)
				LeaveWord()->ShowSysWords(pUser);
		}
		break;
	case actionCreateBooth:
		{
			if(pUser)
			{
				if(pUser->GetEquipItemByPos(9))
					break;
				int nPosX = m_pInfo->unPosX;
				int nPosY = m_pInfo->unPosY;
				if(pUser->QueryBooth())
					break;
				CNpc* pNpc = NULL;
				if(!pUser->GetMap()->QueryObj(nPosX, nPosY, OBJ_NPC, m_pInfo->dwTimeStamp, IPP_OF(pNpc)))
					break;
				if(!(pNpc->GetType() == _ROLE_BOOTH_FLAG_NPC || pNpc->GetType() == 33))
					break;
				if(pNpc->CheckBoothUser())
					break;
				if(pUser->GetDistance(pNpc->GetPosX(), pNpc->GetPosY()) > 3)
					break;
				if(pNpc->GetType() == 33 && !pNpc->IsBoothOwner(pUser))
				{
					DWORD dwMoney = pNpc->GetInt(NPCDATA_INCOME_VALUE);
					if(pUser->GetMoney() < dwMoney)
					{
						pUser->SendSysMsg("Not enough gold. Unable to use the booth.");
						return;
					}
					if(pUser->SpendMoney(dwMoney, true))
					{
						pNpc->PayOldOwner(dwMoney);
						pUser->SendSysMsg("Pay %u gold to %s and you can use the booth for one hour. When time is up, pay again to keep using it.", dwMoney, pNpc->GetInt(NPCDATA_OWNERTYPE) == OWNER_NONE ? pNpc->GetStr(NPCDATA_DEFAULT_OWNER_NAME) : pNpc->GetStr(NPCDATA_OWNER_NAME));
					}
				}
				IF_OK(pUser->CreateBooth(nPosX, nPosY, m_pInfo->unDir, pNpc->GetID()))
				{
					m_pInfo->dwData = pUser->QueryBooth()->GetID();
					pUser->SendMsg(this);
				}
			}
		}
		break;
	case actionSuspendBooth:
		{
			if(pUser && pUser->QueryBooth())
				pUser->QueryBooth()->LeaveMap();
		}
		break;
	case actionResumeBooth:
		{
			if(pUser && pUser->QueryBooth())
			{
				pUser->QueryBooth()->EnterMap(m_pInfo->unPosX, m_pInfo->unPosY, m_pInfo->unDir);
				m_pInfo->dwData = pUser->QueryBooth()->GetID();
				pUser->SendMsg(this);
			}
		}
		break;
	case actionDestroyBooth:
		{
			if(pUser)
				pUser->DestroyBooth();
		}
		break;
	case actionQueryEquipment:
		{
			CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(!pTarget)
				return ;

			pTarget->SendAllEquipInfoTo(pUser);
		}
		break;
	case actionAbortTransform:
		{
			if(pUser)
				pUser->AbortTransform();
		}
		break;
	case actionQueryMedal:
	case actionDelMedal:
	case actionSelectMedal:
	case actionQueryHonorTitle:
	case actionDelHonorTitle:
	case actionSelectHonorTitle:
		{
			if(pUser)
				pUser->ProcessMsgAction(m_pInfo->usAction, m_pInfo->dwData, m_pInfo->idUser);
		}
		break;

	case actionSuperChgMap:
		{
			if(pUser && pUser->IsAgent())
			{
				pRole->ProcessOnMove(MOVEMODE_CHGMAP);
				OBJID idMap = m_pInfo->idTarget;
				pUser->FlyMap(idMap, m_pInfo->unPosX, m_pInfo->unPosY);
			}
		}
		break;
	case actionFullItem:
		{
			if(pUser && pUser->IsAgent())
			{
				CAgent* pAgent = pUser->QueryAgent();
				IF_OK(pAgent)
				{
					pAgent->FullItem(m_pInfo->dwData, 0);
				}
			}
		}
		break;
	case actionQuerySynInfo:
		{
			if(pUser)
			{
				CSyndicate* pSyn = SynManager()->QuerySyndicate(m_pInfo->dwData);
				if(pSyn)
				{
					CMsgSynInfo	msg;
					IF_OK(msg.Create( pSyn, SYN_QUERY_OTHER ))
						pUser->SendMsg(&msg);
				}
			}
		}
		break;
	case actionStudentApply:
		{
			if (!pUser)
				break;

			CUser* pTarget = NULL;
			if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_USER, m_pInfo->idTarget, IPP_OF(pTarget)))
				break;

			if(!::IsLevGapEnough(pUser->GetLev(), pTarget->GetLev()))
				break;

			if (!pTarget->IsAlive())
				break;

			CTutor* pTutor = pTarget->QueryTutor();
			if (pTutor)
			{
				if(!pTutor->GetInfo()->dwBetrayalFlag)
				{
					pUser->SendSysMsg(STR_HAVE_TEACHER_ALREADY);
					return;
				}
				if(pTutor->GetTutorID() != pUser->GetID())
					break;
			}
			else
			{
				if (pUser->IsStudentFull())
				{
					pUser->SendSysMsg(STR_STUDENT_FULL);
					return;
				}

				if (pUser->GetStudent(m_pInfo->idTarget))
				{
					pUser->SendSysMsg(STR_YOUR_STUDENT_ALREADY);
					return;
				}
			}

			pUser->SetApply(CUser::APPLY_STUDENTAPPLY, m_pInfo->idTarget);
			m_pInfo->dwData	= pUser->GetLevTotal(0);
			pTarget->SendMsg(this);

			pTarget->SendSysMsg(STR_STUDENT_APPLY, pUser->GetName());
			pUser->SendSysMsg(STR_STUDENT_APPLY_SENT);
		}
		break;
	case actionTeacherRequest:
		{ 
			if (!pUser)
				break;
			CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if (pTarget)
			{
				pTarget->SendSysMsg(STR_TUTOR_REQUEST, pUser->GetName());
			}
			else
			{
				CAnnounceData* pData = MapGroup(PID)->GetAnnounce()->QueryAnnounceDataByOwner(m_pInfo->idTarget);
				if(!pData)
				{
					pUser->SendSysMsg(STR_TUTOR_NO_ONLINE);
					return;
				}
				else  
				{
					char bufText[1024];
					sprintf(bufText, STR_TUTOR_REQUEST,pUser->GetName());			
					CMsgTalk	msg;
					if (msg.Create(SYSTEM_NAME,pData->GetStr(ANNOUNCEDATA_USER_NAME),bufText))
						MapGroup(PID)->QueryIntraMsg()->TransmitWorldMsg(&msg, m_pInfo->idTarget);
				}
			}
			pUser->SendSysMsg(STR_TUTOR_REQUEST_SEND);
		}
		break;
	case actionTeacherApply:
		{
			if (!pUser)
				break;
			CTutor* pTutor = pUser->QueryTutor();
			if (pTutor && pTutor->GetInfo()->dwBetrayalFlag == 0)
				break;
			CUser* pTarget = NULL;
			if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_USER, m_pInfo->idTarget, IPP_OF(pTarget)))
				break;

			if (pTutor)
			{
				if (pTutor->GetTutorID() != pTarget->GetID())
					break;
			}
			else if (pTarget->IsStudentFull())
			{
				pUser->SendSysMsg(STR_STUDENT_FULL2);
				return;
			}

			if (!::IsLevGapEnough(pTarget->GetLev(), pUser->GetLev()))
				break;

			pUser->SetApply(CUser::APPLY_TEACHERAPPLY, m_pInfo->idTarget);
			m_pInfo->dwData	= pUser->GetLevTotal(0);
			pTarget->SendMsg(this);

			pTarget->SendSysMsg(STR_TEACHER_APPLY, pUser->GetName());
			pUser->SendSysMsg(STR_TEACHER_APPLY_SENT);
		}
		break;
	case actionAgreeStudentApply:
		{
			if (!pUser)
				break;
			CTutor* pTutor = pUser->QueryTutor();
			if (pTutor && pTutor->GetInfo()->dwBetrayalFlag == 0)
				break;

			CUser* pTarget = NULL;
			if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_USER, m_pInfo->idTarget, IPP_OF(pTarget)))
				break;

			if (pTutor && pTutor->GetTutorID() != pTarget->GetID())
				break;

			if (pTarget->FetchApply(CUser::APPLY_STUDENTAPPLY, pUser->GetID()))
			{
				if (pTutor)
				{
					pUser->RestoreTutor();
					return;
				}
				if (pUser->AddTutor(pTarget->GetID(), pTarget->GetName()))
				{

					MSGBUF szMsg;
					sprintf(szMsg, STR_MAKE_TEACHERSTUDENT, pTarget->GetName(), pUser->GetName());
					pUser->BroadcastRoomMsg(szMsg, true);
				}
				else
					::LogSave("Error: add tutor failed.");
			}
			else
			{
				pUser->SendSysMsg(STR_NO_STUDENT_APPLY);
			}
		}
		break;
	case actionAgreeTeacherApply:
		{
			if (!pUser)
				break;
			bool bBetrayed = false;
			CTutor* pStudent = pUser->GetStudent(m_pInfo->idTarget);
			if (pStudent)
			{
				if (pStudent->GetInfo()->dwBetrayalFlag == 0)
				{
					pUser->SendSysMsg(STR_YOUR_STUDENT_ALREADY);
					return;
				}
				if (pStudent->GetTutorID() != pUser->GetID())
					break;
				bBetrayed = true;
			}
			else if (pUser->IsStudentFull())
			{
				pUser->SendSysMsg(STR_STUDENT_FULL2);
				return;
			}

			CUser* pTarget = NULL;
			if(!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_USER, m_pInfo->idTarget, IPP_OF(pTarget)))
				break;
			if (!bBetrayed && pTarget->QueryTutor())
				break;
			if (!::IsLevGapEnough(pUser->GetLev(), pTarget->GetLev()))
				break;

			if (pTarget->FetchApply(CUser::APPLY_TEACHERAPPLY, pUser->GetID()))
			{
				if (pStudent)
				{
					pTarget->RestoreTutor();
					return;
				}
				if (pTarget->AddTutor(pUser->GetID(), pUser->GetName()))
				{
                    if(pUser->IsStudentFull())
					{ 
						DEBUG_TRY
							if(MapGroup(PID)->GetAnnounce()->QueryAnnounceDataByOwner(pUser->GetID()))
							   MapGroup(PID)->GetAnnounce()->DeleteAnnounceByUserID(pUser->GetID(),true);
						DEBUG_CATCH("DeleteAnnounceByOwer(pUser->GetID()) ERROR");
					}
					MSGBUF szMsg;
					sprintf(szMsg, STR_MAKE_TEACHERSTUDENT, pUser->GetName(), pTarget->GetName());
					pTarget->BroadcastRoomMsg(szMsg, true);
				}
				else
					::LogSave("Error: add tutor failed.");
			}
			else
			{
				pUser->SendSysMsg(STR_NO_TEACHER_APPLY);
			}
		}
		break;
	case actionDismissStudent:
		{
			if (!pUser)
				break;
			if (pUser->GetStatusMask() & 6)
			{
				CMsgTalk msg;
				IF_OK(msg.Create(_TXTATR_MESSAGEBOX, STR_PROTECTED_ACCOUNT_OPERATE_DISABLE))
					pUser->SendMsg(&msg);
				return;
			}
			pUser->DelStudent(m_pInfo->idTarget);
		}
		break;
	case actionLeaveTeacher:
		{
			if (!pUser)
				break;
			CTutor* pTutor = pUser->QueryTutor();
			if (!pTutor || pTutor->GetInfo()->dwBetrayalFlag != 0)
				break;
			if (pUser->GetStatusMask() & 6)
			{
				CMsgTalk msg;
				IF_OK(msg.Create(_TXTATR_MESSAGEBOX, STR_PROTECTED_ACCOUNT_OPERATE_DISABLE))
					pUser->SendMsg(&msg);
				return;
			}
			pUser->BetrayTutor();
		}
		break;
	case actionQueryStudentsOfStudent:
		{
			if (!pUser)
				break;
			CUser* pStudent = UserManager()->GetUser(m_pInfo->idTarget);
			if (pStudent)
			{
				CMsgSchoolMember	msg;
				msg.Create(MESSAGEBOARD_ADDMEMBER, NULL, 0);
				for (int i=0; i<pStudent->GetStudentAmount(); i++)
				{
					CTutor* pTutor = pStudent->GetStudentByIndex(i);
					if (pTutor)
					{
						CUser* pTarget = UserManager()->GetUser(pTutor->GetUserID());
						if (pTarget)
							msg.Append(RELATION_STUDENTOFSTUDENT, MEMBERSTATUS_ONLINE, pTarget, pTutor->GetInfo());
						else
							msg.AppendStudent(RELATION_STUDENTOFSTUDENT, MEMBERSTATUS_OFFLINE, pTutor->GetInfo());
					}
				}
				if (pStudent->GetStudentAmount() > 0)
					SendMsg(&msg);
			}
			else
				MapGroup(m_idProcess)->QueryIntraMsg()->TransmitMsg(this, GetSocketID(), GetNpcID());
		}
		break;
	case actionQueryPlayerTaskAcceptedList:
		{
			MercenaryTask()->SendTaskList(pUser->QueryRole(), TASKLIST_ACCEPTED, m_pInfo->dwData);
		}
		break;
	case actionQueryPlayerTaskUnacceptedList:
		{
			MercenaryTask()->SendTaskList(pUser->QueryRole(), TASKLIST_UNACCEPTED, m_pInfo->dwData);
		}
		break;
	case actionQueryPlayerMyTaskList:
		{
			MercenaryTask()->SendTaskList(pUser->QueryRole(), TASKLIST_MYTASK, m_pInfo->dwData);
		}
		break;
	case actionQueryPlayerTaskDetail:
		{
			MercenaryTask()->SendTaskInfo(pUser->QueryRole(), m_pInfo->dwData);
		}
		break;
	case actionAcceptPlayerTask:
		{
			pUser->AcceptMercenaryTask(m_pInfo->dwData);
		}
		break;
	case actionCancelPlayerTask:
		{
			pUser->CancelMercenaryTask(m_pInfo->dwData);
		}
		break;
	case actionBurstXp:
		{
			if (!pUser->BurstXp(m_pInfo->dwData) && m_pInfo->dwData == 2005)
			{
				m_pInfo->dwData	= 0;
				pUser->BroadcastRoomMsg(this, true);
			}
		}
		break;
	case actionStartTeamXp:
		{
			CTeam* pTeam = pUser->GetTeam();
			if (pTeam)
				pTeam->StartTeamXP(m_pInfo->idUser);
		}
		break;
	case actionEudKeepTalent:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if (!pUser)
				break;
			OBJID idNpc = m_pInfo->dwTimeStamp, idEudemon = m_pInfo->idUser;
			DWORD dwData = m_pInfo->dwData;
			IRole* pRole = RoleManager()->QueryRole(idNpc);
			CNpc* pNpc = NULL;
			IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				return;
			if (!pNpc->GetMap()->QueryRole(pNpc->GetPosX(), pNpc->GetPosY(), idEudemon))
				break;
			CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemon(idEudemon);
			if (!pEudemon)
				break;
			pEudemon->KeepTalent(dwData);
		}
		break;
	case actionEudKeepSkill:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if (!pUser)
				break;
			OBJID idNpc = m_pInfo->dwTimeStamp, idEudemon = m_pInfo->idUser;
			DWORD dwData = m_pInfo->dwData;
			IRole* pRole = RoleManager()->QueryRole(idNpc);
			CNpc* pNpc = NULL;
			IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				return;
			if (!pNpc->GetMap()->QueryRole(pNpc->GetPosX(), pNpc->GetPosY(), idEudemon))
				break;
			CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemon(idEudemon);
			if (!pEudemon)
				break;
			pEudemon->KeepSkill(dwData);
		}
		break;
	case actionEudRebuildNotSupport:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if (!pUser)
				break;
			OBJID idNpc = m_pInfo->dwTimeStamp, idEudemon = m_pInfo->idUser;
			IRole* pRole = RoleManager()->QueryRole(idNpc);
			CNpc* pNpc = NULL;
			IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				return;
			if (!pNpc->GetMap()->QueryRole(pNpc->GetPosX(), pNpc->GetPosY(), idEudemon))
				break;
			CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemon(idEudemon);
			if (!pEudemon)
				break;
			pEudemon->RebuildNotSupport();
		}
		break;
	case actionReBuildInitMain:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if (!pUser)
				break;
			OBJID idEudemon = m_pInfo->idUser;
			OBJID idSacrifice = m_pInfo->dwData;
			if (!pUser->GetMap()->QueryRole(pUser->GetPosX(), pUser->GetPosY(), m_pInfo->dwTimeStamp))
				break;
			CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemon(idEudemon);
			CEudemon* pSacrifice = pUser->QueryEudemonPackage()->QueryEudemon(idSacrifice);
			IF_NOT(pEudemon && pSacrifice)
				return;
			DEBUG_TRY
			pEudemon->RebuildMainInit(pSacrifice);
			DEBUG_CATCH("ReBuildInitMain")
		}
		break;
	case actionReBuildMain:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if (!pUser)
				break;
			OBJID idEudemon = m_pInfo->idUser;
			OBJID idSacrifice = m_pInfo->dwData;
			if (!pUser->GetMap()->QueryRole(pUser->GetPosX(), pUser->GetPosY(), m_pInfo->dwTimeStamp))
				break;
			CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemon(idEudemon);
			CEudemon* pSacrifice = pUser->QueryEudemonPackage()->QueryEudemon(idSacrifice);
			IF_NOT(pEudemon && pSacrifice)
				return;
			DEBUG_TRY
			pEudemon->RebuildReborn(pSacrifice);
			DEBUG_CATCH("ReBuildMain")
		}
		break;
	case actionQueryEudemonInfo:
		{
			if (!pUser)
				break;
			CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if (pTarget)
				pTarget->SendEudemonInfo(pUser);
		}
		break;
	case actionLogout:
		{
			if (!pUser)
				break;
			if (pUser->StartLogoutTimer(2))
				pUser->SendMsg(this);
		}
		break;
	case actionCancelLogout:
		{
			if (!pUser)
				break;
			if (pUser->IsAllQuit())
			{
				pUser->SubUserAllCancelQuit();
				pUser->SetAllHungMode2();
			}
			else
			{
				pUser->CancelLogoutTimer();
				pUser->SendMsg(this);
				pUser->QueryHungGame()->SetHungMode(2);
			}
		}
		break;
	case actionEudEquipQuery:
		{
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->idUser);
			if (pRole)
				pRole->IsEudemonEquipQuery();
		}
		break;
	case actionEudEquipAction:
		{
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->idUser);
			if (pRole)
				pRole->EudemonEquipAction();
		}
		break;
	case actionPickItemCheat:
		{
			CUser* pUser = UserManager()->GetUser(m_pInfo->idUser);
			if (pUser)
				pUser->PickItemCheatReport(m_pInfo->dwTimeStamp);
		}
		break;
	case actionClientReport:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if (pUser)
				pUser->IgnoreClientReport(m_pInfo->dwTimeStamp);
		}
		break;
	case actionTransSpell:
		{
			if (!pUser)
				break;
			if (!pUser->GetMap())
			{
				pUser->SendSysMsg("Unable to teleport from your current location.");
				return;
			}
			if (pUser->GetMap()->IsInRegionType(0x200, pUser->GetPosX(), pUser->GetPosY()) || (pUser->GetMap()->GetType() & 0x1000000) != 0)
			{
				pUser->SendSysMsg("Unable to teleport from your current location.");
				return;
			}
			if (pUser->QueryStatus(157))
				break;
			CUser* pTarget = UserManager()->GetUser(m_pInfo->dwTimeStamp);
			if (!pTarget)
				break;
			CTeam* pTeam = pUser->GetTeam();
			CTeam* pTargetTeam = pTarget->GetTeam();
			if (!pTeam || !pTargetTeam || pTeam->GetID() != pTargetTeam->GetID())
				break;
			if (pUser->GetMapID() == pTarget->GetMapID())
			{
				if (!pTarget->IsAlive())
					break;
				if (!pUser->HasItemByType(810001))
					break;
				if (!pUser->UseTransScroll(pTarget, 0))
					break;
				pUser->SpendItemByType(810001);
			}
			else
				pUser->SendSysMsg("Teammate %s is not on your map. Unable to teleport.", pTarget->GetName());
		}
		break;
	case actionCallUpSpellOwner:
		{
			if (!pUser)
				break;
			if (!pUser->GetMap()
					|| pUser->GetMap()->IsInRegionType(0x200, pUser->GetPosX(), pUser->GetPosY()) || (pUser->GetMap()->GetType() & 0x1000000) != 0)
			{
				pUser->SendSysMsg("Unable to teleport from your current location.");
				return;
			}
			CUser* pTarget = UserManager()->GetUser(m_pInfo->dwTimeStamp);
			if (!pTarget)
				break;
			if (pTarget->QueryStatus(157))
				break;
			if (pUser->GetMapID() == pTarget->GetMapID())
			{
				if (!pTarget->IsAlive())
					break;
				CMsgAction msg;
				IF_OK(msg.CreateA(pTarget->GetID(), pUser->GetID(),0,actionCallUpSpellTarget))
					pTarget->SendMsg(&msg);
			}
			else
				pUser->SendSysMsg("Teammate %s is not on your map. Unable to summon.", pTarget->GetName());
		}
		break;
	case actionCallUpSpellTarget:
		{
			if (!pUser)
				break;
			CUser* pTarget = UserManager()->GetUser(m_pInfo->dwTimeStamp);
			if (!pTarget)
				break;
			if (m_pInfo->unDir == 0)
			{
				pTarget->SendSysMsg("The target refused your summons!");
				return;
			}
			if (!pUser->GetMap()
					|| pUser->GetMap()->IsInRegionType(0x200, pUser->GetPosX(), pUser->GetPosY()) || (pUser->GetMap()->GetType() & 0x1000000) != 0)
			{
				pTarget->SendSysMsg("Unable to teleport from your current location.");
				pUser->SendSysMsg("Unable to teleport from your current location.");
				return;
			}
			CTeam* pTeam = pUser->GetTeam();
			CTeam* pTargetTeam = pTarget->GetTeam();
			if (!pTeam || !pTargetTeam || pTeam->GetID() != pTargetTeam->GetID())
				break;
			if (pTargetTeam->GetLeader() != pTarget->GetID())
				break;
			if (pUser->GetMapID() != pTarget->GetMapID())
				break;
			if (!pTarget->IsAlive())
			{
				pTarget->SendSysMsg("The summoned player is dead. Unable to teleport.");
				return;
			}
			if (!pTarget->HasItemByType(810000))
				break;
			if (!pUser->UseTransScroll(pTarget, 1))
				break;
			pTarget->SpendItemByType(810000);
		}
		break;
	case actionEudForgetTalent:
		{ if (!pUser) break; CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByItemID(m_pInfo->dwTimeStamp); if (!pEudemon || !pEudemon->ForgetTalent(m_pInfo->dwData)) break;
			CMsgAction	msg;
			IF_OK(msg.CreateB(pUser->GetID(), pEudemon->GetID(), 0, 0, 0, actionEudForgetTalent, m_pInfo->dwData))
				pUser->SendMsg(&msg); }	break;
	case actionEudQueryRebornRqr:
		{
			if (!pUser)
				break;
			CEudemon* pEudemon = pUser->QueryEudemonByID(m_pInfo->dwTimeStamp);
			if (!pEudemon)
				break;
			SCORE_INFO infoScore;
			memset(&infoScore, 0, sizeof(infoScore));
			pEudemon->CalcStarLev(&infoScore, false);
			int nScore = 0;
			if (infoScore.dwRbnFlag & 0x01)		nScore	= infoScore.nLifeGrowRateScore;
			if (infoScore.dwRbnFlag & 0x02)		nScore	+= infoScore.nMinPhyAtkGrowRateScore + infoScore.nMaxPhyAtkGrowRateScore;
			if (infoScore.dwRbnFlag & 0x04)		nScore	+= infoScore.nPhyDefGrowRateScore;
			if (infoScore.dwRbnFlag & 0x08)		nScore	+= infoScore.nMinMgcAtkGrowRateScore + infoScore.nMaxMgcAtkGrowRateScore;
			if (infoScore.dwRbnFlag & 0x10)		nScore	+= infoScore.nMgcDefGrowRateScore;
			long setData[5] = { 0, 0, 0, 0, 0 };
			pEudemon->GetRebornRqr((int*)&setData[0], (int*)&setData[1], (int*)&setData[2], (int*)&setData[3]);
			setData[4]	= nScore;
			CMsgDataArray msg;
			if (msg.Create(73, 5, setData))
				pUser->SendMsg(&msg);
		}
		break;
	case actionReqHungGame:
		{
			if (!pUser)
				break;
			if (m_pInfo->dwData == 0)
			{
				DWORD dwTotal = pUser->QueryHungGame()->GetHungTimeLimit();
				CMsgAction msg;
				IF_OK(msg.Create(pUser->GetID(), 0,0,0,actionReqHungGame,dwTotal))
					pUser->SendMsg(&msg);
			}
			else
				pUser->QueryHungGame()->SetHungMode(m_pInfo->dwData);
		}
		break;
	case actionBalanceHungGame:
		{
			if (!pUser)
				break;
			DEBUG_TRY
			if (m_pInfo->dwTimeStamp == 1)
				pUser->QueryHungGame()->SendBalanceList(m_pInfo->dwData);
			else if (m_pInfo->dwTimeStamp == 2)
				pUser->QueryHungGame()->BalanceHungGame(m_pInfo->dwData);
			else if (m_pInfo->dwTimeStamp == 3)
				pUser->QueryHungGame()->SendHungInfo();
			DEBUG_CATCH("actionBalanceHungGame")
		}
		break;
	case actionEudLuckCompose:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if (!pUser)
				break;
			if (!pUser->GetMap()->QueryRole(pUser->GetPosX(), pUser->GetPosY(), m_pInfo->dwTimeStamp))
				break;
			CEudemon* pEudemon = pUser->QueryEudemonByItemID(m_pInfo->idUser);
			if (!pEudemon)
			{
				pUser->SendSysMsg("Sorry, please put in a level 70 Eudemon as the Eudemon.");
				return;
			}
			pEudemon->LuckCompose(m_pInfo->dwData);
		}
		break;
	case actionEudRebuildMainLuck:
		{
			if (m_pInfo->idUser == 0xEA)
			{
				pUser->CheatProbeAnswer(m_pInfo->dwData);
				return;
			}
			CUser* pUser = UserManager()->GetUser(this);
			if (!pUser)
				break;
			if (!pUser->GetMap()->QueryRole(pUser->GetPosX(), pUser->GetPosY(), m_pInfo->dwTimeStamp))
				break;
			CEudemon* pEudemon = pUser->QueryEudemonByID(m_pInfo->idUser);
			CEudemon* pSacrifice = pUser->QueryEudemonByID(m_pInfo->dwData);
			if (!pEudemon)
			{
				pUser->SendSysMsg("Sorry, please put in a level 70 Eudemon as the major Eudemon.");
				return;
			}
			if (!pSacrifice)
			{
				pUser->SendSysMsg("Sorry, please put in a suitable Eudemon as the minor Eudemon.");
				return;
			}
			pEudemon->RebuildMainLuck(pSacrifice);
		}
		break;
	case actionEudSwapCard:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if (!pUser)
				break;
			if (!pUser->GetMap()->QueryRole(pUser->GetPosX(), pUser->GetPosY(), m_pInfo->dwTimeStamp))
				break;
			CEudemon* pEudemon = pUser->QueryEudemonByID(m_pInfo->idUser);
			CEudemon* pOther = pUser->QueryEudemonByID(m_pInfo->dwData);
			if (pEudemon && pOther)
				pEudemon->SwapCard(pOther);
			else
				pUser->SendSysMsg("Sorry, transforming the ID card needs two level 70 Eudemons.");
		}
		break;
	case actionEudQueryChart:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if (!pUser)
				break;
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->dwData);
			CEudemon* pEudemon = NULL;
			if (!pRole || !pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
				break;
			DynaSortMgr()->UpdateEudemon(pEudemon);
			CMsgEudemonChart msg;
			if (msg.Create(pEudemon))
				pUser->SendMsg(&msg);
		}
		break;
	case actionEudQueryStarRank:
		{
			if (!pUser)
				break;
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->dwData);
			CEudemon* pEudemon = NULL;
			if (!pRole || !pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
				break;
			EUD_CHART_INFO* pInfo = pEudemon->QueryChartInfo();
			IF_OK(pInfo)
			{
				m_pInfo->dwTimeStamp	= pEudemon->GetItemID();
				m_pInfo->dwData			= pInfo->setRank[15];
				pUser->SendMsg(this);
			}
		}
		break;
	case 262:
		{ if (pUser && pUser->QueryEudemonOfficial()) { m_pInfo->unDir = (USHORT)pUser->QueryEudemonOfficial()->GetOfficialSortRank(m_pInfo->dwData); pUser->SendMsg(this); } }	break;
	case actionDynaSortPay:
		{ CUser* pUser = UserManager()->GetUser(this); if (!pUser) break; OBJID idEudemon = m_pInfo->idUser; int nSubType = m_pInfo->unDir; int nPageNo = m_pInfo->dwData; if (nPageNo == 0 && (pUser->GetMoney() < 10000 || !pUser->SpendMoney(10000, true))) break; DynaSortMgr()->QueryList(pUser, idEudemon, nSubType, nPageNo); }	break;
	case actionRecordMemoryGem:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if (pUser)
				pUser->RecordMemoryGem(m_pInfo->dwData);
		}
		break;
	case actionUseMemoryGem:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if (pUser)
				pUser->UseMemoryGem(m_pInfo->dwData);
		}
		break;
	case actionUseKiwiFruit:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if (pUser)
				pUser->UseKiwiFruit(m_pInfo->dwTimeStamp, m_pInfo->dwData, m_pInfo->unDir);
		}
		break;
	case actionEudemonPrize:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if (!pUser)
				break;
			OBJID idEudemon = m_pInfo->idUser;
			if (!pUser->QueryEudemonByItemID(idEudemon))
				break;
			CEudPrizeData* pData = EudemonPrizeSet()->QueryPrize(idEudemon);
			if (!pData)
			{
				m_pInfo->unDir	= 1;
				pUser->SendMsg(this);
				return;
			}
			if (pData->GetInt(EUDPRIZEDATA_DATE))
			{
				m_pInfo->unDir	= 2;
				m_pInfo->dwData	= pData->GetInt(EUDPRIZEDATA_DATE);
				pUser->SendMsg(this);
				return;
			}
			int nBonusType = pData->GetInt(EUDPRIZEDATA_BONUS_TYPE);
			int nEmoney = CEudemonPrizeSet::GetPrizeAmount(nBonusType);
			IF_OK(nEmoney > 0)
			{
				IF_OK(pUser->AddAttrib(_USERATTRIB_EMONEY, nEmoney, SYNCHRO_TRUE))
				{
					::EmoneyTraceLog(14, pUser->GetID(), nBonusType, nEmoney);
					DEBUG_TRY
					OBJID idAction = pData->GetInt(EUDPRIZEDATA_ACTION);
					if (idAction)
						GameAction()->ProcessAction(idAction, pUser);
					DEBUG_CATCH("EudemonPrize process action")
					int nDate = ::TimeGet(TIME_MINUTE);
					pData->SetInt(EUDPRIZEDATA_PLAYER_ID, pUser->GetID());
					pData->SetInt(EUDPRIZEDATA_DATE, nDate % 100000000);
					pData->Update();
					m_pInfo->unDir	= 0;
					m_pInfo->dwData	= nBonusType;
					pUser->SendMsg(this);
				}
			}
		}
		break;
	case actionPromoteMessage:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if (!pUser)
				break;
			int nCostEmoney = m_pInfo->dwData ? 15 : 5;
			if (pUser->GetEmoney() < nCostEmoney)
			{
				pUser->SendSysMsg("You do not have enough EP. Failed to expedite the Magic Pigeon message.");
				return;
			}
			DEBUG_TRY
			int nRet = MessagePublish()->Promote(m_pInfo->idUser, nCostEmoney);
			if (nRet == -2)
			{
				pUser->SendMessageBox("Your message is already first in the list. No need to expedite it.");
				MessagePublish()->List(pUser, 1);
				return;
			}
			if (nRet == -1)
			{
				pUser->SendSysMsg("The message has already been posted. Failed to expedite the Magic Pigeon message.");
				return;
			}
			char szText[1024];
			if (nRet == 0)
				sprintf(szText, "Magic Pigeon message expedited. Your message is now No.1 in the posting queue.");
			else
				sprintf(szText, "Magic Pigeon message expedited. Your message is now No.%d in the posting queue.", nRet+1);
			CMsgTalk msg;
			IF_OK(msg.Create(_TXTATR_MESSAGEBOX, szText))
				pUser->SendMsg(&msg);
			IF_OK(pUser->AddAttrib(_USERATTRIB_EMONEY, -1 * nCostEmoney, SYNCHRO_TRUE))
			{
				::EmoneyTraceLog(11, pUser->GetID(), 1, nCostEmoney);
				::EmoneyCostLog(2, pUser->GetID(), nCostEmoney, 0, 0, 0, 0, 0, 0, 0);
			}
			MessagePublish()->List(pUser, nRet / 10 + 1);
			DEBUG_CATCH("Message::AdjustPos")
		}
		break;
	case actionListMessage:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if (!pUser)
				break;
			MessagePublish()->List(pUser, m_pInfo->dwData);
		}
		break;
	case actionListMyMessage:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if (!pUser)
				break;
			MessagePublish()->ListMine(pUser, m_pInfo->dwData);
		}
		break;
	case actionListMessagePage:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if (!pUser)
				break;
			MessagePublish()->ListPageOf(pUser, m_pInfo->dwData);
		}
		break;
	case actionRemoveMessage:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if (!pUser)
				break;
			if (pUser->IsGM())
				MessagePublish()->Remove(m_pInfo->dwData);
		}
		break;
	case actionBoardMoveUp:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if (!pUser)
				break;
			if (!pUser->IsAlive())
				break;
			CGameMap* pMap = pUser->GetMap();
			if (!pMap)
				break;
			if (!pMap->IsInRegionType(0x80, pUser->GetPosX(), pUser->GetPosY()))
				break;
			int nCostEmoney = (m_pInfo->dwData == 1) ? 5 : 20;
			if (pUser->GetEmoney() < nCostEmoney)
				break;
			int nType = m_pInfo->dwTimeStamp - 1;
			OBJID idAdvert = m_pInfo->idUser;
			if (!MapGroup(PID)->GetAdvertManager()->IsValidType(nType, pUser))
				break;
			DEBUG_TRY
			int nPage = 1;
			int nRet = MapGroup(PID)->GetAdvertManager()->MoveUp(nType, idAdvert, nCostEmoney);
			if (nRet == -2)
				pUser->SendMessageBox("Your advertisement is already first in the list. No need to expedite it.");
			else if (nRet == -1)
				pUser->SendMessageBox("The advertisement has already been posted. Failed to expedite it.");
			else if (nRet >= 0)
			{
				char szText[1024];
				sprintf(szText, "Advertisement expedited. On board %d your message is now No.%d in the queue, to be posted in about %d minutes.", nType+1, nRet+1, (nRet+1)*10);
				CMsgTalk msg;
				IF_OK(msg.Create(_TXTATR_MESSAGEBOX, szText))
					pUser->SendMsg(&msg);
				IF_OK(pUser->AddAttrib(_USERATTRIB_EMONEY, -1 * nCostEmoney, SYNCHRO_TRUE))
				{
					::EmoneyTraceLog(15, pUser->GetID(), 1, nCostEmoney);
					::EmoneyCostLog(13, pUser->GetID(), nCostEmoney, 0, 0, 0, 0, 0, 0, 0);
				}
				nPage = nRet / 10 + 1;
				if (nPage <= 0)
					break;
			}
			else
				break;
			if (m_pInfo->unDir != 0)
				MapGroup(PID)->GetAdvertManager()->SendMyList(pUser, nType, nPage);
			else
				MapGroup(PID)->GetAdvertManager()->SendList(pUser, nType, nPage, 1);
			DEBUG_CATCH("Message::AdjustPos")
		}
		break;
	default:
		break;
	case actionBoardList:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if (!pUser)
				break;
			int nType = m_pInfo->dwTimeStamp - 1;
			if (!MapGroup(PID)->GetAdvertManager()->IsValidType(nType, pUser))
				break;
			MapGroup(PID)->GetAdvertManager()->SendList(pUser, nType, m_pInfo->dwData, 1);
		}
		break;
	case actionBoardMyList:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if (!pUser)
				break;
			int nType = m_pInfo->dwTimeStamp - 1;
			if (!MapGroup(PID)->GetAdvertManager()->IsValidType(nType, pUser))
				break;
			MapGroup(PID)->GetAdvertManager()->SendMyList(pUser, nType, m_pInfo->dwData);
		}
		break;
	case actionBoardListAt:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if (!pUser)
				break;
			int nType = m_pInfo->dwTimeStamp - 1;
			if (!MapGroup(PID)->GetAdvertManager()->IsValidType(nType, pUser))
				break;
			MapGroup(PID)->GetAdvertManager()->SendListAt(pUser, nType, m_pInfo->dwData);
		}
		break;
	case actionSendFreeFlower:
		{
			CUser* pUser = UserManager()->GetUser(this);
			if (!pUser)
				break;
			pUser->QueryFlowerMgr()->SendFlower(m_pInfo->dwTimeStamp, 1, 0, 0);
		}
		break;
	case 328:
		{ if (!pUser) break; if (m_pInfo->unDir > 0 && m_pInfo->unDir <= 20) MapGroup(PID)->GetRemoteBoothMgr()->Register(pUser, m_pInfo->unDir); }	break;
	case actionBoothQueryBusiness:
		{
			if (!pUser)
				break;
			if (m_pInfo->unDir == 0)
			{
				CBooth* pBooth = NULL;
				if (!pUser->GetMap()->QueryObj(pUser->GetPosX(), pUser->GetPosY(), OBJ_BOOTH, m_pInfo->dwTimeStamp, IPP_OF(pBooth)))
					break;
				CUser* pOwner = pBooth->QueryUser();
				if (pOwner && pOwner->GetID() == pUser->GetID())
					MapGroup(PID)->GetRemoteBoothMgr()->SendRemainTime(pOwner);
				pBooth->SendBusInfo(pUser);
			}
			else
			{
				IRole* pRole = RoleManager()->QueryRole(m_pInfo->dwTimeStamp);
				CNpc* pNpc = NULL;
				if (!pRole || !pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
					break;
				pNpc->SendBusInfo(pUser);
			}
		}
		break;
	case actionBoothBusinessApply:
		{
			if (!pUser)
				break;
			if (!pUser->CheckSecondPassword())
				break;
			CNpc* pNpc = NULL;
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->dwTimeStamp);
			IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				return;
			int nOldOwnerType = pNpc->GetInt(NPCDATA_OWNERTYPE);
			OBJID idOldOwner = pNpc->GetInt(NPCDATA_OWNERID);
			bool bSucc = false;
			int nOwnerType = 0;
			OBJID idOwner = ID_NONE;
			if (m_pInfo->unPosX == 0)
			{
				bSucc = pNpc->PurchaseBoothByUser(pUser, m_pInfo->unPosY);
				nOwnerType = 1;
				idOwner = pUser->GetID();
			}
			else if (m_pInfo->unPosX == 1)
			{
				bSucc = pNpc->PurchaseBoothBySyn(pUser);
				nOwnerType = 2;
				idOwner = pUser->GetSynID();
			}
			else
				break;
			if (!bSucc)
				break;
			if (nOldOwnerType == 1 || nOldOwnerType == 2)
				MapGroup(PID)->GetBoothMgr()->ClrOwnerFlag(nOldOwnerType, idOldOwner, pNpc->GetRecordID(), 1);
			if (nOwnerType == 1 || nOwnerType == 2)
				MapGroup(PID)->GetBoothMgr()->SetOwnerFlag(nOwnerType, idOwner, pNpc->GetRecordID(), 1);
		}
		break;
	case actionBoothQueryDeposit:
		{
			if (!pUser)
				break;
			CNpc* pNpc = NULL;
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->dwTimeStamp);
			IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				return;
			if (!pNpc)
				break;
			unsigned __int64 setData[2];
			if (m_pInfo->unPosX == 0)
			{
				setData[0]	= pNpc->GetUserIncome(pUser->GetID());
				setData[1]	= pNpc->GetInt64(NPCDATA_DEPOSIT);
				CMsgDataArray msg;
				if (msg.Create(80, 2, setData))
					pUser->SendMsg(&msg);
			}
			else
			{
				CSyndicate* pSyn = pUser->GetSyndicate();
				if (!pSyn)
					break;
				setData[0]	= pNpc->GetSynIncome(pSyn->GetID());
				setData[1]	= pNpc->GetInt64(NPCDATA_DEPOSIT);
				CMsgDataArray msg;
				if (msg.Create(80, 2, setData))
					pUser->SendMsg(&msg);
			}
		}
		break;
	case actionBoothAddDeposit:
		{
			if (!pUser)
				break;
			if (!pUser->CheckSecondPassword())
				break;
			CNpc* pNpc = NULL;
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->dwTimeStamp);
			IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				return;
			int nData = m_pInfo->dwData;
			CHECK(nData > 0);
			if (m_pInfo->unPosX == 0)
			{
				if (pNpc->GetInt(NPCDATA_OWNERTYPE) != 1 || pNpc->GetInt(NPCDATA_OWNERID) != pUser->GetID())
					break;
				if (m_pInfo->unPosY == 0)
				{
					if ((unsigned __int64)(__int64)nData > (unsigned __int64)pUser->GetMoneySaved())
					{
						pUser->SendSysMsg("Invalid input. Unable to add to the deposit. Please try again!");
						return;
					}
					__int64 i64OldDeposit = pNpc->GetInt64(NPCDATA_DEPOSIT);
					pUser->AddAttrib(_USERATTRIB_MONEYSAVED, -nData, SYNCHRO_TRUE);
					pNpc->SetInt64(NPCDATA_DEPOSIT, (__int64)nData + pNpc->GetInt64(NPCDATA_DEPOSIT), true);
					pUser->SendSysMsg("Your deposit at %s has been increased!", pNpc->GetStr(NPCDATA_NAME));
					::DLogSave("booth_business", "Add deposit by user. npc_id[%u] user_id[%u] use_money[%d] old_deposit[%I64u] now_deposit[%I64u]",
								pNpc->GetRecordID(), pUser->GetID(), nData, i64OldDeposit, pNpc->GetInt64(NPCDATA_DEPOSIT));
				}
				else
				{
					__int64 i64Deposit = (__int64)nData * 73000;
					if (pUser->GetEmoney() < (DWORD)nData)
						break;
					IF_OK(pUser->AddAttrib(_USERATTRIB_EMONEY, -nData, SYNCHRO_TRUE))
					{
						__int64 i64OldDeposit = pNpc->GetInt64(NPCDATA_DEPOSIT);
						::EmoneyTraceLog(13, pUser->GetID(), pNpc->GetID(), nData);
						pNpc->SetInt64(NPCDATA_DEPOSIT, i64Deposit + pNpc->GetInt64(NPCDATA_DEPOSIT), true);
						pUser->SendSysMsg("Your deposit at %s has been increased!", pNpc->GetStr(NPCDATA_NAME));
						::DLogSave("booth_business", "Add deposit by user use emoney. npc_id[%u] user_id[%u] use_Emoney[%d] old_deposit[%I64u] now_deposit[%I64u]",
									pNpc->GetRecordID(), pUser->GetID(), nData, i64OldDeposit, pNpc->GetInt64(NPCDATA_DEPOSIT));
					}
				}
			}
			else
			{
				CSyndicate* pSyn = pUser->GetSyndicate();
				if (!pSyn || pSyn->GetInt(SYNDATA_LEADERID) != pUser->GetID())
					break;
				if (pNpc->GetInt(NPCDATA_OWNERTYPE) != 2 || pNpc->GetInt(NPCDATA_OWNERID) != pSyn->GetID())
					break;
				if (pSyn->GetInt64(SYNDATA_MONEY) <= 0 || (__int64)m_pInfo->dwData > pSyn->GetInt64(SYNDATA_MONEY))
				{
					pUser->SendSysMsg("Invalid input. Unable to add to the deposit. Please try again!");
					return;
				}
				__int64 i64OldDeposit = pNpc->GetInt64(NPCDATA_DEPOSIT);
				pSyn->AddMoney(-(__int64)m_pInfo->dwData, false);
				pNpc->SetInt64(NPCDATA_DEPOSIT, (__int64)m_pInfo->dwData + pNpc->GetInt64(NPCDATA_DEPOSIT), true);
				pUser->SendSysMsg("Your deposit at %s has been increased!", pNpc->GetStr(NPCDATA_NAME));
				::DLogSave("booth_business", "Add deposit by user use emoney. npc_id[%u] syn_id[%u] user_id[%u] use_money[%u] old_deposit[%I64u] now_deposit[%I64u]",
							pNpc->GetRecordID(), pSyn->GetID(), pUser->GetID(), m_pInfo->dwData, i64OldDeposit, pNpc->GetInt64(NPCDATA_DEPOSIT));
			}
		}
		break;
	case actionBoothFetchDeposit:
		{
			if (!pUser)
				break;
			if (!pUser->CheckSecondPassword())
				break;
			CNpc* pNpc = NULL;
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->dwTimeStamp);
			IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				return;
			if (m_pInfo->unPosX == 0)
			{
				if (pNpc->GetInt(NPCDATA_OWNERTYPE) != 1 || pNpc->GetInt(NPCDATA_OWNERID) != pUser->GetID())
					break;
				if ((__int64)m_pInfo->dwData > pNpc->GetInt64(NPCDATA_DEPOSIT))
					break;
				__int64 i64OldDeposit = pNpc->GetInt64(NPCDATA_DEPOSIT);
				pNpc->SetInt64(NPCDATA_DEPOSIT, pNpc->GetInt64(NPCDATA_DEPOSIT) - m_pInfo->dwData, true);
				pUser->AddAttrib(_USERATTRIB_MONEYSAVED, (__int64)m_pInfo->dwData, SYNCHRO_TRUE);
				pUser->SendSysMsg("Your deposit at %s has been reduced!", pNpc->GetStr(NPCDATA_NAME));
				::DLogSave("booth_business", "Fetch deposit by user. npc_id[%u] user_id[%u] fetch[%u] old_deposit[%I64u] now_deposit[%I64u]",
							pNpc->GetRecordID(), pUser->GetID(), m_pInfo->dwData, i64OldDeposit, pNpc->GetInt64(NPCDATA_DEPOSIT));
			}
			else
			{
				CSyndicate* pSyn = pUser->GetSyndicate();
				if (!pSyn || pSyn->GetInt(SYNDATA_LEADERID) != pUser->GetID())
					break;
				if (pNpc->GetInt(NPCDATA_OWNERTYPE) != 2 || pNpc->GetInt(NPCDATA_OWNERID) != pSyn->GetID())
					break;
				if ((__int64)m_pInfo->dwData > pNpc->GetInt64(NPCDATA_DEPOSIT))
					break;
				__int64 i64OldDeposit = pNpc->GetInt64(NPCDATA_DEPOSIT);
				pNpc->SetInt64(NPCDATA_DEPOSIT, pNpc->GetInt64(NPCDATA_DEPOSIT) - m_pInfo->dwData, true);
				pSyn->AddMoney((__int64)m_pInfo->dwData, false);
				pUser->SendSysMsg("Your /rank9999's deposit at %s has been reduced!", pNpc->GetStr(NPCDATA_NAME));
				::DLogSave("booth_business", "Fetch deposit by syn. npc_id[%u] syn_id[%u] user_id[%u] fetch[%u] old_deposit[%I64u] now_deposit[%I64u]",
							pNpc->GetRecordID(), pSyn->GetID(), pUser->GetID(), m_pInfo->dwData, i64OldDeposit, pNpc->GetInt64(NPCDATA_DEPOSIT));
			}
		}
		break;
	case actionBoothFetchIncome:
		{
			if (!pUser)
				break;
			if (!pUser->CheckSecondPassword())
				break;
			CNpc* pNpc = NULL;
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->dwTimeStamp);
			IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				return;
			if (m_pInfo->unPosX == 0)
			{
				unsigned __int64 i64Income = pNpc->GetUserIncome(pUser->GetID());
				if (i64Income <= 0)
					break;
				pNpc->AddUserIncome(pUser->GetID(), -(__int64)i64Income);
				pUser->AddAttrib(_USERATTRIB_MONEYSAVED, i64Income, SYNCHRO_TRUE);
				pUser->SendSysMsg("Income withdrawn. Your warehouse savings have increased!");
				pUser->SaveMoneyInfo();
				::DLogSave("booth_business", "Fetch income by user. npc_id[%u] user_id[%u] income[%I64u]", pNpc->GetRecordID(), pUser->GetID(), i64Income);
			}
			else
			{
				CSyndicate* pSyn = pUser->GetSyndicate();
				if (!pSyn || pSyn->GetInt(SYNDATA_LEADERID) != pUser->GetID())
					break;
				unsigned __int64 i64Income = pNpc->GetSynIncome(pSyn->GetID());
				if (i64Income <= 0)
					break;
				pNpc->AddSynIncome(pSyn->GetID(), -(__int64)i64Income);
				pSyn->AddMoney(i64Income, true);
				pUser->SendSysMsg("Income withdrawn. Your /rank9999 fund has increased!");
				::DLogSave("booth_business", "Fetch income by syn. npc_id[%u] syn_id[%u] user_id[%u] income[%I64u]", pNpc->GetRecordID(), pSyn->GetID(), pUser->GetID(), i64Income);
			}
		}
		break;
	case actionBoothDrop:
		{
			if (!pUser)
				break;
			if (!pUser->CheckSecondPassword())
				break;
			CNpc* pNpc = NULL;
			IRole* pRole = RoleManager()->QueryRole(m_pInfo->dwTimeStamp);
			IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				return;
			if (m_pInfo->unPosX == 0)
			{
				pNpc->DropBoothByUser(pUser);
				MapGroup(PID)->GetBoothMgr()->ClrOwnerFlag(1, pUser->GetID(), pNpc->GetRecordID(), 1);
			}
			else
			{
				pNpc->DropBoothBySyn(pUser);
				MapGroup(PID)->GetBoothMgr()->ClrOwnerFlag(2, pUser->GetSynID(), pNpc->GetRecordID(), 1);
			}
		}
		break;
	case actionBoothExpel:
		{
			if (!pUser)
				break;
			OBJID idBooth = m_pInfo->dwTimeStamp;
			CBooth* pBooth = NULL;
			if (!pUser->FindAroundObj(OBJ_BOOTH, idBooth, IPP_OF(pBooth)))
				break;
			OBJID idNpc = pBooth->GetNpcID();
			if (idNpc == ID_NONE)
				break;
			CNpc* pNpc = NULL;
			IRole* pRole = RoleManager()->QueryRole(idNpc);
			IF_NOT(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				return;
			pNpc->ExpelBooth(pUser, idBooth);
		}
		break;
	case actionBusinessFail:
		{
			if (!pUser)
				break;
			if (!pUser->QueryStatus(157))
				break;
			pUser->QueryBusiness()->BusinessFail();
			pUser->DetachStatus(157);
		}
		break;
	case actionQueryCharmSort:
		{
			if (!pUser)
				break;
			if (pUser->GetSex() != SEX_WOMAN)
				break;
			int nRank0 = CharmSortMgr()->GetRank(pUser->GetID(), 0);
			int nRank1 = CharmSortMgr()->GetRank2(pUser->GetID(), 0);
			int nRank2 = CharmSortMgr()->GetRank(pUser->GetID(), 1);
			int nRank3 = CharmSortMgr()->GetRank2(pUser->GetID(), 1);
			long setSort[5] = { (long)pUser->GetID(), nRank0, nRank1, nRank2, nRank3 };
			CMsgDataArray msgSort;
			IF_OK(msgSort.Create(_DATAARRAY_QUERY_FLOWER_SORT, 5, setSort))
				pUser->BroadcastRoomMsg(&msgSort, true);
		}
		break;
	case actionSendTaskData:
		{
			if (!pUser)
				break;
			pUser->SendTaskDataAttrib(0, true);
		}
		break;
	case 256:
		{ CUser* pUser = UserManager()->GetUser(this);
			CHECK(pUser);	BegTradeMgr()->SendTradeList(pUser, m_pInfo->unPosY, m_pInfo->unPosX, m_pInfo->dwData); }	break;
	case actionQueryEudemonAttrib:
		{
			CUser* pUser = UserManager()->GetUser(this);
			CHECK(pUser);
			pUser->SendEudemonAttrib(m_pInfo->idUser);
		}
		break;
	case actionSetAdWatchUser:
		{
			if (!pUser->IsGM())
				break;
			if (m_pInfo->dwData != 1000)
				break;
			::SetAdWatchUser(pUser);
			pUser->SendMsg(this);
		}
		break;
	case actionClrAdWatchUser:
		{
			if (!pUser->IsGM())
				break;
			::SetAdWatchUser(NULL);
		}
		break;
	case actionQueryOtherPlayer:
		{
			CUser* pUser = UserManager()->GetUser(this);
			CHECK(pUser);
			CUser* pTarget = UserManager()->GetUser(m_pInfo->dwData);
			if (!pTarget)
				break;
			CMsgPlayer msg;
			IF_OK(msg.Create( (IRole*)pTarget, PLAYERINFO_TYPE_OTHER_QUERY ))
				pUser->SendMsg(&msg);
		}
		break;
	case actionProtectPrize:
		{
			const OBJID ITEMTYPE_PROTECT_PWD_PRIZE = 832001, ITEMTYPE_PROTECT_MOBILE_PRIZE = 832002;
			CUser* pUser = UserManager()->GetUser(this);
			CHECK(pUser);
			if (m_pInfo->dwData == 0)
			{
				int nPwd = pUser->GetAccProtectState(0);
				if (nPwd == 2)
				{
					pUser->SendSysMsg("You have already claimed this prize.");
					return;
				}
				if (nPwd != 1)
					break;
				CHECK(ItemType()->QueryItemType(ITEMTYPE_PROTECT_PWD_PRIZE));
				if (pUser->IsItemFull(ITEMTYPE_PROTECT_PWD_PRIZE, 0))
					break;
				CItem* pItem = pUser->AwardItem(ITEMTYPE_PROTECT_PWD_PRIZE, true, false, true, 0);
				IF_OK(pItem)
				{
					pUser->SetAccProtectState(pUser->GetAccProtectState(1) * 10 + 2, false);
					pUser->SendAccProtectState();
					pUser->SendSysMsg("Congratulations! You have received the super gift pack %s.", pItem->GetTypeName());
				}
			}
			else
			{
				int nMobile = pUser->GetAccProtectState(1);
				if (nMobile == 2)
				{
					pUser->SendSysMsg("You have already claimed this prize.");
					return;
				}
				if (nMobile != 1)
					break;
				CHECK(ItemType()->QueryItemType(ITEMTYPE_PROTECT_MOBILE_PRIZE));
				if (pUser->IsItemFull(ITEMTYPE_PROTECT_MOBILE_PRIZE, 0))
					break;
				CItem* pItem = pUser->AwardItem(ITEMTYPE_PROTECT_MOBILE_PRIZE, true, false, true, 0);
				IF_OK(pItem)
				{
					pUser->SetAccProtectState(pUser->GetAccProtectState(0) + 20, false);
					pUser->SendAccProtectState();
					pUser->SendSysMsg("Congratulations! You have received the super gift pack %s.", pItem->GetTypeName());
				}
			}
		}
		break;
	case actionQueryProtectState:
		{
			CUser* pUser = UserManager()->GetUser(this);
			CHECK(pUser);
			pUser->QueryAccProtectState();
		}
		break;
	case actionIncRebuildTimesByEMoney:
		{
			CUser* pUser = UserManager()->GetUser(this);
			CHECK(pUser);
			CEudStorageSet* pEudStorageSet = pUser->QueryEudStorageSet();
			if(!pEudStorageSet)
				break;
			CItem* pItem = pEudStorageSet->QueryItem(m_pInfo->dwData, ID_NONE);
			if(!pItem)
				break;
			pItem->IncRebuildTimesByEMoney(pUser);
		}
		break;
	}
	DEBUG_CATCH2("switch(MSGACTION) [%d]", m_pInfo->usAction)
}
