#define	MAPGROUP_KERNEL
#include "MessagePort.h"
#include "protocol.h"
#include "MapGroupKernel.h"
#include "NetMsg.h"
#include "BaseFunc.h"
#include "MapGroup.h"
#include "Npc.h"
#include "Agent.h"
#include "MsgSyndicate.h"
#include "DeadLoop.h"
#include "I_mydb.h"
#include "UserManager.h"
#include "RoleManager.h"
#include "NpcManager.h"
#include "SynManager.h"
#include "Team.h"
#include "MapManager.h"
#include "Analyst.h"
#include "GameDbCode/GameDatabase.h"
#include "MemDb/MD_Server.h"

MYHEAP_IMPLEMENTATION(CMapGroupKernel,s_heap)
unsigned int	g_nClientMsgType	= 0;	unsigned int	g_nKernelMsgType	= 0;	extern IIntraMsg*	g_pMapGroupMsg;
bool CMapGroupKernel::Create(IMessagePort* pPort)
{
	m_pMsgPort		= pPort;
	m_idProcess		= m_pMsgPort->GetID();
	m_pMsgPort->Open();
	ASSERT(m_idProcess >= MSGPORT_MAPGROUP_FIRST);

	DB_INFO*	pInfo	= GetDbInfo();
	m_pDb = ::CreateDatabase(pInfo->szServer, pInfo->szUser, pInfo->szPassword, pInfo->szDB, m_pMsgPort);
	if(!m_pDb)
	{
		LOGERROR("Database connection failed!");
		return false;
	}

	m_pMemDb = CreateMemDb(CMD_Server::Instance(), m_pDb);
	CHECKF(m_pMemDb);

	CMapGroup::AddMapGroup(m_pMsgPort->GetID());
	if(!MapGroup(m_pMsgPort->GetID())->Create(pPort->GetID(), this, m_pDb, m_pMemDb, m_pMsgPort))
	{
		MapGroup(m_pMsgPort->GetID())->Destroy();
		return false;
	}
	MapGroup(m_pMsgPort->GetID())->Startup();

	return true;
}

bool CMapGroupKernel::Release()
{
	MapGroup(m_pMsgPort->GetID())->Destroy();
	SAFE_RELEASE(m_pDb);
	SAFE_RELEASE(m_pMemDb);

	delete this;
	return true;
}

bool CMapGroupKernel::ProcessMsg(OBJID idPacket, void* buf, int nType, int nFrom)
{
	g_nKernelMsgType = idPacket;
	switch(idPacket)
	{
	case	KERNEL_CLIENTMSG:
		{
			CLIENTMSG_PACKET0*	pMsg = (CLIENTMSG_PACKET0*)buf;
			SOCKET_ID	idSocket= pMsg->idSocket;
			OBJID	idMsg	= pMsg->idPacket;
			char*	pBuf	= pMsg->buf;
			int		nMsgLen	= pMsg->nSize;

			DEADLOOP_CHECK(PID, "KERNEL_CLIENTMSG: ")
			DEBUG_TRY
			ProcessClientMsg(idSocket, idMsg, pBuf, nMsgLen);
			DEBUG_CATCH2("ProcessClientMsg [%d]", idMsg)
		}
		break;
	case MAPGROUP_TRANSMITMSG_FORCHATROOM:
		{
			TRANSMSG_PACKET0*	pMsg = (TRANSMSG_PACKET0*)buf;
			SOCKET_ID	idSocket= pMsg->idSocket;
			OBJID		idNpc	= pMsg->idNpc;
			OBJID	idMsg	= pMsg->idPacket;
			char*	pBuf	= pMsg->buf;
			int		nMsgLen	= pMsg->nSize;
			int		nTrans	= pMsg->nTrans;

			DEADLOOP_CHECK(PID, "MAPGROUP_TRANSMITMSG: ")
			if(idSocket != SOCKET_NONE)
			{
				ProcessClientMsg(idSocket, idMsg, pBuf, nMsgLen, nTrans);
			}
		}
		break;
	case	MAPGROUP_TRANSMITMSG:
		{
			TRANSMSG_PACKET0*	pMsg = (TRANSMSG_PACKET0*)buf;
			SOCKET_ID	idSocket= pMsg->idSocket;
			OBJID		idNpc	= pMsg->idNpc;
			OBJID	idMsg	= pMsg->idPacket;
			char*	pBuf	= pMsg->buf;
			int		nMsgLen	= pMsg->nSize;
			int		nTrans	= pMsg->nTrans;

			DEADLOOP_CHECK(PID, "MAPGROUP_TRANSMITMSG: ")
			if(idSocket == SOCKET_NONE)
			{
				if(UserManager()->GetUser(idNpc) == NULL)
					ProcessNpcMsg(idNpc, idMsg, pBuf, nMsgLen, nTrans);
			}
			else
			{
				if(UserManager()->GetUserBySocketID(idSocket) == NULL)
					ProcessClientMsg(idSocket, idMsg, pBuf, nMsgLen, nTrans);
			}
		}
		break;
	case	MAPGROUP_REMOTECALL:
		{
			REMOTE_CALL0*	pInfo = (REMOTE_CALL0*)buf;
			CUser*	pUser = UserManager()->GetUser(pInfo->idUser);
			if(pUser)
			{
				DEADLOOP_CHECK(PID, "MAPGROUP_REMOTECALL: ")
				pUser->RemoteCall(pInfo);
			}
		}
		break;
	case	MAPGROUP_RPC:
		{
			DEBUG_TRY
			int	nMsgSize = nType;
			CEventPack	pack((char*)buf, nMsgSize);
			switch(pack.GetEventType())
			{
			case	OBJ_MAP:
				{
					CGameMap* pMap = MapManager()->QueryMap(pack.GetObjID());
					if(pMap)
						pMap->ProcessRpc(pack);
				}
				break;
			default:
				ASSERT(!"switch(MAPGROUP_RPC)");
			}
			DEBUG_CATCH("MAPGROUP_RPC")
		}
		break;
	case	KERNEL_NPCMSG:
		{
			NPCMSG_PACKET0*	pMsg = (NPCMSG_PACKET0*)buf;
			OBJID	idNpc	= pMsg->idNpc;
			OBJID	idMsg	= pMsg->idPacket;
			char*	pBuf	= pMsg->buf;
			int		nMsgLen	= pMsg->nSize;

			DEADLOOP_CHECK(PID, "KERNEL_NPCMSG: ")
			DEBUG_TRY
			ProcessNpcMsg(idNpc, idMsg, pBuf, nMsgLen);
			DEBUG_CATCH2("ProcessNpcMsg", idMsg)
		}
		break;
	case	KERNEL_CLOSEKERNEL:
		{
			CLOSEKERNEL_PACKET0*	pPacket = (CLOSEKERNEL_PACKET0*)buf;
			SOCKET_ID	idSocket = pPacket->idSocket;
			LOGDEBUG("DEBUG: map group kernel[%d] got the close message, SOCKET_ID[%u]", PID, idSocket);
			::MyLogSave("syslog/track_login", "Map group kernel got KERNEL_CLOSEKERNEL. SOCKET_ID[%d] TYPE[%u] desc[%s].", idSocket, pPacket->nReason, pPacket->szText);

			DEBUG_TRY
			DEADLOOP_CHECK(PID, "KERNEL_CLOSEKERNEL: ")
			if(UserManager()->IsLoginMapGroup(idSocket))
			{
				UserManager()->LogoutUser(idSocket, pPacket->nReason, pPacket->szText, true);
			}
			else
			{
				m_pMsgPort->Send(m_idProcess-1, KERNEL_CLOSEKERNEL, STRUCT_TYPE(CLOSEKERNEL_PACKET0), buf);
			}
			DEBUG_CATCH("KERNEL_CLOSEKERNEL")
		}
		break;
	case	MAPGROUP_LOGIN:
		{
			ST_DB_LOGINUSER* pPacket = (ST_DB_LOGINUSER*)buf;
			if(pPacket->idSocket == SOCKET_NONE)
			{
				DEBUG_TRY
				DEADLOOP_CHECK(PID, "MAPGROUP_LOGIN agent: ")
				CAgent* pAgent = UserManager()->CreateAgent(pPacket->idUser);
				IF_NOT(pAgent)
					break;

				CHANGE_NPCPROCESSID	buf;	memset(&buf, 0, sizeof(buf));
				buf.idNpc		= pPacket->idUser;
				buf.idProcess	= m_idProcess;
				m_pMsgPort->Send(MSGPORT_SOCKET, SOCKET_SETNPCPROCESSID, STRUCT_TYPE(CHANGE_NPCPROCESSID), &buf);

				UserManager()->LoginAgent(pAgent);
				DEBUG_CATCH("LoginAgent")
			}
			else
			{
				DEBUG_TRY
				DEADLOOP_CHECK(PID, "MAPGROUP_LOGIN pUser: ")
				CUserPtr pUser = UserManager()->CreateUser(pPacket->idSocket, pPacket->idUser, pPacket);
				if(pUser)
				{
					CHANGE_USERDATA	obj;
					obj.idSocket	= pPacket->idSocket;
					obj.nData		= m_idProcess;
					m_pMsgPort->Send(MSGPORT_SOCKET, SOCKET_SETPROCESSID, STRUCT_TYPE(CHANGE_USERDATA), &obj);

					UserManager()->LoginUser(pPacket->idSocket, pUser);

					MapGroup(PID)->QueryMsgPort()->Send(MSGPORT_WORLD, WORLD_SENDTIME, VARTYPE_INT, &pPacket->idSocket);
					MapGroup(PID)->QueryMsgPort()->Send(MSGPORT_WORLD, WORLD_LOGINRECORD, VARTYPE_ULONG, &pPacket->idAccount);
				}
				DEBUG_CATCH("LoginUser")
			}
		}
		break;
	case	MAPGROUP_BROADCASTMSG:
		{
			CLIENTMSG_PACKET0* pMsg = (CLIENTMSG_PACKET0*)buf;
			DEADLOOP_CHECK(PID, "MAPGROUP_BROADCASTMSG: ")

			BroadcastMapGroupMsg(pMsg->idSocket, pMsg->idPacket, pMsg->buf, pMsg->nSize);
		}
		break;

	case	MAPGROUP_SOCKETUSERINFO:
		{
			ST_USERCHANGEMAPGORUP* pMsg = (ST_USERCHANGEMAPGORUP*)buf;
			DEADLOOP_CHECK(PID, "MAPGROUP_SOCKETUSERINFO: ")

			UserManager()->GetForMapGroup()->JoinMapGroup(pMsg->idSocket, &pMsg->info);

			CHANGE_USERDATA	st;
			st.idSocket		= pMsg->idSocket;
			st.nData		= m_idProcess;
			m_pMsgPort->Send(MSGPORT_SOCKET, SOCKET_SETPROCESSID, STRUCT_TYPE(CHANGE_USERDATA), &st);
			m_pMsgPort->Send(MSGPORT_WORLD, WORLD_SETPROCESSID, STRUCT_TYPE(CHANGE_USERDATA), &st);
		}
		break;

	case	MAPGROUP_SENDOBJINFO:
		{
			CHANGEMAPGORUP_INFO0*	pInfo = (CHANGEMAPGORUP_INFO0*)buf;
			DEADLOOP_CHECK(PID, "MAPGROUP_SENDOBJINFO: ")

			CUserPtr pUser = UserManager()->GetUser(pInfo->idUser);
			if(pUser)
				pUser->AppendObjInfo((INFO_ID)pInfo->nInfoType, pInfo->info);
		}
		break;
	case	MAPGROUP_CHANGEMAPGROUP:
		{
			ST_CHANGEMAPGROUP* pPacket = (ST_CHANGEMAPGROUP*)buf;
			DEADLOOP_CHECK(PID, "MAPGROUP_CHANGEMAPGROUP: ")

			CUserPtr pUser = UserManager()->GetUser(pPacket->idUser);
			if(pUser)
				pUser->JoinMap(pPacket->idMap, pPacket->nPosX, pPacket->nPosY);
		}
		break;
	case	MAPGROUP_DELALLMONSTER:
		{
			DEADLOOP_CHECK(PID, "DelAllMonster")
			NpcManager()->DelAllMonster();
		}
		break;
	case	MAPGROUP_LOADALLPET:
		{
			DEADLOOP_CHECK(PID, "LoadAllPet")
			RoleManager()->LoadAllPet();
		}
		break;
	case	MAPGROUP_CREATENEWNPC:
		{
			DEADLOOP_CHECK(PID, "MAPGROUP_CREATENEWNPC")
			ST_CREATENEWNPC* pPacket = (ST_CREATENEWNPC*)buf;
			if(pPacket->usAction == 2)
				NpcManager()->CreateMonsterEx(pPacket);
			else
				NpcManager()->CreateMonster(pPacket);
		}
		break;
	case	MAPGROUP_CHANGETEAM:
		{
			ST_CHANGETEAM* pPacket = (ST_CHANGETEAM*)buf;
			switch(pPacket->nAction)
			{
			case	CHANGETEAM_ADD:
				{
					DEADLOOP_CHECK(PID, "MAPGROUP_CHANGETEAM: CHANGETEAM_ADD")
					CUserManager::Iterator pUser = UserManager()->NewEnum();
					while(pUser.Next())
					{
						if(pUser && pUser->GetTeam() && pUser->GetTeam()->GetID() == pPacket->idTeam)
							pUser->QueryChangeTeam()->AddTeamMember(pPacket->idUser);
					}
				}
				break;
			case	CHANGETEAM_DEL:
				{
					DEADLOOP_CHECK(PID, "MAPGROUP_CHANGETEAM: CHANGETEAM_DEL")
					CUserManager::Iterator pUser = UserManager()->NewEnum();
					while(pUser.Next())
					{
						if(pUser && pUser->GetTeam() && pUser->GetTeam()->GetID() == pPacket->idTeam)
							pUser->QueryChangeTeam()->DelTeamMember(pPacket->idUser);
					}
				}
				break;
			case	CHANGETEAM_DISMISS:
				{
					DEADLOOP_CHECK(PID, "MAPGROUP_CHANGETEAM: CHANGETEAM_DISMISS")
					CUserManager::Iterator pUser = UserManager()->NewEnum();
					while(pUser.Next())
					{
						if(pUser && pUser->GetTeam() && pUser->GetTeam()->GetID() == pPacket->idTeam)
							pUser->QueryChangeTeam()->DelTeam();
					}
				}
				break;
			case	CHANGETEAM_INFO:
				{
					DEADLOOP_CHECK(PID, "MAPGROUP_CHANGETEAM: CHANGETEAM_INFO")
					SOCKET_ID	idSocket	= pPacket->nData;
					OBJID		idAgent		= pPacket->idUser;
					CUserManager::Iterator pUser = UserManager()->NewEnum();
					while(pUser.Next())
					{
						if(pUser && pUser->GetTeam() && pUser->GetTeam()->GetID() == pPacket->idTeam)
							pUser->QueryChangeTeam()->SendInfo(idSocket, idAgent);
					}
				}
				break;
			case	CHANGETEAM_FLY:
				{
					DEADLOOP_CHECK(PID, "MAPGROUP_CHANGETEAM: CHANGETEAM_FLY")
					OBJID	idMap = pPacket->idTeam;
					CUser* pUser = UserManager()->GetUser(pPacket->idUser);
					if(pUser && pUser->IsAlive())
						pUser->FlyMap(idMap, LOWORD(pPacket->nData), HIWORD(pPacket->nData));
				}
				break;
			case	CHANGETEAM_CHGLEADER:
				{
					DEADLOOP_CHECK(PID, "MAPGROUP_CHANGETEAM: CHANGETEAM_CHGLEADER")
					CUserManager::Iterator pUser = UserManager()->NewEnum();
					while(pUser.Next())
					{
						if(pUser && pUser->GetTeam() && pUser->GetTeam()->GetID() == pPacket->idTeam)
							pUser->QueryChangeTeam()->AddTeamMemberEx(pPacket->idUser);
					}
				}
				break;
			case	CHANGETEAM_PROMOTELEADER:
				{
					DEADLOOP_CHECK(PID, "MAPGROUP_CHANGETEAM: CHANGETEAM_PROMOTELEADER")
					CUserManager::Iterator pUser = UserManager()->NewEnum();
					while(pUser.Next())
					{
						if(pUser && pUser->GetTeam() && pUser->GetTeam()->GetID() == pPacket->idTeam)
							pUser->QueryChangeTeam()->DelTeamMemberEx(pPacket->idUser);
					}
				}
				break;
			}
		}
		break;
	case	KERNEL_CREATESYNDICATE:
		{
			DEADLOOP_CHECK(PID, "KERNEL_CREATESYNDICATE")
			CreateSyndicateInfo* pPacket = (CreateSyndicateInfo*)buf;
			SynManager()->QuerySynchro()->CreateSyndicate(pPacket);
		}
		break;
	case	KERNEL_DESTROYSYNDICATE:
		{
			DEADLOOP_CHECK(PID, "KERNEL_DESTROYSYNDICATE")
			OBJID*	pId		= (OBJID*)buf;
			OBJID	idSyn	= pId[0];
			OBJID	idTarget= pId[1];
			SynManager()->QuerySynchro()->DestroySyndicate(idSyn, idTarget);
		}
		break;
	case	KERNEL_COMBINESYNDICATE:
		{
			DEADLOOP_CHECK(PID, "KERNEL_COMBINESYNDICATE")
			OBJID*	pId		= (OBJID*)buf;
			OBJID idSyn		= pId[0];
			OBJID idTarget	= pId[1];
			SynManager()->QuerySynchro()->CombineSyndicate(idSyn, idTarget);
		}
		break;
	case	KERNEL_CHANGESYNDICATE:
		{
			DEADLOOP_CHECK(PID, "KERNEL_CHANGESYNDICATE")
			SynFuncInfo0* pPacket = (SynFuncInfo0*)buf;
			CSynPtr pSyn = SynManager()->QuerySyndicate(pPacket->idSyn);
			if(pSyn)
				pSyn->ChangeSyndicate(pPacket);
		}
		break;
	case	MAPGROUP_SETMAPSYNID:
		{
			DEADLOOP_CHECK(PID, "MAPGROUP_SETMAPSYNID")
			OBJID*	pId		= (OBJID*)buf;
			OBJID idMap		= pId[0];
			OBJID idSyn		= pId[1];
			SynManager()->QuerySynchro()->SetMapSynID(idMap, idSyn);
		}
		break;
	case	MAPGROUP_CHANGENPC:
		{
			DEADLOOP_CHECK(PID, "MAPGROUP_CHANGENPC")
			char* ptr = (char*)buf;
			OBJID idNpc = *(int*)ptr;
			char* pszField = ptr + sizeof(int);
			char* pszData = pszField + strlen(pszField) + 1;
			int	  nData = atol(pszData);
			bool	bUpdate = UPDATE_FALSE;

			IRole*	pRole = RoleManager()->QueryRole(idNpc);
			if(!pRole)
				return false;

			CNpc*	pTarget;
			IF_NOT(pRole->QueryObj(OBJ_NPC, IPP_OF(pTarget)))
				return false;

			if(stricmp(pszField, "lookface") == 0)
			{
				{
					pTarget->SetInt(NPCDATA_LOOKFACE, nData, bUpdate);
					return true;
				}
			}
			else if(stricmp(pszField, "datastr") == 0)
			{
				{
					pTarget->SetStr(NPCDATA_DATASTR, pszData, _MAX_NAMESIZE, bUpdate);
					return true;
				}
			}
			else if(strnicmp(pszField, "data", 4) == 0)
			{
				int idx = (*(pszField+4) - '0');
				if(idx < 0 || idx >= MAX_NPCDATA)
					return false;
				{
					pTarget->SetData(idx, nData, bUpdate);
					return true;
				}
			}
		}
		break;
	case	MAPGROUP_DELTRANSNPC:
		{
			DEADLOOP_CHECK(PID, "MAPGROUP_DELTRANSNPC")
			OBJID idMastNpc = *(OBJID*)buf;
			MapGroup(PID)->QueryIntraMsg()->DelTransNpc(idMastNpc, false);
		}
		break;
	case	KERNEL_SUPERMANLIST:
		{
			DEADLOOP_CHECK(PID, "KERNEL_SUPERMANLIST")
			VARIANT_SET0* pInfo = (VARIANT_SET0*)buf;
			CUser* pUser = UserManager()->GetUser(pInfo->IntParam(0));
			if(pUser)
				pUser->SynchroSupermanOrder(pInfo->IntParam(1));
		}
		break;
	case	MAPGROUP_FEECMD100:
		{
			DEBUG_TRY
			CUser* pUser = UserManager()->GetUser(*(OBJID*)buf);
			if(pUser)
				pUser->SetVipLevel(((DWORD*)buf)[1]);
			DEBUG_CATCH("MAPGROUP_VIPLEVEL")
		}
		break;
	case	MAPGROUP_FEECMD101:
		{
			DEBUG_TRY
			CUser* pUser = UserManager()->GetUser(*(OBJID*)buf);
			if(pUser)
			{
				DWORD	dwData = ((DWORD*)buf)[1];
				::MyLogSave("syslog\\account_state", "[%u][%s]:%u M.", pUser->GetID(), pUser->GetName(), dwData);
				pUser->SetAccProtectState(dwData, true);
				pUser->SendAccProtectState();
			}
			DEBUG_CATCH("MAPGROUP_VIPLEVEL")
		}
		break;
	case	MAPGROUP_FEECMD104:
		{
			DEBUG_TRY
			UserManager()->SetFatigueInfo((int*)buf, nType);
			DEBUG_CATCH("MAPGROUP_USER_INFO")
		}
		break;
	case	MAPGROUP_CLOSELOGIC:
		{
			SynManager()->SaveAll();
			g_pMapGroupMsg->CloseMapGroup(SOCKET_NONE);
		}
		break;
	case	KERNEL_BASE + 16:
		break;
	default:
		ASSERT(!"CWorldKernel::ProcessMsg()");
	}

	return true;
}

bool CMapGroupKernel::OnTimer(time_t tCurr)
{
	CAnalystTimer	timer(ANALYST_MAPGROUP_ONTIMER);
	MapGroup(PID)->OnTimer(tCurr);

	return true;
}

bool CMapGroupKernel::ProcessClientMsg(SOCKET_ID idSocket, OBJID idMsg, const char *pbufMsg, int nSize, int nTrans)
{
	if(!pbufMsg || nSize <= 0 || nSize >_MAX_MSGSIZE)
        return false;
	DEADLOOP_CHECK(PID, "ProcessClientMsg: ")

	char	bufMsg[0x1400];
	CNetMsg* pMsg	=CNetMsg::CreateMsg(bufMsg, idMsg);
	IF_OK(pMsg && pMsg->MakeClientMsg(m_idProcess, idSocket, idMsg, pbufMsg, nSize, nTrans))
	{
		DEBUG_TRY
		clock_t tStart = clock();
		char	szName[256];
		sprintf(szName, "MsgID:%d", idMsg);
		DWORD	dwTick	= CAnalyst::GetTick();
		g_nClientMsgType = pMsg->GetType();

		DEBUG_TRY
		pMsg->Process(this);
		DEBUG_CATCH("EXECPTION_MSG_PROCESS")

		CAnalyst::Instance()->AddTime(szName, CAnalyst::GetTick() - dwTick);
		clock_t tUsed = clock()-tStart;
		extern struct STAT_STRUCT	g_stat;
		if(tUsed > g_stat.setDebug[0])
		{
			InterlockedExchange(&g_stat.setDebug[0], tUsed);
		}
		DEBUG_CATCH("ProcessClientMsg inner")
		pMsg->~CNetMsg();
	}

	return true;
}

bool CMapGroupKernel::BroadcastMapGroupMsg(SOCKET_ID idSocket, OBJID idMsg, const char *pbufMsg, int nSize)
{
	if(!pbufMsg || nSize <= 0 || nSize >_MAX_MSGSIZE)
        return false;
	DEADLOOP_CHECK(PID, "BroadcastMapGroupMsg: ")

	int nTransmit = 0;
	CNetMsg* pMsg	=CNetMsg::CreateClientMsg(m_idProcess, idSocket, idMsg, pbufMsg, nSize, nTransmit);
	if(pMsg)
	{
		try {
			RoleManager()->BroadcastMapGroupMsg(pMsg);
		}
		catch(...)
		{
			ASSERT(!"catch");
			::LogSave("exception catch at CGameSocket::ProcessMsg()! MsgType:%d, SocketID:%u", idMsg, idSocket);
		}
		SAFE_DELETE(pMsg);
	}

	return true;
}

bool CMapGroupKernel::SendMsg(CNetMsg* pNetMsg)
{
	ASSERT(pNetMsg);
	if(!pNetMsg)
		return false;

	if(!pNetMsg->IsNpcMsg())
		return SendMsg(pNetMsg->GetSocketID(), pNetMsg->GetType(), pNetMsg->GetBuf(), pNetMsg->GetSize());
	else
		return SendNpcMsg(pNetMsg->GetNpcID(), pNetMsg->GetType(), pNetMsg->GetBuf(), pNetMsg->GetSize());
}

bool CMapGroupKernel::SendMsg(SOCKET_ID idSocket, OBJID idMsg, const char *pBuf, int nMsgLen)
{
	if (!pBuf)
	{
		::LogSave("Error: null msg point found in CGameSocket::SendMsg.");
		return false;
	}

	if (_MSG_NONE == idMsg)
	{
		::LogSave("Error: invalid msg type in CGameSocket::SendMsg().");
		return false;
	}

	try {
		char	bufPacket[MAX_MESSAGESIZE];
		SENDCLIENTMSG_PACKET0* pPacket = (SENDCLIENTMSG_PACKET0*)bufPacket;
		pPacket->idSocket	= idSocket;
		pPacket->idPacket	= idMsg;
		pPacket->nSize		= nMsgLen;
		m_pMsgPort->Send(MSGPORT_SOCKET, SOCKET_SENDCLIENTMSG, bufPacket, offsetof(SENDCLIENTMSG_PACKET0, buf), pBuf, nMsgLen);
		if(idMsg == _MSG_INTERACT)
			LOGDUMP("idSocket[%d] send [%s] len[%d].\n", idSocket, "_MSG_INTERACT", nMsgLen);
		return true;
	}
	catch(...)
	{
		ASSERT(!"catch");
		::LogSave("Error: exception catched in CGameSocket::SendMsg(%d).", idMsg);
		return false;
	}

	return true;
}

bool CMapGroupKernel::ProcessNpcMsg(OBJID idNpc, OBJID idMsg, const char *pbufMsg, int nSize, int nTrans)
{
	if(!pbufMsg || nSize <= 0 || nSize >_MAX_MSGSIZE)
        return false;
	DEADLOOP_CHECK(PID, "ProcessNpcMsg: ")

	char	bufMsg[0x1000];
	CNetMsg* pMsg	=CNetMsg::CreateMsg(bufMsg, idMsg);
	IF_OK(pMsg && pMsg->MakeNpcMsg(m_idProcess, idNpc, idMsg, pbufMsg, nSize, nTrans))
	{
		try {
			pMsg->Process(this);
		}
		catch(_EXCEPTION_POINTERS e)
		{
			::LogSaveException(&e, "CATCH: *** CMapGroupKernel::ProcessNpcMsg() MsgType:%d, NpcID:%u crash! ***", idMsg, idNpc);
		}
		catch(...)
		{
			::LogSave("exception catch at CGameSocket::ProcessNpcMsg()! MsgType:%d, NpcID:%u", idMsg, idNpc);
		}
		pMsg->~CNetMsg();
	}

	return true;
}

bool CMapGroupKernel::SendNpcMsg(OBJID idNpc, OBJID idMsg, const char *pBuf, int nMsgLen)
{
	if (!pBuf)
	{
		::LogSave("Error: null msg point found in CGameSocket::SendNpcMsg.");
		return false;
	}

	if (_MSG_NONE == idMsg)
	{
		::LogSave("Error: invalid msg type in CGameSocket::SendNpcMsg().");
		return false;
	}

	try {
		char	bufPacket[MAX_MESSAGESIZE];
		SENDNPCMSG_PACKET0* pPacket = (SENDNPCMSG_PACKET0*)bufPacket;
		pPacket->idNpc		= idNpc;
		pPacket->idPacket	= idMsg;
		pPacket->nSize		= nMsgLen;
		m_pMsgPort->Send(MSGPORT_SOCKET, SOCKET_SENDNPCMSG, bufPacket, offsetof(SENDNPCMSG_PACKET0, buf), pBuf, nMsgLen);
		return true;
	}
	catch(...)
	{
		ASSERT(!"catch");
		::LogSave("Error: exception catched in CGameSocket::SendNpcMsg().");
		return false;
	}

	return true;
}

bool CMapGroupKernel::CloseSocket(SOCKET_ID idSocket, DWORD nType, const char* pszDesc)
{
	char	bufPacket[0x48] = { 0 };
	CLOSESOCKET_PACKET0* pPacket = (CLOSESOCKET_PACKET0*)bufPacket;
	pPacket->szDesc[0]	= 0;
	pPacket->idSocket	= idSocket;
	pPacket->nType		= nType;
	if(pszDesc && *pszDesc)
		SafeCopy(pPacket->szDesc, pszDesc, 0x40);
	::MyLogSave("syslog/track_login", "MapGroupKernel::CloseSocket idSocket:%u type:%u desc:%s", idSocket, nType, pszDesc);
	m_pMsgPort->Send(MSGPORT_SOCKET, SOCKET_BREAKCONNECT, STRUCT_TYPE(bufPacket), bufPacket);

	return true;
}

void CMapGroupKernel::SynchroData()
{
	CGameMap* pMap = MapManager()->QueryMap(SET_WHITE_SYN);
	if(pMap)
		::MapGroup(PID)->GetSynManager()->QueryModify()->SetMapSynID(pMap->GetID(), pMap->GetOwnerID());
	 pMap = MapManager()->QueryMap(SET_BLACK_SYN);
	if(pMap)
		::MapGroup(PID)->GetSynManager()->QueryModify()->SetMapSynID(pMap->GetID(), pMap->GetOwnerID());
}

IMapGroup* IMapGroup::CreateNew()
{
	return (IMapGroup*)new CMapGroupKernel;
}
