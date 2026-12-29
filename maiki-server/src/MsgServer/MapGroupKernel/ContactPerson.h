#if !defined(MK_CONTACTPERSON_H)
#define MK_CONTACTPERSON_H

#if _MSC_VER > 1000
#pragma once
#endif

#include <windows.h>
#include <map>
#include "define.h"
#include "AutoLink.h"

struct CONTACTINFO
{
	OBJID	id;
	char	szName[_MAX_NAMESIZE];
	DWORD	dwPart18;
	int		nLeaveWordTime;
};

class CUser;
class IDatabase;
class CMsgName;
class CContactPerson
{
public:
	CContactPerson();
	virtual ~CContactPerson();	void Release() { delete this; }

public:
	bool	Create				(CUser* pUser, IDatabase* pDb);
	bool	AddContact			(OBJID idLink, LPCTSTR szName);
	bool	DelContact			(OBJID idLink);
	bool	DelContactRecord	(OBJID idLink);
	bool	BeforeDelRole		();
	BOOL	AppendList			(int nFrom, int nTo, CMsgName* pMsg);
	bool	SendContactInfo		(OBJID idUser);
	bool	SendList			(int nStep);
	int		GetMaxAmount		();
	int		GetAmount			();
	LPCTSTR	GetName				(OBJID idLink);
	OBJID	GetApplyID			()				{ return m_idApply; }
	void	SetApplyID			(OBJID idApply)	{ m_idApply = idApply; }
	bool	IsContact			(OBJID idLink);
	OBJID	FindByName			(LPCTSTR szName);
	bool	IsLeaveWordEnable	(OBJID idLink);
	void	BroadcastOnline		(bool bOnline);

protected:
	typedef	std::map<OBJID, CONTACTINFO>	CONTACT_SET;
	CONTACT_SET			m_setContact;
	IDatabase*			m_pDb;
	CAutoLink<CUser>	m_pOwner;
	OBJID				m_idApply;
};

#endif
