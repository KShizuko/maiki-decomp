#if !defined(MK_PKITEMMGR_H)
#define MK_PKITEMMGR_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "define.h"

class CUser;
class CNpc;
class CItem;
struct PKITEM_MSG_INFO;

class CPKItemMgr
{
public:
	CPKItemMgr();
	virtual ~CPKItemMgr();
	ULONG	Release()				{ delete this; return 0; }

public:
	bool	Create			();
	void	NotifyLogin		(CUser* pUser);
	bool	Redeem			(CUser* pUser, OBJID id);
	bool	Prize			(CUser* pUser, OBJID id);
	void	QuerySize		(CUser* pUser, DWORD dwData);
	void	QueryItemList	(CUser* pUser, int nPage, int nPageSize, bool bIsEx);
	void	QueryDestroyList(CUser* pUser, int nPage, int nPageSize, bool bIsEx);
	bool	ProcessTimeOut	(OBJID idTarget);
	bool	IsHunter		(OBJID idHunter);
	bool	IsTarget		(OBJID idTarget);

protected:
	bool	BuildItemInfo	(OBJID id, CItem* pItem, PKITEM_MSG_INFO* pInfo, OBJID idBeHunter, LPCTSTR pszBeHunter, int nPassDays, int nEMoney, int nBonus);
	int		GetRedeemEMoney	(CItem* pItem);
	int		GetPassDays		(DWORD dwDate);

protected:
	CNpc*	m_pNpc;
};

#endif
