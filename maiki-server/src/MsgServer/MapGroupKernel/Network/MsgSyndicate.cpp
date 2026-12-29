#include "AllMsg.h"
#include "basefunc.h"
#include "MapGroup.h"
#include "SynManager.h"
#include "MsgSyndicate.h"
#include "UserManager.h"
#include "SynHireAndDismiss.h"
#include "LeaveWord.h"

CMsgSyndicate::CMsgSyndicate()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}

CMsgSyndicate::~CMsgSyndicate()
{
}
BOOL	CMsgSyndicate::Create(unsigned short usAction, OBJID idTarget, OBJID idFealty, LPCTSTR szName)
{
	if(usAction == ACTION_NONE)
	{
		ASSERT(!"CMsgSyndicate::Create()");
		return false;
	}

	this->Init();

	m_pInfo->usAction	=usAction;
	m_pInfo->idTarget	=idTarget;
	m_pInfo->idFealty	=idFealty;
	m_StrPacker.AddString(szName);
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	m_unMsgType	=_MSG_SYNDICATE;

	return true;
}
BOOL	CMsgSyndicate::Create(unsigned short usAction, OBJID idTarget, OBJID idFealty)
{
	if(usAction == ACTION_NONE)
	{
		ASSERT(!"CMsgSyndicate::Create()");
		return false;
	}

	this->Init();

	m_pInfo->usAction	=usAction;
	m_pInfo->idTarget	=idTarget;
	m_pInfo->idFealty	=idFealty;
	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_SYNDICATE;

	return true;
}
BOOL	CMsgSyndicate::Create(unsigned short usAction, OBJID idTarget, OBJID idFealty, UCHAR ucIndexCode, LPCTSTR szName)
{
	if(usAction == ACTION_NONE)
	{
		ASSERT(!"CMsgSyndicate::Create()");
		return false;
	}

	this->Init();

	m_pInfo->usAction	=usAction;
	m_pInfo->idTarget	=idTarget;
	m_pInfo->idFealty	=idFealty;
	m_pInfo->ucIndexCode	=ucIndexCode;
	m_StrPacker.AddString(szName);
	m_unMsgSize	=sizeof(MSG_Info)-1+m_StrPacker.GetSize();
	m_unMsgType	=_MSG_SYNDICATE;

	return true;
}
BOOL	CMsgSyndicate::Create		(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;

	if(_MSG_SYNDICATE != this->GetType())
		return false;

	return true;
}
extern IIntraMsg*	g_pMapGroupMsg;
void	CMsgSyndicate::Process		(void* pSocket)
{

	ASSERT(pSocket);
	if(!pSocket)
		return;

	CUserPtr pUser = UserManager()->GetUser(this);
	IF_NOT(pUser)
		return;
	OBJID idUser = pUser->GetID();
	IF_NOT(idUser != ID_NONE)
		return;

	if(!pUser->IsAlive())
	{
		pUser->SendSysMsg(STR_DIE);
		return ;
	}

	char szName[_MAX_NAMESIZE] = "";
	if (m_StrPacker.GetStrAmount() > 0)
		m_StrPacker.GetString(0, szName, _MAX_NAMESIZE);

	switch(m_pInfo->usAction)
	{
	case SYN_DEMISE:
		{
			if(!szName || strcmp(szName, "") == 0)
				return ;
			if(pUser->GetStatusMask() & 6)
			{
				CMsgTalk msg;
				IF_OK(msg.Create(_TXTATR_MESSAGEBOX, STR_PROTECTED_ACCOUNT_OPERATE_DISABLE))
					pUser->SendMsg(&msg);
				return ;
			}

			CUser* pTarget = UserManager()->GetUser(szName);
			if(!pTarget)
				return ;

			DEBUG_TRY
			pUser->QuerySynHireAndDismiss()->DemiseLeader(pTarget);
			DEBUG_CATCH("DemiseLeader")
		}
		break;
	case SYN_SET_ASSISTANT:
		{
			ASSERT(!"NOT SUPPORT.");
			return;
		}
		break;
	case SYN_SET_TEAMLEADER:
		{
			ASSERT(!"NOT SUPPORT.");
			return;
		}
		break;

	case SYNMEMBER_ASSIGN:
		{
			int nRank = pUser->GetSynRank();
			if(nRank!=RANK_LEADER || nRank!=RANK_SUBLEADER)
			{
				return;
			}
		}
		break;
	case	APPLY_JOIN:
		{
			if(m_pInfo->idTarget == ID_NONE || m_pInfo->idTarget == idUser)
				return;

			CUserPtr pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(!pTarget)
				return ;

			if(pUser->GetMap()->IsSynMap() || pTarget->GetMap()->IsSynMap())
				return ;

			OBJID	idSyn	= pUser->GetSynID();
			int		nRank	= pUser->GetSynRank();
			OBJID	idTargetSyn = pTarget->GetSynID();
			int		nTargetRank	= pTarget->GetSynRank();

			if(idSyn != ID_NONE || idTargetSyn == ID_NONE)
			{
				pUser->SendSysMsg("Please ask the /rank1000 or a /rank990 to join!");
				return;
			}

			CSyndicate* pTargetSyn = SynManager()->QuerySyndicate(idTargetSyn);
			if (!pTargetSyn)
				return;

			if(!pTargetSyn->CanDo(nTargetRank, nRank, 1))
				return;

			if (pTargetSyn->GetInt64(SYNDATA_MONEY) < SYN_MONEY_BASELINE)
			{
				pUser->SendSysMsg("Not enough /rank9999 fund. This function is closed.");
				return;
			}

			if(!pTarget->FetchApply(CUser::APPLY_INVITE_JOIN_SYN, idUser))
			{
				pUser->SetApply(CUser::APPLY_JOIN_SYN, m_pInfo->idTarget);
				IF_OK_(Create(APPLY_JOIN, idUser))
					pTarget->SendMsg(this);
				return;
			}

			pUser->QuerySynAttr()->JoinSyn(idTargetSyn, RANK_Normal, 0, false);
			pUser->SendSysMsg("Congratulations! You are now a member of the %s /rank9999.", pTargetSyn->GetStr(SYNDATA_NAME));

			MSGBUF	szMsg;
			sprintf(szMsg, "Extra! Extra! %s has joined the /rank9999.", pUser->GetName());
			pTargetSyn->BroadcastSubSynMsg(GetSocketID(), GetNpcID(), szMsg);
		}
		break;
	case	INVITE_JOIN:
		{
			if(m_pInfo->idTarget == ID_NONE || m_pInfo->idTarget == idUser)
				return;

			CUserPtr pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(!pTarget)
				return ;

			if(pUser->GetMap()->IsSynMap() || pTarget->GetMap()->IsSynMap())
				return ;

			OBJID	idSyn	= pUser->GetSynID();
			int		nRank	= pUser->GetSynRank();
			OBJID	idTargetSyn = pTarget->GetSynID();
			int		nTargetRank	= pTarget->GetSynRank();
			if(idSyn == ID_NONE || idTargetSyn != ID_NONE)
			{
				pUser->SendSysMsg(STR_JOIN_SYN_FAILED);
				return;
			}

			CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
			if (!pSyn)
				return;
			if(!pSyn->CanDo(nRank, nTargetRank, 1))
				return;
			if(pSyn->GetInt64(SYNDATA_MONEY) < SYN_MONEY_BASELINE)
			{
				pUser->SendSysMsg("Not enough /rank9999 fund. This function is closed.");
				return;
			}

			if(!pTarget->FetchApply(CUser::APPLY_JOIN_SYN, idUser))
			{
				pUser->SetApply(CUser::APPLY_INVITE_JOIN_SYN, m_pInfo->idTarget);
				IF_OK_(Create(INVITE_JOIN, idUser))
					pTarget->SendMsg(this);
				return;
			}

			pTarget->QuerySynAttr()->JoinSyn(idSyn, RANK_Normal, 0, false);
			pTarget->SendSysMsg("Congratulations! You are now a member of the %s /rank9999.", pSyn->GetMasterSyn()->GetStr(SYNDATA_NAME));

			MSGBUF	szMsg;
			sprintf(szMsg, "Extra! Extra! %s has joined the /rank9999.", pTarget->GetName());
			pSyn->BroadcastSubSynMsg(GetSocketID(), GetNpcID(), szMsg);
		}
		break;

	case	LEAVE_SYN:
		{
			OBJID idSyn = pUser->GetSynID();
			if(idSyn == ID_NONE)
				return;

			if(pUser->GetStatusMask() & 6)
			{
				CMsgTalk msg;
				IF_OK(msg.Create(_TXTATR_MESSAGEBOX, STR_PROTECTED_ACCOUNT_OPERATE_DISABLE))
					pUser->SendMsg(&msg);
				return ;
			}

			int	nRank = pUser->GetSynRank();
			if(nRank == RANK_Leader)
			{
				pUser->SendSysMsg("The /rank9999 is too large to disband. Please pass on the leadership instead.");
				return;
			}
			else
			{
				CONST int MINPROFFER_QUITSYN = 10;
				int nProfferTotal = pUser->QuerySynAttr()->GetProfferTotal();
				if (nRank > 100 && nProfferTotal < MINPROFFER_QUITSYN)
				{
					pUser->SendSysMsg("Your /rank9999 contribution is less than %d. You are not allowed to quit the /rank9999!", MINPROFFER_QUITSYN);
					return;
				}
			}

			CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
			OBJID idAssistantLeader = ID_NONE;
			if (pSyn)
			{
				SYNMEMBER_INFO* pLeaderInfo = pSyn->FindMemberByAssistant(pUser->GetID());
				if (pLeaderInfo)
					idAssistantLeader = pLeaderInfo->idUser;
			}
			pUser->QuerySynAttr()->LeaveSyn(false, true, true, false);
			if (pSyn)
			{
				char szMsg[256];
				sprintf(szMsg, "%s has quit the /rank9999!", pUser->GetName());

				CMsgTalk	msg;
				IF_OK (msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, 0xFFFFFF, _TXTATR_SYNDICATE))
					pSyn->BroadcastSynMsg(&msg);
			}
			if (idAssistantLeader != ID_NONE)
			{
				CUser* pLeader = UserManager()->GetUser(idAssistantLeader);
				if (pLeader)
				{
					CMsgSyndicate msgDismissSucc;
					IF_OK(msgDismissSucc.Create(SYN_DISMISS_SUCC, pUser->GetID(),idAssistantLeader))
						pLeader->SendMsg(&msgDismissSucc);
				}
			}
		}
		break;
	case KICKOUT_MEMBER_NOAGREE:
		{
			char	szSQL[1024];
			sprintf(szSQL, "SELECT * FROM %s WHERE words LIKE 'ApplyDismiss'", _TBL_LEAVEWORD);
			IRecordset *pRes = Database()->CreateNewRecordset(szSQL);
			if(pRes)
			{
				for(int i = 0; i < pRes->RecordCount(); i++)
				{
					char	szRecvUser[_MAX_NAMESIZE];
					SafeCopy(szRecvUser, pRes->GetStr(LEAVEWORDDATA_USER), _MAX_NAMESIZE);

					CUserPtr pUser = g_UserManager.GetUser(szRecvUser);
					if(pUser && !pUser->IsMoreLeaveWord())
					{
						char	szTime[_MAX_NAMESIZE];
						char	szWords[_MAX_WORDSSIZE];
						SafeCopy(szTime, pRes->GetStr(LEAVEWORDDATA_TIME), _MAX_NAMESIZE);
						SafeCopy(szWords, pRes->GetStr(LEAVEWORDDATA_WORDS), _MAX_WORDSSIZE);
						char szBuffer[255]="";
						OBJID idSyn;
						char  szNameDismissed[16];
						char  szLeaderName[16];

						if(4!=sscanf(szWords,"%s %d %s %s",szBuffer,&idSyn,szLeaderName,szNameDismissed))
							continue;
						if(strcmp(szBuffer,"ApplyDismiss")==0 && idSyn>0 )
						{
							CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
							CHECK(pSyn);
							DWORD dwMainSynID = pSyn->GetMasterSynID();

							char szCurLeaderName[16];
							sprintf(szCurLeaderName,"%s",pSyn->GetStr(SYNDATA_LEADERNAME));

							if(strcmp(szNameDismissed,szName)==0)
							{
								OBJID	idMsg = pRes->GetInt(LEAVEWORDDATA_ID);
								sprintf(szSQL, "DELETE FROM %s WHERE id=%u LIMIT 1", _TBL_LEAVEWORD, idMsg);
								g_db.ExecuteSQL(szSQL);
								break;
							}
						}
					}
				}
				pRes->MoveNext();
			}
			pRes->Release();

		}
		break;

	case KICKOUT_MEMBER_INFO_QUERY:
		{
			if(pUser->GetSynRank() != RANK_Leader)
				return;

			char	szSQL[1024];
			sprintf(szSQL, "SELECT * FROM %s WHERE words LIKE 'ApplyDismiss'", _TBL_LEAVEWORD);
			IRecordset *pRes = Database()->CreateNewRecordset(szSQL);
			if(pRes)
			{
				for(int i = 0; i < pRes->RecordCount(); i++)
				{
					char	szRecvUser[_MAX_NAMESIZE];
					SafeCopy(szRecvUser, pRes->GetStr(LEAVEWORDDATA_USER), _MAX_NAMESIZE);

					CUserPtr pUser = g_UserManager.GetUser(szRecvUser);
					if(pUser && !pUser->IsMoreLeaveWord())
					{
						char	szTime[_MAX_NAMESIZE];
						char	szWords[_MAX_WORDSSIZE];
						SafeCopy(szTime, pRes->GetStr(LEAVEWORDDATA_TIME), _MAX_NAMESIZE);
						SafeCopy(szWords, pRes->GetStr(LEAVEWORDDATA_WORDS), _MAX_WORDSSIZE);

						char szBuffer[255]="";
						OBJID idSyn;
						char  szNameDismissed[16];
						char  szLeaderName[16];

						if(4!=sscanf(szWords,"%s %d %s %s",szBuffer,&idSyn,szLeaderName,szNameDismissed))
							continue;

						if(strcmp(szBuffer,"ApplyDismiss")==0 && idSyn>0 )
						{
							time_t	tDelta = time(NULL);
							tDelta -= 7 * 86400;
							char	szDelta[_MAX_NAMESIZE];

							tm*	pTm		= localtime(&tDelta);
							if(pTm)
							{
								sprintf(szDelta, "%04d%02d%02d%02d%02d%02d",
									pTm->tm_year+1900, pTm->tm_mon+1, pTm->tm_mday, pTm->tm_hour, pTm->tm_min, pTm->tm_sec);
							}

							if(strcmp(szTime,szDelta) < 0)
							{
								CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
								if(pSyn && pSyn->GetInt64(SYNDATA_MONEY) < SYN_MONEY_BASELINE)
								{
									pUser->SendSysMsg("Not enough /rank9999 fund. This function is closed.");
									return;
								}
								pUser->QuerySynAttr()->KickoutMember(szNameDismissed);

								MSGBUF	szMsg;
								sprintf(szMsg, "%s was expelled from the %s /rank9999.", szNameDismissed, pSyn->GetMasterSyn()->GetStr(SYNDATA_NAME));
								if(pSyn)
									pSyn->BroadcastSubSynMsg(pUser->GetSocketID(), 0, szMsg);

								OBJID	idMsg = pRes->GetInt(LEAVEWORDDATA_ID);
								sprintf(szSQL, "DELETE FROM %s WHERE id=%u LIMIT 1", _TBL_LEAVEWORD, idMsg);
								g_db.ExecuteSQL(szSQL);
							}
							else
							{

								CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
								DWORD dwMainSynID = pSyn->GetMasterSynID();

								char szCurLeaderName[16];
								sprintf(szCurLeaderName,"%s",pSyn->GetStr(SYNDATA_LEADERNAME));

								if(strcmp(szCurLeaderName,szLeaderName)==0)
								{
								}
								else
								{
									OBJID	idMsg = pRes->GetInt(LEAVEWORDDATA_ID);
									sprintf(szSQL, "DELETE FROM %s WHERE id=%u LIMIT 1", _TBL_LEAVEWORD, idMsg);
									g_db.ExecuteSQL(szSQL);
								}
							}
						}
					}
					pRes->MoveNext();
				}
				pRes->Release();
			}
		}
		break;
	case KICKOUT_MEMBER_AGREE:

		{
			OBJID idSyn = pUser->GetSynID();
			int nRank = pUser->GetSynRank();

			if(idSyn == ID_NONE || nRank != RANK_Leader )
			{
				pUser->SendSysMsg(STR_NOT_AUTHORIZED);
				return;
			}

			CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);

			if(pSyn && pSyn->GetInt64(SYNDATA_MONEY) < SYN_MONEY_BASELINE)
			{
				pUser->SendSysMsg("Not enough /rank9999 fund. This function is closed.");
				return;
			}

			pUser->QuerySynAttr()->KickoutMember(szName);

			MSGBUF	szMsg;
			sprintf(szMsg, "%s was expelled from the %s /rank9999.", LPCTSTR(szName), pSyn->GetMasterSyn()->GetStr(SYNDATA_NAME));
			IF_OK(pSyn)
				pSyn->BroadcastSubSynMsg(GetSocketID(), GetNpcID(), szMsg);

			char	szSQL[1024];
			sprintf(szSQL, "SELECT * FROM %s WHERE words LIKE 'ApplyDismiss'", _TBL_LEAVEWORD);
			IRecordset *pRes = Database()->CreateNewRecordset(szSQL);
			if(pRes)
			{
				for(int i = 0; i < pRes->RecordCount(); i++)
				{
					char	szRecvUser[_MAX_NAMESIZE];
					SafeCopy(szRecvUser, pRes->GetStr(LEAVEWORDDATA_USER), _MAX_NAMESIZE);

					CUserPtr pUser = g_UserManager.GetUser(szRecvUser);
					if(pUser && !pUser->IsMoreLeaveWord())
					{
						char	szTime[_MAX_NAMESIZE];
						char	szWords[_MAX_WORDSSIZE];
						SafeCopy(szTime, pRes->GetStr(LEAVEWORDDATA_TIME), _MAX_NAMESIZE);
						SafeCopy(szWords, pRes->GetStr(LEAVEWORDDATA_WORDS), _MAX_WORDSSIZE);
						char szBuffer[255]="";
						OBJID idSyn;
						char  szNameDismissed[16];
						char  szLeaderName[16];

						if(4!=sscanf(szWords,"%s %d %s %s",szBuffer,&idSyn,szLeaderName,szNameDismissed))
							continue;
						if(strcmp(szBuffer,"ApplyDismiss")==0 && idSyn>0 )
						{
							CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
							CHECK(pSyn);
							DWORD dwMainSynID = pSyn->GetMasterSynID();

							char szCurLeaderName[16];
							sprintf(szCurLeaderName,"%s",pSyn->GetStr(SYNDATA_LEADERNAME));

							if(strcmp(szNameDismissed,szName)==0)
							{
								OBJID	idMsg = pRes->GetInt(LEAVEWORDDATA_ID);
								sprintf(szSQL, "DELETE FROM %s WHERE id=%u LIMIT 1", _TBL_LEAVEWORD, idMsg);
								g_db.ExecuteSQL(szSQL);
								break;
							}
						}
					}
				}
				pRes->MoveNext();
			}
			pRes->Release();
		}
		break;

	case	KICKOUT_MEMBER:
		{
			if(pUser->GetStatusMask() & 6)
			{
				CMsgTalk msg;
				IF_OK(msg.Create(_TXTATR_MESSAGEBOX, STR_PROTECTED_ACCOUNT_OPERATE_DISABLE))
					pUser->SendMsg(&msg);
				return ;
			}

			OBJID idSyn = pUser->GetSynID();
			int nRank = pUser->GetSynRank();
			if(idSyn == ID_NONE)
			{
				pUser->SendSysMsg(STR_NOT_AUTHORIZED);
				return;
			}
			CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
			CHECK(pSyn);

			SYNMEMBER_INFO* pMember = pSyn->QueryMemberSet()->GetByName(szName);
			if(!pMember)
				return;
			if(!pSyn->CanDo(nRank, pMember->nRank, 2))
			{
				pUser->SendSysMsg(STR_NOT_AUTHORIZED);
				return;
			}

			if(pSyn->GetInt64(SYNDATA_MONEY) < SYN_MONEY_BASELINE)
			{
				pUser->SendSysMsg("Not enough /rank9999 fund. This function is closed.");
				return;
			}

			OBJID idAssistantLeader = ID_NONE;
			OBJID idAssistant = ID_NONE;
			pMember = pSyn->QueryMemberSet()->GetByName(szName);
			if(pMember)
			{
				idAssistant = pMember->idUser;
				SYNMEMBER_INFO* pLeaderInfo = pSyn->FindMemberByAssistant(idAssistant);
				if(pLeaderInfo)
					idAssistantLeader = pLeaderInfo->idUser;
			}

			CUser* pTargetUser = UserManager()->GetUser(szName);
			if (pTargetUser)
			{
				pTargetUser->SendSysMsg("%s was expelled from the %s /rank9999.", pTargetUser->GetName(), pSyn->GetMasterSyn()->GetStr(SYNDATA_NAME));
				if (pTargetUser->GetSynID() == idSyn)
				{
					CSyndicate* pTargetSyn = SynManager()->QuerySyndicate(idSyn);
					if(pTargetSyn && !pTargetSyn->CanKickout(pTargetUser->QuerySynAttr()->GetInt(SYNATTRDATA_MEMBERLEVEL)))
						return;
					pTargetUser->QuerySynAttr()->LeaveSyn(false, true, true, false);
					CMsgSyndicate MsgSyn;
					IF_OK(MsgSyn.Create(KICKOUT_MEMBER,pTargetUser->GetID()))
						pUser->SendMsg(&MsgSyn);
				}
			}
			else
			{
				pUser->QuerySynAttr()->KickoutMember(szName);
			}

			MSGBUF	szMsg;

			sprintf(szMsg, "%s was expelled from the %s /rank9999.", szName, pSyn->GetMasterSyn()->GetStr(SYNDATA_NAME));
			pSyn->BroadcastSubSynMsg(GetSocketID(), GetNpcID(), szMsg);
			if(idAssistantLeader != ID_NONE && idAssistant != ID_NONE)
			{
				CUser* pLeader = UserManager()->GetUser(idAssistantLeader);
				if(pLeader)
				{
					CMsgSyndicate msgDismissSucc;
					IF_OK(msgDismissSucc.Create(SYN_DISMISS_SUCC, idAssistant,idAssistantLeader))
						pLeader->SendMsg(&msgDismissSucc);
				}
			}
		}
		break;
	case	QUERY_SYN_NAME:
		{
			OBJID idSyn	= m_pInfo->idTarget;
			if(idSyn == ID_NONE)		return;
			CSynPtr pSyn = SynManager()->QuerySyndicate(idSyn);
			if(!pSyn)
			{
				return;
			}
			CSynPtr pMasterSyn = pSyn->GetMasterSyn();
			CHECK(pMasterSyn);

			CMsgName	msg;
			IF_OK(msg.Create(NAMEACT_SYNDICATE, pMasterSyn->GetStr(SYNDATA_NAME), idSyn))
			{
				if(pSyn->GetID() != pMasterSyn->GetID())
				{
					ASSERT(msg.AppendStr(pSyn->GetStr(SYNDATA_NAME)));
				}
				pUser->SendMsg(&msg);
			}
		}
		break;
	case	DONATE_MONEY:
		{
			if(pUser->GetSynID() == ID_NONE)
				return ;

			int nMoney = m_pInfo->idTarget;

			if(pUser->QuerySynAttr())
				pUser->QuerySynAttr()->DonateMoney(nMoney);
		}
		break;
	case	SYN_DONATE_EMONEY:
		{
			if(pUser->GetSynID() == ID_NONE)
				return ;

			DWORD dwEMoney = m_pInfo->dwData;
			if(dwEMoney >= 0x7FFFFFFF)
				dwEMoney = 0x7FFFFFFF;

			if(pUser->QuerySynAttr())
				pUser->QuerySynAttr()->DonateEMoney(dwEMoney);
		}
		break;
	case	QUERY_SYNATTR:
		{
			pUser->QuerySynAttr()->SendInfoToClient(false);
		}
		break;
	case	SYN_APPLY_ALLY:
		{
			if(m_pInfo->idTarget == ID_NONE || m_pInfo->idTarget == idUser)
				return;

			CUserPtr pTargetUser = UserManager()->GetUser(m_pInfo->idTarget);
			if(!pTargetUser)
				return;
			OBJID	idSyn	= pUser->GetSynID();
			int		nRank	= pUser->GetSynRankShow();
			OBJID	idTargetSyn = pTargetUser->GetSynID();
			int		nTargetRank	= pTargetUser->GetSynRankShow();
			if(idSyn == ID_NONE || nRank != RANK_Leader
				|| idTargetSyn == ID_NONE || nTargetRank != nRank)
			{
				pUser->SendSysMsg("Both sides must be the /rank1000 of a /rank9999!");
				return;
			}
  			CSyndicate* pSyn = pUser->GetSyndicate();
			CHECK(pSyn);
			CSyndicate* pTargetSyn = pTargetUser->GetSyndicate();
			CHECK(pTargetSyn);

			int nIdx = -1;
			for(int i = 0; i < MAX_SYNALLYSIZE; i++)
			{
				OBJID idTarget = pSyn->GetInt((SYNDATA)(SYNDATA_ALLY0+i));
				if(idTarget == ID_NONE || SynManager()->QuerySyndicate(idTarget) == NULL || idTarget == pTargetSyn->GetID())
					nIdx = i;
			}
			if(nIdx == -1)
			{
				pUser->SendSysMsg(STR_ALLY_FULL);
				return ;
			}
			int nIdx2 = -1;
			for(int i = 0; i < MAX_SYNALLYSIZE; i++)
			{
				OBJID idTarget = pTargetSyn->GetInt((SYNDATA)(SYNDATA_ALLY0+i));
				if(idTarget == ID_NONE || SynManager()->QuerySyndicate(idTarget) == NULL || idTarget == pSyn->GetID())
					nIdx2 = i;
			}
			if(nIdx2 == -1)
			{
				pUser->SendSysMsg(STR_HIS_ALLY_FULL);
				return ;
			}

			if(pSyn->IsFriendly(pTargetSyn->GetID(), true))
			{
				pUser->SendSysMsg("Error! The target /rank9999 is already an ally of your /rank9999.");
				return ;
			}
			if(pSyn->IsHostile(pTargetSyn->GetID(), true) || pTargetSyn->IsHostile(pSyn->GetID(), true))
			{
				pUser->SendSysMsg("Error! The target /rank9999 is already hostile to your /rank9999.");
				return ;
			}
			if(!pTargetUser->FetchApply(CUser::APPLY_ALLY_SYN, idUser))
			{
				pUser->SetApply(CUser::APPLY_ALLY_SYN, m_pInfo->idTarget);
				IF_OK_(Create(SYN_APPLY_ALLY, idUser))
					pTargetUser->SendMsg(this);
				return;
			}

			pSyn->SetData((SYNDATA)(SYNDATA_ALLY0+nIdx), pTargetSyn->GetID(), true);
			pTargetSyn->SetData((SYNDATA)(SYNDATA_ALLY0+nIdx2), pSyn->GetID(), true);

			MSGBUF szMsg;
			sprintf(szMsg, "The %s /rank9999 has become a brother /rank9999 of our /rank9999. From now on we live in peace, sharing the world of Eudemons.", pTargetSyn->GetStr(SYNDATA_NAME));
			pSyn->BroadcastSynTalk(szMsg, NULL, _TXTATR_SYNDICATE);
			sprintf(szMsg, "The %s /rank9999 has become a brother /rank9999 of our /rank9999. From now on we live in peace, sharing the world of Eudemons.", pSyn->GetStr(SYNDATA_NAME));
			pTargetSyn->BroadcastSynTalk(szMsg, NULL, _TXTATR_SYNDICATE);
			pUser->SendSysMsg("Allied /rank9999 request accepted. The %s /rank9999 and your /rank9999 have made a pact to live in peace.", pTargetSyn->GetStr(SYNDATA_NAME));
			pTargetUser->SendSysMsg("Allied /rank9999 relationship established. The %s /rank9999 and your /rank9999 have made a pact to live in peace.", pSyn->GetStr(SYNDATA_NAME));
			{
				CMsgSyndicate	msg;
				IF_OK(msg.Create(SET_ALLY, pTargetSyn->GetID()))
					MapGroup(PID)->QueryIntraMsg()->SendNpcMsg(pSyn->GetID(), &msg);
			}
		}
		break;
	case _REFUSE_ALLY:
		{
			if(m_pInfo->idTarget == ID_NONE || m_pInfo->idTarget == idUser)
				return;

			CUserPtr pTargetUser = UserManager()->GetUser(m_pInfo->idTarget);
			if(!pTargetUser)
				return;

			if(!pTargetUser->FetchApply(CUser::APPLY_ALLY_SYN, idUser))
				return;

			CSyndicate* pSyn = pUser->GetSyndicate();
			CSyndicate* pTargetSyn = pTargetUser->GetSyndicate();
			if(!pSyn || !pTargetSyn)
				return;

			pTargetUser->SendSysMsg("The %s /rank9999 refused to ally with your /rank9999.", pSyn->GetStr(SYNDATA_NAME));
			pUser->SendSysMsg("You refused the alliance request of the %s /rank9999.", pTargetSyn->GetStr(SYNDATA_NAME));
		}
		break;
	case _CLEAR_ALLY:
		{
			OBJID idSyn = pUser->QuerySynAttr()->GetSynID();
			int	nRankShow	= pUser->QuerySynAttr()->GetSynRankShow();
			if(idSyn == ID_NONE || nRankShow != RANK_Leader)
				return ;
			CSynPtr pSyn = SynManager()->QuerySyndicate(idSyn);
			CHECK(pSyn);

			CSyndicate* pTargetSyn = SynManager()->QuerySynByName(szName);
			if (!pTargetSyn)
				return ;

			pSyn->ClearAllySyn(pTargetSyn);
			pUser->SendSysMsg("You ended the alliance with the %s /rank9999. Relations are now neutral.", szName);

			MSGBUF szMsg;
			sprintf(szMsg, "The %s /rank9999 and our /rank9999 ended their alliance. Relations are now neutral.", szName);
			pSyn->BroadcastSynTalk(szMsg, NULL, _TXTATR_SYNDICATE);

			sprintf(szMsg, "The %s /rank9999 and our /rank9999 ended their alliance. Relations are now neutral.", pSyn->GetStr(SYNDATA_NAME));
			pTargetSyn->BroadcastSynTalk(szMsg, NULL, _TXTATR_SYNDICATE);
		}
		break;
	case _SET_ANTAGONIZE:
		{
			OBJID idSyn = pUser->QuerySynAttr()->GetSynID();
			int nRankShow = pUser->QuerySynAttr()->GetSynRankShow();
			if (idSyn == ID_NONE || nRankShow != RANK_Leader)
				return ;
			CSynPtr pSyn = SynManager()->QuerySyndicate(idSyn);
			CHECK(pSyn);

			CSyndicate* pTargetSyn = SynManager()->QuerySynByName(szName);
			if (!pTargetSyn)
			{
				pUser->SendSysMsg("The /rank9999 you entered does not exist.");
				return;
			}

			if(pSyn->IsFriendly(pTargetSyn->GetID(), true))
			{
				pUser->SendSysMsg("Error! The target /rank9999 is already an ally of your /rank9999.");
				return ;
			}
			if(pSyn->IsHostile(pTargetSyn->GetID(), true))
			{
				pUser->SendSysMsg("Error! The target /rank9999 is already hostile to your /rank9999.");
				return ;
			}
			if(pTargetSyn->GetID() == idSyn)
				return ;
			for(int i = 0; i < MAX_SYNENEMYSIZE; i++)
			{
				OBJID idTarget = pSyn->GetInt((SYNDATA)(SYNDATA_ENEMY0+i));
				if(idTarget == ID_NONE || SynManager()->QuerySyndicate(idTarget) == NULL)
				{
					pSyn->SetData((SYNDATA)(SYNDATA_ENEMY0+i), pTargetSyn->GetID(), true);

					pUser->SendSysMsg("Hostility declared. From now on the %s /rank9999 and your /rank9999 are enemies.", pTargetSyn->GetStr(SYNDATA_NAME));
					MSGBUF szMsg;
					sprintf(szMsg, "Relations between the %s /rank9999 and our /rank9999 have turned hostile.", pTargetSyn->GetStr(SYNDATA_NAME));
					pSyn->BroadcastSynTalk(szMsg, NULL, _TXTATR_SYNDICATE);
					sprintf(szMsg, "Relations between the %s /rank9999 and our /rank9999 have turned hostile.", pSyn->GetStr(SYNDATA_NAME));
					pTargetSyn->BroadcastSynTalk(szMsg, NULL, _TXTATR_SYNDICATE);

					break;
				}
			}
			CMsgSyndicate	msg;
			IF_OK(msg.Create(SET_ANTAGONIZE, pTargetSyn->GetID()))
				g_pMapGroupMsg->SendNpcMsg(pSyn->GetID(), &msg);
		}
		break;
	case _CLEAR_ANTAGONIZE:
		{
			OBJID idSyn = pUser->QuerySynAttr()->GetSynID();
			int nRankShow = pUser->QuerySynAttr()->GetSynRankShow();
			if (idSyn == ID_NONE || nRankShow != RANK_Leader)
				return ;
			CSynPtr pSyn = SynManager()->QuerySyndicate(idSyn);
			CHECK(pSyn);

			CSyndicate* pTargetSyn = SynManager()->QuerySynByName(szName);
			if (!pTargetSyn)
				return;

			pSyn->ClearEnemySyn(pTargetSyn);

			pUser->SendSysMsg("You ended the hostility with the %s /rank9999. Relations are now neutral.", pTargetSyn->GetStr(SYNDATA_NAME));

			MSGBUF szMsg;
			sprintf(szMsg, "The %s /rank9999 and our /rank9999 ended their hostility. Relations are now neutral.", pSyn->GetStr(SYNDATA_NAME));
			pTargetSyn->BroadcastSynTalk(szMsg, NULL, _TXTATR_SYNDICATE);
			sprintf(szMsg, "The %s /rank9999 and our /rank9999 ended their hostility. Relations are now neutral.", pTargetSyn->GetStr(SYNDATA_NAME));
			pSyn->BroadcastSynTalk(szMsg, NULL, _TXTATR_SYNDICATE);
		}
		break;
	case	SYN_HIRE:
		{
			if(!m_pInfo->idTarget)
				return;
			CUserPtr pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(!pTarget)
				return;
			pUser->QuerySynHireAndDismiss()->Hire(pTarget, m_pInfo->idFealty);
		}
		break;
	case	SYN_RENEWALOFDESIGNATED:
		{
			if(!m_pInfo->idTarget)
				return;
			pUser->QuerySynHireAndDismiss()->Renew(m_pInfo->idTarget);
		}
		break;
	case	SYN_HIRE_REFUSE:
		{
			if(!m_pInfo->idTarget)
				return;
			CUserPtr pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(!pTarget)
				return;
			pUser->QuerySynHireAndDismiss()->RefuseHire(pTarget);
		}
		break;
	case	SYN_HIRE_ACCEPT:
		{
			if(!m_pInfo->idTarget)
				return;
			CUserPtr pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(!pTarget)
				return;
			pUser->QuerySynHireAndDismiss()->AcceptHire(pTarget);
		}
		break;
	case	SYN_DISMISS:
		{
			if(!szName)
				return;
			pUser->QuerySynHireAndDismiss()->Dismiss(szName);
		}
		break;
	case	SYN_RESIGN_ASSISTANT:
		{
			if(!szName)
				return;
			pUser->QuerySynHireAndDismiss()->ResignAssistant();
		}
		break;
	case	SYN_HIRE_HENCHMAN:
		{
			if(!m_pInfo->idTarget)
				return;
			CUserPtr pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(!pTarget)
				return;
			pUser->QuerySynHireAndDismiss()->HireHenchman(pTarget, m_pInfo->idFealty);
		}
		break;
	case	SYN_HIRE_HENCHMAN_ACCEPT:
		{
			if(!m_pInfo->idTarget)
				return;
			CUserPtr pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(!pTarget)
				return;
			pUser->QuerySynHireAndDismiss()->AcceptHenchman(pTarget);
		}
		break;
	case	SYN_HIRE_HENCHMAN_REFUSE:
		{
			if(!m_pInfo->idTarget)
				return;
			CUserPtr pTarget = UserManager()->GetUser(m_pInfo->idTarget);
			if(!pTarget)
				return;
			pUser->QuerySynHireAndDismiss()->RefuseHenchman(pTarget);
		}
		break;
	case	SYN_HIRE_HENCHMAN_DISMISS:
		{
			if(!m_pInfo->idTarget)
				return;
			pUser->QuerySynHireAndDismiss()->DismissHenchman(m_pInfo->idTarget);
		}
		break;
	case	SYN_HIRE_HENCHMAN_REQDISMISS:
		pUser->QuerySynHireAndDismiss()->ResignHenchman();
		break;
	case	SYN_HIRE_SUCC:
	case	SYN_DISMISS_SUCC:
		break;
	default:
		LOGERROR("MsgSyndicate action:%u.", m_pInfo->usAction);
		return;
	}
}
