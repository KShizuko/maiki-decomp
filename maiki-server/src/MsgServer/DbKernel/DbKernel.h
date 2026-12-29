#ifndef	DBKERNEL_H
#define	DBKERNEL_H

#pragma warning(disable:4786)
#include <map>
#include <vector>
#include "define.h"
#include "..\..\MsgServer\share\I_Shell.h"

class	IDatabase;
class	IMessagePort;

const int	MSGPORT_DB			= MSGPORT_DBSERVICE;

struct USERINFO
{
	OBJID				idUser;
	DWORD				tCreate;
	std::vector<OBJID>	setKey;
};

class CDBKernel : public IDBService
{
public:
	CDBKernel()				{}
	virtual ~CDBKernel()	{}

public:
	virtual bool	Create(IMessagePort* pPort);
	virtual bool	ProcessMsg(OBJID idPacket, void* buf, int nType, int nFrom);
	virtual bool	OnTimer(time_t tCurr);
	virtual bool	Release();

protected:
	bool		OnUserLogin	(const void* pMsg);
	USERINFO*	CreateInfo	(OBJID idUser);
	void		EraseInfo	(OBJID idUser);
	USERINFO*	FindInfo	(OBJID idUser);
	void		ReleaseInfo	(USERINFO* pInfo);

protected:
	typedef	std::map<OBJID, USERINFO*>	INFO_SET;
	INFO_SET		m_setInfo;
	int				m_nTimeoutRelease;
	OBJID			m_idProcess;
	IMessagePort*	m_pMsgPort;
	IDatabase*		m_pDb;
};

#endif
