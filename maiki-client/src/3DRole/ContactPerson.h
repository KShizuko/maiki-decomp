#if !defined(AFX_CONTACTPERSON_H__INCLUDED_)
#define AFX_CONTACTPERSON_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"

class CContactPerson
{
	friend struct ContactPersonProbe;
public:
	CContactPerson();
	virtual ~CContactPerson();

private:
	OBJID	m_idContact;
	char	m_szName[_MAX_NAMESIZE];
	UCHAR	m_ucOnline;
	DWORD	m_dwFace;
	DWORD	m_dwLook;
	DWORD	m_dwLevel;
	DWORD	m_dwData28;
	DWORD	m_dwProfessional;
	int		m_nPK;
	OBJID	m_idSyndicate;
	USHORT	m_usRank;
	char	m_szMate[_MAX_NAMESIZE];
	UCHAR	m_ucNobilityRank;
	DWORD	m_dwData4C;
	UCHAR	m_ucData50;

public:
	static CContactPerson* CreateNew(OBJID id, char* pszName, UCHAR ucOnline);
	OBJID	GetID();
	char*	GetName();
	UCHAR	GetOnline();
	DWORD	GetFace(){return m_dwFace;}
	DWORD	GetLook(){return m_dwLook;}
	DWORD	GetLevel(){return m_dwLevel;}
	DWORD	GetProfessional();
	int		GetPK(){return m_nPK;}
	OBJID	GetSynDicateID(){return m_idSyndicate;}
	USHORT	GetRank(){return m_usRank;}
	char*	GetMate(){return m_szMate;}
	UCHAR	GetNobilityRank(){return m_ucNobilityRank;}
	UCHAR	GetData50(){return m_ucData50;}
	char*	GetProfessionalName();
	char*	GetSyndicateName();
	char*	GetRankName();

	void	SetID(OBJID id);
	void	SetName(char* pszName);
	void	SetOnline(UCHAR ucOnline);
	void	SetFace(DWORD dwFace){m_dwFace = dwFace;}
	void	SetLook(DWORD dwLook){m_dwLook = dwLook;}
	void	SetLevel(DWORD dwLevel){m_dwLevel = dwLevel;}
	void	SetProfessional(DWORD dwProfessional){m_dwProfessional = dwProfessional;}
	void	SetPK(int nPK){m_nPK = nPK;}
	void	SetSyndicateID(OBJID idSyndicate){m_idSyndicate = idSyndicate;}
	void	SetRank(USHORT usRank){m_usRank = usRank;}
	void	SetMate(char* pszMate){strcpy(m_szMate, pszMate);}
	void	SetNobilityRank(UCHAR ucNobilityRank){m_ucNobilityRank = ucNobilityRank;}
	void	SetData50(UCHAR ucData){m_ucData50 = ucData;}
};

#endif
