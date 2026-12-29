#ifndef	SSOCKET_H
#define	SSOCKET_H

#include "LinkCipher.h"
#include "Common.h"

#define	PURE_VIRTUAL_DECLARE		PURE_VIRTUAL_FUNCTION
#define	PURE_VIRTUAL_DECLARE_0		PURE_VIRTUAL_FUNCTION_0

#define LOGIN_KEY1				0x896035F4
#define LOGIN_KEY2				0x8E82D1BD

const int		RECV_BUFFER_SIZE		= 4096;
const int		SEND_BUFFER_SIZE		= 64*1024;

bool	ServerSocketInit();
bool	ServerSocketFinal();

typedef	char* CPacket;

class	IListenSocket
{
public:
	virtual bool Listen(int nPort, int nSndBuf = 0, int nRcvBuf = 0)	PURE_VIRTUAL_DECLARE_0

	virtual SOCKET		Accept()	PURE_VIRTUAL_DECLARE_0

	virtual void		Close()		PURE_VIRTUAL_DECLARE

	virtual SOCKET		Socket()	PURE_VIRTUAL_DECLARE_0

	virtual void		Release()	PURE_VIRTUAL_DECLARE
};

class	CListenSocket : IListenSocket
{
public:
	IListenSocket*	GetInterface() { return (IListenSocket*)this; }
public:
	CListenSocket();
	~CListenSocket() { Close(); }
protected:
	virtual bool		Listen(int nPort, int nSndBuf = 0, int nRcvBuf = 0);
	virtual SOCKET		Accept();
	virtual void		Close();
	virtual SOCKET		Socket() { return m_sock; }
	virtual void		Release() { delete this; }

protected:
	SOCKET		m_sock;
};

class	IServerSocket
{
public:
	virtual bool		Unknown00	(DWORD dwData1, DWORD dwData2)	PURE_VIRTUAL_DECLARE_0
	virtual const char*	GetPacket	(int* nLen, BOOL bFromNet = true)				PURE_VIRTUAL_DECLARE_0
	virtual bool		ClearPacket	(int nLen)				PURE_VIRTUAL_DECLARE_0
	virtual bool		SendPacket	(const char* pack, int nLen)	PURE_VIRTUAL_DECLARE_0
	virtual bool		IsOpen		()						PURE_VIRTUAL_DECLARE_0
	virtual void		Close		(BOOL bNoLinger = false)	PURE_VIRTUAL_DECLARE
	virtual DWORD		GetPeerIP	()						PURE_VIRTUAL_DECLARE_0

	virtual SOCKET		Socket()							PURE_VIRTUAL_DECLARE_0

	virtual int 		SetBufSize(int nSendBuf, int nRecvBuf=0)			PURE_VIRTUAL_DECLARE_0

	virtual void		ChangeCode(DWORD dwData)			PURE_VIRTUAL_DECLARE

	virtual void		Release		()						PURE_VIRTUAL_DECLARE
	virtual void		SetIDPtr	(short* pIdSocket)		PURE_VIRTUAL_DECLARE
	virtual short*		GetIDPtr	()						PURE_VIRTUAL_DECLARE_0
	virtual int			GetCloseType()						PURE_VIRTUAL_DECLARE_0
};
class	CServerSocket : IServerSocket
{
public:
	IServerSocket*	GetInterface() { return (IServerSocket*)this; }
public:
	static CServerSocket*	CreateNew(SOCKET sock);

	virtual void		Release		() { delete this; }

protected:
	virtual bool		Unknown00	(DWORD dwData1, DWORD dwData2) { return false; }
	virtual const char*	GetPacket	(int* pLen, BOOL bFromNet );
	virtual bool		ClearPacket	(int nLen);
	virtual bool		SendPacket	(const char* pack, int nLen);
	virtual bool		IsOpen		();
	virtual	void		Close		(BOOL bNoLinger = false);
	virtual DWORD		GetPeerIP	();
	virtual SOCKET		Socket() { return m_sock; }
	virtual int			SetBufSize	(int nSendBuf, int nRecvBuf);
	virtual void		SetIDPtr	(short* pIdSocket)	{ m_pIdSocket = pIdSocket; }
	virtual short*		GetIDPtr	()					{ return m_pIdSocket; }
	virtual int			GetCloseType()					{ return m_nCloseType; }
	bool				Flush		();

public:
	CServerSocket(SOCKET sock);
	~CServerSocket();
protected:
	SOCKET		m_sock;
	char		m_bufMsg[RECV_BUFFER_SIZE];
	int			m_nLen;
	char		m_bufSend[SEND_BUFFER_SIZE];
	int			m_nSendLen;
	short*		m_pIdSocket;
	int			m_nCloseType;

public:
	void	ChangeCode(DWORD dwData);
protected:
	CLinkCipher*	m_pEncryptRecv;
	CLinkCipher*	m_pEncryptSend;
};

#endif
