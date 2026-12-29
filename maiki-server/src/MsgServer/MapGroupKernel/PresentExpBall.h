#if !defined(MK_PRESENTEXPBALL_H)
#define MK_PRESENTEXPBALL_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include <time.h>
#include "define.h"
#include <vector>
#include <map>

class CUser;

const int		EXPBALL_INTERVAL_SECS	= 600;
const DWORD		EXPBALL_ANSWER_SECS		= 30;
const DWORD		EXPBALL_ROUND_SECS		= 90;
const int		EXPBALL_TRIES			= 3;
const int		EXPBALL_CANDIDATE_MAX	= 3000;
const DWORD		EXPBALL_COOLDOWN_TYPE	= 8;
const OBJID		EXPBALL_PRIZE_ACTION	= 1000180;
const OBJID		EXPBALL_MAP_EXCLUDE1	= 601;
const OBJID		EXPBALL_MAP_EXCLUDE2	= 600;

enum
{
	EXPBALL_IDLE	= 0,
	EXPBALL_SEND	= 1,
	EXPBALL_WAIT	= 2,
	EXPBALL_END		= 3,
};

struct EXPBALL_INFO
{
	int		nTimes;
	OBJID	idQuiz;
	int		nAnswer;
	DWORD	tSend;
};

class CPresentExpBall
{
public:
	CPresentExpBall();
	virtual ~CPresentExpBall();
	ULONG	Release()					{ delete this; return 0; }

public:
	void	OnTimer			(time_t tCurr);
	void	Answer			(CUser* pUser, int nAnswer);
	void	QuitUser		(CUser* pUser);

protected:
	int		GetBallAmount	();
	bool	SelectUsers		();
	void	CheckEnd		();
	void	SetInfo			(OBJID idUser, int nTimes, OBJID idQuiz, int nAnswer);
	bool	SendQuestion	(CUser* pUser, int nTimes);
	void	EraseUser		(OBJID idUser);
	bool	GetInfo			(OBJID idUser, int* pTimes, DWORD* pSend);

protected:
	typedef std::vector<OBJID>				USER_SET;
	typedef std::map<OBJID, EXPBALL_INFO>	INFO_SET;
	USER_SET	m_setUser;
	INFO_SET	m_setInfo;
	int			m_nInterval;
	int			m_tLast;
	int			m_nState;
	DWORD		m_tStart;
};

#endif
