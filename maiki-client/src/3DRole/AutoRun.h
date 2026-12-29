#if !defined(AFX_AUTORUN_H__INCLUDED_)
#define AFX_AUTORUN_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include "Path.h"
#include <string>

class CAStar;

class CAutoRun
{
public:
	CAutoRun();
	~CAutoRun();

	static CAutoRun*	GetInstance();

public:
	virtual int			Start			(int nPosX, int nPosY, const char* pszDest, BOOL bRandom);
	virtual void		Stop			();
	virtual BOOL		IsRunning		();
	virtual BOOL		IsMoving		();
	virtual BOOL		CheckArrive		();
	virtual void		Go				();
	virtual void		StartSearch		();
	virtual void		StopSearch		();
	virtual BOOL		FindPath		();
	virtual BOOL		Interrupt		();
	virtual DEQUE_STEP&	ResetStep		();
	virtual void		GetNextPos		(CMyPos& posNext);
	virtual void		InsertPath		(int nPosX, int nPosY, CPath& objPath);
	virtual void		FillPath		(CPath& objPath);
	virtual void		Init			();
	virtual void		SetArriveData	(int nData);

private:
	HANDLE			m_hThread;
	CMyPos			m_posStart;
	CMyPos			m_posTarget;
	std::string		m_strDest;
	BOOL			m_bRunning;
	BOOL			m_bMoving;
	int				m_nData30;
	int				m_nRetry;
	CAStar*			m_pAStar;
	DEQUE_STEP		m_setStep;
	int				m_nArriveData;
};

CAutoRun*	AutoRunQuery	();

#endif
