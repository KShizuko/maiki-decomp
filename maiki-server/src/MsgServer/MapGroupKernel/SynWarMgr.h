#if !defined(MK_SYNWARMGR_H)
#define MK_SYNWARMGR_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include <time.h>
#include "define.h"
#include "TimeOut.h"
#include <vector>
#include <map>

struct MK_SYNWAR_BATTLELEV
{
	OBJID	idUser;
	OBJID	idSyn;
	int		nBattleLev;
};
struct MK_SYNWAR_SORT
{
	OBJID	idUser;
	int		nNum;
	char	szName[_MAX_NAMESIZE];
};
struct MK_SYNWAR_ELEM14
{
	DWORD	dwMk[5];
};
struct MK_SYNWAR_SYN
{
	OBJID	idSyn;
	char	szName[_MAX_NAMESIZE];
};

class CUser;	class CEudemon;
class CSynWarMgr
{
	friend class CMsgSynWar;
public:
	CSynWarMgr();
	virtual ~CSynWarMgr();	void	Release()	{ delete this; }

public:
	bool	Create		(PROCESS_ID idProcess);
	void	OnTimer		(time_t tCurr);

public:
	void	SetFlag98	(BYTE bFlag)		{ m_btPart83 = bFlag; }
	BYTE	GetFlag98	()					{ return m_btPart83; }
	void	SetFlag99	(BYTE bFlag)		{ m_btPart84 = bFlag; }
	BYTE	GetFlag99	()					{ return m_btPart84; }
	bool	FinishByFlag		();
	bool	OnFlagNpcDie		();
	void	SetWarNpc			(OBJID idNpc, OBJID idOwnerSyn);

public:
	bool	EnterWar			(CUser* pUser, bool bByReadyMap);
	bool	IsWarTime			();	bool	IsSynWarTime		()	{ return IsWarTime(); }	void	SetBroodNpcID	(OBJID idNpc)	{ m_idBroodNpc = idNpc; }
	bool	SendStart			(CUser* pUser);
	bool	UpdateKillSort		(CUser* pUser);
	bool	SendAllyName		(CUser* pUser);
	bool	SendEnemyNames		(CUser* pUser, int nPage);
	OBJID	GetSynMapOccupySynID	();
	bool	SendLeaderBattleLev	(CUser* pUser);
	void	SendNpcBrood		(CUser* pUser);
	bool	ReviveOther			(CUser* pUser, CEudemon* pTarget, bool bSecond);
	bool	ReviveSelf			(CUser* pUser, bool bSecond);
	bool	LeaveWar			(CUser* pUser);
	bool	QuerySynWarScore	(CUser* pUser);

protected:
	__int64	GetExpAward			(int nExpType, int nOldLev, __int64 i64OldExp, int nNewLev, __int64 i64NewExp);
	void	CountMapUser		(int* pOwnerAmount, int* pOtherAmount);
	DWORD	GetWeekTime			();
	bool	IsInWeekTime		(DWORD dwStart, DWORD dwEnd);
	bool	BroadcastStart		();
	bool	FinishByTime		();
	bool	EndWar				();
	bool	SendMapMaster		(CUser* pUser);
	void	SendKillSort		();
	bool	IsKillSortChanged	();
	void	AddWarSyn			(OBJID idSyn, LPCTSTR szName);
	MK_SYNWAR_SYN*	GetWarSynByIndex	(int nIndex);
	bool	IsUserAwarded		(OBJID idUser);
	void	SetUserAwarded		(OBJID idUser, DWORD dwFlag);
	void	RebuildBattleLev	();
	void	SendBattleLev		();
	void	SendUserPos			();
	void	AddBattleLev		(OBJID idUser, OBJID idSyn, int nBattleLev);

protected:
	CTimeOut		m_tmWar;
	CTimeOut		m_tmScore;
	CTimeOut		m_tmKillSort;
	CTimeOut		m_tmBattleLev;
	CTimeOut		m_tmUserPos;
	CTimeOut		m_tmCount;
	DWORD			m_dwPart47;
	DWORD			m_dwEndTime;
	DWORD			m_dwStartTime;
	int				m_nStatus;
	BYTE			m_bStarted;
	DWORD			m_dwWarSecs;
	OBJID			m_idOwnerSyn;
	OBJID			m_idFlagNpc;
	OBJID			m_idBroodNpc;
	OBJID			m_idWarMap;
	int				m_nOwnerRect[4];
	int				m_nEntryRect[8];
	OBJID			m_idReadyMap;
	int				m_nPart81;
	int				m_nPart82;
	BYTE			m_btPart83;
	BYTE			m_btPart84;
	PROCESS_ID		m_idProcess;
	std::vector<MK_SYNWAR_SORT>		m_vecSort;
	std::vector<OBJID>				m_setSortSent;
	int				m_nOtherAmount;
	int				m_nOwnerAmount;
	std::vector<MK_SYNWAR_ELEM14>	m_setPart85;
	std::vector<MK_SYNWAR_SYN>		m_setWarSyn;
	std::map<OBJID, DWORD>			m_mapAward;
	std::vector<MK_SYNWAR_BATTLELEV>	m_vecBattleLev;
};

#endif
