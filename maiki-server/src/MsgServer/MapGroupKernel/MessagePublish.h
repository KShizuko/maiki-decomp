#if !defined(MK_MESSAGEPUBLISH_H)
#define MK_MESSAGEPUBLISH_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameObj.h"
#include "GameData.h"
#include "TimeOut.h"
#include <list>

enum MESSAGEDATA
{
	MESSAGE_Id = 0,
	MESSAGE_NextId,
	MESSAGE_UserId,
	MESSAGE_UserName,
	MESSAGE_CreateTime,
	MESSAGE_Addition,
	MESSAGE_Words,
};
char	szAdQueueTable[];
typedef	CGameData<MESSAGEDATA, szAdQueueTable, szID>		CMessageData;

const int	_MAX_MSG_DB_LEN				= 120;
const int	_MAX_MSG_SEND_LEN			= 81;
const unsigned short _TXTATR_WORLD_AD	= 2017;
const int	MESSAGE_INTERVAL_SECS		= 45;
const int	MESSAGE_MAX_PER_USER		= 5;
const int	MESSAGE_PROMOTE_TOP			= 15;
const int	MESSAGE_PER_PAGE			= 10;
const int	MESSAGE_PART0_LAST			= 5;
const int	CONFIGTYPE_GM_MESSAGE		= 4000;

class IDatabase;
class CUser;
class CMessagePublish
{
public:
	CMessagePublish();
	virtual ~CMessagePublish();	void	Release()	{ delete this; }

public:
	bool	Create		(IDatabase* pDb, PROCESS_ID idProcess);
	bool	CanPublish	(CUser* pUser);
	bool	CheckMessage(LPCTSTR szMessage);
	bool	Publish		(CUser* pUser, LPCTSTR szMessage);
	int		Promote		(OBJID idMsg, int nSteps);
	void	Remove		(OBJID idMsg);
	bool	OnTimer		();
	void	List		(CUser* pUser, int nPageNo);
	void	ListMine	(CUser* pUser, int nPageNo);
	void	ListPageOf	(CUser* pUser, OBJID idMsg);
	void	Dump		();
protected:
	void	NotifyRemoved(OBJID idUser);

protected:
	typedef std::list<CMessageData*>	MESSAGE_SET;
	MESSAGE_SET		m_setMessage;
	CTimeOut		m_tBroadcast;
	CTimeOut		m_tPart3;
	PROCESS_ID		m_idProcess;
};

BOOL	IsMessageLevel(int nLevel);

#endif
