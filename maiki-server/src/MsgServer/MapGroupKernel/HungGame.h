#if !defined(MK_HUNGGAME_H)
#define MK_HUNGGAME_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "define.h"
#include "AutoLink.h"
#include "User.h"

struct HUNG_INFO
{
	int		nEffectTime;
	int		nGodTime;
	int		nRemainTime;
};

struct HUNG_ADJUST
{
	bool			bAward;
	OBJID			idEudemon;
	MK_UPLEV_INFO	info;
	HUNG_ADJUST()	{ bAward = false; idEudemon = ID_NONE; }
};

class CHungGame
{
public:
	CHungGame();
	virtual ~CHungGame();
	virtual void	Release()		{ delete this; }

public:
	bool	Create				(PROCESS_ID idProcess, CUser* pUser);
	bool	IsAutoExercise		();
	bool	CheckHungMap		();
	bool	SaveHungTime		();
	void	ResetBeginOnline	();
	int		GetHungTimeLimit	();
	void	GetHungInfo			(HUNG_INFO* pInfo);
	void	SetHungMode			(int nMode);
	bool	IsAutoHung			();
	bool	BalanceHungGame		(DWORD dwData);
	bool	SendHungInfo		();
	bool	SendBalanceList		(DWORD dwData);
	int		GetHungAddRate		();
	int		GodStatusToMinutes	(DWORD dwStatus);
	bool	AwardHungTime		(int nMinutes);

protected:
	CAutoLink<CUser>	m_pOwner;
	PROCESS_ID			m_idProcess;
	int					m_nHungMode;
	DWORD				m_dwBeginOnline;
};

#endif
