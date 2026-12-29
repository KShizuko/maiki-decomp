#include "AllMsg.h"
#include "mapgroup.h"
#include "WantedList.h"
#include "PoliceWanted.h"
#include "BetOutside.h"
#include "UserManager.h"
#include "RoleManager.h"
#include "User.h"
#include "Npc.h"
#include "Eudemon.h"
#include "Syndicate.h"
#include "SynManager.h"
#include "SynWarMgr.h"
#include "SynProfferSort.h"
#include "Family.h"
#include "FamilyAttr.h"
#include "MessagePublish.h"
#include "AdvertManager.h"
#include "DonationDynaSortMgr.h"
#include "CastleMgr.h"
#include "NewTrainMgr.h"
#include "TutorDataSet.h"
#include "EudemonOfficial.h"
#include "GameMap.h"
#include "WorldKernel/StrChecker.h"
#include "MsgEudemonInfo.h"
#include "RemoteBoothMgr.h"
#include "LostItemMgr.h"
CMsgName::CMsgName()
{
	Init();
	m_pInfo	=(MSG_Info* )m_bufMsg;

	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}
#include "DataInterim.h"
CMsgName::~CMsgName()
{

}
#include "GameLogicFunc.h"
BOOL CMsgName::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_NAME != this->GetType())
		return false;

	return true;
}
#include "CharmSort.h"
BOOL CMsgName::Create(int nType, const char* pszName, DWORD dwData )
{
	if (nType == NAMEACT_NONE || !pszName)
		return false;

	this->Init();

	m_pInfo->usType	= nType;
	m_pInfo->dwData	= dwData;

	m_StrPacker.AddString(pszName);

	m_unMsgType	=_MSG_NAME;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();

	return true;
}

BOOL CMsgName::Create(int nType, const char* pszName, USHORT usPosX, USHORT usPosY)
{
	if (nType == NAMEACT_NONE || !pszName)
		return false;

	this->Init();

	m_pInfo->usType	= nType;
	m_pInfo->usPosX	= usPosX;
	m_pInfo->usPosY	= usPosY;

	m_StrPacker.AddString(pszName);

	m_unMsgType	=_MSG_NAME;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();

	return true;
}

BOOL CMsgName::CreateHead(int nType, DWORD dwData)
{
	if (nType == NAMEACT_NONE)
		return false;

	this->Init();

	m_pInfo->usType	= nType;
	m_pInfo->dwData	= dwData;

	m_unMsgType	=_MSG_NAME;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();

	return true;
}
bool CMsgName::CreateHead(int nType, USHORT usPosX, USHORT usPosY)
{
	CHECKF(nType != NAMEACT_NONE);

	this->Init();
	m_pInfo->usType	= nType;
	m_pInfo->usPosX	= usPosX;
	m_pInfo->usPosY	= usPosY;
	m_unMsgType	=_MSG_NAME;
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	return true;
}

BOOL CMsgName::	AppendStr(const char* pszName)
{
	CHECKF(pszName);

	m_StrPacker.AddString(pszName);
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	CHECKF(m_unMsgSize < MAX_PACKETSIZE);

	return true;
}

BOOL CMsgName::AppendStr(const char* pszName, DWORD dwData)
{
	if (!pszName)
		return false;

	m_pInfo->dwData	= dwData;
	m_StrPacker.AddString(pszName);
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	CHECKF(m_unMsgSize < MAX_PACKETSIZE);

	return true;
}

BOOL CMsgName::AppendStrWord(const char* pszName, USHORT usPosX)
{
	if (!pszName)
		return false;

	m_pInfo->usPosX	= usPosX;
	m_StrPacker.AddString(pszName);
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	CHECKF(m_unMsgSize < MAX_PACKETSIZE);

	return true;
}

bool CMsgName::CreateForSynInfo(int nType, OBJID idSyn)
{
	CHECKF(idSyn);
	CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);

	IF_OK(pSyn)
	{
		CHECKF(this->CreateHead(nType, 1));
		char szText[255];
		memset(szText, 0, sizeof(szText));
		sprintf(szText, "%u %s %u %d", idSyn, pSyn->GetStr(SYNDATA_NAME), pSyn->GetMemberAmount(), pSyn->GetInt(SYNDATA_RANK));
		CHECKF(this->AppendStr(szText));
	}
	return true;
}

bool CMsgName::CreateForSynInfoList(int nType, std::vector<OBJID>& setID)
{
	if(setID.size() == 0)
		return false;

	int nAmount = setID.size();
	CHECKF(this->CreateHead(nType, nAmount));
	for(int i = 0; i < nAmount; i++)
	{
		OBJID idSyn = setID[i];
		CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
		if(!pSyn)
			continue;

		char szText[255];
		memset(szText, 0, sizeof(szText));
		if(i == 0)
			sprintf(szText, "%u", idSyn);
		else
			sprintf(szText, "%u %s %u %d", idSyn, pSyn->GetStr(SYNDATA_NAME), pSyn->GetMemberAmount(), pSyn->GetInt(SYNDATA_RANK));

		CHECKF(this->AppendStr(szText));
	}
	return true;
}

void CMsgName::Process(void *pInfo)
{
	if(m_pInfo->usType == 55)
	{
		bool	bFlag = (GetSocketID() == 0xE89);
		CHECK(bFlag);
	}

	CUserPtr pUser = UserManager()->GetUser(this);
	if(!pUser)
		return;

	char szName[_MAX_WORDSSIZE];
	m_StrPacker.GetString(0, szName, sizeof(szName));

	switch(m_pInfo->usType)
	{
	case	NAMEACT_BUY_SKILL_UPLEVTIME:	{ pUser->BuySkillUplevTime(m_pInfo->dwData); }	break;
	case	NAMEACT_CANCEL_BUSINESS:
		{
			pUser->CancelBusiness();
		}
		break;
	case	NAMEACT_APPLY_BUSINESS_FIRST_LOGIN:
		{
			pUser->BusinessBindSucc();
		}
		break;
	case	235:	pUser->SendUnlockingItems();	break;
	case	232:	{ m_pInfo->usPosY = MapGroup(PID)->GetRemoteBoothMgr()->IsRemoteBoothNum(m_pInfo->usPosX); pUser->SendMsg(this); }	break;
	case	227:	pUser->CheckOutLostItem(m_pInfo->dwData);	break;
	case	NAMEACT_GIVE_BACK_PWD:	LostItemMgr()->CheckPwd(pUser, szName);	break;
	case	NAMEACT_DISABLE_FLAG_2:
		{
			pUser->QueryUserData()->SetDisableFlag(pUser->GetDisableFlag() | 2, true);
		}
		break;
	case	NAMEACT_QUERY_SHORTCUT_KET:	{ pUser->SendShortcutKey(); }	break;	case	NAMEACT_SET_SHORTCUT_KEY:	{ pUser->SetShortcutKey((m_pInfo->dwData != 1) + 2, szName, false); }	break;
	case	NAMEACT_AWARD_FRIEND_SHARE_EXP:	{ pUser->AwardFriendShareExp(); }	break;
	case	203:	UserManager()->SearchTeam(pUser);	break;	case	202:	UserManager()->SearchMember(pUser);	break;
	case	NAMEACT_QUERY_SYNLEADER_BATTLELEV:
		{
			MapGroup(PID)->GetSynWarMgr()->SendLeaderBattleLev(pUser);
		}
		break;
	case	NAMEACT_SYNWAR_ALLY_SYNNAME:
		{
			MapGroup(PID)->GetSynWarMgr()->SendAllyName(pUser);
		}
		break;
	case	NAMEACT_SYNWAR_ENEMY_SYNNAME:
		{
			MapGroup(PID)->GetSynWarMgr()->SendEnemyNames(pUser, m_pInfo->dwData);
		}
		break;
	case	NAMEACT_GET_INTERVAL_SEC_TO_ZERO:
		{
			time_t	tCur;
			time(&tCur);
			tm*	pTm = localtime(&tCur);
			if(!pTm)
				return;
			DWORD	dwIntervalSec = 86400 - ((pTm->tm_hour*60 + pTm->tm_min)*60 + pTm->tm_sec);
			CMsgName	msgInterval;
			IF_OK(msgInterval.CreateHead(NAMEACT_GET_INTERVAL_SEC_TO_ZERO, dwIntervalSec))
				pUser->SendMsg(&msgInterval);
		}
		break;
	case	NAMEACT_QUERY_SYN_COACH_MEMBERLIST:
		{
			CSyndicate* pSyn = pUser->GetSyndicate();
			if(!pSyn)
				return;
			pSyn->SendCoachList(pUser);
		}
		break;
	case	NAMEACT_COACH:
		{
			CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(!pTarget)
				return;
			if(!pTarget->IsAlive())
				return;
			if(!pUser->IsAlive())
				return;
			if(pTarget->QueryStatus(STATUS_XPFULL) || pUser->QueryStatus(STATUS_XPFULL))
			{
				pTarget->SendSysMsg("Unable to teach while an XP skill is in use.");
				pUser->SendSysMsg("Unable to teach while an XP skill is in use.");
				return;
			}
			if(pUser->GetCoach() < 100)
				return;
			if(pUser->GetLev() < 100)
				return;
			int nTargetLev = pTarget->GetLev();
			if((int)pUser->GetLev() - nTargetLev < 20)
				return;
			if(pTarget->GetCoachTime() + 120 > pTarget->GetCoachCost())
			{
				pUser->SendSysMsg("%s has gained enough teaching Exp and cannot benefit from your teaching any more.", pTarget->GetName());
				pTarget->SendSysMsg("You have gained enough teaching Exp and cannot benefit from teaching by %s any more.", pUser->GetName());
				return;
			}
			USHORT	usDate		= pTarget->GetCoachDate();
			int		nDay		= usDate / 10;
			int		nTimes		= usDate % 10;
			DWORD	dwToday		= ::TimeGet(TIME_DAY) % 10000;
			USHORT	usNewDate;
			if(dwToday == (USHORT)nDay)
			{
				if(nTimes >= 5)
				{
					pTarget->SendSysMsg("You have been taught 5 times today. Unable to accept teaching from %s.", pUser->GetName());
					pUser->SendSysMsg("%s has been taught 5 times today and cannot benefit from your teaching.", pTarget->GetName());
					return;
				}
				usNewDate = nDay*10 + nTimes + 1;
			}
			else
				usNewDate = dwToday*10 + 1;

			CTutorTypeData* pData = TutorTypeSet()->QueryTutorType(pUser->GetTutorLevel());
			IF_OK(pData)
			{
				int nExp = pData->GetInt(TUTORTYPEDATA_COACH_TIME);
				pUser->AwardTutorExp(nExp);
				pUser->SendSysMsg("%s gained %u Mentor Exp.", pUser->GetName(), nExp/6);
			}
			pTarget->QueryUserData()->SetCoachDate(usNewDate, false);
			pUser->QueryUserData()->SetCoachDeed(pUser->GetCoachDeed()+1, false);
			pUser->SpendCoach(1, false);

			CMsgUserAttrib	msgAttrib;
			IF_OK(msgAttrib.Create(pUser->GetID(), _USERATTRIB_COACH, pUser->GetCoach()))
			{
				IF_OK(msgAttrib.Append(_USERATTRIB_COACH_DEED, pUser->GetCoachDeed()))
					pUser->SendMsg(&msgAttrib);
			}
			pTarget->QueryUserData()->SetCoachTime(pTarget->GetCoachTime() + 120, false);
			pTarget->SendTaskDataAttrib(_USERATTRIB_COACH_TIME, true);

			MK_UPLEV_INFO	info;
			if(pTarget->CalcExpPointAdjust(4800, &info, true))
				pTarget->ApplyUplevInfo(&info);
			int		nUpLev	= info.sUpLev;
			__int64	i64Exp	= info.i64Exp;
			double	dTime	= pTarget->GetCoachTime() * (double)0.05f;
			int		nTime	= (int)dTime;
			if(nTime + 0.00001 <= dTime)
				nTime++;
			nTime *= 10;
			IF_OK(this->CreateHead(NAMEACT_COACH_SUCC_TOSELF, 1))
				pUser->SendMsg(this);

			char szBuf[1024];
			sprintf(szBuf, "%u %s %d %d %d %d %I64u", pUser->GetID(), pUser->GetName(), 120, nUpLev, nTime, usNewDate, i64Exp);
			IF_OK(this->Create(NAMEACT_COACH_SUCC_TOTARGET, szBuf, 1))
				pTarget->SendMsg(this);

			sprintf(szBuf, "%u %u", pUser->GetID(), pTarget->GetID());
			IF_OK(this->Create(NAMEACT_COACH_SUCC, szBuf, 1))
				pUser->BroadcastRoomMsg(this, INCLUDE_SELF);

			CMsgPlayer	msgPlayer;
			IF_OK(msgPlayer.Create(pUser))
				pUser->BroadcastRoomMsg(&msgPlayer, INCLUDE_SELF);
		}
		break;
	case	NAMEACT_SYN_COACH:
		{
			CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(!pTarget)
				return;
			if(!pTarget->IsAlive())
				return;
			CSyndicate* pSyn = pTarget->GetSyndicate();
			if(!pSyn)
				return;
			if(pSyn->GetLeaderID() != pUser->GetID())
				return;
			if(pSyn->GetID() != pUser->GetSynID())
				pUser->SendSysMsg("You are not the target's Legion leader. Unable to give Legion teaching.");
			if(pSyn->IsCoach(pTarget->GetID()))
				return;
			if(!pUser->IsAlive())
				return;
			if(pTarget->QueryStatus(STATUS_XPFULL) || pUser->QueryStatus(STATUS_XPFULL))
			{
				pTarget->SendSysMsg("Unable to teach while an XP skill is in use.");
				pUser->SendSysMsg("Unable to teach while an XP skill is in use.");
				return;
			}
			if(pSyn->GetCoachRoom() <= 0)
				return;
			if(pUser->GetLev() < 100)
				return;
			int nTargetLev = pTarget->GetLev();
			if((int)pUser->GetLev() - nTargetLev < 20)
				return;
			if(pTarget->GetCoachTime() + 120 > pTarget->GetCoachCost())
			{
				pUser->SendSysMsg("%s has gained enough teaching Exp and cannot benefit from your teaching any more.", pTarget->GetName());
				pTarget->SendSysMsg("You have gained enough teaching Exp and cannot benefit from teaching by %s any more.", pUser->GetName());
				return;
			}
			USHORT	usDate		= pTarget->GetCoachDate();
			int		nDay		= usDate / 10;
			int		nTimes		= usDate % 10;
			DWORD	dwToday		= ::TimeGet(TIME_DAY) % 10000;
			USHORT	usNewDate;
			if(dwToday == (USHORT)nDay)
			{
				if(nTimes >= 5)
				{
					pTarget->SendSysMsg("You have been taught 5 times today. Unable to accept teaching from %s.", pUser->GetName());
					pUser->SendSysMsg("%s has been taught 5 times today and cannot benefit from your teaching.", pTarget->GetName());
					return;
				}
				usNewDate = nDay*10 + nTimes + 1;
			}
			else
				usNewDate = dwToday*10 + 1;
			pTarget->QueryUserData()->SetCoachDate(usNewDate, false);
			pSyn->AddCoach(pTarget, true);
			pTarget->QueryUserData()->SetCoachTime(pTarget->GetCoachTime() + 120, false);
			pTarget->SendTaskDataAttrib(_USERATTRIB_COACH_TIME, true);

			MK_UPLEV_INFO	info;
			if(pTarget->CalcExpPointAdjust(4800, &info, true))
				pTarget->ApplyUplevInfo(&info);
			__int64	i64Exp	= info.i64Exp;
			int		nUpLev	= info.sUpLev;
			double	dTime	= pTarget->GetCoachTime() * (double)0.05f;
			int		nTime	= (int)dTime;
			if(nTime + 0.00001 <= dTime)
				nTime++;
			nTime *= 10;
			IF_OK(this->CreateHead(NAMEACT_COACH_SUCC_TOSELF, 2))
				pUser->SendMsg(this);

			char szBuf[1024];
			sprintf(szBuf, "%u %s %d %d %d %d %I64u", pUser->GetID(), pUser->GetName(), 120, nUpLev, nTime, usNewDate, i64Exp);
			IF_OK(this->Create(NAMEACT_COACH_SUCC_TOTARGET, szBuf, 2))
				pTarget->SendMsg(this);

			sprintf(szBuf, "%u %u", pUser->GetID(), pTarget->GetID());
			IF_OK(this->Create(NAMEACT_COACH_SUCC, szBuf, 2))
				pUser->BroadcastRoomMsg(this, INCLUDE_SELF);

			CMsgPlayer	msgPlayer;
			IF_OK(msgPlayer.Create(pUser))
				pUser->BroadcastRoomMsg(&msgPlayer, INCLUDE_SELF);
		}
		break;
	case	NAMEACT_QUERY_WANTED:
		{
			CWantedData* pWanted = CWantedList::s_WantedList.GetWanted(pUser->GetWantedID());
			if (pWanted)
			{
				CUser* pTarget = UserManager()->GetUser(pWanted->GetStr(DATA_TARGET_NAME));
				if (pTarget && pUser->FindAroundUser(pTarget->GetID()))
					pUser->SendSysMsg(_TXTATR_NORMAL, STR_FOND_WANTED, pTarget->GetName());
			}
		}
		break;

	case	NAMEACT_QUERY_POLICEWANTED:
		{
			OBJID idWanted = pUser->PoliceWantedID();
			PoliceWantedStruct* pInfo = PoliceWanted().GetWanted(idWanted);

			if (pUser->FindAroundUser(idWanted) && pInfo)
				pUser->SendSysMsg(_TXTATR_NORMAL, STR_FOND_POLICEWANTED, pInfo->strName.c_str());
		}
		break;

	case	NAMEACT_FIREWORKS:
		{
			pUser->BroadcastRoomMsg(this, EXCLUDE_SELF);
		}
		break;
	case	NAMEACT_CREATE_SYN:
		{
			ASSERT(!"NAMEACT_CREATE_SYN");
		}
		break;
	case	NAMEACT_SYNDICATE:
		{
			ASSERT(!"NAMEACT_SYNDICATE");
		}
		break;
	case	NAMEACT_CHANGE_TITLE:
		{
			ASSERT(!"NAMEACT_CHANGE_TITLE");
		}
		break;
	case	NAMEACT_DELROLE:
		{
			ASSERT(!"NAMEACT_DELROLE");
		}
		break;
	case	NAMEACT_MATE:
		{
			ASSERT(!"NAMEACT_MATE");
		}
		break;
	case	NAMEACT_QUERY_NPC:
		{
			OBJID idNpc = m_pInfo->idTarget;
			if(idNpc == ID_NONE)
				return ;
			CNpc* pNpc;
			IRole* pRole = RoleManager()->QuerySet()->GetObj(idNpc);
			if (pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
			{
				Create(NAMEACT_QUERY_NPC, pNpc->GetName(), idNpc);
				pUser->SendMsg(this);
			}
		}
		break;
	case NAMEACT_MEMBERLIST_SPECIFYSYN:
		{
 			CSyndicate * pSyn = SynManager()->QuerySynByName(szName);
			CHECK(pSyn);
			OBJID idSyn = pSyn->GetID();
			CHECK(idSyn != ID_NONE);
			SetTransData(idSyn);
			MapGroup(PID)->QueryIntraMsg()->TransmitWorldMsg(this);
		}
		break;
	case	NAMEACT_MEMBERLIST:
		{
			int nType = 0;
			OBJID idSyn = ID_NONE;
			if(sscanf(szName, "%d %u", &nType, &idSyn) != 2)
				return;
			CHECK(idSyn != ID_NONE);
			CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
			if(!pSyn)
				return;
			pSyn->SendMemberList(pUser, m_pInfo->usPosX, m_pInfo->usPosY == 1, nType);
		}
		break;
	case	NAMEACT_QUERY_MATE:
		{
			CUser* pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(pTarget)
			{
				IF_OK(Create(NAMEACT_QUERY_MATE, pTarget->GetMate(), m_pInfo->idTarget))
					SendMsg(this);
			}
		}
		break;
	case	NAMEACT_ADDDICE_PLAYER:
		{
			IRole* pRole = pUser->FindAroundRole(m_pInfo->idTarget);
			CNpc* pNpc;
			if(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)) && pNpc->IsBetNpc())
			{
				pNpc->QueryBet()->JoinBet(pUser);
			}
		}
		break;
	case	NAMEACT_DELDICE_PLAYER:
		{
			CMsgName	msg;
			IF_OK(msg.Create(NAMEACT_DELDICE_PLAYER, pUser->GetName(), m_pInfo->idTarget))
				pUser->SendMsg(&msg);

			IRole* pRole = RoleManager()->QueryRole(m_pInfo->idTarget);
			CNpc* pNpc;
			if(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)) && pNpc->IsBetNpc())
			{
				pNpc->QueryBet()->LeaveBet(pUser);
			}
		}
		break;
	case	NAMEACT_CHANGE_EUDEMON_NAME:
		{
			this->ProcessChangeEudemonName();
		}
		break;
	case	NAMEACT_MAGIC_PIGEON:
		{
			CUserPtr pUser = UserManager()->GetUser(this);
			if(!pUser)
				return;
			if(!pUser->IsAlive())
				return;
			if(pUser->GetLev() < 50)
				return;
			if(pUser->GetDisableFlag() & 1)
				return;
			if(m_StrPacker.GetStrAmount() < 1)
				return;
			char szMsg[120];
			if(!m_StrPacker.GetString(0, szMsg, sizeof(szMsg)))
				return;
			if(!MessagePublish()->CheckMessage(szMsg))
				return;

			int nCost = 5;
			if(pUser->GetLev() >= 70)
			{
				DWORD dwVipLev = pUser->GetVipLevel();
				int nUsed = pUser->GetTaskDigit(7);
				if(::IsMessageLevel(dwVipLev) > nUsed && !pUser->IsSubUser())
					nCost = 0;
			}
			if(!::TalkStrCheck(szMsg, false) || !::IsStrNotEmpty(szMsg))
			{
				pUser->SendMessageBox("Sorry, your message contains illegal characters and was not posted.");
				return;
			}
			if(!MessagePublish()->CanPublish(pUser))
				return;

			if(nCost == 0)
			{
				pUser->SendSysMsg("You have submitted a Magic Pigeon message.");
				MessagePublish()->Publish(pUser, szMsg);
				pUser->AddTaskDigit(7, 1);
				pUser->SendTaskDataAttrib(55, true);
				return;
			}

			CUser::PAY_INFO	payInfo;
			memset(&payInfo, 0, sizeof(payInfo));
			if(!pUser->CanPay(&payInfo, nCost))
				return;
			payInfo.idUser	= pUser->GetID();
			payInfo.idData	= 0;
			payInfo.nCost	= nCost;
			payInfo.nPart15	= 11;
			payInfo.nPart16	= 1;
			IF_OK(pUser->Pay(&payInfo))
			{
				pUser->SendSysMsg("You have submitted a Magic Pigeon message.");
				MessagePublish()->Publish(pUser, szMsg);
			}
		}
		break;
	case	NAMEACT_BILLBOARD:
		{
			CUserPtr pUser = UserManager()->GetUser(this);
			if(!pUser)
				return;
			if(!pUser->IsAlive())
				return;
			if(pUser->GetDisableFlag() & 1)
				return;
			CGameMap* pMap = pUser->GetMap();
			if(!pMap)
				return;
			if(!pMap->IsInRegionType(0x80, pUser->GetPosX(), pUser->GetPosY()))
				return;
			if(m_StrPacker.GetStrAmount() < 1)
				return;
			char szWords[81];
			if(!m_StrPacker.GetString(0, szWords, sizeof(szWords)))
				return;
			int nCostEmoney = 25;
			if(pUser->GetEmoney() < nCostEmoney)
				return;
			IF_OK(pUser->AddAttrib(_USERATTRIB_EMONEY, -1 * nCostEmoney, SYNCHRO_TRUE))
			{
				::EmoneyTraceLog(15, pUser->GetID(), 0, nCostEmoney);
				::EmoneyCostLog(12, pUser->GetID(), nCostEmoney, 0, 0, 0, 0, 0, 0, 0);
				pUser->SendSysMsg("You have submitted an advertisement.");
				int nType = m_pInfo->dwData - 1;
				MapGroup(PID)->GetAdvertManager()->Publish(pUser, nType, szWords);
			}
		}
		break;
	case	NAMEACT_QUERY_PLAYER_INFO_EX:
		{
			if(!szName[0])
				return;
			CUser* pTarget = UserManager()->GetUser(szName);
			if(!pTarget)
				return;
			char szSyn[_MAX_NAMESIZE] = "";
			CSyndicate* pSyn = pTarget->GetSyndicate();
			if(pSyn)
				SafeCopy(szSyn, pSyn->GetStr(SYNDATA_NAME), _MAX_NAMESIZE);
			char szFamily[_MAX_NAMESIZE] = "";
			if(pTarget->QueryFamilyAttr())
			{
				CFamily* pFamily = pTarget->QueryFamilyAttr()->QueryFamily();
				if(pFamily)
					SafeCopy(szFamily, pFamily->GetStr(FAMILYDATA_family_name), _MAX_NAMESIZE);
			}
			char szText[256] = "";
			sprintf(szText, "%u %d %d %d #%s #%s %s", pTarget->GetID(), pTarget->GetLev(), pTarget->GetBattleValue(0), pTarget->GetNobilityRank(), szSyn, szFamily, pTarget->GetMate());
			this->AppendStr(szText);
			pUser->SendMsg(this);
		}
		break;
	case	NAMEACT_OPEN_ELOCK:
		{
			pUser->UnlockElock(szName);
		}
		break;
	case	NAMEACT_QUERY_SYN_PROFFER_SORT:
		{
			CSyndicate* pSyn = pUser->GetSyndicate();
			if(!pSyn)
				return;
			pSyn->SendProfferSort(pUser, m_pInfo->usPosX, m_pInfo->usPosY, false);
		}
		break;
	case	NAMEACT_SYN_SNOOP_BY_NAME:
		{
			SNOOP_INFO	info;
			memset(&info, 0, sizeof(info));
			info.nSnoopType	= 0;
			SafeCopy(info.szName, szName, _MAX_NAMESIZE);
			SynManager()->Snoop(pUser, info, m_pInfo->dwData);
		}
		break;
	case	NAMEACT_SYN_SNOOP_BY_ID:
		{
			if(!szName[0])
				return;
			if(strlen(szName) == 0)
				return;
			OBJID idSyn = atoi(szName);
			if(idSyn == ID_NONE)
				return;
			SNOOP_INFO	info;
			memset(&info, 0, sizeof(info));
			info.nSnoopType	= 1;
			info.idSyn		= idSyn;
			info.nType		= m_pInfo->usPosX;
			info.nPage		= m_pInfo->usPosY;
			SynManager()->Snoop(pUser, info, 0);
		}
		break;
	case	NAMEACT_SYN_SLEF_EUDSTARSORT:	{ CSynAttr* pSynAttr = pUser->QuerySynAttr(); if(pSynAttr && pSynAttr->QuerySynUserEudSortMgr()) pSynAttr->QuerySynUserEudSortMgr()->SendList(m_pInfo->dwData); }	break;
	case	NAMEACT_PASSWORD_CARD:	{ DWORD dwAns[3]; if(sscanf(szName, "%u %u %u", &dwAns[0], &dwAns[1], &dwAns[2]) != 3) return; BYTE ucAns[3] = { (BYTE)dwAns[0], (BYTE)dwAns[1], (BYTE)dwAns[2] }; pUser->CheckPasswordCard(m_pInfo->dwData, ucAns, 3); }	break;	case	NAMEACT_PASSWORD_CARD_QUERY:	{ pUser->SendPasswordCardQuestion(m_pInfo->dwData); }	break;
	case	NAMEACT_QUERYSYN_RANK_NUMBER:
		{
			int nRank = m_pInfo->dwData;
			CSyndicate* pSyn = pUser->GetSyndicate();
			if(!pSyn)
				return;
			char szRank[64];
			sprintf(szRank, "%d", nRank);
			USHORT usCurMember = pSyn->GetMemberAmountByRank(nRank);
			USHORT usMaxMember = pSyn->GetPostMaxAmount(nRank);
			IF_OK(this->Create(NAMEACT_QUERYSYN_RANK_NUMBER, szRank, usMaxMember, usCurMember))
				pUser->SendMsg(this);
		}
		break;
	case	NAMEACT_SYN_QUERYMAXRANKMEMBER:
		{
			int nRank = m_pInfo->dwData;
			CSyndicate* pSyn = pUser->GetSyndicate();
			if(!pSyn)
				return;
			int nFlag = 0;
			int nCurMember = pSyn->GetMemberAmountByRank(nRank);
			int nMaxMember = pSyn->GetPostMaxAmount(nRank);
			if(nCurMember >= nMaxMember) nFlag = 1;
			IF_OK(this->Create(NAMEACT_SYN_QUERYMAXRANKMEMBER, pUser->GetName(), nFlag, nRank))
				pUser->SendMsg(this);
		}
		break;
	case	NAMEACT_QUERY_SYNMEMBER_EMPLOYTIME:
		{
			OBJID idMember = m_pInfo->dwData;
			CSyndicate* pSyn = pUser->GetSyndicate();
			if(!pSyn)
				return;
			SYNMEMBER_INFO* pInfo = pSyn->QueryMemberSet()->GetById(idMember);
			if(!pInfo)
				return;
			Create(NAMEACT_QUERY_SYNMEMBER_EMPLOYTIME, pInfo->szName, pInfo->dwEmployTime);
			pUser->SendMsg(this);
		}
		break;
	case	NAMEACT_QUERY_HENCHMAN_LIMIT:
		{
			CUser* pTarget = UserManager()->GetUser(m_pInfo->dwData);
			if(!pTarget)
				return;
			CSyndicate* pSyn = pTarget->GetSyndicate();
			if(!pSyn)
				return;
			int nLimit	= pSyn->GetHenchmanLimit(pTarget->GetSynRank());
			int nAmount	= pSyn->CountHenchmen(pTarget->GetID());
			char szText[32] = "";
			sprintf(szText, "%d %d", nLimit, nAmount);
			Create(NAMEACT_QUERY_HENCHMAN_LIMIT, szText, pTarget->GetID());
			pUser->SendMsg(this);
		}
		break;
	case	NAMEACT_QUERYHENCHMANINFO:
		{
			CUser* pTarget = UserManager()->GetUser(m_pInfo->dwData);
			if(!pTarget)
				return;
			CSyndicate* pSyn = pTarget->GetSyndicate();
			if(!pSyn)
				return;
			pSyn->SendHenchmanInfo(pUser, m_pInfo->dwData);
		}
		break;
	case	NAMEACT_QUERY_SYN_OFFICER_LIST:
		{
			CSyndicate* pSyn = SynManager()->QuerySyndicate(m_pInfo->dwData);
			if(!pSyn)
				return;
			pSyn->SendOfficerList(pUser, atol(szName), false);
		}
		break;
	case	NAMEACT_QUERY_SYN_OFFICER_LIST2:
		{
			CSyndicate* pSyn = SynManager()->QuerySyndicate(m_pInfo->dwData);
			if(!pSyn)
				return;
			pSyn->SendOfficerList(pUser, atol(szName), true);
		}
		break;
	case	NAMEACT_RED_FLOWER_SORT:	{ CharmSortMgr()->SendList(pUser, m_pInfo->dwData, CHARMSORT_TYPE_RED); }	break;	case	NAMEACT_WHITE_FLOWER_SORT:	{ CharmSortMgr()->SendList(pUser, m_pInfo->dwData, CHARMSORT_TYPE_WHITE); }	break;
	case	NAMEACT_SYN_RANK_INFO:
		{
			CSyndicate* pSyn = SynManager()->QuerySynByName(szName);
			if(!pSyn)
				return;
			pSyn->SendRankInfo(pUser);
		}
		break;
	case	NAMEACT_QUERY_SYN_RELATION:
		{
			CSyndicate* pSyn = SynManager()->QuerySyndicate(m_pInfo->dwData);
			if(!pSyn)
				return;
			pSyn->SendSynRelationInfo(pUser);
		}
		break;
	case	NAMEACT_QUERY_SYN_ANNOUNCE:
	case	NAMEACT_QUERY_SYN_TENET:
		{
			CSyndicate* pSyn = SynManager()->QuerySynByName(szName);
			if(!pSyn)
				return;
			pSyn->SendInfoToClientEx(pUser);
		}
		break;
	case	121:	{ CUser* pTarget = UserManager()->GetUser(m_pInfo->dwData); if(!pTarget) return; pTarget->SendBattleLevList(pUser); }	break;	case	122:	{ CUser* pTarget = UserManager()->GetUser(m_pInfo->dwData); if(!pTarget) return; pTarget->SendBattleLevExtraList(pUser); }	break;
	case	NAMEACT_USE_BITE_MAGIC:	{ pUser->DetachStatus(184); pUser->UseBiteMagic(m_pInfo->dwData); }	break;
	case	NAMEACT_DETACH_BITE_STATUS:
		{
			pUser->DetachStatus(164);
		}
		break;
	case	NAMEACT_CASTLE_RENAME:
		{
			if(CastleMgr()->RenameCastle(pUser, m_pInfo->dwData, szName))
				pUser->SendMsg(this);
		}
		break;
	case	NAMEACT_CASTLE_BUILD:
		{
			CastleMgr()->BuildCastle(pUser, szName);
		}
		break;
	case	NAMEACT_QUERY_NOBILITY:
		{
			if(strlen(szName) == 0)
				return;
			int nQueryMode = atol(szName);
			MapGroup(PID)->GetDonationSortMgr()->SendNobility(pUser, m_pInfo->dwData, nQueryMode);
		}
		break;
	case	NAMEACT_QUERY_DONATION_MARKET:
		{
			MapGroup(PID)->GetDonationSortMgr()->SendDonationMarket(pUser);
		}
		break;
	case	NAMEACT_NOBILITY_ACTION:	{ pUser->ProcessNobilityAction(); }	break;
	case	NAMEACT_CHECKOUT_ALL_CARD:
		{
			pUser->CheckOutAllCard();
		}
		break;
	case	NAMEACT_USE_ITEM_WITH_TEXT:	{ pUser->UseItemWithText(m_pInfo->dwData, szName); }	break;
	case	NAMEACT_SYNWAR_NPC_BROOD:
		{
			MapGroup(PID)->GetSynWarMgr()->SendNpcBrood(pUser);
		}
		break;
	case	NAMEACT_GODTRANSLATE_FLYTO:
		{
			CUserPtr pTarget = UserManager()->GetUser(szName);
			if(!pTarget)
			{
				pUser->SendSysMsg("The target is offline!");
				return;
			}
			if(pTarget->GetID() == pUser->GetID())
				return;

			int	nMaxTimes = 0;
			int	nBattle = 0;
			int	nIndex = -1;
			if(!pUser->CanGodTranslate(&nMaxTimes, &nBattle, &nIndex))
				return;

			CGameMap* pMap = pTarget->GetMap();
			if(!pMap || (pMap->GetType() & 0x40000000) != 0)
			{
				pUser->SendSysMsg("Unable to perform a dimension teleport to the target's location!");
				return;
			}
			if((pUser->GetMap()->GetType() & 0x40000000) != 0)
				return;
			if(pUser->QueryStatus(157))
				return;
			if(pUser->QueryStatus(166))
				pUser->DetachStatus(166);

			MK_GODTRANSLATE_POS pos;
			pos.idMap	= pUser->GetMapID();
			pos.nPosX	= pUser->GetPosX();
			pos.nPosY	= pUser->GetPosY();
			pUser->SetGodTranslatePos(pos);
			if(pUser->FlyNearUser(pTarget) == FLYMAP_ERROR)
			{
				MK_GODTRANSLATE_POS posNone = { ID_NONE, 0, 0 };
				pUser->SetGodTranslatePos(posNone);
				return;
			}
			pUser->AttachStatus(166, 0, 180, 0, 0, 0, 0);
			pUser->UseGodTranslate(1);
			IF_OK(this->CreateHead(NAMEACT_GODTRANSLATE_FLYTO, 0))
				pUser->SendMsg(this);
			int nRelation	= ::GetRelation(pUser, pTarget);
			int nNobility	= pUser->GetNobilityRank();
			::DLogSave("god_trans", "user_id:%u max_times:%u battle:%u index:%d nobility:%u relation:%d",
					pUser->GetID(), nMaxTimes, nBattle, nIndex, nNobility, nRelation);
		}
		break;
	case	NAMEACT_GODTRANSLATE_FLYBACK:
		{
			if(!pUser->IsAlive())
				return;
			if((pUser->GetMap()->GetType() & 0x40000000) != 0)
				return;
			if(!pUser->QueryStatus(166))
				return;
			if(pUser->QueryStatus(157))
			{
				pUser->DetachStatus(166);
				return;
			}

			OBJID	idMap = ID_NONE;
			int		nPosX = 0;
			int		nPosY = 0;
			MK_GODTRANSLATE_POS* pPos = pUser->QueryGodTranslatePos();
			if(pPos)
			{
				idMap = pPos->idMap;	nPosX = pPos->nPosX;	nPosY = pPos->nPosY;
			}
			if(idMap == ID_NONE)
			{
				MK_DATAINTERIM_DATA* pData = DataInterim()->Get(pUser->GetID(), 1);
				if(!pData)
					return;
				idMap = pData->dwData0;	nPosX = pData->dwData1;	nPosY = pData->dwData2;
				DataInterim()->Del(pUser->GetID(), 1);
			}
			int nRet = pUser->FlyMap(idMap, nPosX, nPosY);
			if(nRet != FLYMAP_ERROR)
				pUser->DetachStatus(166);
			IF_OK(this->CreateHead(NAMEACT_GODTRANSLATE_FLYBACK, nRet))
				pUser->SendMsg(this);
		}
		break;
	case	NAMEACT_GODTRANSLATE_CANCEL:
		{
			if(pUser->QueryStatus(166))
				pUser->DetachStatus(166);
			MK_GODTRANSLATE_POS posNone = { ID_NONE, 0, 0 };
			pUser->SetGodTranslatePos(posNone);
		}
		break;
	case	NAMEACT_NEWTRAIN_USER_LIST:
		{
			NewTrainMgr()->SendUserList(pUser, m_pInfo->dwData);
		}
		break;
	case	NAMEACT_NEWTRAIN_RESET_POS:
		{
			NewTrainMgr()->ResetPos(pUser);
		}
		break;
	case	NAMEACT_NEWTRAIN_PASS_TO:
		{
			NewTrainMgr()->PassTo(pUser, m_pInfo->dwData);
		}
		break;
	case	NAMEACT_NEWTRAIN_PROC_TRAIN:
		{
			OBJID idNpc = 0;
			if(sscanf(szName, "%u", &idNpc) != 1)
				return;
			NewTrainMgr()->ProcTrain(pUser, m_pInfo->dwData, idNpc);
		}
		break;
	case	NAMEACT_NEWTRAIN_ENTER:
		{
			NewTrainMgr()->RequestEnter(pUser);
		}
		break;
	case	NAMEACT_NEWTRAIN_LEAVE:
		{
			NewTrainMgr()->Leave(pUser);
		}
		break;
	case	NAMEACT_NEWTRAIN_STOP_TRAIN:
		{
			NewTrainMgr()->StopTrain(pUser);
		}
		break;
	case	NAMEACT_NEWTRAIN_CANCEL_ENTER:
		{
			NewTrainMgr()->CancelEnter(pUser);
		}
		break;
	}
}

void CMsgName::ProcessChangeEudemonName()
{
	CUserPtr pUser = UserManager()->GetUser(this);
	if(!pUser)
		return;

	if (m_StrPacker.GetStrAmount()<1)
		return;

	CItem* pItem = pUser->GetItem(m_pInfo->idTarget);
	if (!pItem || !pItem->IsEudemon())
		return ;

	char szName[_MAX_NAMESIZE];
	if (!m_StrPacker.GetString(0, szName, _MAX_NAMESIZE))
		return;
	if (!StrChecker()->IsLegal(szName) || !NameStrCheck(szName))
	{
		m_pInfo->usType	= NAMEACT_CHANGE_EUDEMON_NAME_REFUSE;
		pUser->SendMsg(this);
		return;
	}

	pUser->SendSysMsg("Eudemon renamed. You gave the eudemon %s the new name %s.", pItem->GetStr(ITEMDATA_NAME), szName);
	pUser->SendMsg(this);
	pItem->SetStr(ITEMDATA_NAME, szName, _MAX_NAMESIZE, false);
	pItem->SendInfo(pUser);

	CSynAttr* pSynAttr = pUser->QuerySynAttr();
	if(pSynAttr)
	{
		CSynUserEudSortMgr* pSort = pSynAttr->QuerySynUserEudSortMgr();
		CEudemon* pEud = pUser->QueryEudemonByItemID(m_pInfo->idTarget);
		if(pSort && pEud)
			pSort->SetName(pEud->GetID(), szName);
	}
	pUser->QueryEudemonOfficial()->SetEudName(pItem->GetID(), szName);

	CEudemon* pEudemon = pUser->QueryEudemonByItemID(pItem->GetID());
	if (pEudemon && pEudemon->IsPart12())
	{
		CMsgEudemonInfo	msg;
		if (msg.Create(pEudemon, 0))
			pEudemon->BroadcastRoomMsg(&msg, true);
	}
}
