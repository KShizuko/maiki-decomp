#include <winsock2.h>
#include <windows.h>
#include <stddef.h>

#ifdef	NDEBUG
#define	private		public
#define	protected	public
#include "ClientSocket.h"
#include "KernelThread.h"

static_assert(offsetof(CClientSocket, m_szIP) == 0x00 && offsetof(CClientSocket, m_nPort) == 0x10 && offsetof(CClientSocket, m_nSndSize) == 0x14 && offsetof(CClientSocket, m_nRcvSize) == 0x18, "");
static_assert(offsetof(CClientSocket, m_sock) == 0x1C && offsetof(CClientSocket, m_bufMsg) == 0x20 && offsetof(CClientSocket, m_nLen) == 0x820 && offsetof(CClientSocket, m_bufSendMsg) == 0x824, "");
static_assert(offsetof(CClientSocket, m_nSendLen) == 0x17F4 && offsetof(CClientSocket, m_nState) == 0x17F8 && offsetof(CClientSocket, m_pSendEncrypt) == 0x17FC && offsetof(CClientSocket, m_pRecvEncrypt) == 0x1800 && sizeof(CClientSocket) == 0x1804, "");
static_assert(offsetof(CKernelThread, m_pDialog) == 0x10 && offsetof(CKernelThread, m_sockClient) == 0x14 && offsetof(CKernelThread, m_pKernel) == 0x1818 && offsetof(CKernelThread, m_tNextClock) == 0x181C && sizeof(CKernelThread) == 0x1820, "");
#endif
