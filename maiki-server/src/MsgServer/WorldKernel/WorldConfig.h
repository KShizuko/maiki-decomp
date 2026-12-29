#if !defined(WORLDCONFIG_H_HEADFILE)
#define WORLDCONFIG_H_HEADFILE

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include <map>
using namespace std;

const int	MAX_BORNPOINT		= 3;

struct BORNPOINT
{
	OBJID		idMap;
	int			nPosX;
	int			nPosY;
};

class IDatabase;
class CWorldConfig
{
public:
	CWorldConfig();
	~CWorldConfig();
	ULONG	Release()			{ delete this; return 0; }

public:
	bool	Create(IDatabase* pDb);
	bool	IsAllowedIP(DWORD dwIP);
	bool	IsOpen();
	BORNPOINT*	GetBornPoint();

protected:
	typedef	map<DWORD, DWORD>	IP_SET;
	IP_SET			m_setIP;
	DWORD			m_dwOpenTime;
	BORNPOINT		m_setBornPoint[MAX_BORNPOINT];
	int				m_nBornPoint;

public:
	MYHEAP_DECLARATION(s_heap)
};

#endif
