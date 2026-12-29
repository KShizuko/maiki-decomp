#if !defined(AFX_ENEMY_H__CC5A9660_4AE9_429E_8E5E_6FC497EC6EEE__INCLUDED_)
#define AFX_ENEMY_H__CC5A9660_4AE9_429E_8E5E_6FC497EC6EEE__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"

class CEnemy
{
	friend struct EnemyProbe;
public:
	CEnemy();
	virtual ~CEnemy();

private:
	OBJID	m_idEnemy;
	char	m_szName[_MAX_NAMESIZE];
	BOOL	m_bFlagOnline;
	DWORD	m_dwFace;
	DWORD	m_dwLook;
	DWORD	m_dwLevel;
	DWORD	m_dwProfessional;
	int		m_nPK;
	DWORD	m_IDSyndicate;
	USHORT	m_usRank;
	DWORD	m_dwRace;
	char	m_szMate[_MAX_NAMESIZE];
	UCHAR   m_ucNobilityRank;
	DWORD	m_dwExtra;
	UCHAR	m_ucData54;
public:
	static CEnemy* CreateNew(OBJID id, char* pszName,DWORD dwLookFace, BOOL m_bFlagOnline);
	OBJID	GetID(){return m_idEnemy;}
	DWORD	GetRace(){return m_dwRace;}
	DWORD	GetLook(){return m_dwLook;}
	char*	GetName(){return m_szName;}
	BOOL	IsOnline(){return m_bFlagOnline;}
	DWORD	GetFace(){return m_dwFace;}
	DWORD	GetLevel(){return m_dwLevel;}
	DWORD	GetProfessional();
	int		GetPK(){return m_nPK;}
	OBJID	GetSynDicateID(){return m_IDSyndicate;}
	USHORT	GetRank(){return m_usRank;}
	char*	GetMate(){return m_szMate;}
	UCHAR   GetNobilityRank(){return m_ucNobilityRank;}
	DWORD	GetExtra(){return m_dwExtra;}
	UCHAR	GetData54(){return m_ucData54;}
	char*	GetProfessionalName();
	char*	GetSyndicateName();
	char*	GetRankName();

	void	SetID(OBJID id){m_idEnemy = id;}
	void	SetName(char* pszName){assert(pszName); strcpy(m_szName, pszName);}
	void	Online(){m_bFlagOnline = true;}
	void	Offline(){m_bFlagOnline = false;}
	void	SetFace(DWORD dwFace){m_dwFace = dwFace;}
	void	SetLook(int nLook){m_dwLook = nLook;}
	void	SetRace(int nRace){m_dwRace = nRace;}
	void	SetLevel(DWORD dwLevel){m_dwLevel = dwLevel;}
	void	SetProfessional(DWORD dwProfessional){m_dwProfessional = dwProfessional;}
	void	SetPK(int nPK){m_nPK = nPK;}
	void	SetSyndicateID(OBJID idSyndicate){m_IDSyndicate = idSyndicate;}
	void	SetRank(USHORT usRank){m_usRank = usRank;}
	void	SetMate(char* pszMate){strcpy(m_szMate, pszMate);}
	void	SetNobilityRank(UCHAR ucNobilityRank){m_ucNobilityRank = ucNobilityRank;}
	void	SetExtra(DWORD dwExtra){m_dwExtra = dwExtra;}
	void	SetData54(UCHAR ucData){m_ucData54 = ucData;}
};

#include <deque>
using namespace std;
class CPlayer;
typedef deque<CEnemy* >  DEQUE_ENEMY;

#endif
