#if !defined(AFX_NPCMANAGER_H__6F4AFF3F_CAF1_499D_A8AD_DAF034223CE6__INCLUDED_)
#define AFX_NPCMANAGER_H__6F4AFF3F_CAF1_499D_A8AD_DAF034223CE6__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "define.h"
#include "npc.h"
#include "GameObjSet.h"
#include "NpcGenerator.h"
#include "T_SingleMap.h"
#include "T_MyQueue.h"

const int	MAXNPC_PER_ONTIMER			= 20;

#ifdef	_DEBUG
const int	AGENT_GEN_DELAY_SECS		= 1;
#else
const int	AGENT_GEN_DELAY_SECS		= 10;
#endif

typedef	IGameObjSet<INpc>	INpcSet;
typedef	CGameObjSet<INpc>	CNpcSet;
typedef	CSingleMap<INpc>	INpcBigSet;
typedef	CSingleMap<INpc>	CNpcBigSet;

struct NpcInfoStruct;
class CNpcManager
{
public:
	CNpcManager();
	virtual ~CNpcManager();
	bool			Create();
	virtual void	Release()		{ delete this; }

	INpc*		QueryNpc(OBJID id)	{ return QuerySet()->GetObj(id); }
	CAgent*		QueryAgent(OBJID id)	{ INpc* pNpc=QuerySet()->GetObj(id); if(pNpc) return pNpc->QueryInterface(TYPE_OF(CAgent)); return NULL; }
	CAgent*		QueryAgent(LPCTSTR szName);
	INpcBigSet*	QuerySet()			{ CHECKF(m_pNpcSet); return m_pNpcSet; }
	typedef	CMyQueue<OBJID>	NPCID_RECYCLE;
	NPCID_RECYCLE*	QueryRecycle()	{ return &m_setRecycle; }
	void		ClearNpc()			{ CHECK(m_pNpcSet); m_pNpcSet->Clear(); }

public:
	void OnTimer(DWORD nCurr);
	int	CountActiveNpc();
	void	BusySleep(int nMilliSecs);

public:
	OBJID	SpawnNewNpcID();

protected:
	INpcBigSet*	m_pNpcSet;
	CMyQueue<CAgent*>	m_setAgentGen;

private:
	OBJID		m_idLastNewNpc;
	CMyQueue<OBJID>	m_setRecycle;
	CTimeOut	m_tAgentDelay;

public:
	int			m_nActiveNpc;
	bool		m_bBusy;
	CTimeOut	m_tBusy;
};

class CGenManager
{
public:
	bool	Create();
	void	OnTimer();
protected:
	int		m_idxCurrGen;
	int		m_nStep;
};

#endif
