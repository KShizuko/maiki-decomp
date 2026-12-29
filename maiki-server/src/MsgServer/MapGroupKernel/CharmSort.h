#if !defined(MK_CHARMSORT_H)
#define MK_CHARMSORT_H

#if _MSC_VER > 1000
#pragma once
#endif

#include <windows.h>
#include <vector>
#include "define.h"
#include "basefunc.h"
#include "I_mydb.h"

const int	CHARMSORT_LOAD_AMOUNT	= 120;
const int	CHARMSORT_TYPE_RED		= 0;
const int	CHARMSORT_TYPE_WHITE	= 1;
const int	CHARMSORT_SEND_AMOUNT	= 100;
class CUser;

struct CHARM_INFO
{
	OBJID	id;
	int		nValue;
	int		nLevel;
	char	szName[_MAX_NAMESIZE];

	CHARM_INFO()	{}
	CHARM_INFO(OBJID idUser, int nLev, LPCTSTR szUserName, int nVal)
	{
		id		= idUser;
		nLevel	= nLev;
		nValue	= nVal;
		memset(szName, 0, sizeof(szName));
		if(szUserName)
			SafeCopy(szName, szUserName, _MAX_NAMESIZE);
	}
	bool operator < (const CHARM_INFO& info) const	{ return nValue > info.nValue; }
};

class CCharmSortMgr
{
public:
	CCharmSortMgr();
	virtual ~CCharmSortMgr();	void	Release()	{ delete this; }

public:
	bool	Create			(IDatabase* pDb);
	bool	UpdateCharm		(OBJID id, int nLevel, LPCTSTR szName, int nType, int nValue);
	bool	UpdateCharm2	(OBJID id, int nLevel, LPCTSTR szName, int nType, int nValue);
	int		GetRank			(OBJID id, int nType);
	int		GetRank2		(OBJID id, int nType);
	bool	SendList		(CUser* pUser, int nPage, int nType);

protected:
	typedef	std::vector<CHARM_INFO>	CHARM_SET;
	CHARM_SET		m_setRed;
	CHARM_SET		m_setRed2;
	CHARM_SET		m_setWhite;
	CHARM_SET		m_setWhite2;
};

#endif
