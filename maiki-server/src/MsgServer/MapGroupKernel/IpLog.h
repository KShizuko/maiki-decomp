#if !defined(MK_IPLOG_H)
#define MK_IPLOG_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "GameData.h"
#include "GameObj.h"
#include "AutoLink.h"
#include "Myheap.h"

enum IPLOGDATA
{
	IPLOGDATA_ID_=0,
	IPLOGDATA_ACCOUNT_ID,
	IPLOGDATA_IP_ADDR1,
	IPLOGDATA_IP_CODE1,
	IPLOGDATA_IP_SCORE1,
	IPLOGDATA_LOGIN_TIME1,
	IPLOGDATA_IP_ADDR2, IPLOGDATA_IP_CODE2, IPLOGDATA_IP_SCORE2, IPLOGDATA_LOGIN_TIME2,
	IPLOGDATA_IP_ADDR3, IPLOGDATA_IP_CODE3, IPLOGDATA_IP_SCORE3, IPLOGDATA_LOGIN_TIME3,
	IPLOGDATA_IP_ADDR4, IPLOGDATA_IP_CODE4, IPLOGDATA_IP_SCORE4, IPLOGDATA_LOGIN_TIME4,
	IPLOGDATA_IP_ADDR5, IPLOGDATA_IP_CODE5, IPLOGDATA_IP_SCORE5, IPLOGDATA_LOGIN_TIME5,
	IPLOGDATA_LAST_IP_CODE,
	IPLOGDATA_LAST_LOGIN_TIME,
};
#define	IPLOG_SLOT(col, idx)	((IPLOGDATA)((col) + (idx)*4))
char	szIpLogTable[];
typedef	CGameData<IPLOGDATA, szIpLogTable, szID>	CIpLogData;

enum { IP_INDEX_MIN = 0, IP_INDEX_MAX = 4 };
const int	IPLOG_TRUST_SCORE		= 30;
const int	IPLOG_MAX_SCORE			= 60;

class CUser;
class CIpLog
{
public:
	CIpLog();
	virtual ~CIpLog();
	void	Release()			{ delete this; }

public:
	bool	Create			(CUser* pUser);
	void	OnLogin			(DWORD dwIP);

protected:
	bool	IsTrusted		(int nIndex);
	bool	IsEmpty			(int nIndex);
	bool	HasEmptySlot	();
	bool	IsLastCode		(DWORD dwCode);
	bool	Update			(DWORD dwIP, DWORD dwCode, int nIndex);

protected:
	CIpLogData*			m_pData;
	CAutoLink<CUser>	m_pOwner;

public:
	MYHEAP_DECLARATION(s_heap)
};

#endif
