#if !defined(MK_DATAINTERIM_H)
#define MK_DATAINTERIM_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include <time.h>
#include <map>

const int	DATAINTERIM_CLEAR_SECS	= 60;

struct MK_DATAINTERIM_DATA
{
	DWORD	dwExpire;
	DWORD	dwData0;
	DWORD	dwData1;
	DWORD	dwData2;
};

class CDataInterim
{
public:
	CDataInterim();
	virtual ~CDataInterim();	void	Release()	{ delete this; }

public:
	bool	Set		(OBJID idKey, DWORD dwType, int nSecs, DWORD dwData0, DWORD dwData1, DWORD dwData2);
	MK_DATAINTERIM_DATA*	Get		(OBJID idKey, DWORD dwType);
	void	Del		(OBJID idKey, DWORD dwType);
	void	OnTimer	(time_t tCurr);

protected:
	void	ClearTimeOut();

protected:
	typedef std::pair<OBJID, DWORD>						DATA_KEY;
	typedef std::map<DATA_KEY, MK_DATAINTERIM_DATA>		DATA_MAP;
	DATA_MAP	m_setData;
	DWORD		m_dwPart20;
	int			m_nLastClearSecs;
};

#endif
