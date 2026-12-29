#define	_WINSOCKAPI_
#include "MessagePort.h"
#include "inifile.h"
#include "protocol.h"
#include "windows.h"
#include "Winuser.h"
#include "BaseFunc.h"
#include "I_MessagePort.h"
#include "AllMsg.h"
#include "NetMsg.h"
#include "MessageBoard.h"
#include "WorldKernel.h"
#include "MsgAccount_A.h"
#include "MsgConnect_A.h"
#include "MsgLogin_A.h"
#include "MsgFee_A.h"
#include "MsgQueryFee_A.h"
#include "SynWorldManager.h"
#include "SupermanList.h"
#include "AutoPtr.h"
#include "UserInfoTrace.h"
#include "GameDatabase.h"

using namespace world_kernel;

CUserInfoTrace*	g_pUserTrace = NULL;
CWorldKernel*	CWorldKernel::m_pWorld = NULL;

bool CWorldKernel::Create(IMessagePort* pPort)
{
	m_pMsgPort		= pPort;
	m_idProcess		= m_pMsgPort->GetID();
	m_pMsgPort->Open();
	ASSERT(m_idProcess == MSGPORT_WORLD);
	m_idNpcSocket	= SOCKET_NONE;

	DB_INFO*	pInfo	= ::GetDbInfo();
	m_pDb	= ::CreateDatabase(pInfo->szServer, pInfo->szUser, pInfo->szPassword, pInfo->szDB, NULL);
	if(!m_pDb)
	{
		LOGERROR("Database connection failed!");
		return false;
	}

	m_pUserList	= CUserList::CreateNew();
	if(!m_pUserList)
		return false;
	m_pUserList->Create(GetSocketInterface(), m_pDb);

	m_pMapList	= CMapList::CreateNew();
	if(!m_pMapList)
		return false;
	m_pMapList->Create(m_pDb);

	m_pWorld	= this;

	m_pSynManager	= new CSynWorldManager;
	CHECKF(m_pSynManager);
	m_pSynManager->Create(m_pDb);

	m_setConnectClient		= CConnectSet::CreateNew(true);
	m_setConnectAccount		= CConnectSet::CreateNew(true);

	CIniFile	ini(CONFIG_FILENAME, "AccountServer");
	NAMESTR		ACCOUNT_IP;
	int			ACCOUNT_PORT;

	ini.GetString(ACCOUNT_IP, "ACCOUNT_IP", _MAX_NAMESIZE);
	ACCOUNT_PORT	= ini.GetInt("ACCOUNT_PORT");
	ini.GetString(m_szServer, "SERVERNAME", _MAX_NAMESIZE);
	ini.GetString(m_szAccount, "LOGINNAME", _MAX_NAMESIZE);
	ini.GetString(m_szPassword, "PASSWORD", _MAX_NAMESIZE);
	if(ACCOUNT_PORT == 0)
	{
		LOGERROR("INI configuration error!");
		return false;
	}

	m_ptrTradeMsgBd		= CMessageBoard::CreateNew(_TXTATR_MSG_TRADE);
	m_ptrFriendMsgBd	= CMessageBoard::CreateNew(_TXTATR_MSG_FRIEND);
	m_ptrTeamMsgBd		= CMessageBoard::CreateNew(_TXTATR_MSG_TEAM);
	m_ptrOtherMsgBd		= CMessageBoard::CreateNew(_TXTATR_MSG_OTHER);
	m_ptrSystemMsgBd	= CMessageBoard::CreateNew(_TXTATR_MSG_SYSTEM);

	LoadConfig(m_pDb);

	m_tQueryFee.Startup(20);
	g_pUserTrace	= new CUserInfoTrace;
	CHECKF(g_pUserTrace);

	m_pStrChecker	= new CStrChecker;
	CHECKF(m_pStrChecker);
	m_pStrChecker->Create(m_pDb);

	m_pWorldConfig	= new CWorldConfig;
	CHECKF(m_pWorldConfig);
	m_pWorldConfig->Create(m_pDb);

	return true;
}

bool CWorldKernel::ProcessMsg(OBJID idPacket, void* buf, int nType, int nFrom)
{
	switch(idPacket)
	{
	case	KERNEL_CLIENTMSG:
		{
			CLIENTMSG_PACKET0*	pMsg = (CLIENTMSG_PACKET0*)buf;
			SOCKET_ID	idSocket= pMsg->idSocket;
			OBJID	idMsg	= pMsg->idPacket;
			char*	pBuf	= pMsg->buf;
			int		nMsgLen	= pMsg->nSize;
			ProcessClientMsg(idSocket, idMsg, pBuf, nMsgLen, 0, pMsg->dwPeerIP);
		}
		break;
	case	KERNEL_ACCOUNTMSG:
		{
			ACCOUNTMSG_PACKET0*	pMsg = (ACCOUNTMSG_PACKET0*)buf;
			DEBUG_TRY
			ProcessAccountMsg(pMsg->idPacket, pMsg->buf, pMsg->nSize);
			DEBUG_CATCH("ProcessClientMsg")
		}
		break;
	case	WORLD_TRANSMITMSG:
		{
			TRANSMSG_PACKET0*	pMsg = (TRANSMSG_PACKET0*)buf;
			SOCKET_ID	idSocket= pMsg->idSocket;
			OBJID		idNpc	= pMsg->idNpc;
			OBJID	idMsg	= pMsg->idPacket;
			char*	pBuf	= pMsg->buf;
			int		nMsgLen	= pMsg->nSize;
			int		nTrans	= pMsg->nTrans;
			if(idSocket == SOCKET_NONE)
				ProcessNpcMsg(idNpc, idMsg, pBuf, nMsgLen, nTrans);
			else
				ProcessClientMsg(idSocket, idMsg, pBuf, nMsgLen, nTrans, 0);
		}
		break;
	case	KERNEL_NPCMSG:
		{
			NPCMSG_PACKET0*	pMsg = (NPCMSG_PACKET0*)buf;
			OBJID	idNpc	= pMsg->idNpc;
			OBJID	idMsg	= pMsg->idPacket;
			char*	pBuf	= pMsg->buf;
			int		nMsgLen	= pMsg->nSize;
			ProcessNpcMsg(idNpc, idMsg, pBuf, nMsgLen);
		}
		break;
	case	WORLD_SHELLTALK:
		{
			char* pText = (char*)buf;
			m_pMsgPort->Send(MSGPORT_SHELL, SHELL_PRINTTEXT, STRING_TYPE(pText), pText);

			char szCmd[256] = "";
			if (sscanf(pText, "%s", szCmd) == 1)
			{
				if (0 == stricmp(szCmd, "setmaxplayer"))
				{
					int nMaxPlayers = 0;
					if (2 == sscanf(pText, "%s %d", szCmd, &nMaxPlayers))
					{
						extern DWORD g_dwMaxPlayer;
						InterlockedExchange((long*)&g_dwMaxPlayer, nMaxPlayers);
						{
							char szMsg[256] = "";
							sprintf(szMsg, "Set max player limit to %d", g_dwMaxPlayer);
							m_pMsgPort->Send(MSGPORT_SHELL, SHELL_PRINTTEXT, STRING_TYPE(szMsg), szMsg);
						}
					}
				}
				else if (0 == stricmp(szCmd, "kickoutcheat"))
				{
					int	nData = 0;
					if (2 == sscanf(pText, "%s %d", szCmd, &nData))
					{
						extern long	g_sKickoutCheat;
						long nOld = InterlockedExchange(&g_sKickoutCheat, nData);
					}
				}
				else if (0 == stricmp(szCmd, "kickoutall"))
				{
					OBJID idGmSocket = -1;
					m_pMsgPort->Send(MSGPORT_SOCKET, SOCKET_BREAKALLCONNECT, VARTYPE_INT, &idGmSocket);
				}
				else if (0 == stricmp(szCmd, "broadcast"))
				{
					char* pCmd = pText + strlen(szCmd);
					if(*pCmd == ' ')
						pCmd++;

					GameWorld()->QueryUserList()->BroadcastMsg(pCmd, NULL, NULL, 0x00FF0000, _TXTATR_GM);
				}
				else if (0 == stricmp(szCmd, "shutdown"))
				{
					GameWorld()->QueryUserList()->BroadcastMsg(STR_SHUTDOWN_NOTIFY, NULL, NULL, 0x00FF0000, _TXTATR_GM);

					char* pMsg = "Send shut down broadcast message.";
					m_pMsgPort->Send(MSGPORT_SHELL, SHELL_PRINTTEXT, STRING_TYPE(pMsg), pMsg);
				}
				else if (0 == stricmp(szCmd, "restartserver"))
				{
					extern long g_nServerClosed;
					if(g_nServerClosed)
					{
						extern long g_nRestart;
						g_nRestart = true;
					}
					else
					{
						LPCTSTR pMsg = "Please <kickoutall> before <restartserver>!";
						m_pMsgPort->Send(MSGPORT_SHELL, SHELL_PRINTTEXT, STRING_TYPE(pMsg), pMsg);
					}
				}
				else if (0 == stricmp(szCmd, "restartwindows"))
				{
					extern long g_nServerClosed;
					if(g_nServerClosed)
					{
						HANDLE hToken;
						TOKEN_PRIVILEGES tkp;

						if (!OpenProcessToken(GetCurrentProcess(), TOKEN_ADJUST_PRIVILEGES | TOKEN_QUERY, &hToken))
						{
							LOGERROR("OpenProcessToken");
							break;
						}

						LookupPrivilegeValue(NULL, SE_SHUTDOWN_NAME, &tkp.Privileges[0].Luid);
						tkp.PrivilegeCount = 1;
						tkp.Privileges[0].Attributes = SE_PRIVILEGE_ENABLED;

						AdjustTokenPrivileges(hToken, FALSE, &tkp, 0, (PTOKEN_PRIVILEGES)NULL, 0);

						if (GetLastError() != ERROR_SUCCESS)
						{
							LOGERROR("AdjustTokenPrivileges");
							break;
						}

#define EWX_FORCEIFHUNG      0x00000010
						if (!ExitWindowsEx(EWX_REBOOT | EWX_FORCEIFHUNG, 0))
						{
							LOGERROR("ExitWindowsEx");
							break;
						}

					}
					else
					{
						LPCTSTR pMsg = "Please <kickoutall> before <restartserver>!";
						m_pMsgPort->Send(MSGPORT_SHELL, SHELL_PRINTTEXT, STRING_TYPE(pMsg), pMsg);
					}
				}
			}
		}
		break;
	case	KERNEL_CLOSEKERNEL:
		{
			CLOSEKERNEL_PACKET0*	pPacket = (CLOSEKERNEL_PACKET0*)buf;
			SOCKET_ID	idSocket = pPacket->idSocket;
			LOGDEBUG("DEBUG: the world kernel got the close kernel message, SOCKET_ID[%u]", idSocket);
			::MyLogSave("syslog/track_login", "The world kernel got the close kernel message idSocket:%u type:%u desc:%s.", idSocket, pPacket->nReason, pPacket->szText);
#ifdef	NEW_LOGOUT
			g_UserList.LogoutUser(idSocket);
			m_pMsgPort->Send(MSGPORT_SOCKET, SOCKET_CLOSESOCKET, STRUCT_TYPE(CLOSEKERNEL_PACKET0), pPacket);
#else
			if(g_UserList.IsLoginMapGroup(idSocket))
			{
				for(int i = MSGPORT_MAPGROUP_FIRST; i < m_pMsgPort->GetSize(); i++)
					m_pMsgPort->Send(i, KERNEL_CLOSEKERNEL, VARTYPE_INT, &idSocket);
			}
			else
				m_pMsgPort->Send(MSGPORT_SOCKET, SOCKET_CLOSESOCKET, VARTYPE_INT, &idSocket);
#endif
		}
		break;
	case	KERNEL_CLOSENOTIFY:
		{
			CLOSEKERNEL_PACKET0*	pPacket = (CLOSEKERNEL_PACKET0*)buf;
			UserList()->RemovePendingLogin(pPacket->idSocket);
		}
		break;
	case	WORLD_CLOSESOCKET:
		{
#ifdef	NEW_LOGOUT
			ASSERT(!"WORLD_CLOSESOCKET");
#else
			SOCKET_ID	idSocket = *(SOCKET_ID*)buf;
			LOGDEBUG("DEBUG: the world kernel got the close network message, SOCKET_ID[%u]", idSocket);
			g_UserList.LogoutUser(idSocket);
			m_pMsgPort->Send(MSGPORT_SOCKET, SOCKET_CLOSESOCKET, VARTYPE_INT, &idSocket);
#endif
		}
		break;
	case	WORLD_SETPROCESSID:
		{
			CHANGE_USERDATA* pPakcet = (CHANGE_USERDATA*)buf;
			g_UserList.ChangeProcessID(pPakcet->idSocket, pPakcet->nData);
		}
		break;
	case	WORLD_USERNAMEMSG:
		{
			USERNAMEMSG_PACKET0*	pMsg = (USERNAMEMSG_PACKET0*)buf;
			SOCKET_ID	idSocket= pMsg->idSocket;
			OBJID	idMsg	= pMsg->idPacket;
			char*	pBuf	= pMsg->buf;
			int		nMsgLen	= pMsg->nSize;

			CPlayer* pPlayer = UserList()->GetPlayer(pMsg->szName);
			if(pPlayer)
			{
				if(!pPlayer->IsAgent())
					SendMsg(pPlayer->idSocket, idMsg, pBuf, nMsgLen);
				else
					SendNpcMsg(pPlayer->GetID(), idMsg, pBuf, nMsgLen);
			}
			else if(idMsg == _MSG_TALK && idSocket != SOCKET_NONE)
			{
				CPlayer* pSender = UserList()->GetPlayerBySocket(idSocket);
				if(pSender)
				{
					CMsgName	msg;
					if(msg.Create(25, pMsg->szName, 0))
						pSender->SendMsg(&msg);
				}
			}
		}
		break;
	case	WORLD_USERIDMSG:
		{
			USERIDMSG_PACKET0*	pMsg = (USERIDMSG_PACKET0*)buf;
			SOCKET_ID	idSocket= pMsg->idSocket;
			OBJID	idMsg	= pMsg->idPacket;
			char*	pBuf	= pMsg->buf;
			int		nMsgLen	= pMsg->nSize;
			CPlayer* pPlayer = UserList()->GetPlayer(pMsg->idUser);
			if(pPlayer)
			{
				if(!pPlayer->IsAgent())
					SendMsg(pPlayer->idSocket, idMsg, pBuf, nMsgLen);
				else
					SendNpcMsg(pPlayer->GetID(), idMsg, pBuf, nMsgLen);
			}
		}
		break;
	case	WORLD_LEVELUP:
		{
			if(buf)
			{
				OBJID idUser = ((OBJID*)buf)[0];
				CPlayer* pPlayer = GameWorld()->QueryUserList()->GetPlayer(idUser);
				IF_OK(pPlayer)
					pPlayer->m_nLevel	= ((int*)buf)[1];
			}
		}
		break;
	case	WORLD_QUERYFEE:
		{
			OBJID idAccount = *(OBJID*)buf;
			if(IsAccountLoginOK())
				SendQueryFee(idAccount, 0, 0, ((int*)buf)[1]);
		}
		break;
	case	WORLD_SENDTIME:
		{
			SOCKET_ID idSocket = *(SOCKET_ID*)buf;
			IF_OK(idSocket != SOCKET_NONE)
				UserList()->SendTimeToSocket(idSocket);
		}
		break;
	case	KERNEL_SUPERMANLIST:
		{
			VARIANT_SET0* pInfo  = (VARIANT_SET0*)buf;
			OBJID	idUser	= pInfo->IntParam(0);
			int		nNumber	= pInfo->IntParam(1);
			if(nNumber)
				UserList()->QuerySupermanList()->AddMember(idUser, nNumber);
			else
				UserList()->QuerySupermanList()->QueryMember(idUser);
		}
		break;
	case	KERNEL_QUERYSUPERMANLIST:
		{
			VARIANT_SET0* pInfo  = (VARIANT_SET0*)buf;
			OBJID	idUser	= pInfo->IntParam(0);
			int		nIndex	= pInfo->IntParam(1);
			OBJID	idAction	= pInfo->IntParam(2);
			int		nNumber	= pInfo->IntParam(3);
			UserList()->QuerySupermanList()->SendList(idUser, nIndex, nNumber, idAction);
		}
		break;
	case	WORLD_LOGINACCOUNT:
		SendAccount(m_szAccount, m_szPassword, m_szServer);
		break;
	case	WORLD_LOGINRECORD:
		if(buf)
			UserList()->ProcessLoginRecord(((OBJID*)buf)[1], *(SOCKET_ID*)buf);
		break;
	case	KERNEL_SUBUSER_READY:
		{
			OBJID	idUser	= ((OBJID*)buf)[0];
			DWORD	dwData	= ((DWORD*)buf)[1];
			CPlayer* pPlayer = UserList()->GetPlayer(idUser);
			if(!pPlayer)
				break;
			CMsgName	msgReady;
			IF_OK(msgReady.CreateHead(NAMEACT_SUBUSER_READYTOREGISTER, dwData))
				SendClientMsg(pPlayer->idSocket, &msgReady);
			pPlayer->ucSubUser	= 1;
		}
		break;
	case	KERNEL_SUBUSER_SWITCH:
		{
			CPlayer* pPlayer = UserList()->GetPlayer(((OBJID*)buf)[0]);
			if(pPlayer)	{ pPlayer->ucType = 1; SetLoginFlag(pPlayer->idSocket, 1); }
			pPlayer = UserList()->GetPlayer(((OBJID*)buf)[1]);
			if(pPlayer)	{ pPlayer->ucType = 0; SetLoginFlag(pPlayer->idSocket, 0); }
		}
		break;
	case	WORLD_LOGINBAN:
		{
			OBJID	idAccount	= ((OBJID*)buf)[0];
			time_t	tCurr		= time(NULL);
			g_setPunishBan.erase(idAccount);
			LOGINBAN_INFO	info = { idAccount, tCurr, ((int*)buf)[1] };
			g_setPunishBan.insert(CLoginBanSet::value_type(idAccount, info));
		}
		break;
	default:
		ASSERT(!"CWorldKernel::ProcessMsg()");
	}

	return true;
}

extern	char*	GetServerSetting();
struct SRVCONFIG_MK { char bufHead[0xC0]; int nSrvListenPort; };
inline SRVCONFIG_MK*	SrvConfig()		{ return (SRVCONFIG_MK*)GetServerSetting(); }

bool CWorldKernel::OnTimer(time_t tCurr)
{
	g_UserList.OnTimer(tCurr);
	g_setPwdBan.ClearTimeout();
	g_setPunishBan.ClearTimeout();

	if(m_tBusy.ToNextTime(60))
	{
		char	szMsg[256];
		sprintf(szMsg, "%s%d", "SERVER_BUSY", CMessagePort::GetQueueSize(MSGPORT_MAPGROUP_FIRST));
		CMsgTalk	msg;
		if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, szMsg, NULL, _COLOR_WHITE, _TXTATR_ENTRANCE))
			SendNpcMsg(ID_NONE, &msg);
	}

	if(m_tQueryFee.ToNextTime())
		SendQueryFee(ID_NONE, QueryUserList()->GetUserAmount(), 0, 103);

	return true;
}

#define SAFE_DELETE_MK(ptr) { if(ptr){ try{ delete ptr; }catch(...){ log_assert("SAFE_RELEASE", #ptr, __FILE__, __LINE__); } ptr = 0; } }
bool CWorldKernel::Release()
{
	g_UserList.LogoutAllUser();

	SAFE_RELEASE (m_pUserList);
	SAFE_RELEASE (m_pMapList);
	SAFE_RELEASE (m_pSynManager);

	SAFE_DELETE_MK (g_pUserTrace);

	m_pMsgPort->Close();

	GameWorld()->SendFee(ID_NONE, CMsgFee_A::SERVER_CLOSE);

	SAFE_RELEASE (m_setConnectClient);
	SAFE_RELEASE (m_setConnectAccount);

	SAFE_RELEASE (m_pDb);

	SAFE_RELEASE (m_pStrChecker);
	SAFE_RELEASE (m_pWorldConfig);

	delete this;
	return true;
}

bool CWorldKernel::ProcessClientMsg(SOCKET_ID idSocket, OBJID idMsg, const char *pbufMsg, int nSize, int nTrans, DWORD dwIP)
{
	if(idMsg == _MSG_NONE || !pbufMsg || nSize <= 0 || nSize >_MAX_MSGSIZE)
        return false;

	CNetMsg* pMsg	=CNetMsg::CreateClientMsg(m_idProcess, idSocket, idMsg, pbufMsg, nSize, nTrans, dwIP);
	if(pMsg)
	{
		try {
			pMsg->Process(this);
		}
		catch(...)
		{
			ASSERT(!"pMsg->Process(this);");
			::LogSave("exception catch at CGameSocket::ProcessMsg()! MsgType:%d, SocketID:%u", idMsg, idSocket);
		}
		delete pMsg;
	}

	return true;
}
bool CWorldKernel::ProcessAccountMsg(OBJID idMsg, const char *pbufMsg, int nSize, int nTrans)
{
	CNetMsg* pMsg	=CNetMsg::CreateAccountMsg(m_idProcess, idMsg, pbufMsg, nSize, nTrans);
	if(pMsg)
	{
		try {
			pMsg->Process(this);
		}
		catch(...)
		{
			ASSERT(!"ACCOUNT pMsg->Process(this);");
			::LogSave("ACCOUNT exception catch at CGameSocket::ProcessMsg()! MsgType:%d", idMsg);
		}
		delete pMsg;
	}
	return true;
}

bool CWorldKernel::SendMsg(CNetMsg* pNetMsg)
{
	ASSERT(pNetMsg);
	if(!pNetMsg)
		return false;

	if(pNetMsg->IsNpcMsg())
		return SendNpcMsg(pNetMsg->GetNpcID(), pNetMsg->GetType(), pNetMsg->GetBuf(), pNetMsg->GetSize());
	else if(pNetMsg->GetSocketID() == SOCKET_ACCOUNT)
		return SendAccountMsg(pNetMsg->GetType(), pNetMsg->GetBuf(), pNetMsg->GetSize());
	else
		return SendMsg(pNetMsg->GetSocketID(), pNetMsg->GetType(), pNetMsg->GetBuf(), pNetMsg->GetSize());
}

bool CWorldKernel::SendMsg(SOCKET_ID idSocket, OBJID idMsg, const char *pBuf, int nMsgLen)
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
		MESSAGESTR	bufPacket;
		SENDCLIENTMSG_PACKET0* pPacket = (SENDCLIENTMSG_PACKET0*)bufPacket;
		pPacket->idSocket	= idSocket;
		pPacket->idPacket	= idMsg;
		pPacket->nSize		= nMsgLen;
		memcpy(pPacket->buf, pBuf, nMsgLen);
		m_pMsgPort->Send(MSGPORT_SOCKET, SOCKET_SENDCLIENTMSG, STRUCT_TYPE(bufPacket), &bufPacket);
		return true;
	}
	catch(...)
	{
		ASSERT(!"catch");
		::LogSave("Error: exception catched in CGameSocket::SendMsg().");
		return false;
	}

	return true;
}

bool CWorldKernel::ProcessNpcMsg(OBJID idNpc, OBJID idMsg, const char *pbufMsg, int nSize, int nTrans)
{
	if(idMsg == _MSG_NONE || !pbufMsg || nSize <= 0 || nSize >_MAX_MSGSIZE)
        return false;

	CNetMsg* pMsg	=CNetMsg::CreateNpcMsg(m_idProcess, idNpc, idMsg, pbufMsg, nSize, nTrans);
	if(pMsg)
	{
		try {
			pMsg->Process(this);
		}
		catch(...)
		{
			ASSERT(!"pMsg->Process(this);");
			::LogSave("exception catch at CGameSocket::ProcessMsg()! MsgType:%d, NPCID:%u", idMsg, idNpc);
		}
		delete pMsg;
	}

	return true;
}

bool CWorldKernel::SendNpcMsg(CNetMsg* pNetMsg)
{
	ASSERT(pNetMsg);
	if(!pNetMsg)
		return false;

	return SendNpcMsg(pNetMsg->GetNpcID(), pNetMsg->GetType(), pNetMsg->GetBuf(), pNetMsg->GetSize());
}

bool CWorldKernel::SendAccountMsg(CNetMsg* pMsg)
{
	CHECKF(pMsg);

	return SendAccountMsg(pMsg->GetType(), pMsg->GetBuf(), pMsg->GetSize());
}

bool CWorldKernel::SendAccountMsg(OBJID idMsg, const char *pBuf, int nMsgLen)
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
		MESSAGESTR	bufPacket;
		SENDACCOUNTMSG_PACKET0* pPacket = (SENDACCOUNTMSG_PACKET0*)bufPacket;
		pPacket->idPacket	= idMsg;
		pPacket->nSize		= nMsgLen;
		memcpy(pPacket->buf, pBuf, nMsgLen);
		m_pMsgPort->Send(MSGPORT_SOCKET, SOCKET_SENDACCOUNTMSG, STRUCT_TYPE(bufPacket), &bufPacket);
		return true;
	}
	catch(...)
	{
		ASSERT(!"catch");
		::LogSave("Error: exception catched in CGameSocket::SendMsg().");
		return false;
	}

	return true;
}

bool CWorldKernel::SendNpcMsg(OBJID idNpc, OBJID idMsg, const char *pBuf, int nMsgLen)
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
		MESSAGESTR	bufPacket;
		SENDNPCMSG_PACKET0* pPacket = (SENDNPCMSG_PACKET0*)bufPacket;
		pPacket->idNpc		= idNpc;
		pPacket->idPacket	= idMsg;
		pPacket->nSize		= nMsgLen;
		memcpy(pPacket->buf, pBuf, nMsgLen);
		m_pMsgPort->Send(MSGPORT_SOCKET, SOCKET_SENDNPCMSG, STRUCT_TYPE(bufPacket), &bufPacket);
		return true;
	}
	catch(...)
	{
		ASSERT(!"catch");
		::LogSave("Error: exception catched in CGameSocket::SendMsg().");
		return false;
	}

	return true;
}

bool CWorldKernel::CloseSocket(SOCKET_ID idSocket)
{
	m_pMsgPort->Send(MSGPORT_SOCKET, SOCKET_BREAKCONNECT, VARTYPE_INT, &idSocket);

	if(idSocket == m_idNpcSocket)
	{
		LOGMSG("CWorldKernel::CloseSocket break npc connect!", idSocket);
		m_idNpcSocket	= SOCKET_NONE;
	}

	return true;
}

bool CWorldKernel::SendClientMsg(SOCKET_ID idSocket, CNetMsg* pMsg)
{
#ifdef _MYDEBUG
	::LogMsg("SendMsg:%d, size:%d", m_unMsgType, m_unMsgSize);

#endif

	pMsg->AppendInfo(MSGPORT_WORLD, idSocket, ID_NONE);
    return SendMsg(pMsg);
}

bool CWorldKernel::SendNpcMsg(OBJID idNpc, CNetMsg* pMsg)
{
#ifdef _MYDEBUG
	::LogMsg("SendMsg:%d, size:%d", m_unMsgType, m_unMsgSize);

#endif

	pMsg->AppendInfo(MSGPORT_WORLD, SOCKET_NONE, idNpc);
    return SendNpcMsg(pMsg);
}

bool CWorldKernel::PrintText			(LPCTSTR szText)
{
	return m_pMsgPort->Send(MSGPORT_SHELL, SHELL_PRINTTEXT, STRING_TYPE(szText), szText);
}

bool CWorldKernel::ChangeCode(SOCKET_ID idSocket, DWORD dwData)
{
	CHANGE_USERDATA	st;
	st.idSocket		= idSocket;
	st.nData		= dwData;
	return m_pMsgPort->Send(MSGPORT_SOCKET, SOCKET_CHANGECODE, STRUCT_TYPE(CHANGE_USERDATA), &st);
}

bool CWorldKernel::SendAccount(LPCTSTR szAccount, LPCTSTR szPassword, LPCTSTR szServer)
{
	CMsgAccount_A	msg;
	IF_OK(msg.Create(szAccount, szPassword, szServer, SrvConfig()->nSrvListenPort))
		SendAccountMsg(&msg);

	return true;
}

bool CWorldKernel::SendLogin(OBJID idAccount, DWORD dwCheckData, int usVersion, LPCTSTR szUserName)
{
	CMsgLogin_A	msg;
	IF_OK(msg.Create(idAccount, dwCheckData, usVersion, szUserName))
		SendAccountMsg(&msg);

	return true;
}

bool CWorldKernel::SendFee(OBJID idAccount, int nType)
{
	CMsgFee_A	msg;
	IF_OK(msg.Create(idAccount, nType))
		SendAccountMsg(&msg);

	return true;
}

bool CWorldKernel::SendQueryFee(OBJID idAccount, DWORD dwData, int nTime, int ucType)
{
	CMsgQueryFee_A	msg;
	IF_OK(msg.Create(idAccount, ucType, dwData, nTime))
		SendAccountMsg(&msg);

	return true;
}

bool CWorldKernel::SendPCNumber(OBJID idAccount, LPCTSTR lpcszPCNumber)
{
	CHECKF(lpcszPCNumber && strlen(lpcszPCNumber) > 0);

	return true;
}

void CWorldKernel::ProcessLogin(OBJID idAccount, DWORD dwCheckData, int usVersion, LPCTSTR szUserName)
{
	if(idAccount == ID_NONE)
	{
		PrintText("Account server login failed!");
		return;
	}

	m_idServer	= idAccount;
	PrintText("Account server login OK.");
	SendLogin(idAccount, dwCheckData, usVersion, szUserName);
	m_nState = STATE_NORMAL;
}

static char		s_szToken[33];
const int		MAX_TOKENSIZE	= 32;
static const char* SkipSpace(const char* pText);
static char* GetToken(char** ppCursor)
{
	s_szToken[0]	= 0;
	if(*ppCursor == NULL)
		return NULL;
	char* p = (char*)SkipSpace(*ppCursor);
	if(p == NULL)
		return NULL;

	int	nLen = 0;
	do
	{
		if(nLen < MAX_TOKENSIZE)
			s_szToken[nLen++]	= *p;
	} while(*(++p) > ' ');
	if(nLen == MAX_TOKENSIZE)
	{
		LOGERROR("Token exceeded %i chars, discarded.\n", nLen);
		nLen	= 0;
	}
	s_szToken[nLen]	= 0;
	*ppCursor	= p;
	return s_szToken;
}

static const char* SkipSpace(const char* pText)
{
	while(*pText <= ' ')
	{
		if(*pText == 0)
			return NULL;
		pText++;
	}
	return pText;
}

bool CWorldKernel::ProcessConnect(OBJID idAccount, DWORD dwData, LPCTSTR szInfo)
{
	int		nVipLevel	= 0;
	int		nState		= 0;
	char*	pCursor		= (char*)szInfo;
	char*	pToken		= GetToken(&pCursor);
	if(pToken[0])
	{
		if(strcmp(pToken, "vip") == 0)
		{
			pToken	= GetToken(&pCursor);
			if(pToken[0])
				nVipLevel	= atoi(pToken);
		}
		else
		{
			nVipLevel	= atoi(pToken);
			pToken	= GetToken(&pCursor);
			if(pToken[0])
				nState	= atoi(pToken);
		}
	}

	extern DWORD g_dwMaxPlayer;
	if(GameWorld()->QueryUserList()->GetUserAmount() >= g_dwMaxPlayer && idAccount > MAX_GM_ID && nVipLevel == 0)
	{
		GameWorld()->SendFee(idAccount, CMsgFee_A::SERVER_FULL);
		return false;
	}

	bool	bNew = true;
	CConnectUser* pConnect = m_setConnectClient->GetObj(idAccount);
	if(pConnect)
	{
		if(pConnect->IsValid() && pConnect->CheckData(dwData))
		{
			LOGIN_INFO	info;
			info.idAccount	= pConnect->GetID();
			info.idSocket	= pConnect->GetSocketID();
			SafeCopy(info.szInfo, szInfo, _MAX_NAMESIZE);
			info.nVipLevel	= nVipLevel;
			info.nState		= nState;
			info.dwIP		= pConnect->GetIP();
			info.dwData		= dwData;
			if(LoginUser(&info))
				bNew = false;
		}
		m_setConnectClient->DelObj(idAccount);
	}

	if(!bNew)
		return false;

	pConnect = CConnectUser::CreateNew();
	CHECKF(pConnect->Create(idAccount, dwData, szInfo, SOCKET_NONE, nVipLevel, nState));
	m_setConnectAccount->DelObj(idAccount);
	m_setConnectAccount->AddObj(pConnect);

	return false;
}

bool CWorldKernel::ClientConnect(OBJID idAccount, DWORD dwData, LPCTSTR szInfo, SOCKET_ID idSocket, DWORD dwIP)
{
	CHECKF(idSocket != SOCKET_NONE);

	bool	bNew = true;
	CConnectUser* pConnect = m_setConnectAccount->GetObj(idAccount);
	if(pConnect)
	{
		extern DWORD g_dwMaxPlayer;
		if(UserList()->GetUserAmount() >= g_dwMaxPlayer && idAccount > MAX_GM_ID && pConnect->GetVipLevel() == 0)
		{
			CMsgTalk msg;
			if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, "Error: the server is full. Please re-log in later!", NULL, _COLOR_WHITE, _TXTATR_ENTRANCE))
				SendClientMsg(idSocket, &msg);
			GameWorld()->SendFee(idAccount, CMsgFee_A::FEE_END);
			return false;
		}

		if(pConnect->IsValid() && pConnect->CheckData(dwData))
		{
			LOGIN_INFO	info;
			info.idAccount	= pConnect->GetID();
			info.idSocket	= idSocket;
			SafeCopy(info.szInfo, pConnect->GetInfo(), _MAX_NAMESIZE);
			info.nVipLevel	= pConnect->GetVipLevel();
			info.nState		= pConnect->GetState();
			info.dwIP		= dwIP;
			info.dwData		= dwData;
			if(LoginUser(&info))
				bNew = false;
		}
		m_setConnectAccount->DelObj(idAccount);
	}

	if(!bNew)
		return false;

	pConnect = CConnectUser::CreateNew();
	CHECKF(pConnect->Create(idAccount, dwData, szInfo, idSocket, 0, 0, dwIP));
	m_setConnectClient->DelObj(idAccount);
	m_setConnectClient->AddObj(pConnect);

	return false;
}

void CWorldKernel::ProcessFee(OBJID idAccount, int nType)
{
	switch(nType)
	{
	case	CMsgFee_A::HEARTBEAT:
		SendFee(idAccount, CMsgFee_A::HEARTBEAT);
		break;
	case	CMsgFee_A::FEE_KICKOUT:
		LOGMSG("DEBUG: the account server kicked out account[%u]", idAccount);
		KickOutAccount(idAccount, STR_LOGIN_ANOTHER);
		break;
	default:
		break;
	}

}

enum { c_typeNone = 0, c_typePoint, c_typeTime, c_typeNetBarPoint, c_typeNetBarTime, c_typeISP, c_typeFree, c_typeAll };
void CWorldKernel::ProcessQueryFee(OBJID idAccount, DWORD dwData, int nTime, int ucType)
{
	CPlayer*  pUser	=UserList()->GetPlayerByAccountID(idAccount);
	if(pUser)
	{
		char szMsg[1024] = STR_FEETYPE_KNOWN;
		switch(ucType)
		{
		case	c_typePoint:
			sprintf(szMsg, STR_FEETYPE_HOUR, dwData/20, (dwData/2)%10);
			break;
		case	c_typeTime:
			sprintf(szMsg, STR_FEETYPE_MONTH, nTime/10000, (nTime/100) % 100, nTime % 100);
			break;
		case	c_typeNetBarPoint:
			sprintf(szMsg, STR_FEETYPE_BARHOUR, dwData);
			break;
		case	c_typeNetBarTime:
			sprintf(szMsg, STR_FEETYPE_BARMONTH, dwData);
			break;
		case	c_typeISP:
			sprintf(szMsg, STR_FEETYPE_ISP, dwData);
			break;
		case	c_typeFree:
			sprintf(szMsg, "Payment type: free forever.", dwData);
			break;
		case	100:
			UserList()->PostMapGroup10021(pUser, dwData);
			return;
		case	101:
			UserList()->PostMapGroup10023(pUser, dwData);
			return;
		case	104:
		case	105:
		case	106:
			{
				CPlayer* pMain = UserList()->GetPlayerByAccountID(idAccount);
				if(!pMain)
					break;
				OBJID	idAcc	= pMain->m_idAccount;
				for(int i = 0; i < UserList()->GetUserSetSize(); i++)
				{
					CPlayer* pRole = UserList()->GetPlayerByIndex(i);
					if(pRole && pRole->m_idAccount == idAcc)
					{
						struct { int nAmount; OBJID idUser; int nType; DWORD dwData; int nTime; } st;
						st.nAmount	= 1;
						st.idUser	= pRole->GetID();
						st.nType	= ucType - 104;
						st.dwData	= dwData;
						st.nTime	= nTime;
						UserList()->PostMapGroup10024(&st, sizeof(st));
					}
				}
			}
			break;
		case	108:
			if(dwData && (nTime == 1 || nTime == 2))
			{
				CMsgTalk	msg;
				if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, "ip", NULL, dwData, _TXTATR_NORMAL+115))
					pUser->SendMsg(&msg);
				LOGMSG("DEBUG: the account server kicked out account[%u] reason[%u]", idAccount, nTime);
				KickOutSocket(pUser->idSocket);
			}
			else if(nTime == 4)
			{
				CMsgTalk	msg;
				if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, "chgpwd", NULL, dwData, _TXTATR_NORMAL+115))
					pUser->SendMsg(&msg);
				LOGMSG("DEBUG: [password changed] the account server kicked out account[%u]", idAccount);
				KickOutSocket(pUser->idSocket);
			}
			else if(nTime == 5)
			{
				CMsgTalk	msg;
				if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, "freeze", NULL, dwData, _TXTATR_NORMAL+115))
					pUser->SendMsg(&msg);
				LOGMSG("DEBUG: [ban requested] the account server kicked out account[%u]", idAccount);
				KickOutSocket(pUser->idSocket);
			}
			else
			{
				LOGMSG("DEBUG: the account server kicked out account[%u] dwData[%u]", idAccount, dwData);
				KickOutAccount(idAccount, STR_LOGIN_ANOTHER);
			}
			break;
		case	111:
		case	112:
		case	113:
			{
				PENDING_MAPGROUP	st;
				st.idKey	= idAccount;
				st.dwData1	= pUser->GetID();
				st.dwData2	= 0;
				st.dwData3	= (USHORT)ucType;
				UserList()->PostMapGroup10027(&st, sizeof(st));
			}
			break;
		case	114:
			{
				PENDING_MAPGROUP	st;
				st.idKey	= idAccount;
				st.dwData1	= pUser->GetID();
				st.dwData2	= nTime;
				st.dwData3	= (USHORT)ucType;
				UserList()->SetPendingMapGroup(&st);
			}
			break;
		default:
			return;
		}

		CMsgTalk	msg;
		IF_OK(msg.Create(SYSTEM_NAME, pUser->GetName(), szMsg))
			pUser->SendMsg(&msg);

	}
	else
	{
		switch(ucType)
		{
		case	104:
		case	105:
		case	106:
			UserList()->SetLoginRecord(idAccount, ucType - 104, dwData, nTime);
			return;
		case	111:
		case	112:
		case	113:
			{
				PENDING_MAPGROUP	st;
				st.idKey	= idAccount;
				st.dwData1	= ID_NONE;
				st.dwData2	= 0;
				st.dwData3	= (USHORT)ucType;
				UserList()->PostMapGroup10027(&st, sizeof(st));
			}
			return;
		case	114:
			{
				PENDING_MAPGROUP	st;
				st.idKey	= idAccount;
				st.dwData1	= ID_NONE;
				st.dwData2	= nTime;
				st.dwData3	= (USHORT)ucType;
				UserList()->SetPendingMapGroup(&st);
			}
			return;
		default:
			return;
		}
	}
}

IWorld* IWorld::CreateNew()
{
	return (IWorld*)new CWorldKernel;
}

bool CWorldKernel::CreateSyndicate		(const CreateSyndicateInfo* pInfo)
{
	for(int i = MSGPORT_MAPGROUP_FIRST; i < GameWorld()->GetMsgPort()->GetSize(); i++)
	{
		m_pMsgPort->Send(i, KERNEL_CREATESYNDICATE, STRUCT_TYPE(CreateSyndicateInfo), pInfo);
	}
	return true;
}

bool CWorldKernel::DestroySyndicate	(OBJID idSyn, OBJID idTarget)
{
	OBJID	setID[2];
	setID[0]	= idSyn;
	setID[1]	= idTarget;
	for(int i = MSGPORT_MAPGROUP_FIRST; i < GameWorld()->GetMsgPort()->GetSize(); i++)
	{
		m_pMsgPort->Send(i, KERNEL_DESTROYSYNDICATE, STRUCT_TYPE(setID), &setID);
	}
	return true;
}

bool CWorldKernel::CombineSyndicate(OBJID idSyn, OBJID idTarget)
{
	OBJID	setID[2];
	setID[0]	= idSyn;
	setID[1]	= idTarget;
	for(int i = MSGPORT_MAPGROUP_FIRST; i < GameWorld()->GetMsgPort()->GetSize(); i++)
	{
		m_pMsgPort->Send(i, KERNEL_COMBINESYNDICATE, STRUCT_TYPE(setID), &setID);
	}
	return true;
}

bool CWorldKernel::ChangeSyndicate		(const SynFuncInfo0* pFuncInfo)
{
	for(int i = MSGPORT_MAPGROUP_FIRST; i < GameWorld()->GetMsgPort()->GetSize(); i++)
	{
		m_pMsgPort->Send(i, KERNEL_CHANGESYNDICATE, BUFFER_TYPE(pFuncInfo->nSize), pFuncInfo);
	}
	return true;
}

enum { CONFIGDATA_NAME=1, CONFIGDATA_DATA, CONFIGDATA_STRING };
bool CWorldKernel::LoadConfig(IDatabase *pDb)
{
	return true;
}

bool CWorldKernel::LoginUser(const LOGIN_INFO* pInfo)
{
	OBJID	idAccount	= pInfo->idAccount;
	if(!GameWorld()->QueryWorldConfig()->IsOpen() && !GameWorld()->QueryWorldConfig()->IsAllowedIP(pInfo->dwIP))
	{
		CMsgTalk msg;
		if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, "The server has not started!", NULL, _COLOR_WHITE, _TXTATR_ENTRANCE))
			SendClientMsg(pInfo->idSocket, &msg);
		KickOutAccount(idAccount, "The server is not open yet!");
		LOGWARNING("[kickout]Disable login. account_id[%u] type[%d]. Reason: %s", pInfo->idAccount, pInfo->ucType, "The server is not open yet!");
		return false;
	}

	if(pInfo->ucType == 0)
	{
		if(UserList()->GetPlayerByAccountID(idAccount))
		{
			KickOutAccount(idAccount, STR_LOGIN_AGAIN);
			CMsgTalk msg;
			if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, "The same character is already in the game. Login failed. ", NULL, _COLOR_WHITE, _TXTATR_ENTRANCE))
				SendClientMsg(pInfo->idSocket, &msg);
			return false;
		}
	}

	if(g_setPunishBan.find(idAccount) != g_setPunishBan.end())
	{
		CMsgName	msg;
		IF_OK(msg.CreateHead(NAMEACT_DISABLE_LOGIN_BY_GIVEBACK_PROC,0))
			SendClientMsg(pInfo->idSocket, &msg);
		char	szMsg[256];
		sprintf(szMsg, "[kickout]Punish Disable login. account_id[%u].", pInfo->idAccount);
		UserList()->KickOutAccount(pInfo->idAccount, szMsg);
		return false;
	}

	if(g_setPwdBan.find(idAccount) != g_setPwdBan.end())
	{
		CMsgName	msg;
		if(msg.Create(52, "", 2))
			SendClientMsg(pInfo->idSocket, &msg);
		char	szMsg[256];
		sprintf(szMsg, "[kickout]Disable login. account_id[%u].", pInfo->idAccount);
		UserList()->KickOutAccount(pInfo->idAccount, szMsg);
		return false;
	}

	int ret = UserList()->LoginUser(idAccount, pInfo->idSocket, pInfo->szInfo, pInfo->nVipLevel, pInfo->nState, pInfo->dwIP,
										pInfo->ucType, pInfo->dwData, pInfo->idPlayer);
	if (ret == LOGIN_OK)
	{
		CPlayer* pPlayer = UserList()->GetPlayerBySocket(pInfo->idSocket);
		IF_OK(pPlayer)
		{
			if(!pPlayer->IsPwdSetted() || pPlayer->ucType)	pPlayer->LoginToMapGroup();
		}
		return true;
	}
	else if(ret == LOGIN_BAN)
	{
		CMsgTalk msg;
		if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, "Error: insufficient balance. Please recharge soon! ", NULL, _COLOR_WHITE, _TXTATR_ENTRANCE))
			SendClientMsg(pInfo->idSocket, &msg);
		return false;
	}

	AddLoginInfo(*pInfo);
	RESUME_INFO	infoResume;
	if(g_UserList.CanResume(idAccount, &infoResume))
	{
		CMsgResumePlayer msgResume;
		IF_OK(msgResume.Create(idAccount, infoResume.usLev, infoResume.usProfession, infoResume.szName))
		{
			SendClientMsg(pInfo->idSocket, &msgResume);
			return true;
		}
	}
	{
		CMsgTalk msg;
		if (msg.Create(SYSTEM_NAME, ALLUSERS_NAME, NEW_ROLE_STR, NULL, _COLOR_WHITE, _TXTATR_ENTRANCE))
			SendClientMsg(pInfo->idSocket, &msg);
	}
	return true;
}

void CWorldKernel::AddLoginInfo(const LOGIN_INFO& info)
{
	CHECK(info.idAccount != ID_NONE);
	DelLoginInfo(info.idSocket);
	m_setLoginInfo.push_back(info);
}

void CWorldKernel::DelLoginInfo(int idSocket)
{
	CHECK(idSocket != SOCKET_NONE);
	for(LOGININFO_SET::iterator it = m_setLoginInfo.begin(); it != m_setLoginInfo.end(); it++)
	{
		if(it->idSocket == idSocket)
		{
			m_setLoginInfo.erase(it);
			return;
		}
	}
}

bool CWorldKernel::GetLoginInfo(int idSocket, LOGIN_INFO* pInfo)
{
	CHECKF(pInfo);

	for(LOGININFO_SET::iterator it = m_setLoginInfo.begin(); it != m_setLoginInfo.end(); it++)
	{
		if(it->idSocket == idSocket)
		{
			*pInfo	= *it;
			return true;
		}
	}
	return false;
}

bool CWorldKernel::SetLoginFlag(int idSocket, UCHAR ucFlag)
{
	for(LOGININFO_SET::iterator it = m_setLoginInfo.begin(); it != m_setLoginInfo.end(); it++)
	{
		if(it->idSocket == idSocket)
		{
			it->ucType	= ucFlag;
			return true;
		}
	}
	return false;
}

bool CWorldKernel::KickOutAccount(OBJID idAccount, LPCTSTR szText)
{
	CHECKF(szText);

	LOGERROR(szText);
	GameWorld()->SendFee(idAccount, CMsgFee_A::FEE_END);
	UserTrace()->KickOut(idAccount);

	CPlayer* pPlayer = UserList()->GetPlayerByAccountID(idAccount);
	if(!pPlayer)
		return false;

	{
		CMsgTalk	msg;
		if(msg.Create(SYSTEM_NAME, ALLUSERS_NAME, (char*)szText, NULL, _COLOR_WHITE, _TXTATR_REGISTER))
			pPlayer->SendMsg(&msg);
	}

	for(int i = 0; i < UserList()->GetUserSetSize(); i++)
	{
		CPlayer* p = UserList()->GetPlayerByIndex(i);
		if(p && p->m_idAccount == idAccount && p->GetID() != pPlayer->GetID())
		{
			if(!GetSocketInterface()->CloseSocket(p->idSocket))
				LOGERROR("[kickout error]. account_id[%u] playerid[%u].", idAccount, p->GetID());
		}
	}
	return GetSocketInterface()->CloseSocket(pPlayer->idSocket);
}

bool CWorldKernel::KickOutSocket(SOCKET_ID idSocket)
{
	CPlayer* pPlayer = UserList()->GetPlayerBySocket(idSocket);
	if(pPlayer && !pPlayer->ucType)
	{
		for(int i = 0; i < UserList()->GetUserSetSize(); i++)
		{
			CPlayer* p = UserList()->GetPlayerByIndex(i);
			if(p && p->m_idAccount == pPlayer->m_idAccount && p->idSocket != idSocket)
				GameWorld()->GetSocketInterface()->CloseSocket(p->idSocket);
		}
	}
	return GetSocketInterface()->CloseSocket(idSocket);
}
