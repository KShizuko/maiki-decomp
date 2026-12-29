#if !defined(MK_CASTLEMGR_H)
#define MK_CASTLEMGR_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include <map>
#include <vector>

class CCastle;
const int	CASTLE_BUILD_LEVEL	= 50;
const int	CASTLE_MAX_AMOUNT	= 2;
const DWORD	NOT_FOUND_CASTLE	= 0;
class CUser;	class CMsgName;	struct CASTLE_INFO;
class CCastleMgr
{
public:
	bool ProcessUserAction(CUser* pUser);	CCastleMgr();
	virtual ~CCastleMgr();	void	Release()	{ delete this; }
	static CCastleMgr*	CreateNew()		{ return new CCastleMgr; }

public:
	CCastle* QueryCastleByType(OBJID idOwner, int nType);	int GetCastleAmount(OBJID idOwner);		bool	Create		();
	bool	BuildCastle			(CUser* pUser, LPCTSTR pcszCastle);
	void	OnUserLogin			(CUser* pUser);
	void	OnUserLogout		(CUser* pUser);
	void	OnDelRole			(CUser* pUser);
	CCastle*	QueryCastle		(OBJID idCastle);
	CCastle*	QueryCastle		(OBJID idOwner, OBJID idCastle);
	bool	EnterCastle			(CUser* pUser, OBJID idCastle, int nMode);
	bool	RenameCastle		(CUser* pUser, OBJID idCastle, LPCTSTR pcszName);
	bool	IsInPart3			(OBJID idCastle);
	bool	TransPosInCastle	(CUser* pUser, OBJID idCastle, int nPosX, int nPosY, int nMode);
	bool	LeaveCastle			(CUser* pUser, OBJID idCastle);
	void	QueryWhoInCastle	(CUser* pUser);
	void	SetPart3			(OBJID idCastle, DWORD dwData);

protected:
	bool	AddCastle			(CCastle* pCastle);
	bool	AppendCastleInfo	(CMsgName& msg, OBJID idOwner, bool bMate);
	void	LoadUserCastle		(CUser* pUser);
	void	ReleaseUserCastle	(CUser* pUser, bool bKeepRecord);
	void	ReleaseAll			();
	void	ReleaseByOwner		(OBJID idOwner);
	void	UpdateDaily			();
	bool	UpdateCastleDaily	(CASTLE_INFO* pInfo, int nDay);

protected:
	typedef std::vector<CCastle*>				CASTLE_SET;
	typedef std::map<OBJID, CASTLE_SET>			OWNER_CASTLE_MAP;
	OWNER_CASTLE_MAP	m_mapCastle;
	std::map<OBJID, DWORD>	m_mapPart3;
};

#endif
