#ifndef	CLIENTSOCKET_H
#define	CLIENTSOCKET_H

#include <winsock2.h>
#include "typedef.h"
#include "LinkCipher.h"

const int	RECV_BUFFER_SIZE	= 2048;
const int	SEND_BUFFER_SIZE	= 4048;

#include "common.h"

bool	ClientSocketInit();
bool	ClientSocketFinal();

class	CClientSocket
{
public:
	CClientSocket();
	~CClientSocket();
public:
	bool		Open(const char* szName, int nPort, int nBlockSecs = 0, int nSndBuf = 0, int nRcvBuf = 0);
	bool		Open(int nBlockSecs = 0);

	LPCTSTR		GetPacket(int *pBufSize, bool bFromNet = true);

	bool		ClearPacket(int nPacketSize);

	void		Close();

public:
	bool		SendPacket(const char* pack, int nLen, bool bFlush = false);

	bool		Flush();

public:
	bool		IsOpen();

protected:
	IPSTR		m_szIP;
	int			m_nPort;
	int			m_nSndSize;
	int			m_nRcvSize;

	SOCKET		m_sock;
	char		m_bufMsg[RECV_BUFFER_SIZE];
	int			m_nLen;
	char		m_bufSendMsg[SEND_BUFFER_SIZE];
	int			m_nSendLen;

	enum { STATE_CLOSED = 0, STATE_CONNECT, STATE_OPEN, };
	int			m_nState;
public:
	void	ChangeCode(DWORD dwData) { m_pSendEncrypt->ChangeCode(dwData); }
protected:
	CLinkCipher*	m_pSendEncrypt;
	CLinkCipher*	m_pRecvEncrypt;
};

#endif
