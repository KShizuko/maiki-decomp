#if !defined(AFX_USERLIST_H__419FFB53_E120_437C_9BF8_B8839D75C9E1__INCLUDED_)
#define AFX_USERLIST_H__419FFB53_E120_437C_9BF8_B8839D75C9E1__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "AllMsg.h"
#include "define.h"
#include "windows.h"
#include "NetworkDef.h"
#include "TimeOut.h"
#include "AutoPtr.h"
#include "GameObjSet.h"
#include <time.h>
#include <vector>
using namespace std;
using namespace world_kernel;
#include "INetMsgProxy.h"
#include "Player.h"
#include <list>
#include <map>

class CSupermanList;
struct LOGIN_INFO;	struct RESUME_INFO;
struct PENDING_MAPGROUP
{
	OBJID		idKey;
	DWORD		dwData1;
	DWORD		dwData2;
	DWORD		dwData3;
};

enum { LOGIN_OK, LOGIN_NEW, LOGIN_BAN };

class IDatabase;
class CUserList : public INetMsgProxy
{
public:
	CUserList();
	virtual ~CUserList();
	static CUserList*	CreateNew()		{ return new CUserList; }
	bool	Create(ISocket* pPort, IDatabase* pDb);
	ULONG	Release()			{ delete this; return 0; }

public:
	void DelAllAgent();
	int		LoginUser(OBJID idAccount, SOCKET_ID idSocket, LPCTSTR szInfo, int nVipLevel, int nState, DWORD dwIP, UCHAR ucType, DWORD dwData, OBJID idUser);
	bool	LoginAgent(OBJID idAgent);
	bool	LogoutUser(SOCKET_ID idSocket);
	bool	KickOutAccount(OBJID idAccount, LPCTSTR szText);
	bool	KickOutSocket(SOCKET_ID idSocket);
	void	OnTimer(time_t tCurr);
	void	LogoutAllUser();
	CPlayer*	CreateUser(const PlayerInfo* pInfo);
	bool	CreateAgent(PROCESS_ID idProcess, OBJID idAgent, LPCTSTR szName);
	CPlayer*	GetPlayer(LPCTSTR szName);
	CPlayer*	GetPlayer(OBJID idUser);
	CPlayer*	GetPlayerBySocket(SOCKET_ID idSocket)	{ if(idSocket>=0 && idSocket<m_setUser.size()) return m_setUser[idSocket]; return NULL; }
	CPlayer*	GetPlayerByIndex(int nIndex)			{ if(nIndex>=0 && nIndex<m_setUser.size()) return m_setUser[nIndex]; return NULL; }
	CPlayer*	GetPlayerByAccountID(OBJID idAccount);
	CPlayer*	GetGM()		{ if (m_setGm.size() <= 0) return NULL; else return this->GetPlayer(m_setGm.front()); }
	bool	CreateNewPlayer(SOCKET_ID idSocket, LPCTSTR szAccount, LPCTSTR szName, LPCTSTR szPassword,
							int unLook, int unData, OBJID idAccount, char cLength, char cFat, UCHAR ucType, DWORD dwIP, OBJID idMainRole);
	void	ChangeProcessID(SOCKET_ID idSocket, PROCESS_ID idProcess);
	bool	IsLoginMapGroup(SOCKET_ID idSocket)			{ return (idSocket>=0 && idSocket<m_setUser.size() && m_setUser[idSocket] && m_setUser[idSocket]->idProcess >= MSGPORT_MAPGROUP_FIRST); }
	int		GetUserAmount()								{ return m_nPlayerAmount; }
	void	SendTimeToSocket(SOCKET_ID idSocket);
	CSupermanList*	QuerySupermanList()					{ ASSERT(m_pSupermanSet); return m_pSupermanSet; }

	void	BroadcastMsg(CNetMsg* pMsg, CPlayer* pExcludeSender=NULL);
	void	BroadcastMsg(LPCTSTR szMsg, CPlayer* pExcludeSender=NULL, LPCTSTR pszEmotion=NULL, DWORD dwColor=0xffffff, int nAttribute=_TXTATR_NORMAL);

public:
	void	RemovePendingLogin(SOCKET_ID idSocket);
	void	PostMapGroup10021(CPlayer* pPlayer, DWORD dwData);
	void	PostMapGroup10023(CPlayer* pPlayer, DWORD dwData);
	void	PostMapGroup10024(const void* pBuf, int nSize);
	void	PostMapGroup10027(const void* pInfo, int nSize);
	virtual DWORD	GetPlayerData(SOCKET_ID idSocket);
	void	SetLoginRecord(OBJID idKey, DWORD dwData1, DWORD dwData2, DWORD dwData3);
	void	ProcessLoginRecord(OBJID idKey, SOCKET_ID idSocket);
	int		CountOnline(OBJID idAccount);
	int		CountRoles(OBJID idAccount);
	bool	CanResume(OBJID idAccount, RESUME_INFO* pInfo);
	bool	ResumePlayer(SOCKET_ID idSocket, OBJID idAccount);
	int		GetUserSetSize()						{ return m_setUser.size(); }
	void	SetPendingMapGroup(const PENDING_MAPGROUP* pInfo);
	void	ErasePendingMapGroup(OBJID idKey);

protected:
	int m_nHour;
	CTimeOut m_tHour;
	typedef vector<CPlayer*>	USERLIST_SET;
	USERLIST_SET	m_setUser;
	typedef	CGameObjSet<CPlayer>	AGENT_SET;
	CAutoPtr<AGENT_SET>		m_setAgent;
	vector<OBJID>	m_setGm;

	ISocket*		m_pSocket;

	CAutoPtr<CSupermanList>		m_pSupermanSet;
	int				m_nPlayerAmount;
	int				m_nMaxPlayerAmount;

	typedef	list<LOGIN_INFO*>	PENDINGLOGIN_SET;
	PENDINGLOGIN_SET	m_setPendingLogin;
	typedef	map<OBJID, PENDING_MAPGROUP>	PENDINGMAPGROUP_SET;
	PENDINGMAPGROUP_SET	m_mapPendingMapGroup;

public:
	MYHEAP_DECLARATION(s_heap)
};

struct RESUME_INFO
{
	OBJID		idAccount;
	OBJID		idPlayer;
	USHORT		usLev;
	USHORT		usProfession;
	NAMESTR		szName;
	RESUME_INFO() : idAccount(ID_NONE), idPlayer(ID_NONE), usLev(0), usProfession(0) { memset(szName, 0, sizeof(szName)); }
};

#endif
