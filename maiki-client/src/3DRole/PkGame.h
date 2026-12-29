#if !defined(AFX_PKGAME_H__INCLUDED_)
#define AFX_PKGAME_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include <string>
#include <time.h>

struct PKGAME_RANK
{
	DWORD			dwData;
	std::string		strName;
};

class IPkGame
{
public:
	virtual bool			IsActive			()									= 0;
	virtual void			Show				(int nPosX, int nPosY)				= 0;
	virtual void			Reset				()									= 0;
	virtual void			Begin				()									= 0;
	virtual void			End					()									= 0;
	virtual void			ChangeField			()									= 0;
	virtual void			SetRank				(int nIndex, const char* pszName, DWORD dwData)	= 0;
	virtual void			SetResult			(const DWORD* pdwKill, const __int64* pi64Exp)	= 0;
	virtual void			GetResult			(int* pnField, DWORD* pdwKill, __int64* pi64Exp)	= 0;
	virtual void			SetSurvival			(const DWORD* pdwSurvival, const DWORD* pdwGhost)	= 0;
	virtual void			ShowLeaveMsg		(const char* pszName, int nRank)	= 0;
	virtual BOOL			CanJoin				()									= 0;
	virtual void			Join				()									= 0;
	virtual void			AddKill				()									= 0;
};

class CPkGame : public IPkGame
{
public:
	CPkGame();
	~CPkGame();

	static IPkGame*	GetInstance();

public:
	virtual bool			IsActive			();
	virtual void			Show				(int nPosX, int nPosY);
	virtual void			Reset				();
	virtual void			Begin				();
	virtual void			End					();
	virtual void			ChangeField			();
	virtual void			SetRank				(int nIndex, const char* pszName, DWORD dwData);
	virtual void			SetResult			(const DWORD* pdwKill, const __int64* pi64Exp);
	virtual void			GetResult			(int* pnField, DWORD* pdwKill, __int64* pi64Exp);
	virtual void			SetSurvival			(const DWORD* pdwSurvival, const DWORD* pdwGhost);
	virtual void			ShowLeaveMsg		(const char* pszName, int nRank);
	virtual BOOL			CanJoin				();
	virtual void			Join				();
	virtual void			AddKill				();

private:
	__time32_t		GetTodayTime		(const struct tm* pTm, int nHour, int nMin, int nSec);

private:
	bool			m_bActive;
	DWORD			m_dwSurvival;
	DWORD			m_dwGhost;
	PKGAME_RANK		m_setRank[3];
	OBJID			m_idDoc;
	int				m_nField;
	DWORD			m_dwKill;
	__int64			m_i64Exp;
	USHORT			m_usKillCount;
	bool			m_bOver;
};

IPkGame*	PkGameQuery	();

#endif
