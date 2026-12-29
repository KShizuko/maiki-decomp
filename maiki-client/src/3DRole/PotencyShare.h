#if !defined(AFX_POTENCYSHARE_H__INCLUDED_)
#define AFX_POTENCYSHARE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"

class CPotencyShare
{
public:
	CPotencyShare();
	~CPotencyShare();

	static CPotencyShare*	GetInstance();

public:
	virtual BOOL		IsFamilyLinked	();
	virtual BOOL		IsSharing		();
	virtual OBJID		GetMemberID		();
	virtual DWORD		GetPotency		();
	virtual char*		GetMemberName	();
	virtual void		SetShare		(OBJID idMember, DWORD dwPotency);
	virtual void		Reset			();

private:
	OBJID	m_idMember;
	DWORD	m_dwPotency;
	char	m_szMemberName[256];
};

CPotencyShare*	PotencyShareQuery	();

#endif
