#if !defined(PLAYER_H_HEADFILE)
#define PLAYER_H_HEADFILE

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "windows.h"
#include "TimeOut.h"
#include "NetMsg.h"
#include <time.h>
#include <map>
using namespace std;
using namespace world_kernel;

struct PlayerInfo
{
	int			tPoint;
	OBJID		idAccount;
	int			nLevel;
	DWORD		dwData0C;
	DWORD		dwData10;
	DWORD		dwData14;
	NAMESTR		szAccount;
	OBJID		idUser;
	NAMESTR		szName;
	PROCESS_ID	idProcess;
	NAMESTR		szNotify;
	SOCKET_ID	idSocket;
	UCHAR		ucTimer;
	DWORD		idPassword;
	int			nData58;
	int			nData5C;
	int			nData60;
	UCHAR		ucType;
	UCHAR		ucSubUser;
	DWORD		dwData68;
};

struct CPlayer
{
	CPlayer();
	OBJID	GetID()					{ return idUser; }	char*	GetName()	{ return szName; }
	void	ReleaseByOwner()		{ delete this; }
	OBJID	GetProcessID()			{ return idProcess; }
	bool	SendMsg(CNetMsg* pMsg);
	bool	IsAgent()				{ return idSocket == SOCKET_NONE; }
	bool	IsGM()					{ return (strstr(szName, "[GM]") || strstr(szName, "[PM]")); }
	bool	IsPM()					{ return (strstr(szName, "[PM]") != NULL); }

public:
	void	OnTimer(time_t tCurr);
public:
	void	Create(const PlayerInfo* pInfo);
	void	LoginToMapGroup();
	int		GetRoleLimit() const;
	bool	IsPwdSetted()			{ return idPassword != 0; }	bool	MatchPwd(const int* pIdx, const char* pInput, int nLen);	void	SendPwdChallenge();	bool	CheckPwd(const char* pInput, int nLen);

public:
	CTimeOut	m_tTick;
	int		m_tPoint;
	OBJID	m_idAccount;
	int 	m_nLevel;
	DWORD	m_dwData14;
	DWORD	m_dwData18;
	DWORD	m_dwData1C;
	NAMESTR		szAccount;
	OBJID		idUser;
	NAMESTR		szName;
	PROCESS_ID	idProcess;
	NAMESTR		szNotify;
	SOCKET_ID	idSocket;	void	SetPwdChar(int index, UCHAR ucChar)	{ CHECK(index>=0 && index<26); m_setPwd[index] = ucChar; }
	UCHAR		ucTimer;
	DWORD		idPassword;
	int			nData60;
	int			nData64;
	int			nData68;
	UCHAR		ucType;
	UCHAR		ucSubUser;
	DWORD		dwData70;
	UCHAR		m_setPwdIdx[3];
	UCHAR		m_setPwd[26];
	UCHAR		m_bufPad91[3];
	int			m_nPwdErrCount;
	CTimeOut	m_tTimer;
	CTimeOut	m_tPwd;

public:
	MYHEAP_DECLARATION(s_heap)
};

struct LOGINBAN_INFO
{
	OBJID		idAccount;
	time_t		tStart;
	int			nSecs;
};
class CLoginBanSet : public map<OBJID, LOGINBAN_INFO>
{
public:
	void	ClearTimeout();
};
extern CLoginBanSet	g_setPwdBan;
extern CLoginBanSet	g_setPunishBan;

#endif
