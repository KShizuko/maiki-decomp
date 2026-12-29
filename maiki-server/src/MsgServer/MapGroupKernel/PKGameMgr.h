#if !defined(MK_PKGAMEMGR_H)
#define MK_PKGAMEMGR_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include <time.h>
#include "define.h"
#include "TimeOut.h"
#include <map>
#include <vector>
class CGameMap;
class CUser;

struct PKGAME_SCORE
{
	OBJID	id;
	int		nValue;
	char	szName[_MAX_NAMESIZE];

	PKGAME_SCORE()	{}
	PKGAME_SCORE(OBJID idUser, int nVal, LPCTSTR szUserName)
	{
		id		= idUser;
		nValue	= nVal;
		memset(szName, 0, sizeof(szName));
		if(szUserName)
			SafeCopy(szName, szUserName, _MAX_NAMESIZE);
	}
	bool operator < (const PKGAME_SCORE& info) const	{ return nValue > info.nValue; }
};

class CPKGameMgr
{
public:
	CPKGameMgr();
	virtual ~CPKGameMgr();	void	Release()	{ delete this; }

public:
	bool	Create		(PROCESS_ID idProcess);
	void	OnTimer		(time_t tCurr);
	bool	OnMapTimer	(CGameMap* pMap);
	bool	EnterMap	(CUser* pUser, bool bNoRecord);
	bool	UpdateScore	(OBJID idUser, int nGroup, LPCTSTR szName, int nValue);
	int		GetRank		(CUser* pUser);
	__int64	GetGainedExp(CUser* pUser);
	bool	IsInTopGroup(OBJID idUser);				int	GetTopGroupAmount()	{ return m_setTopGroup.size(); }
	bool	RankTopGroup(OBJID idWinner);
	bool	RewardRank	(CUser* pUser, int nRank);
	void	RemoveTopGroupUser(OBJID idUser);	int	GetState()	{ return m_nState; }

protected:
	void	ClearScoreList();
	bool	IsTime		(int* pType);
	bool	GetLevInfo	(int nLev, OBJID* pidMap, int* pnUserPoint, int* pnEudPoint, int* pnGroup);
	bool	JoinGame	(CUser* pUser);
	bool	GetGameSecs	(int* pnSecs);
	bool	End			();
	void	AddTopGroupUser(OBJID idUser);
	static bool	IsValidTime(int nType, int nDay, int nHour, int nMin);

protected:
	DWORD			m_dwPart43;
	int				m_nMonthDay;
	int				m_nMonthHour;
	int				m_nMonthMin;
	int				m_nWeekDay;
	int				m_nWeekHour;
	int				m_nWeekMin;
	CTimeOutMS		m_tmEnter;
	CTimeOutMS		m_tmGame;
	int				m_nState;
	int				m_nType;
	typedef std::vector<PKGAME_SCORE>			SCORE_VEC;
	typedef std::map<int, SCORE_VEC>			SCORE_SET;
	SCORE_SET		m_setScore;
	typedef std::map<OBJID, OBJID>				TOPGROUP_SET;
	TOPGROUP_SET	m_setTopGroup;
	bool			m_bTopFiveLogged;
};

#endif
