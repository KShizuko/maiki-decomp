#define _WINSOCKAPI_
#define FD_SETSIZE      2048
#include <winsock2.h>
#include <windows.h>
#pragma	warning(disable:4786)
#include "define.h"
#include "protocol.h"
#include "LinkCipher.h"
#include "SSocket.h"
#include "I_Shell.h"
#include "ServerSocket.h"
#include "I_MessagePort.h"
#include "basefunc.h"
#include "NetConnect.h"
#include "ClientSocket.h"
#include "Analyst.h"

#define		MAX_USERSIZE	(FD_SETSIZE - 48)

extern	char*	GetServerSetting();
const	int		SETTING_ACCOUNTIP		= 0x00;
const	int		SETTING_ACCOUNTPORT		= 0x40;
const	int		SETTING_LISTENPORT		= 0xC0;

bool CSocketKernel::Create(IMessagePort* pPort)
{
	m_idNpcSocket = SOCKET_NONE;
	m_pMsgPort = pPort;
	m_pMsgPort->Open();

	if(!ServerSocketInit())
		return false;

	m_nAccountState	= ACCSTATE_NONE;
	m_pConnectMgr	= new CNetConnect;
	if(m_pConnectMgr)
		m_pConnectMgr->Init(MAX_USERSIZE+1);

	m_pAccSocket	= new CClientSocket(true);
	m_pListen		= (IListenSocket*)new CListenSocket;
	CHECKF(m_pAccSocket && m_pListen);

	if(!m_pListen->Listen(*(int*)(GetServerSetting() + SETTING_LISTENPORT), SOCKET_SENDBUFSIZE, 0))
		return false;

	char	szIP[IPSTR_SIZE];
	SafeCopy(szIP, GetServerSetting() + SETTING_ACCOUNTIP, IPSTR_SIZE);
	if(m_pAccSocket->Open(szIP, *(int*)(GetServerSetting() + SETTING_ACCOUNTPORT), 0, SOCKET_ACCOUNTBUFSIZE, SOCKET_ACCOUNTBUFSIZE))
		m_nAccountState	= ACCSTATE_CONNECT;

	return true;
}

bool CSocketKernel::ProcessMsg(OBJID idPacket, void* buf, int nType, int nFrom)
{
	switch(idPacket)
	{
	case	SOCKET_CLOSESOCKET:
		{
			const CLOSESOCKET_PACKET0*	pPack = (CLOSESOCKET_PACKET0*)buf;
			SOCKET_ID	idSocket	= pPack->idSocket;
			::MyLogSave("syslog/track_login", "SocketKernel SOCKET_CLOSESOCKET. SOCKET_ID[%u] TYPE:[%u] desc[%s].", idSocket, pPack->nType, pPack->szDesc);

			if(m_pConnectMgr->GetSocket(idSocket))
			{
				m_pConnectMgr->Remove(idSocket);
				if(m_idNpcSocket == idSocket)
				{
					LOGDUMP("m_idNpcSocket(%d) = SOCKET_NONE", m_idNpcSocket);
					m_idNpcSocket = SOCKET_NONE;

					char*	pText = "NPC server broken connect.";
					m_pMsgPort->Send(MSGPORT_SHELL, SHELL_PRINTTEXT, STRING_TYPE(pText), pText);
				}
			}
		}
		break;
	case	SOCKET_SETPROCESSID:
		{
			const CHANGE_USERDATA*	pPack = (CHANGE_USERDATA*)buf;
			CONNECT* pConnect = m_pConnectMgr->Find(pPack->idSocket);
			if(pConnect && pConnect->pSocket
					&& !m_pConnectMgr->IsNetBreakFlag(pPack->idSocket) )
				pConnect->idProcess = pPack->nData;
			else
			{
				CLOSEKERNEL_PACKET0	info;
				info.idSocket	= pPack->idSocket;
				info.nReason	= 3;
				info.szText[0]	= 0;
				SafeCopy(info.szText, "From SocketKernel::SOCKET_SETPROCESSID", sizeof(info.szText));
				m_pMsgPort->Send(nFrom, KERNEL_CLOSEKERNEL, STRUCT_TYPE(info), &info);
			}
		}
		break;
	case	SOCKET_SENDCLIENTMSG:
		{
			const SENDCLIENTMSG_PACKET0* pPack = (SENDCLIENTMSG_PACKET0*)buf;
			IServerSocket* pSocket = m_pConnectMgr->GetSocket(pPack->idSocket);
			if(!pSocket)
				break;

			char buf[MAX_PACKETSIZE];
			int	nNetPacketSize = UnitePacket(buf, MAX_PACKETSIZE, pPack->idPacket, pPack->buf, pPack->nSize);
			ASSERT(nNetPacketSize);
			if(nNetPacketSize)
			{
#ifdef	PALED_DEBUG
				OBJID	idPacket = *((unsigned short*)buf + 1);
				char	szText[256];
				sprintf(szText, "VVV sent message %u", idPacket);
				m_pMsgPort->Send(MSGPORT_SHELL, SHELL_PRINTTEXT, STRING_TYPE(szText), szText);
#endif
				clock_t	clkDebug = clock();
				pSocket->SendPacket(buf, nNetPacketSize);
				{
					extern struct STAT_STRUCT	g_stat;
					InterlockedExchangeAdd(&g_stat.nSocketBytes, nNetPacketSize);

				}
			}
		}
		break;
	case	SOCKET_SENDNPCMSG:
		{
			const SENDNPCMSG_PACKET0* pPack = (SENDNPCMSG_PACKET0*)buf;
			OBJID	idNpc = pPack->idNpc;
			if(m_idNpcSocket != SOCKET_NONE)
			{
				char buf[MAX_PACKETSIZE];
				int	nLen = UniteNpcPacket(buf, MAX_PACKETSIZE, pPack->idPacket, pPack->buf, pPack->nSize, idNpc);
				ASSERT(nLen);
				if(nLen)
				{
#ifdef	DUMP_NPC_MSG
					OBJID	idPacket = *((unsigned short*)buf + 1);
					char	szText[256];
					sprintf(szText, "VVV sent NPC message %u", idPacket);
					m_pMsgPort->Send(MSGPORT_SHELL, SHELL_PRINTTEXT, STRING_TYPE(szText), szText);
#endif
					IServerSocket* pSocket = m_pConnectMgr->GetSocket(m_idNpcSocket);
					if(!pSocket)
						break;
					clock_t	clkDebug = clock();
					pSocket->SendPacket(buf, nLen);
					{
						extern struct STAT_STRUCT	g_stat;
						InterlockedExchangeAdd(&g_stat.nNpcSocketBytes, nLen);

					}
				}
				break;
			}
		}
		break;
	case	SOCKET_SENDCLIENTMSG_LIST:
		{
			const SENDCLIENTMSG_LIST_PACKET0* pPack = (SENDCLIENTMSG_LIST_PACKET0*)buf;
			const SOCKET_ID* pSetSocket = (const SOCKET_ID*)(pPack->buf + pPack->nSize);
			char buf[MAX_PACKETSIZE];
			int	nNetPacketSize = UnitePacket(buf, MAX_PACKETSIZE, pPack->idPacket, pPack->buf, pPack->nSize);
			IF_NOT(nNetPacketSize > 0)
				break;

			for(int i = 0; i < pPack->nAmount; i++)
			{
				IServerSocket* pSocket = m_pConnectMgr->GetSocket(pSetSocket[i]);
				if(pSocket)
				{
					clock_t	clkDebug = clock();
					pSocket->SendPacket(buf, nNetPacketSize);
					{
						extern struct STAT_STRUCT	g_stat;
						InterlockedExchangeAdd(&g_stat.nSocketBytes, nNetPacketSize);
					}
				}
			}
		}
		break;
	case	SOCKET_SENDALLCLIENTMSG:
		{
			const SENDALLCLIENTMSG_PACKET0* pPack = (SENDALLCLIENTMSG_PACKET0*)buf;
			char buf[MAX_PACKETSIZE];
			int	nNetPacketSize = UnitePacket(buf, MAX_PACKETSIZE, pPack->idPacket, pPack->buf, pPack->nSize);
			IF_NOT(nNetPacketSize > 0)
				break;

			int	idExcept = SOCKET_NONE;
			if(pPack->bExcept > 0)
				idExcept = *(const SOCKET_ID*)(pPack->buf + pPack->nSize);
			for(int i = 0; i < m_pConnectMgr->GetCount(); i++)
			{
				if(i == m_idNpcSocket || i == idExcept)
					continue;

				IServerSocket* pSocket = m_pConnectMgr->GetSocket(i);
				if(pSocket)
				{
					pSocket->SendPacket(buf, nNetPacketSize);
					{
						extern struct STAT_STRUCT	g_stat;
						InterlockedExchangeAdd(&g_stat.nSocketBytes, nNetPacketSize);
					}
				}
			}
		}
		break;
	case	SOCKET_SETNPCSOCKETID:
		{
			SOCKET_ID	idSocket = *(SOCKET_ID*)buf;

			IServerSocket* pSocket = NULL;
			if(idSocket != m_idNpcSocket && m_idNpcSocket != SOCKET_NONE && (pSocket = m_pConnectMgr->GetSocket(m_idNpcSocket)))
			{
				LOGDUMP("m_idNpcSocket(%d)->Close()", m_idNpcSocket);
				pSocket->Close();
				LOGWARNING("NPC server logged in again, the former SOCKET is disconnected!");
			}

			LOGDUMP("m_idNpcSocket(%d) = idSocket(%d)", m_idNpcSocket, idSocket);
			m_idNpcSocket = idSocket;
			LOGMSG("The NPC server's SOCKET index is %u.", idSocket);
			if(pSocket = m_pConnectMgr->GetSocket(m_idNpcSocket))
				pSocket->SetBufSize(SOCKET_NPCBUFSIZE, SOCKET_NPCBUFSIZE);
		}
		break;
	case	SOCKET_SETNPCPROCESSID:
		{
			ASSERT(!"SOCKET_SetNpcProcessID");
		}
		break;
	case	MAPGROUP_DELALLMONSTER:
		{
			ASSERT(!"SOCKET_MAPGROUP_DELALLMONSTER");
		}
		break;
	case	SOCKET_CHANGECODE:
		{
			const CHANGE_USERDATA*	pPack = (CHANGE_USERDATA*)buf;
			SOCKET_ID idSocket	= pPack->idSocket;
			DWORD	dwData		= pPack->nData;
			IServerSocket* pSocket = m_pConnectMgr->GetSocket(idSocket);
			if(pSocket)
				pSocket->ChangeCode(dwData);
		}
		break;
	case	SOCKET_BREAKCONNECT:
		{
			SOCKET_ID	idSocket = *(SOCKET_ID*)buf;
			::MyLogSave("syslog/track_login", "SocketKernel SOCKET_BREAKCONNECT. SOCKET_ID[%d]", idSocket);
			CONNECT* pConnect = m_pConnectMgr->Find(idSocket);
			if(pConnect && pConnect->pSocket && !pConnect->bNetBreak)
			{
				pConnect->pSocket->Close(true);
				SendCloseNotify(idSocket, 3);
				pConnect->bNetBreak	= true;
			}
		}
		break;
	case	SOCKET_BREAKALLCONNECT:
		{
			SOCKET_ID	idGmSocket = *(SOCKET_ID*)buf;
			LOGDEBUG("DEBUG: the network kernel closes all SOCKETs at a GM's request, SOCKET_ID[%d]", idGmSocket);
			extern long g_nServerClosed;
			g_nServerClosed = true;
			for(int i = m_pConnectMgr->GetCount()-1; i >= 0; i--)
			{
				IServerSocket* pSocket = m_pConnectMgr->GetSocket(i);
				if(i != idGmSocket && i != m_idNpcSocket && pSocket)
				{
					LOGDUMP("m_setSocket[%d]->Close(true);", i);
					pSocket->Close(true);
				}
			}
		}
		break;
	case	SOCKET_SENDACCOUNTMSG:
		{
			const SENDACCOUNTMSG_PACKET0* pPack = (SENDACCOUNTMSG_PACKET0*)buf;
			char buf[MAX_PACKETSIZE];
			int	nNetPacketSize = UnitePacket(buf, MAX_PACKETSIZE, pPack->idPacket, pPack->buf, pPack->nSize);
			if(nNetPacketSize)
			{
				m_pAccSocket->SendPacket(buf, nNetPacketSize, true);
			}
		}
		break;
	default:
		LOGERROR("CSocketKernel::ProcessMsg()");
		return false;
	}

	return true;
}

bool CSocketKernel::ProcessNewComing()
{
	fd_set	readmask;
	FD_ZERO(&readmask);
	FD_SET(m_pListen->Socket(), &readmask);

	struct timeval	timeout;
	timeout.tv_sec	= 0;
	timeout.tv_usec = 0;
	if(select(0, &readmask, (fd_set *) 0, (fd_set *) 0, &timeout) == SOCKET_ERROR)
		return false;

	if(FD_ISSET(m_pListen->Socket(), &readmask))
	{
		AcceptNewSocket();
	}

	return true;
}

bool CSocketKernel::ProcessSocket()
{
	fd_set	readmask;
	FD_ZERO(&readmask);
	for(int i = 0; i < m_pConnectMgr->GetCount(); i++)
	{
		IServerSocket* pSocket = m_pConnectMgr->GetSocket(i);
		if(!pSocket)
			continue;

		FD_SET(pSocket->Socket(), &readmask);
	}

	int	nBlockMilli = 0;
	struct timeval	timeout;
	timeout.tv_sec	= (nBlockMilli*1000) / 1000000;
	timeout.tv_usec = (nBlockMilli*1000) % 1000000;
	int ret = select(FD_SETSIZE, &readmask, (fd_set *) 0, (fd_set *) 0, &timeout);

	for(int i = m_pConnectMgr->GetCount()-1; i >= 0; i--)
	{
		CONNECT* pConnect = m_pConnectMgr->Find(i);
		IServerSocket* pSocket = pConnect->pSocket;
		if(!pSocket)
			continue;

		int		nBufLen = 0;
		BOOL	bHaveNetData = FD_ISSET(pSocket->Socket(), &readmask);
		const char* pBuf = pSocket->GetPacket(&nBufLen, bHaveNetData);

		if(!pSocket->IsOpen())
		{
			if(!m_pConnectMgr->IsNetBreakFlag(i))
			{
				char	szText[128] = "";
				SafeCopy(szText, pSocket->GetCloseType() == 1 ? "client close" : "server close");
				::MyLogSave("syslog/track_login", "network break. idSocket:%u reason:%s", i, szText);
				SendCloseNotify(i, 0);
				m_pConnectMgr->SetNetBreakFlag(i);

				if(m_idNpcSocket == i)
				{
					LOGDUMP("m_setSocket(%d) = SOCKET_NONE", m_idNpcSocket);
					m_idNpcSocket = SOCKET_NONE;

					char*	pText = "NPC server broken connect!";
					m_pMsgPort->Send(MSGPORT_SHELL, SHELL_PRINTTEXT, STRING_TYPE(pText), pText);
				}
			}

			pBuf	= NULL;
			nBufLen = 0;
		}

		if(pBuf && nBufLen > 0)
		{
#ifdef	DUMP_DEBUG_MSG
			OBJID	idPacket = *(((short*)pBuf)+1);
			if(idPacket == 1002)
				LOGDUMP("LOGIN pocket(%u), idSocket(%d), m_idNpcSocket(%d)", idPacket, i, m_idNpcSocket);
#endif
			if(i != m_idNpcSocket)
			{
				OBJID	idPacket;
				char*	pMsg;
				int		nMsgSize;
				int		nNetPacketSize;
				if(( nNetPacketSize = SplitPacket(pBuf, nBufLen, &idPacket, &pMsg, &nMsgSize) ))
				{
					char	bufPacket[MAX_MESSAGESIZE];
					CLIENTMSG_PACKET0* pPacket = (CLIENTMSG_PACKET0*)bufPacket;
					pPacket->idSocket	= i;
					pPacket->idPacket	= idPacket;
					pPacket->dwPeerIP	= pConnect->dwPeerIP;
					pPacket->nSize		= nMsgSize;
					memcpy(pPacket->buf, pMsg, nMsgSize);
					m_pMsgPort->Send(pConnect->idProcess, KERNEL_CLIENTMSG, STRUCT_TYPE(bufPacket), bufPacket);

#ifdef	_DEBUGx
					char	szText[256];
					sprintf(szText, "AAA received message %u", idPacket);
					m_pMsgPort->Send(MSGPORT_SHELL, SHELL_PRINTTEXT, STRING_TYPE(szText), szText);
#endif
					pSocket->ClearPacket(nNetPacketSize);
					CAnalyst::Instance()->AddSize(5, nNetPacketSize);

					extern struct STAT_STRUCT	g_stat;
					InterlockedIncrement(&g_stat.nSocketPackets);
				}
			}
			else
			{
				do
				{
					OBJID	idNpc;
					OBJID	idPacket;
					char*	pMsg;
					int		nMsgSize;
					if(SplitNpcPacket(pBuf, nBufLen, &idPacket, &pMsg, &nMsgSize, &idNpc))
					{
						PROCESS_ID	idProcess = MSGPORT_MAPGROUP_FIRST;
#ifdef	DUMP_DEBUG_MSG
						if(idPacket == 1002)
							LOGDUMP("LOGIN AGENT %u in process id %d", idNpc, idProcess);
#endif

						char	bufPacket[MAX_MESSAGESIZE];
						NPCMSG_PACKET0* pPacket = (NPCMSG_PACKET0*)bufPacket;
						pPacket->idNpc		= idNpc;
						pPacket->idPacket	= idPacket;
						pPacket->nSize		= nMsgSize;
						memcpy(pPacket->buf, pMsg, nMsgSize);
						m_pMsgPort->Send(idProcess, KERNEL_NPCMSG, STRUCT_TYPE(bufPacket), bufPacket);

						int	nCurrMsgSize = PROTOCOL_NPCMSG_HEADSIZE+nMsgSize;
#ifdef	DUMP_NPC_MSG
						char	szText[256];
						sprintf(szText, "AAA received NPC message %u", idPacket);
						m_pMsgPort->Send(MSGPORT_SHELL, SHELL_PRINTTEXT, STRING_TYPE(szText), szText);
#endif
						IF_NOT(pSocket->ClearPacket(nCurrMsgSize))
							break;

						extern struct STAT_STRUCT	g_stat;
						InterlockedIncrement(&g_stat.nNpcSocketPackets);
					}
					else
						break;

					bHaveNetData = false;
					pBuf = pSocket->GetPacket(&nBufLen, bHaveNetData);
				}while(pBuf && nBufLen > 0);
			}
		}
	}

	if(m_pAccSocket->IsOpen())
	{
		int		nBufLen = 0;
		const char* pBuf = m_pAccSocket->GetPacket(&nBufLen, true);
		if(pBuf && nBufLen > 0)
		{
			OBJID	idPacket;
			char*	pMsg;
			int		nMsgSize;
			int		nNetPacketSize;
			if(( nNetPacketSize = SplitPacket(pBuf, nBufLen, &idPacket, &pMsg, &nMsgSize) ))
			{
				char	bufPacket[MAX_MESSAGESIZE];
				ACCOUNTMSG_PACKET0* pPacket = (ACCOUNTMSG_PACKET0*)bufPacket;
				pPacket->idPacket	= idPacket;
				pPacket->nSize		= nMsgSize;
				memcpy(pPacket->buf, pMsg, nMsgSize);
				m_pMsgPort->Send(MSGPORT_WORLD, KERNEL_ACCOUNTMSG, STRUCT_TYPE(bufPacket), bufPacket);

				m_pAccSocket->ClearPacket(nNetPacketSize);
			}
		}
	}

	return true;
}

bool CSocketKernel::OnTimer(time_t tCurr)
{
	if(!m_pAccSocket->IsOpen())
	{
		m_nAccountState	= ACCSTATE_NONE;
		char*	pText = "Connect to account server again...";
		m_pMsgPort->Send(MSGPORT_SHELL, SHELL_PRINTTEXT, STRING_TYPE(pText), pText);
		if(m_pAccSocket->Open(0))
			m_nAccountState	= ACCSTATE_CONNECT;
	}

	if(m_nAccountState == ACCSTATE_CONNECT)
	{
		char*	pText = "Login account";
		m_pMsgPort->Send(MSGPORT_WORLD, WORLD_LOGINACCOUNT, STRING_TYPE(pText), pText);
		m_nAccountState	= ACCSTATE_LOGIN;
	}

	return true;
}

bool CSocketKernel::Release()
{
	m_pAccSocket->Release();
	m_pListen->Release();
	SAFE_RELEASE(m_pConnectMgr);
	ServerSocketFinal();
	m_pMsgPort->Close();
	delete this;
	return true;
}

SOCKET_ID CSocketKernel::AcceptNewSocket()
{
	extern long g_nServerClosed;
	if(g_nServerClosed)
		return SOCKET_NONE;
	SOCKET socket = m_pListen->Accept();
	if(socket == INVALID_SOCKET)
	{
		LOGERROR("Accept new socket error %d. total socket size:%u.", GetLastError(), m_pConnectMgr->GetCount());
		return SOCKET_NONE;
	}
	CServerSocket* pSocket = CServerSocket::CreateNew(socket);
	if(!pSocket)
		return SOCKET_NONE;
	SOCKET_ID idSocket = m_pConnectMgr->Add(pSocket->GetInterface(), MSGPORT_WORLD);
	if(idSocket == SOCKET_NONE)
	{
		SAFE_RELEASE(pSocket);
		return idSocket;
	}

	return idSocket;
}

bool CSocketKernel::SendCloseNotify(SOCKET_ID idSocket, int nReason)
{
	LOGDEBUG("DEBUG: the network kernel closed a SOCKET, kicked out SOCKET_ID[%d]", idSocket);
	CLOSEKERNEL_PACKET0	info;
	info.idSocket	= idSocket;
	info.nReason	= nReason;
	info.szText[0]	= 0;
#ifdef	NEW_LOGOUT
	m_pMsgPort->Send(m_pMsgPort->GetSize()-1, KERNEL_CLOSEKERNEL, STRUCT_TYPE(info), &info);
#else
	if(m_setProcessID[idSocket] == MSGPORT_WORLD)
		m_pMsgPort->Send(MSGPORT_WORLD, KERNEL_CLOSEKERNEL, VARTYPE_INT, &idSocket);
	else
	{
		for(int j = MSGPORT_MAPGROUP_FIRST; j < m_pMsgPort->GetSize(); j++)
			m_pMsgPort->Send(j, KERNEL_CLOSEKERNEL, VARTYPE_INT, &idSocket);
	}
#endif
	m_pMsgPort->Send(MSGPORT_WORLD, KERNEL_CLOSENOTIFY, STRUCT_TYPE(info), &info);

	return true;
}

ISocketKernel* ISocketKernel::CreateNew()
{
	return (ISocketKernel*)new CSocketKernel;
}
