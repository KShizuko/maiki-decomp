#ifndef	CLIENTSOCKET_H
#define	CLIENTSOCKET_H

#include <winsock2.h>
#include "define.h"
#include "LinkCipher.h"

#define	ENCRYPT_ENABLE

const int	CLT_RECV_BUFFER_SIZE	= 4096;
const int	CLT_SEND_BUFFER_SIZE	= 4096;

#include "common.h"

class	CClientSocket
{
public:
	CClientSocket(bool bEncrypt);
	virtual void	Release()		{ delete this; }
public:
	virtual bool		Open(const char* szName, int nPort, int nBlockSecs = 0, int nSndBuf = 0, int nRcvBuf = 0);
	virtual bool		Open(int nBlockSecs = 0);

	virtual LPCTSTR		GetPacket(int *pBufSize, bool bFromNet = true);

	virtual bool		PutPacket(const char* pack, int nLen)	{ ASSERT(!"PutPacket"); return false; }

	virtual bool		ClearPacket(int nPacketSize);

	virtual void		Close();

public:
	virtual bool		SendPacket(const char* pack, int nLen, bool bFlush = false);

	virtual bool		Flush();

public:
	virtual bool		IsOpen();

	virtual SOCKET		Socket()		{ return m_sock; }
	virtual ~CClientSocket();

protected:
	NAMESTR		m_szIP;
	int			m_nPort;
	int			m_nSndSize;
	int			m_nRcvSize;

	SOCKET		m_sock;
	char		m_bufMsg[CLT_RECV_BUFFER_SIZE];
	int			m_nLen;
	char		m_bufSendMsg[CLT_SEND_BUFFER_SIZE];
	int			m_nSendLen;

	enum { STATE_CLOSED = 0, STATE_CONNECT, STATE_OPEN, };
	int			m_nState;

	bool			m_bEncrypt;
	CLinkCipher*	m_pEncryptSend;
	CLinkCipher*	m_pEncryptRecv;
};

#endif
