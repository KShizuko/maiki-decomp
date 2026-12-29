#include "MessagePort.h"
#pragma warning(disable:4786)
#include "AllMsg.h"
#include "MapGroup.h"
#pragma warning(disable:4786)
#include <algorithm>
#include "netmsg.h"
#include "protocol.h"
#include "PoliceWanted.h"
#include "Agent.h"
#include "UserManager.h"
#include "RoleManager.h"
#include "MapManager.h"
#include "GameMap.h"
#include "GameAction.h"
#include "GameConfig.h"
#include "UserStatusSave.h"
#include "ClusterMsg.h"
#include "TeamSearch.h"
#include "CastleMgr.h"
#include "MagicFieldMgr.h"
#include "CounterMgr.h"
#include "ContactPerson.h"
#include "Eudemon.h"

MYHEAP_IMPLEMENTATION(CUserManager,s_heap)

bool CUserManager::Create()
{
	m_pTeamSet		= CTeamSet::CreateNew(false);
	m_idLastTeam	= m_idProcess;
	m_pUserStatusSave	= CUserStatusSave::CreateNew();
	return true;
}

void CUserManager::Release()
{
	LogoutAllUser();
	if(m_pTeamSet)
		m_pTeamSet->Release();
	if(m_pUserStatusSave)
		m_pUserStatusSave->Release();
	delete this;
}

void CUserManager::OnTimer(time_t tCurr)
{
	m_pUserStatusSave->OnTimer(tCurr);

	DWORD	dwTime	= ::TimeGet(TIME_MINUTE);
	int		nDay	= (dwTime % 1000000) / 10000;	int		nHour	= (dwTime % 10000) / 100;	int		nMinute	= dwTime % 100;
	if(nHour == 0 && nMinute == 0 && m_nLastZeroDay != nDay)
	{
		m_nLastZeroDay	= nDay;
		CMsgName	msgZero;
		IF_OK(msgZero.CreateHead(NAMEACT_ZERO_BROADCAST, 0))
			this->BroadcastMsg(&msgZero, NULL);
	}
}

CUser* CUserManager::CreateUser(SOCKET_ID idSocket, OBJID idUser, void* pInfo)
{
	if(idSocket == SOCKET_NONE || idUser == ID_NONE)
	{
		ASSERT(!"CUserManager::LoginUser");
		return NULL;
	}

	if(idSocket < m_setUser.size() && m_setUser[idSocket])
	{
		ASSERT(!"CUserManager::LoginUser 重复SOCKET_ID");
		DEBUG_TRY
		LogoutUser(idSocket, 1, "CUserManager::LoginUser repeated SOCKET_ID", true);
		DEBUG_CATCH("LogoutUser(idSocket)")
		m_setUser[idSocket]	= NULL;
	}

	CUserPtr pOldUser = GetUser(idUser);
	if(pOldUser)
	{
		SOCKET_ID idOldSocket = pOldUser->GetSocketID();

		DEBUG_TRY
		LOGMSG("DEBUG: kicked out the repeated login USER_ID[%u], SOCKET_ID[%d]", idUser, idOldSocket);
		KickOutSocket(idOldSocket, "repeated login");
		DEBUG_CATCH("LogoutUser(id)")
		return NULL;
	}

	CUser* pUser = CUser::CreateNew();
	if(!pUser)
		return NULL;

	if(!pUser->Create(m_idProcess, idSocket, idUser, (MK_USER_LOGIN_INFO*)pInfo))
	{
		pUser->ReleaseByOwner();
		LOGWARNING("Player login failed idSocket[%d]. Reason: player data error", idSocket);
		MapGroup(PID)->QueryIntraMsg()->CloseSocket(idSocket, 1, "pUser->Create player data error");
		return NULL;
	}

	if(pUser->IsGM() && !ConfigSet()->IsAllowedIP(((ST_DB_LOGINUSER*)pInfo)->dwData14))
	{
		pUser->ReleaseByOwner();
		LOGWARNING("Player login failed idSocket[%d]. The GM account is limited by IP", idSocket);
		MapGroup(PID)->QueryIntraMsg()->CloseSocket(idSocket, 1, "The GM account is limited by IP");
		return NULL;
	}

	::MyLogSave("syslog/track_login", "1 UserManager::CreateUser User:%s idSocket:%u idAccount:%u", pUser->GetName(), pUser->GetSocketID(), pUser->GetAccountID());
	return pUser;
}

CAgent* CUserManager::CreateAgent(OBJID idAgent)
{
	if(idAgent == ID_NONE)
	{
		ASSERT(!"CUserManager::LoginAgent");
		return NULL;
	}

	CAgent* pAgent = CAgent::CreateNew();
	if(!pAgent)
		return NULL;

	if(!pAgent->Create(m_idProcess, idAgent))
	{
		pAgent->ReleaseByOwner();
		return NULL;
	}

	return pAgent;
}

bool CUserManager::LoginUser(SOCKET_ID idSocket, CUser* pUser)
{
	CHECKF(pUser);

	if(idSocket >= m_setUser.size())
		m_setUser.resize(idSocket + 1, NULL);

	m_setUser[idSocket]	= pUser;
	RoleManager()->QuerySet()->AddObj(pUser->QueryRole());
	this->AddUserName(pUser->GetName(), pUser->GetID());

	CMsgUserInfo	msg;
	if(msg.Create(pUser))
		MapGroup(PID)->QueryIntraMsg()->SendClientMsg(idSocket, &msg);

	{
		CMsgUserAttrib	msg;
		if(msg.Create(pUser->GetID(), pUser->GetEffect(NULL))
				&& msg.Append(_USERATTRIB_MAXLIFEPERCENT, (I64)pUser->GetMaxLifePercent())
				&& msg.Append(_USERATTRIB_MAXMANA, (I64)pUser->GetMaxMana()))
			MapGroup(PID)->QueryIntraMsg()->SendClientMsg(idSocket, &msg);
	}

	if (pUser->GetPk() >= PKVALUE_BADGUY)
	{
		if (MAP_PRISON != pUser->GetRecordMapID())
			PoliceWanted().AddWanted(pUser);
	}

	if (pUser->IsMarried())
	{
		CUser* pMate = UserManager()->GetUser(pUser->GetMate());
		if (pMate)
		{
			const char* pszMsg = MALE_MATE_LOGIN;
			if (pMate->GetSex() == SEX_MAN)
				pszMsg = FEMALE_MATE_LOGIN;

			pMate->SendSysMsg(_TXTATR_NORMAL, pszMsg);
			pMate->m_idPart102	= pUser->GetID();
			pUser->m_idPart102	= pMate->GetID();
		}
	}

	DWORD dwUserAmount = this->GetUserAmount();
	if (dwUserAmount >= m_dwMaxUser)
	{
		m_dwMaxUser = dwUserAmount;
	}

	const int ACTION_LOGINPROMPT = 1000000;
	GameAction()->ProcessAction(ACTION_LOGINPROMPT, pUser);
	const int ACTION_LOGINPROMPT2 = 1000160;
	GameAction()->ProcessAction(ACTION_LOGINPROMPT2, pUser);

	if (pUser->IsGM())
		m_setGm.push_back(pUser->GetID());

	if(m_pUserStatusSave)
		m_pUserStatusSave->OnLogin(pUser);
	pUser->OnLogin();

	::MyLogSave("syslog/track_login", "2 UserManager::LoginUser User:%s idSocket:%u idAccount:%u", pUser->GetName(), pUser->GetSocketID(), pUser->GetAccountID());
	return true;
}

bool CUserManager::LoginAgent(CAgent* pAgent)
{
	CHECKF(pAgent);

	RoleManager()->QuerySet()->AddObj(pAgent->QueryRole());

	CMsgUserInfo	msg;
	if(msg.Create(pAgent))
		pAgent->SendMsg(&msg);

	{
		CMsgUserAttrib	msg;
		if(msg.Create(pAgent->GetID(), pAgent->GetEffect(NULL)))
			pAgent->SendMsg(&msg);
	}

	if (pAgent->GetPk() >= PKVALUE_BADGUY)
	{
		if (MAP_PRISON != pAgent->GetRecordMapID())
			PoliceWanted().AddWanted(pAgent);
	}

	if (pAgent->IsMarried())
	{
		CUser* pMate = UserManager()->GetUser(pAgent->GetMate());
		if (pMate)
		{
			const char* pszMsg = MALE_MATE_LOGIN;
			if (pMate->GetSex() == SEX_MAN)
				pszMsg = FEMALE_MATE_LOGIN;

			pMate->SendSysMsg(_TXTATR_NORMAL, pszMsg);
		}
	}

	return true;
}

void CUserManager::LogoutUserObj(CUser* pUser, bool bOffline)
{
	if(!pUser)
		return;

	SOCKET_ID idSocket = pUser->GetSocketID();
	DEBUG_TRY
		if(m_pUserStatusSave)
			m_pUserStatusSave->OnLogout(pUser);

		pUser->SaveInfo();

		if(bOffline)
		{
			if(pUser->IsAlive())
			{
				CGameMap* pMap = pUser->GetMap();
				if(pMap && pMap->IsStandEnable(pUser->GetPosX(), pUser->GetPosY()) && !pMap->IsRecordDisable()
						&& !pMap->IsInRegionType(0x100, pUser->GetPosX(), pUser->GetPosY()))
					pUser->SetRecordPos(pMap->GetID(), pUser->GetPosX(), pUser->GetPosY(), false);
			}

			if(pUser->GetMap())
			{
				pUser->ClrOwnTrap(0);
				for(int i = 0; i < pUser->QueryEudemonPackage()->Size(); i++)
				{
					CEudemon* pEudemon = pUser->QueryEudemonPackage()->QueryEudemonByIndex(i);
					if(pEudemon && pEudemon->IsAlive() && pEudemon->IsPart12())
						pEudemon->ClrOwnTrap(0);
				}
			}

			for(int i = 0; i < pUser->GetFriendAmount(); i++)
			{
				CFriend* pFriend = pUser->GetFriendByIndex(i);
				if(pFriend)
				{
					OBJID	idFriend	= pFriend->GetFriendID();
					CMsgFriend	msg;
					IF_OK(msg.Create(_FRIEND_OFFLINE, pUser->GetID(), pUser->GetName()))
						MapGroup(PID)->QueryIntraMsg()->TransmitWorldMsg(&msg, idFriend);
				}
			}
			CEnemy* pEnemy = pUser->QueryEnemy();
			if(pEnemy) pEnemy->BeforeLogout();

			CBizPartner* pBizPartner = pUser->QueryBizPartner();
			if(pBizPartner)
				pBizPartner->BroadcastOnline(false);

			pUser->NotifyTutorStatus(MEMBERSTATUS_OFFLINE);
			PoliceWanted().DelWanted(pUser->GetID());

			CastleMgr()->OnUserLogout(pUser);
			pUser->ShareXpExpToFriend();
			MgcFieldMgr()->DelFieldByUser(pUser, 0, NULL);
			pUser->SaveFriendShareExp();
			pUser->QueryContactPerson()->BroadcastOnline(false);
			CounterMgr()->UserLeave(pUser->GetLev());

			if (pUser->IsGM())
			{
				vector<OBJID>::iterator iter;
				for (iter = m_setGm.begin(); iter != m_setGm.end(); iter++)
				{
					if (pUser->GetID() == *iter)
					{
						m_setGm.erase(iter);
						break;
					}
				}
			}
		}
	DEBUG_CATCH2("logout user [%d]", idSocket)

	this->DelUserName(pUser->GetName());
	m_setUser[idSocket] = NULL;
	pUser->SetDelThis();
	MapGroup(PID)->QueryIntraMsg()->SendCloseKernel(3, idSocket, 3, "");
}

bool CUserManager::LogoutUser(SOCKET_ID idSocket, int nReason, LPCTSTR szText, BOOL bOffline )
{
	if(idSocket >= m_setUser.size() || !m_setUser[idSocket])
		return false;

	CUserPtr pUser = GetUserBySocketID(idSocket);
	CHECKF(pUser);

	for(int i = 0; i < pUser->GetSubUserAmount(); i++)
	{
		SUBUSER_INFO* pInfo = pUser->GetSubUserByIndex(i);
		if(pInfo)
		{
			CUser* pSubUser = this->GetUser(pInfo->id);
			if(pSubUser)
				this->LogoutUserObj(pSubUser, true);
		}
	}
	this->LogoutUserObj(pUser, bOffline);
	return true;
}

void CUserManager::LogoutAgentObj(CUser* pUser, bool bOffline)
{
	if(!pUser)
		return;

	{
		DEBUG_TRY

		pUser->SaveInfo();

		if(bOffline)
		{
			for(int i = 0; i < pUser->GetFriendAmount(); i++)
			{
				CFriend* pFriend = pUser->GetFriendByIndex(i);
				if(pFriend)
				{
					OBJID	idFriend	= pFriend->GetFriendID();
					CMsgFriend	msg;
					IF_OK(msg.Create(_FRIEND_OFFLINE, pUser->GetID(), pUser->GetName()))
						MapGroup(PID)->QueryIntraMsg()->TransmitWorldMsg(&msg, idFriend);
				}
			}

			PoliceWanted().DelWanted(pUser->GetID());
		}
		DEBUG_CATCH("logout agent")
		RoleManager()->QuerySet()->DelObj(pUser->GetID());
	}
}

bool CUserManager::LogoutAgent(CUser* pUser, BOOL bOffline )
{
	ASSERT(pUser && pUser->IsAgent());

	for(int i = 0; i < pUser->GetSubUserAmount(); i++)
	{
		SUBUSER_INFO* pInfo = pUser->GetSubUserByIndex(i);
		if(pInfo)
		{
			CUser* pSubUser = this->GetUser(pInfo->id);
			if(pSubUser)
				this->LogoutAgentObj(pSubUser, true);
		}
	}
	this->LogoutAgentObj(pUser, true);
	return true;
}

bool CUserManager::KickOutSocket(SOCKET_ID idSocket, LPCTSTR szReason )
{
	CHECKF(idSocket >= 0 && idSocket < m_setUser.size());

	CUserPtr pUser = GetUserBySocketID(idSocket);
	if (pUser)
	{
		pUser->SaveInfo();
		if(szReason)
			LOGWARNING("KickOutSocket() kicked out SOCKET_ID[%d], player[%s]. Reason: %s", idSocket, pUser->GetName(), szReason);

		if(pUser->GetType() == 0)
		{
			for(int i = 0; i < pUser->GetSubUserAmount(); i++)
			{
				SUBUSER_INFO* pInfo = pUser->GetSubUserByIndex(i);
				if(pInfo)
				{
					CUser* pSubUser = this->GetUser(pInfo->id);
					if(pSubUser)
					{
						pSubUser->SaveInfo();
						LOGWARNING("KickOutSocket() kicked out SOCKET_ID[%d], player[%s]. Reason: main character kicked out", pSubUser->GetSocketID(), pSubUser->GetName());
						MapGroup(PID)->QueryIntraMsg()->CloseSocket(pSubUser->GetSocketID(), 1, "");
					}
				}
			}
		}
	}
	else
	{
		if(szReason)
			LOGWARNING("KickOutSocket() kicked out SOCKET_ID[%d]. Reason: %s", idSocket, szReason);
	}

	MapGroup(PID)->QueryIntraMsg()->CloseSocket(idSocket, 1, "");
	return true;
}

void CUserManager::LogoutAllUser()
{
	CUserManager::Iterator pUser = UserManager()->NewEnum();
	while(pUser.Next())
	{
		if(!pUser->IsAgent())
			LogoutUser(pUser->GetSocketID(), 3, "CUserManager::LogoutAllUser", true);
		else
			LogoutAgent(pUser, true);
	}
}

void CUserManager::LoginBan(OBJID idAccount, int nSecs)
{
	MapGroup(PID)->QueryIntraMsg()->LoginBan(idAccount, nSecs);
}

CUser* CUserManager::GetUser(OBJID idUser)
{
	IRole* pRole = RoleManager()->QueryRole(idUser);
	CUser* pUser;
	if(pRole && pRole->QueryObj(OBJ_USER, IPP_OF(pUser)))
		return pUser;

	return NULL;
}

CUser* CUserManager::GetUser(LPCTSTR szName)
{
	ASSERT(szName);

	USERNAME_SET::iterator iter = m_setUserName.find(szName);
	if(iter == m_setUserName.end())
		return NULL;

	CUser* pUser = this->GetUser(iter->second);
	if(!pUser)
		this->DelUserName(szName);
	return pUser;
}

CUser* CUserManager::GetUser(CNetMsg* pMsg)
{
	ASSERT(pMsg);

	if(pMsg->IsNpcMsg())
	{
		IRole* pRole = RoleManager()->QuerySet()->GetObj(pMsg->GetNpcID());
		if(!pRole)
			return NULL;
		CUser* pUser = NULL;
		pRole->QueryObj(OBJ_USER, IPP_OF(pUser));
		return pUser;
	}
	else
		return GetUserBySocketID(pMsg->GetSocketID());
}

bool CUserManager::FindNextSynMember(OBJID idSyn, int& nIter)
{
	CHECKF(idSyn != ID_NONE);

	OBJID	idLastUser	= nIter;
	CUser*	pTarget		= NULL;
	bool	bFindNext	= true;
	CUserManager::Iterator pUser = UserManager()->NewEnum();
	while(pUser.Next())
	{
		if(pUser && pUser->GetSynID() == idSyn)
		{
			if(bFindNext)
			{
				pTarget		= pUser;
				bFindNext	= false;
			}

			if(pUser->GetID() == idLastUser)
			{
				pTarget		= NULL;
				bFindNext	= true;
				continue;
			}
		}
	}

	if(pTarget)
	{
		nIter = pTarget->GetID();
		return true;
	}
	return false;
}

void CUserManager::BroadcastMsg(CNetMsg* pMsg, CUser* pExcludeSender )
{
	CHECK(pMsg);

	BroadcastMapGroupMsg(pMsg, pExcludeSender);

	MapGroup(PID)->QueryIntraMsg()->SendBroadcastMsg(pMsg);
}

void CUserManager::BroadcastMsg(LPCTSTR szMsg, CUser* pExcludeSender , LPCTSTR pszEmotion, DWORD dwColor, int nAttribute)
{
	CHECK(szMsg);

	CMsgTalk	msg;
	if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, pszEmotion, dwColor, nAttribute))
		BroadcastMsg(&msg, pExcludeSender);
}

void CUserManager::BroadcastMapMsg(OBJID idMap, CNetMsg* pMsg, CUser* pExcludeSender)
{
	ASSERT(pMsg);

	CClusterMsg	msgCluster;
	CHECK(msgCluster.Create(pMsg));

	CGameMap* pMap = MapManager()->QueryMap(idMap);
	CHECK(pMap);

	OBJID	idExclude	= pExcludeSender ? pExcludeSender->GetID() : ID_NONE;
	for(CGameMap::USER_SET::iterator iter = pMap->m_setUser.begin(); iter != pMap->m_setUser.end(); iter++)
	{
		CUser* pUser = UserManager()->GetUser(iter->first);
		if(pUser && pUser->GetID() != idExclude)
			msgCluster.AddSocket(pUser->GetSocketID());
	}

	if(msgCluster.GetSocketAmount() > 0)
		MapGroup(PID)->QueryIntraMsg()->SendClientMsgList(&msgCluster);
}

void CUserManager::BroadcastMapGroupMsg(CNetMsg* pMsg, CUser* pExcludeSender)
{
	ASSERT(pMsg);

	CClusterMsg	msgCluster;
	CHECK(msgCluster.Create(pMsg));
	if(pExcludeSender)
		msgCluster.AddSocket(pExcludeSender->GetSocketID());
	MapGroup(PID)->QueryIntraMsg()->SendAllClientMsg(&msgCluster);
}

void CUserManager::JoinMapGroup(SOCKET_ID idSocket, UserInfoStruct* pInfo)
{
	CHECK(idSocket != SOCKET_NONE && pInfo);

	if(idSocket >= m_setUser.size())
		m_setUser.resize(idSocket + 1, NULL);
	CHECK(m_setUser[idSocket] == NULL);

	CUser* pUser = CUser::CreateNewUser(m_idProcess, idSocket, pInfo);
	if(!pUser)
		return;

	ASSERT(!m_setUser[idSocket]);
	m_setUser[idSocket]	= pUser;
	RoleManager()->QuerySet()->AddObj(pUser->QueryRole());
}

DWORD CUserManager::GetUserAmount()
{
	DWORD dwUsers = 0;
	for(int i = 0; i < m_setUser.size(); i++)
	{
		if(m_setUser[i])
			dwUsers++;
	}

	return dwUsers;
}

DWORD CUserManager::GetMapUserAmount(OBJID idMap)
{
	DWORD dwUsers = 0;
	for(int i = 0; i < m_setUser.size(); i++)
	{
		CUser* pUser = m_setUser[i];
		if (pUser && pUser->GetMapID() == idMap)
			dwUsers++;
	}

	return dwUsers;
}

int CUserManager::GetTeamAmount()
{
	CHECKF(m_pTeamSet);

	return m_pTeamSet->GetAmount();
}

CTeam* CUserManager::GetTeamByIndex(int nIndex)
{
	CHECKF(m_pTeamSet);

	CTeam* pTeam	= m_pTeamSet->GetObjByIndex(nIndex);
	return pTeam;
}

BOOL CUserManager::AddTeam(CTeam* pTeam)
{
	if (!pTeam)
		return false;

	m_pTeamSet->AddObj(pTeam);
	return true;
}

void CUserManager::DelTeam(CTeam* pTeam)
{
	if (!pTeam)
		return;

	for (int i=0; i<this->GetTeamAmount(); i++)
	{
		CTeam* pNowTeam	= this->GetTeamByIndex(i);
		if (pNowTeam && pNowTeam->GetID() == pTeam->GetID())
		{
			m_pTeamSet->DelObj(pTeam->GetID());
			return;
		}
	}
}

OBJID CUserManager::SpawnNewTeamID()
{
	m_idLastTeam += MapGroup(PID)->GetMapGroupAmount();
	ASSERT(m_idLastTeam < 4012345678);
	return m_idLastTeam;
}

CUserManager::Iterator CUserManager::NewEnum()
{
	return Iterator(&m_setUser);
}

void CUserManager::SetFatigueInfo(int* pData, int nSize)
{
	if(pData[0] == 1)
	{
		CUser* pUser = UserManager()->GetUser((OBJID)pData[1]);
		IF_OK(pUser)
			pUser->SetFatigueInfo(pData, nSize);
	}
}

bool CUserManager::AddUserName(LPCTSTR szName, OBJID idUser)
{
	ASSERT(szName);
	CHECKF(idUser != ID_NONE);

	m_setUserName[szName]	= idUser;
	return true;
}

bool CUserManager::DelUserName(LPCTSTR szName)
{
	ASSERT(szName);

	m_setUserName.erase(szName);
	return true;
}

void CUserManager::DisableTalk(LPCTSTR szName)
{
	CHECK(szName && szName[0]);

	CUser* pUser = UserManager()->GetUser(szName);
	if(pUser)
	{
		pUser->QueryUserData()->SetDisableFlag(pUser->GetDisableFlag() | 1, true);
		::MyLogSave("syslog/DisableTalk", "user_id[%u] name:[%s] disable talk.", pUser->GetID(), szName);
	}
	else
	{
		char szSQL[1024];
		sprintf(szSQL, "UPDATE %s SET disableFlag = disableFlag|1 WHERE name='%s' LIMIT 1", _TBL_USER, szName);
		Database()->ExecuteSQL(szSQL, true);
		::MyLogSave("syslog/DisableTalk", "name:[%s] disable talk.", szName);
	}
}

bool CUserManager::SearchTeam(CUser* pUser)
{
	CHECKF(pUser);

	CTeamSearch search;
	IF_NOT(search.Create(pUser))
		return false;

	if(search.SearchTeam(m_pTeamSet))
		search.SendTeamList(false);
	else
		pUser->SendSysMsg("No suitable team found.");
	return true;
}

bool CUserManager::SearchMember(CUser* pUser)
{
	CHECKF(pUser);

	CTeamSearch search;
	IF_NOT(search.Create(pUser))
		return false;

	if(search.SearchMember())
		search.SendMemberList();
	else
		pUser->SendSysMsg("No suitable player found.");
	return true;
}
