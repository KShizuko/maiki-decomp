#if !defined(MK_USERSTATUSSAVE_H)
#define MK_USERSTATUSSAVE_H

#if _MSC_VER > 1000
#pragma once
#endif

#include <map>
#include <time.h>
#include "define.h"
#include "StatusMore.h"

class CUser;

struct USERSTATUS
{
	typedef std::map<int, StatusInfoStruct>	MAP_STATUS;
	typedef std::map<OBJID, int>			MAP_EGG;
	MAP_STATUS		setStatus;
	MAP_EGG			setEggTime;
	int				nKeepMS;
	clock_t			tSave;
	USERSTATUS() : nKeepMS(0), tSave(0) {}
};

class CUserStatusSave
{
public:
	CUserStatusSave();
	virtual ~CUserStatusSave();
	virtual void	Release()		{ delete this; }
	static CUserStatusSave*	CreateNew()		{ return new CUserStatusSave; }

public:
	int		GetEggTime	(OBJID idUser, OBJID idItem);
	bool	OnLogin		(CUser* pUser);
	bool	OnLogout	(CUser* pUser);
	void	OnTimer		(time_t tCurr);

protected:
	bool	RestoreStatus	(CUser* pUser);
	int		QueryEggTime	(OBJID idUser, OBJID idItem);
	bool	IsSaved			(OBJID idUser);
	bool	SaveStatus		(CUser* pUser);
	bool	EraseUser		(OBJID idUser);
	bool	Clear			();
	bool	IsSaveStatus	(int nStatus);

protected:
	typedef std::map<OBJID, USERSTATUS>	MAP_USER;
	MAP_USER		m_setUser;

	MYHEAP_DECLARATION(s_heap)
};

#endif
