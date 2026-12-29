#if !defined(MK_VIRTUALTIME_H)
#define MK_VIRTUALTIME_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include <vector>

class CVirtualTimeOut
{
public:
	CVirtualTimeOut(int nIntervalSecs);
	virtual ~CVirtualTimeOut();

public:
	void	Update		();
	bool	IsTimeOut	();
	bool	IsTimeOut	(int nSecs);
	bool	ToNextTick	(int nSecs);
	int		GetRemain	();
	void	SetInterval	(int nSecs)				{ m_nInterval = nSecs; }
	bool	TimeOver	()						{ if(IsActive() && IsTimeOut()) return Clear(),true; return false; }
	void	Clear		()						{ m_nInterval = m_tUpdateTime = 0; }
	bool	IsActive	()						{ return m_tUpdateTime != 0; }

protected:
	int		m_nInterval;
	DWORD	m_tUpdateTime;
};

struct VTIME_DAY
{
	WORD	usYear;
	BYTE	ucMonth;
	BYTE	ucDay;
	BYTE	ucSolarTerm;
	WORD	usSunrise;
	WORD	usSunset;
};

class CUser;
class CNetMsg;
class CVirtualTime
{
public:
	CVirtualTime();
	virtual ~CVirtualTime();
	void	Release()				{ delete this; }

public:
	bool	Create		();
	DWORD	GetTimeData	(int nType);
	VTIME_DAY*	QueryDay	(DWORD dwTime);
	void	SetSpeed	(DWORD dwSpeed);
	void	AddTime		(DWORD dwAddSec);
	DWORD	GetTime		();
	void	OnTimer		();
	void	BroadcastMsg(CNetMsg* pMsg);
	void	SendTime	(CUser* pUser);
	void	ShowTime	(CUser* pUser);

protected:
	std::vector<VTIME_DAY>	m_vecVitualTime;
	CVirtualTimeOut	m_tmDay;
	CVirtualTimeOut	m_tmSunrise;
	CVirtualTimeOut	m_tmSunset;
	DWORD	m_dwAddSec;
	DWORD	m_dwSpeed;
	BYTE	m_bNight;
	DWORD	m_tLast;
	DWORD	m_dwVirtualSec;
};

#endif
