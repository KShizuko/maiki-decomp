#if !defined(MK_FLOWERMGR_H)
#define MK_FLOWERMGR_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "define.h"
#include "AutoLink.h"
#include "Myheap.h"

const DWORD	_FLOWER_GM_COLOR	= 0xFC00D5;

class CUser;
class CFlowerMgr
{
public:
	CFlowerMgr();
	virtual ~CFlowerMgr();
	virtual void	Release()		{ delete this; }
	bool	SendFlowerInfo();		bool	IsCanSendFlower(CUser* pTarget, bool bCheckDay);	bool	SendFlower(OBJID idTarget, DWORD dwFlowerNumber, int nType, int nItemType);
	bool	SendFlowerEx(CUser* pTarget, DWORD dwFlowerNumber, int nType, int nItemType, int nEffect, int nChannel, int nRange, LPCTSTR pszBroadcastContent, int nStatus, int nStatusSecs);
public:
	bool	Create		(PROCESS_ID idProcess, CUser* pUser);

protected:
	bool	QueryFlower	(OBJID idPlayer, DWORD* pFlower, DWORD* pFlowerW);
	DWORD	AddFlower	(OBJID idPlayer, DWORD dwAdd, int nType);
	int		GetToday	();

protected:
	CAutoLink<CUser>	m_pOwner;
	PROCESS_ID			m_idProcess;

public:
	MYHEAP_DECLARATION(s_heap)
};

#endif
