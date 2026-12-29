#if !defined(AFX_DEFSHARE_H__INCLUDED_)
#define AFX_DEFSHARE_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include <string>

class CDefShare
{
public:
	CDefShare();
	~CDefShare();

	static CDefShare*	GetInstance();

public:
	virtual BOOL		IsActive			();
	virtual void		Activate			();
	virtual void		Reset				();
	virtual int			GetMDefShare		();
	virtual int			GetDefShare			();
	virtual OBJID		GetMDefMemberID		();
	virtual OBJID		GetDefMemberID		();
	virtual const char*	GetDefMemberName	();
	virtual const char*	GetMDefMemberName	();
	virtual void		SetShare			(OBJID idDefMember, int nDefShare, OBJID idMDefMember, int nMDefShare);

private:
	void	ShowTeamEffect	(const char* pszEffect);
	void	ShowMsg			(int nMsg);
	void	ShowEffect		(const char* pszHeroEffect, OBJID idMember, const char* pszMemberEffect);

private:
	int			m_nDefShare;
	int			m_nMDefShare;
	int			m_idDefMember;
	int			m_idMDefMember;
	std::string	m_strDefMemberName;
	std::string	m_strMDefMemberName;
	BOOL		m_bActive;
};

CDefShare*	DefShareQuery	();

#endif
