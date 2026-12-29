#if !defined(MK_NEWTRAINMGR_H)
#define MK_NEWTRAINMGR_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "TimeOut.h"
#include <vector>

struct MK_NEWTRAIN_INFO
{
	OBJID	idUser;
	int		nLevTotal;
	char	szName[16];
	DWORD	dwLookFace;
};

class IRole;
class CUser;
class CEudemon;
class CNewTrainMgr
{
public:
	CNewTrainMgr();
	virtual ~CNewTrainMgr();	void	Release()	{ delete this; }	void	OnEudemonCallBack(class CEudemon* pEudemon);

public:
	bool	Create		();
	void	OnTimer		(DWORD tCurr);
	void	OnUnlearnMagic	(IRole* pRole, int nType);

public:
	bool	RequestEnter	(CUser* pUser);
	void	CancelEnter		(CUser* pUser);
	bool	Enter			(CUser* pUser);
	void	Leave			(CUser* pUser);
	bool	ProcTrain		(CUser* pUser, OBJID idMagicType, OBJID idNpc);
	void	OnUserLogout	(CUser* pUser);
	void	StopTrain		(CUser* pUser);
	void	ResetPos		(CUser* pUser);
	void	PassTo			(CUser* pUser, OBJID idTarget);
	void	SendUserList	(CUser* pUser, int nPage);

public:
	static bool	GetPageRange(int nPage, int nAmount, int* pFirst, int* pLast)
	{
		int nFirst	= nPage*NEWTRAIN_PAGE_SIZE - NEWTRAIN_PAGE_SIZE;
		int nLast	= nPage*NEWTRAIN_PAGE_SIZE - 1;
		if(nFirst < 0 || nFirst > nAmount-1)
			return false;
		if(nLast >= nAmount-1)
			nLast = nAmount-1;
		*pFirst	= nFirst;
		*pLast	= nLast;
		return true;
	}
	enum { NEWTRAIN_PAGE_SIZE = 12 };
	static bool	SortGreater(const MK_NEWTRAIN_INFO& a, const MK_NEWTRAIN_INFO& b)	{ return a.nLevTotal > b.nLevTotal; }

protected:
	void	RefreshSort		();
	bool	AddUser			(CUser* pUser);
	void	DelUser			(OBJID idUser);

protected:
	typedef std::vector<MK_NEWTRAIN_INFO>	TRAIN_SET;
	TRAIN_SET		m_setTrain;
	CTimeOut		m_tSort;
};

#endif
