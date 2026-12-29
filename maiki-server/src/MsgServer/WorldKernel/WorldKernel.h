#if !defined(AFX_WORLDKERNEL_H__9A393F65_C167_402E_8A17_7EA70AC5879E__INCLUDED_)
#define AFX_WORLDKERNEL_H__9A393F65_C167_402E_8A17_7EA70AC5879E__INCLUDED_

#include <time.h>
#include <winsock2.h>
#include "I_mydb.h"
#include "NetMsg.h"
#include "I_Shell.h"
#include "T_Singlemap.h"
#include "SynWorldManager.h"
#include "AutoPtr.h"

#if _MSC_VER > 1000
#pragma once
#endif

#include "protocol.h"
using namespace world_kernel;
#include "UserList.h"
#include "MapList.h"
#include "ConnectUser.h"
#include "T_SingleMap.h"
#include "StrChecker.h"
#include "WorldConfig.h"
#define ROLE_RESUME_ERR_STR	"ROLE_RESUME_ERR"
#define NEW_ROLE_STR		"NEW_ROLE"
const int	MAX_GM_ID			= 1000;

typedef	ISingleMap<CConnectUser>	IConnectSet;
typedef	CSingleMap<CConnectUser>	CConnectSet;

class ISynMessage
{
public:
	virtual bool	CreateSyndicate		(const CreateSyndicateInfo* pInfo)				PURE_VIRTUAL_FUNCTION_0
	virtual bool	DestroySyndicate	(OBJID idSyn, OBJID idTarget = ID_NONE)			PURE_VIRTUAL_FUNCTION_0
	virtual bool	CombineSyndicate	(OBJID idSyn, OBJID idTarget)					PURE_VIRTUAL_FUNCTION_0
	virtual bool	ChangeSyndicate		(const SynFuncInfo0* pFuncInfo)					PURE_VIRTUAL_FUNCTION_0
};

struct LOGIN_INFO
{
	OBJID		idAccount;
	SOCKET_ID	idSocket;
	NAMESTR		szInfo;
	int			nVipLevel;
	int			nState;
	DWORD		dwIP;
	int			nData24;
	int			nData28;
	int			nData2C;
	OBJID		idPlayer;
	UCHAR		ucType;
	DWORD		dwData;
	CTimeOut	tTimeOut;
	LOGIN_INFO() : nVipLevel(0), dwIP(0), nData24(3), nData28(0), nData2C(0), idPlayer(ID_NONE), ucType(0), dwData(0) {}
};

class CWorldKernel : IWorld, ISocket, ISynMessage
{
public:
	CWorldKernel() {m_setConnectClient=m_setConnectAccount=0;m_nState=0;}
	virtual ~CWorldKernel() {}

public:
	IWorld*	GetInterface()				{ return (IWorld*)this; }
	ISocket*	GetSocketInterface()	{ return (ISocket*)this; }
	CUserList*	QueryUserList()			{ ASSERT(m_pUserList); return m_pUserList; }
	CMapList*	QueryMapList()			{ ASSERT(m_pMapList); return m_pMapList; }
	ISynMessage*	QuerySynMessage()	{ return (ISynMessage*)this; }
	CSynWorldManager*	QuerySynManager()	{ ASSERT(m_pSynManager); return m_pSynManager; }
	CStrChecker*	QueryStrChecker()		{ ASSERT(m_pStrChecker); return m_pStrChecker; }
	CWorldConfig*	QueryWorldConfig()		{ ASSERT(m_pWorldConfig); return m_pWorldConfig; }

protected:
	virtual bool	Create(IMessagePort* pPort);
	virtual bool	ProcessMsg(OBJID idPacket, void* buf, int nType, int nFrom);
	virtual bool	OnTimer(time_t tCurr);
	virtual bool	Release();

protected:
	virtual bool SendMsg			(CNetMsg* pNetMsg);
	virtual bool SendMsg			(SOCKET_ID idSocket, OBJID idMsg, const char* pBuf, int nMsgLen);
	virtual bool SendNpcMsg			(CNetMsg* pNetMsg);
	virtual bool SendNpcMsg			(OBJID idNpc, OBJID idMsg, const char* pBuf, int nMsgLen);
	virtual bool SendAccountMsg		(CNetMsg* pNetMsg);
	virtual bool SendAccountMsg		(OBJID idMsg, const char* pBuf, int nMsgLen);
	virtual bool CloseSocket		(SOCKET_ID idSocket);

public:
	virtual bool SendClientMsg		(SOCKET_ID idSocket, CNetMsg* pNetMsg);
	virtual bool SendNpcMsg			(OBJID idNpc, CNetMsg* pNetMsg);
	virtual bool PrintText			(LPCTSTR szText);
	virtual bool ChangeCode			(SOCKET_ID idSocket, DWORD dwData);

public:
	bool IsAccountLoginOK()						{ return m_nState == STATE_NORMAL; }
	bool SendAccount(LPCTSTR szAccount, LPCTSTR szPassword, LPCTSTR szServer);
	bool SendLogin(OBJID idAccount, DWORD dwCheckData, int usVersion, LPCTSTR szUserName);
	bool SendFee(OBJID idAccount, int nType);
	bool SendQueryFee(OBJID idAccount, DWORD dwData, int nTime, int ucType);
	bool SendPCNumber(OBJID idAccount, LPCTSTR lpcszPCNumber);
	void ProcessLogin(OBJID idAccount, DWORD dwCheckData, int usVersion, LPCTSTR szUserName);
	void ProcessFee(OBJID idAccount, int ucType);
	void ProcessQueryFee(OBJID idAccount, DWORD dwData, int nTime, int ucType);
	bool ProcessConnect(OBJID idAccount, DWORD dwData, LPCTSTR szInfo);
	bool ClientConnect(OBJID idAccount, DWORD dwData, LPCTSTR szInfo, SOCKET_ID idSocket, DWORD dwIP);
	bool SubUserConnect(OBJID idAccount, DWORD dwData, LPCTSTR szInfo, SOCKET_ID idSocket, DWORD dwIP, UCHAR ucFlag, OBJID idPlayer, OBJID idMainPlayer);

protected:
	bool ProcessNpcMsg		(OBJID idNpc, OBJID idMsg, const char* pBuf, int nMsgLen, int nTrans=0);
	bool ProcessClientMsg	(SOCKET_ID idSocket, OBJID idMsg, const char* pBuf, int nMsgLen, int nTrans=0, DWORD dwIP=0);
	bool ProcessAccountMsg	(OBJID idMsg, const char* pBuf, int nMsgLen, int nTrans=0);
	PROCESS_ID	GetProcessID() { return m_idProcess; }

public:
	IMessagePort*	GetMsgPort()							{ return m_pMsgPort; }
	IDatabase*		GetDatabase()							{ return m_pDb; }
	SOCKET_ID		GetNpcSocketID()						{ return m_idNpcSocket; }
	void			SetNpcSocketID(SOCKET_ID idNpcSocket)	{ m_idNpcSocket = idNpcSocket; }
	bool			LoadConfig(IDatabase* pDb);
public:
	bool			LoginUser(const LOGIN_INFO* pInfo);
	void			AddLoginInfo(const LOGIN_INFO& info);
	void			DelLoginInfo(int idSocket);
	bool			GetLoginInfo(int idSocket, LOGIN_INFO* pInfo);
	bool			SetLoginFlag(int idSocket, UCHAR ucFlag);

public:
	bool SendMapGroupMsgForChatRoom(int nMapGroup,SOCKET_ID idSocket,CNetMsg* pMsg);
	CMessageBoard*	QueryTradeMsgBd()						{ CHECKF(m_ptrTradeMsgBd); return m_ptrTradeMsgBd; }
	CMessageBoard*	QueryFriendMsgBd()						{ CHECKF(m_ptrFriendMsgBd); return m_ptrFriendMsgBd; }
	CMessageBoard*	QueryTeamMsgBd()						{ CHECKF(m_ptrTeamMsgBd); return m_ptrTeamMsgBd; }
	CMessageBoard*	QueryOtherMsgBd()						{ CHECKF(m_ptrOtherMsgBd); return m_ptrOtherMsgBd; }
	CMessageBoard*	QuerySystemMsgBd()						{ CHECKF(m_ptrSystemMsgBd); return m_ptrSystemMsgBd; }
protected:
	typedef	CAutoPtr<CMessageBoard>	MSGBD_PTR;
	MSGBD_PTR		m_ptrTradeMsgBd;
	MSGBD_PTR		m_ptrFriendMsgBd;
	MSGBD_PTR		m_ptrTeamMsgBd;
	MSGBD_PTR		m_ptrOtherMsgBd;
	MSGBD_PTR		m_ptrSystemMsgBd;
	typedef	vector<LOGIN_INFO>	LOGININFO_SET;
	LOGININFO_SET	m_setLoginInfo;

public:
	bool			KickOutAccount(OBJID idAccount, LPCTSTR szText);
	bool			KickOutSocket(SOCKET_ID idSocket);

protected:
	virtual bool	CreateSyndicate		(const CreateSyndicateInfo* pInfo);
	virtual bool	DestroySyndicate	(OBJID idSyn, OBJID idTarget = ID_NONE);
	virtual bool	CombineSyndicate	(OBJID idSyn, OBJID idTarget);
	virtual bool	ChangeSyndicate		(const SynFuncInfo0* pFuncInfo);

protected:
	PROCESS_ID		m_idProcess;
	IDatabase*		m_pDb;
	IMessagePort*	m_pMsgPort;
	CUserList*		m_pUserList;
	CMapList*		m_pMapList;
	CSynWorldManager*	m_pSynManager;
	CStrChecker*	m_pStrChecker;
	CWorldConfig*	m_pWorldConfig;

	SOCKET_ID		m_idNpcSocket;
	CTimeOut		m_tBusy;
	CTimeOut		m_tQueryFee;

protected:
	IConnectSet*		m_setConnectClient;
	IConnectSet*		m_setConnectAccount;
	OBJID		m_idServer;
	enum { STATE_NONE, STATE_CONNECTOK, STATE_ACCOUNTOK, STATE_NORMAL };
	int			m_nState;
	NAMESTR		m_szServer;
	NAMESTR		m_szAccount;
	NAMESTR		m_szPassword;
protected:
	static CWorldKernel*	m_pWorld;
	friend CWorldKernel* GameWorld();
};

inline CWorldKernel* GameWorld()		{ ASSERT(CWorldKernel::m_pWorld); return CWorldKernel::m_pWorld; }
inline CUserList*	UserList()			{ return GameWorld()->QueryUserList(); }
inline CMapList*	MapList()			{ return GameWorld()->QueryMapList(); }
inline CSynWorldManager*	SynWorldManager()	{ return GameWorld()->QuerySynManager(); }

#define	g_UserList	(*UserList())

#endif
