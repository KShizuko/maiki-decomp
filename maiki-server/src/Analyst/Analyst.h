#ifndef	ANALYST_H
#define	ANALYST_H

#include <windows.h>

enum
{
	ANALYST_SQL_SELECT			= 0,
	ANALYST_SQL_INSERT			= 1,
	ANALYST_SQL_UPDATE			= 2,
	ANALYST_SQL_DELETE			= 3,
	ANALYST_DB_EXECUTE			= 4,
	ANALYST_SOCKET_BYTES		= 5,
	ANALYST_MAPGROUP_ONTIMER	= 7,
	ANALYST_USERLOGIN			= 8,
	ANALYST_NPC_WALKEX			= 10,
	ANALYST_USER_ONTIMER		= 11,
	ANALYST_MONSTER_ONTIMER		= 12,
	ANALYST_EUDEMON_ONTIMER		= 13,
	ANALYST_PHYATTACK			= 14,
	ANALYST_MGCATTACK			= 15,
	ANALYST_BATTLEHAND2HAND		= 16,
	ANALYST_EUDONTIMERBATTLE	= 17,
};

enum { ANALYST_MASK_TIME = 1, ANALYST_MASK_SIZE = 2 };

const int	ANALYST_MAX_STATIS		= 0x400;
const int	ANALYST_MAX_STATIS2		= 0x80;
const int	ANALYST_STATIS2_HASH	= 0x100;

struct AnalystStatis
{
	DWORD		dwMask;
	long		nTimeTotal;
	long		nTimeMax;
	long		nSizeTotal;
	long		nSizeMax;
	long		unk14;
	long		nTimeCount;
	long		nSizeCount;
	long		unk20;
	char*		pszName;
};

struct AnalystStatisTbl
{
	int				nMax;
	int				nCount;
	AnalystStatis	set[ANALYST_MAX_STATIS];
};

struct AnalystStatis2
{
	DWORD		dwFlag;
	int			nTotal;
	int			nMax;
	int			nCount;
	char*		pszName;
	AnalystStatis2*	pNext;
};

struct AnalystStatis2Tbl
{
	int				nMax;
	int				nCount;
	AnalystStatis2*	setBucket[ANALYST_STATIS2_HASH];
	AnalystStatis2*	pSet;
	AnalystStatis2	set[ANALYST_MAX_STATIS2];
};

class CAnalyst
{
public:
	static CAnalyst*	Instance	();
	void		Reset		();
	bool		Register	(int id, DWORD dwMask, const char* pszName);
	void		AddTime		(int id, DWORD dwTicks);
	void		AddSize		(int id, DWORD dwSize);
	void		Report		();
	void		AddTime		(const char* pszName, DWORD dwTicks);

	static bool		InitClock	(bool bHighRes);
	static DWORD	GetTick		();
	static DWORD	TickToMs	(DWORD dwTicks);

protected:
	CAnalyst();
	~CAnalyst();
	bool		Init		();
	static void	Create		();
};

class CAnalystTimer
{
public:
	CAnalystTimer(int nType)		{ m_nType = nType; m_dwStart = CAnalyst::GetTick(); }
	~CAnalystTimer()				{ m_dwEnd = CAnalyst::GetTick(); CAnalyst::Instance()->AddTime(m_nType, m_dwEnd - m_dwStart); }
protected:
	DWORD	m_dwStart;
	DWORD	m_dwEnd;
	int		m_nType;
};

#endif
