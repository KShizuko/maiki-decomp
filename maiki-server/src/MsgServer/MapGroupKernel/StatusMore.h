#if !defined(AFX_STATUSONCE_H__D1AD5A1E_58D9_49C0_ACE9_B9A0C4B20336__INCLUDED_2)
#define AFX_STATUSONCE_H__D1AD5A1E_58D9_49C0_ACE9_B9A0C4B20336__INCLUDED_2

#if _MSC_VER > 1000
#pragma once
#endif

#include "I_Role.h"
#include "BaseType.h"
#include "MyHeap.h"
const int	STATUS_FLASH_REMAIN_MS		= 5000;

struct StatusInfoStruct
{
	int	nStatus;
	int nPower;
	int	nSecs;
	int	nTimes;
	DWORD	dwData0;		DWORD	dwData1;
};

struct StatusInfoStruct;
class CStatusMore : IStatus
{
protected:
	CStatusMore();
	virtual ~CStatusMore();
public:
	static CStatusMore* CreateNew()			{ return new CStatusMore; }
	ULONG	ReleaseByOwner()				{ delete this; return 0; }
	OBJID	GetID()							{ return m_nStatus; }
	bool	Create(IRole* pRole, int nStatus, int nPower, int nSecs, int nTimes, DWORD dwData0, DWORD dwData1)
			{ m_pOwner = pRole; m_nStatus = nStatus; m_nData = nPower; m_dwData0 = dwData0; m_dwData1 = dwData1; m_tKeep.Startup(nSecs); m_nTimes = nTimes; return true; }
	IStatus*	QueryInterface()			{ return (IStatus*)this; }

public:
	bool		IsValid()					{ return m_nTimes > 0; }
	int			GetPower();
	DWORD		GetPart3()					{ return m_dwData0; }		DWORD		GetPart4()					{ return m_dwData1; }
	bool		GetInfo(StatusInfoStruct* pInfo);
	void		OnTimer(DWORD tCurr);
	bool		ChangeData(int nPower, int nSecs, int nTimes, DWORD dwData0, DWORD dwData1);
	bool		IncTime(int nMilliSecs, int nLimit)			{ return false; }
	bool		ToFlash();

protected:
	IRole*		m_pOwner;
	int			m_nData;
	int			m_nStatus;
	DWORD		m_dwData0;		DWORD		m_dwData1;
	CTimeOut	m_tKeep;
	int			m_nTimes;
	auto_long	m_bFlash;

	MYHEAP_DECLARATION(s_heap)
};

#endif
