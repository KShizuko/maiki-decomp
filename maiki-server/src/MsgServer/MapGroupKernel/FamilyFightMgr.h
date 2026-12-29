#if !defined(MK_FAMILYFIGHTMGR_H)
#define MK_FAMILYFIGHTMGR_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "TimeOut.h"
#include "Myheap.h"
#include <vector>
#include <map>

class CUser;	class CGameMap;	class CFamily;
typedef std::map<OBJID, OBJID>	FAMILYMAP_SET;
const int	MAP_LEV_MIN		= 1;
const int	MAP_LEV_MAX		= 5;
const int	FAMILY_LEV_MIN	= 0;
const int	FAMILY_LEV_MAX	= 4;

class CFightMap
{
public:
	CFightMap(OBJID idMap, int nMapLev, OBJID idNpc, OBJID idFamily);
	virtual ~CFightMap();
	static CFightMap*	CreateNew(OBJID idMap, int nMapLev, OBJID idNpc, OBJID idFamily);

public:
	bool	AddChallenger		(OBJID idFamily);
	bool	DelChallenger		(OBJID idFamily);
	bool	IsChallenger		(OBJID idFamily);
	void	ClearChallenger		();
	void	ClearChallengeMap	();
	int		GetChallengerAmount	()							{ return m_setChallenger.size(); }

public:
	void	SendStartNotice		();
	void	SendJoinChallenge	();
	bool	HasOtherChallengerInMap	(CGameMap* pMap, CUser* pUser);
	bool	HasFamilyMemberInMap	(CGameMap* pMap, OBJID idFamily);
	OBJID	SelectVictor		(CGameMap* pMap);
	bool	JudgeVictor			(CGameMap* pMap, CUser* pUser, bool bTimeUp);
	void	EndFight			(CGameMap* pMap, OBJID idWinner);
	void	Reset				();
	void	SetOccupyFamily		(OBJID idVictor);
	void	OnDayTimer			();
	static bool	IsSystemTruce	();
	bool	EnterMap			(CUser* pUser);
	bool	OccupyDirect		(CFamily* pFamily);
	bool	CancleOccupy		(CUser* pUser);
	int		GetTruce			();
	static bool	IsTruce			(int nTruce);
	bool	AwardOccupyPrize	(CUser* pUser, int nFamilyLev);
	bool	AwardOccupyExp		(CUser* pUser);
	int		GetChallengeCost	();
	int		GetHarvestDate		();
	int		GetOccupyDays		();
	static OBJID	GetOccupyPrize	(int nMapLev, int nFamilyLev);
	static OBJID	GetDayPrize		(int nDays, int nMapLev, int nFamilyLev, bool bFlag);
	static LPCTSTR	GetPrizeName	(OBJID idItemType);
	static int	GetExpPrizeRate	(int nDays);
	bool	IsFightTime			();

public:
	OBJID	GetMapID			()							{ return m_idMap; }
	LPCTSTR	GetMapName			();
	LPCTSTR	GetOwnerName		();
	OBJID	GetNpcID			()							{ return m_idNpc; }
	OBJID	GetOwnerFamily		()							{ return m_idOwnerFamily; }
	int		GetMapLev			()							{ return m_nMapLev; }

protected:
	typedef std::vector<OBJID>		CHALLENGER_SET;
	CHALLENGER_SET	m_setChallenger;
	OBJID			m_idOwnerFamily;
	OBJID			m_idVictor;
	OBJID			m_idNpc;
	OBJID			m_idMap;
	int				m_nMapLev;
	PROCESS_ID		m_idProcess;

	friend class CFamilyFightMgr;

public:
	MYHEAP_DECLARATION(s_heap)
};

class CFamilyFightMgr
{
public:
	CFamilyFightMgr();
	virtual ~CFamilyFightMgr();	void	Release()	{ delete this; }
	static CFamilyFightMgr*	CreateNew(PROCESS_ID idProcess)		{ CFamilyFightMgr* pMgr = new CFamilyFightMgr; if (pMgr) pMgr->m_idProcess = idProcess; return pMgr; }
	bool	JudgeVictor(CUser* pUser);
public:
	bool	Create		();
	void	OnTimer		(int* pTimerState);

public:
	CFightMap*	QueryFightMap		(OBJID idMap);
	int			GetChallengerAmount	(OBJID idMap);
	bool		AddChallenger		(OBJID idMap, OBJID idFamily);
	bool		DelChallenger		(OBJID idMap, OBJID idFamily);
	static DWORD	GetLocalHHMM	();
	static int	GetPhase			(DWORD dwHHMM);
	bool		Challenge			(CUser* pUser, OBJID idMap);
	bool		CancleOccupy		(CUser* pUser, OBJID idMap);
	bool		EnterFight			(CUser* pUser, OBJID idMap);
	bool		IsAllowEnterMap		();
	bool		QueryMapChallenge	(CUser* pUser, OBJID idNpc);
	void		QueryMapList		(CUser* pUser, int nPageNo);
	void		QueryPrizeInfo		(CUser* pUser, OBJID idMap);
	bool		FamilyAction29		(CUser* pUser, OBJID idMap);
	bool		FamilyAction30		(CUser* pUser, OBJID idMap);
	void		SendFightInfo		(CUser* pUser);
	bool		CancleChallenge		(CUser* pUser, OBJID idMap);
	CFightMap*	QueryFightMapByNpc	(OBJID idNpc);
	bool		IsChallengeTime		();
	bool		IsBeforeFight		();
	bool		IsBeforeFightDay	(DWORD dwYYMMDDhhmm);
	bool		CheckMemberExpDate	(CUser* pUser);
	bool		CheckMemberJoinDate	(CUser* pUser);
	bool		IsSameFightDay		(DWORD dwCancleYYMMDDhhmm);

protected:
	bool		AddFightMap			(OBJID idMap, int nMapLev, OBJID idOwnerNpc, OBJID idFamily);
	void		SetPhase			(int nPhase);
	void		SendStartNotice		();
	void		SendChallengeExist	(CUser* pUser);
	void		SendJoinChallenge	();
	void		ClearChallengeAll	();
	void		ResetAll			();
	void		ReleaseAll			();
	void		OnDayTimer			();

protected:
	typedef std::vector<CFightMap*>		FIGHTMAP_SET;
	FIGHTMAP_SET	m_setFightMap;
	int				m_nPhase;
	CTimeOut		m_tPhase;
	PROCESS_ID		m_idProcess;
};

#endif
