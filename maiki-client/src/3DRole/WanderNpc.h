#if !defined(AFX_WANDERNPC_H__INCLUDED_)
#define AFX_WANDERNPC_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "Player.h"

class CWanderNpc : public CPlayer
{
	friend struct WanderNpcProbe;
public:
	CWanderNpc();
	virtual ~CWanderNpc();

public:
	virtual void	Process			(void* pInfo);
	virtual BOOL	ProcessCommand	(void);

	void			SetCenter		(int nPosX, int nPosY);
	void			SetRange		(int nRangeX, int nRangeY);
	void			Pause			(void);
	void			Resume			(void);

private:
	void			WalkTo			(int nPosX, int nPosY);

private:
	DWORD	m_dwWanderTime;
	BOOL	m_bWanderReady;
	CMyPos	m_posCenter;
	int		m_nRangeX;
	int		m_nRangeY;
	BOOL	m_bPause;
};

#endif
