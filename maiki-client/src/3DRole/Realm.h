#if !defined(AFX_REALM_H__INCLUDED_)
#define AFX_REALM_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include "BaseFunc.h"
#include "MyGameDataImp.h"
#include <string>
#include <vector>
#include <map>
#include <set>

class CPlayer;
class CRoleEffect;

class IRealmObserver
{
public:
	virtual void	OnEnter	(OBJID idType, OBJID id)	=0;
	virtual void	OnLeave	(OBJID idType, OBJID id)	=0;
	virtual void	OnReset	(void)						=0;
};

class CRealmEffect
{
public:
	CRealmEffect(int nPosX, int nPosY, const char* pszIndex);
	~CRealmEffect();
	void	Show	(void);

public:
	int				m_nPosX;
	int				m_nPosY;
	CRoleEffect*	m_pEffect;
};

typedef std::map<OBJID, CPlayer*>	MAP_REALMPLAYER;
typedef std::set<CPlayer*>			SET_REALMPLAYER;

class CRealm
{
public:
	CRealm();
	~CRealm();

public:
	void	Reset		(void);
	void	ShowEffect	(void);
	void	CreateEffect(void);
	BOOL	IsMember	(CPlayer* pPlayer);
	void	AddEffect	(int nPosX, int nPosY, const char* pszIndex);
	void	ClearEffect	(void);
	CMyPos	GetCenter	(void)	{return m_posCell;}
	OBJID	GetID		(void)	{return m_id;}
	const char*	GetName		(void)	{return m_strName.c_str();}
	const char*	GetGroup	(void)	{return m_strGroup.c_str();}
	const char*	GetCreator	(void)	{return m_strCreator.c_str();}
	RECT	GetRect		(void);
	void	BuildDesc	(void);
	void	AddLine		(const char* pszLine);
	void	ShowDesc	(int nPosX, int nPosY);
	void	ShowBack	(int nPosX, int nPosY, int nWidth, int nHeight);
	BOOL	HasPlayer	(CPlayer* pPlayer);
	void	AddPlayer	(CPlayer* pPlayer);
	void	DelPlayer	(CPlayer* pPlayer);
	OBJID	GetType		(void)	{return m_idType;}
	OBJID	GetNpcID	(void)	{return m_idNpc;}
	OBJID	GetOwner	(void)	{return m_idOwner;}
	DWORD	GetLook		(void)	{return m_dwLook;}
	BOOL	IsNoCell	(void)	{return m_bNoCell;}

public:
	OBJID			m_id;
	OBJID			m_idType;
	OBJID			m_idNpc;
	OBJID			m_idOwner;
	DWORD			m_dwLook;
	int				m_nKind;
	DWORD			m_dwData18;
	DWORD			m_dwData1C;
	DWORD			m_dwData20;
	DWORD			m_dwData24;
	CMyPos			m_posCell;
	int				m_nEffect;
	std::string		m_strCreator;
	std::string		m_strName;
	DWORD			m_dwTimeEnd;
	BOOL			m_bNoCell;
	int				m_nPower;
	std::vector<std::string>	m_setLine;
	DWORD			m_dwLineWidth;
	MAP_REALMPLAYER	m_mapPlayer;
	std::vector<CRealmEffect*>	m_setEffect;
	std::string		m_strGroup;
	OBJID			m_idGroup;
};

class CRealmSet
{
public:
	CRealmSet();
	virtual ~CRealmSet();

public:
	CRealm*	AddRealm	(OBJID id, int nEffect, int nPosX, int nPosY, int nPower, const char* pszCreator, OBJID idOwner,
						DWORD dwSecond, OBJID idGroup, const char* pszGroup, const RealmRecord* pRecord, BOOL bShowMsg);
	CRealm*	AddRealmNoCell	(OBJID id, int nEffect, int nPower, const char* pszCreator, OBJID idOwner, DWORD dwSecond,
						OBJID idGroup, const char* pszGroup, const RealmRecord* pRecord, BOOL bShowMsg);
	void	DelRealm	(OBJID id, BOOL bShowMsg);
	void	OnOwnerLeaveGroup	(OBJID idOwner, int nKind);
	void	ShowReplaced		(OBJID idRecord, OBJID idRecordMine, int nPower, const char* pszCreator);
	void	CollectByOwner		(OBJID idOwner, std::vector<CRealm*>& setRealm);
	void	OnOwnerLeave		(OBJID idOwner);
	void	ShowOutOfRange		(OBJID idRecord, const char* pszName);
	void	OnOwnerKilled		(OBJID idOwner, const char* pszKiller);
	void	ShowPowerTooLow		(OBJID idRecord);
	BOOL	CanCreate	(const RealmRecord* pRecord);
	int		GetEffectValue	(void);
	CRealm*	FindRealm	(OBJID id);
	CRealm*	FindRealmByNpc	(OBJID idNpc);
	void	Reset		(void);
	void	ShowSelectedDesc	(void);
	void	ShowDesc	(OBJID id, int nPosX, int nPosY);
	void	UpdatePlayers	(CRealm* pRealm, SET_REALMPLAYER& setOwner, SET_REALMPLAYER& setMember);
	void	Process		(void);
	void	Notify		(CRealm* pRealm);
	void	Show		(void);
	CRealm*	GetByIndex	(int nIndex);
	int		GetAmount	(void);
	OBJID	NewNpcID	(void)	{return m_idNpc++;}

public:
	std::vector<CRealm*>	m_setRealmNoCell;
	std::vector<CRealm*>	m_setRealm;
	OBJID					m_idNpc;
	IRealmObserver*			m_pObserver;
	OBJID					m_idSel;
};

#endif
