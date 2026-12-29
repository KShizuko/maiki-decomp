#if !defined(MK_REMOTEBOOTHMGR_H)
#define MK_REMOTEBOOTHMGR_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "TimeOut.h"
#include "AutoLink.h"
#include <map>

class CUser;
class CBooth;

const int	REMOTE_BOOTH_COST		= 100000;

class CRemoteBooth
{
public:
	CRemoteBooth();
	~CRemoteBooth();
	bool	Create		(CUser* pUser, int nRegHour);	CBooth*	QueryBooth();	bool	SendGoods(CUser* pTarget, int nMode);
	bool	ProcessHour();
	DWORD	GetRemainSec();
	void	DecHour();

protected:
	int					m_nRegHour;
	DWORD				m_dwPart43;
	CAutoLink<CUser>	m_pOwner;
	CTimeOut			m_tHour;
	friend class CRemoteBoothMgr;
};

class CRemoteBoothMgr
{
public:
	CRemoteBoothMgr();
	virtual ~CRemoteBoothMgr();	void	Release()	{ delete this; }

public:
	void	OnTimer		();
	bool	UnRegister	(CUser* pUser);
	void	SendRemainTime	(CUser* pOwner);
	CRemoteBooth*	QueryRemoteBooth		(int nBoothNum);
	CRemoteBooth*	QueryRemoteBoothByUser	(CUser* pUser);
	bool	Register	(CUser* pUser, int nRegHour);	bool	IsValidBoothNum(int nBoothNum);	void	QueryRemote(CUser* pTarget, int nBoothNum, int nMode);	void	QueryNext(CUser* pTarget, int nBoothNum);	bool	BuyRemote(CUser* pTarget, OBJID idItem, int nPrice, bool bEmoney, int nBoothNum);	bool	IsRemoteBoothNum(int nBoothNum);

protected:
	typedef std::map<int, CRemoteBooth>		BOOTH_SET;
	BOOTH_SET		m_setBooth;
};

#endif
