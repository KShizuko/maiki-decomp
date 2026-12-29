#define _WINSOCKAPI_
#include <winsock2.h>
#include <windows.h>
#include <assert.h>
#include <stddef.h>
#include <time.h>
#include <vector>
#include <map>

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#include "define.h"
#include "protocol.h"
#include "I_Shell.h"
#include "SSocket.h"
#include "NetConnect.h"
#include "ClientSocket.h"
#include "ServerSocket.h"
#undef	private
#undef	protected

static_assert(offsetof(CServerSocket, m_sock) == 0x04 && offsetof(CServerSocket, m_bufMsg) == 0x08 && offsetof(CServerSocket, m_nLen) == 0x1008, "");
static_assert(offsetof(CServerSocket, m_bufSend) == 0x100C && offsetof(CServerSocket, m_nSendLen) == 0x1100C, "");
static_assert(offsetof(CServerSocket, m_pIdSocket) == 0x11010 && offsetof(CServerSocket, m_nCloseType) == 0x11014, "");
static_assert(offsetof(CServerSocket, m_pEncryptRecv) == 0x11018 && offsetof(CServerSocket, m_pEncryptSend) == 0x1101C && sizeof(CServerSocket) == 0x11020, "");
static_assert(RECV_BUFFER_SIZE == 0x1000 && SEND_BUFFER_SIZE == 0x10000, "");

static_assert(LOGIN_KEY1 == 0x896035F4 && LOGIN_KEY2 == 0x8E82D1BD, "");

static_assert(offsetof(CListenSocket, m_sock) == 0x04 && sizeof(CListenSocket) == 8, "");

static_assert(offsetof(CNetConnect, m_setConnect) == 0x00 && offsetof(CNetConnect, m_nCount) == 0x04 && offsetof(CNetConnect, m_nMax) == 0x08 && sizeof(CNetConnect) == 0x0C, "");
static_assert(offsetof(CONNECT, pSocket) == 0x00 && offsetof(CONNECT, idProcess) == 0x04 && offsetof(CONNECT, bNetBreak) == 0x08, "");
static_assert(offsetof(CONNECT, dwPeerIP) == 0x0C && offsetof(CONNECT, idSocket) == 0x10 && sizeof(CONNECT) == 0x14, "");

static_assert(offsetof(CClientSocket, m_szIP) == 0x04 && offsetof(CClientSocket, m_nPort) == 0x14 && offsetof(CClientSocket, m_nSndSize) == 0x18 && offsetof(CClientSocket, m_nRcvSize) == 0x1C, "");
static_assert(offsetof(CClientSocket, m_sock) == 0x20 && offsetof(CClientSocket, m_bufMsg) == 0x24 && offsetof(CClientSocket, m_nLen) == 0x1024 && offsetof(CClientSocket, m_bufSendMsg) == 0x1028, "");
static_assert(offsetof(CClientSocket, m_nSendLen) == 0x2028 && offsetof(CClientSocket, m_nState) == 0x202C && offsetof(CClientSocket, m_bEncrypt) == 0x2030, "");
static_assert(offsetof(CClientSocket, m_pEncryptSend) == 0x2034 && offsetof(CClientSocket, m_pEncryptRecv) == 0x2038 && sizeof(CClientSocket) == 0x203C, "");

static_assert(offsetof(CSocketKernel, m_pListen) == 0x04 && offsetof(CSocketKernel, m_pConnectMgr) == 0x08 && offsetof(CSocketKernel, m_pMsgPort) == 0x0C, "");
static_assert(offsetof(CSocketKernel, m_idNpcSocket) == 0x10 && offsetof(CSocketKernel, m_setNpcProcessID) == 0x14, "");

static_assert(offsetof(CLOSEKERNEL_PACKET0, nReason) == 0x04 && offsetof(CLOSEKERNEL_PACKET0, szText) == 0x08 && sizeof(CLOSEKERNEL_PACKET0) == 0x48, "");
static_assert(offsetof(CLOSESOCKET_PACKET0, nType) == 0x04 && offsetof(CLOSESOCKET_PACKET0, szDesc) == 0x08, "");
static_assert(offsetof(ACCOUNTMSG_PACKET0, nSize) == 0x04 && offsetof(ACCOUNTMSG_PACKET0, buf) == 0x08, "");
static_assert(offsetof(SENDACCOUNTMSG_PACKET0, nSize) == 0x04 && offsetof(SENDACCOUNTMSG_PACKET0, buf) == 0x08, "");
static_assert(offsetof(SENDCLIENTMSG_LIST_PACKET0, nAmount) == 0x04 && offsetof(SENDCLIENTMSG_LIST_PACKET0, nSize) == 0x08 && offsetof(SENDCLIENTMSG_LIST_PACKET0, buf) == 0x0C, "");
static_assert(offsetof(SENDALLCLIENTMSG_PACKET0, bExcept) == 0x04 && offsetof(SENDALLCLIENTMSG_PACKET0, nSize) == 0x08 && offsetof(SENDALLCLIENTMSG_PACKET0, buf) == 0x0C, "");
static_assert(KERNEL_ACCOUNTMSG == 1004 && KERNEL_CLOSENOTIFY == 1005 && WORLD_LOGINACCOUNT == 20010, "");
static_assert(SOCKET_SENDACCOUNTMSG == 30012 && SOCKET_SENDCLIENTMSG_LIST == 30013 && SOCKET_SENDALLCLIENTMSG == 30014, "");
#endif
