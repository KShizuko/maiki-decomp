#if !defined(AFX_MATEINTEAM_H__INCLUDED_)
#define AFX_MATEINTEAM_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"

class CMateInTeam
{
public:
	CMateInTeam();
	~CMateInTeam();

	static CMateInTeam*	GetInstance();

public:
	virtual void		CheckMate		();
	virtual void		Reset			();
	virtual BOOL		IsMateInTeam	();
	virtual BOOL		IsMateNear		();
	virtual BOOL		DelMember		(OBJID idMember);
	virtual BOOL		AddMember		(OBJID idMember);
	virtual void		Process			();
	virtual void		SetMate			(const char* pszMate);

private:
	void				UpdateMate		();

private:
	OBJID	m_idMate;
	DWORD	m_dwData08;
	DWORD	m_dwTimeSearch;
	BOOL	m_bMateNear;
	BOOL	m_bActive;
};

CMateInTeam*	MateInTeamQuery	();

#endif
