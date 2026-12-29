#ifndef _BASEFUNC_H
#define _BASEFUNC_H

#pragma	warning(disable:4786)
#include <time.h>
#include "common.h"
#include "BaseType.h"
#include <vector>
using namespace std;

String	DumpBuffer(const char* buf, int nSize);
void	DateTime(char * buf20, time_t tInput = 0);
void	DateTimeStamp(char * buf15, time_t tInput = 0);
int		DateStamp(time_t tTime=0);
int		DateHourStamp(time_t tTime=0);
int		DateStampPass(int nDate, int nDays);
bool	IsActiveTime(time_t tCurr, unsigned long nFormat);
bool	IsTimeRange(unsigned long nBegin, unsigned long nEnd, time_t tCurr=0);
inline long	GetCurrTime()				{ return time(NULL); }
char*	StrStrCh(const char* string, const char* strCharSet);

enum TIME_TYPE{ TIME_MILLISECOND=0, TIME_SECOND, TIME_MINUTE, TIME_DAY, TIME_DAYTIME, TIME_STAMP };

DWORD	TimeGet(TIME_TYPE type=TIME_MILLISECOND, int nOffset=0);
DWORD	SysTimeGet(void);

inline long	GetClock()		{ return clock(); }
int		RandGet		(int nMax, BOOL bReset=false);
void	DDALineEx(int x0, int y0, int x1, int y1, vector<POINT>& vctPoint);

void	LogSave		(const char* fmt, ...);
void	MyLogSave	(const char* pszName, const char* fmt, ...);
void	LogSaveException	(_EXCEPTION_POINTERS* pException, const char* fmt, ...);
void	DataLogSave	(const char* fmt, ...);
void	ErrorLogSave	(const char* pszName, const char* fmt, ...);
void	DLogSave	(const char* pszName, const char* fmt, ...);
void	FormatTimeText	(char* pszBuf, int nSize, time_t* pTime);
void	SysLogSave	(const char* pszName, const char* fmt, ...);

void	GmLogSave	(const char* fmt, ...);
void	MsgLogSave	(const char* pszFileName, const char* fmt, ...);

bool	StringCheck	(char* pszString, BOOL bNewLineEnable=false);
bool	TalkStrCheck(char* pszString, BOOL bNewLineEnable=false);
bool	DisableWordCheck(char* pszString, BOOL bNewLineEnable=false);
bool	NameStrCheck(char* pszString);
bool	NameWordCheck	(char* pszString);
bool	NameCharCheck	(const char* pszString, int nLen);
bool	QuoteCheck		(const char* pszString);
bool	IsStrNotEmpty	(const char* pszString);
DWORD	TimeAddHour		(DWORD nTime, int nAddHour);
int		HourStampDiff	(DWORD t1, DWORD t2);
int		DateStampDiff	(DWORD d1, DWORD d2);
int		MonthDayDiff	(DWORD a, DWORD b);

DWORD	MulDivDword		(DWORD a, DWORD b, DWORD c);
__int64	MulDivInt64		(const __int64& a, const __int64& b, const __int64& c);
double	RandomDeviationGet	(double dRange);

inline int	AddToTop(int nData, int nAdd, int nTop) { int res=nData+nAdd; if(nAdd>0 && res<nData || res>nTop) return nTop; else return res; }

class CTimeCostChk
{
public:
	CTimeCostChk(const char* pszStr, DWORD tmChk) : m_tmChk(tmChk) 
	{
		m_tmBegin	= ::TimeGet();
		m_pszStr	= pszStr;
	}
	
	~CTimeCostChk(void)
	{
		DWORD tmCost = ::TimeGet()-m_tmBegin;
		if (tmCost > m_tmChk)
		{
			if (m_pszStr)
				::LogSave("Overtime (%u) when chk %s", tmCost, m_pszStr); 
			else
				::LogSave("Overtime (%u)", tmCost); 
		}
	}

private:
	DWORD m_tmChk;
	const char* m_pszStr;

	DWORD m_tmBegin;
};

template<TYPENAME T>
inline T	CutOverflow(T x, T y) { return (x <= y) ? x : y; }
template<TYPENAME T>
inline T	CutTrail(T x, T y) { return (x >= y) ? x : y; }
template<TYPENAME T>
inline T	CutRange(T n, T min, T max) { return (n<min) ? min : ((n>max) ? max : n); }

inline unsigned int	ExchangeShortBits(unsigned long nData, int nBits)
{
	ASSERT(nBits >= 0 && nBits < 16);
	nData	&= 0xFFFF;
	return ((nData>>nBits) | (nData<<(16-nBits))) & 0xFFFF;
}

inline unsigned int	ExchangeLongBits(unsigned long nData, int nBits)
{
	ASSERT(nBits >= 0 && nBits < 32);
	return (nData>>nBits) | (nData<<(32-nBits));
}

inline int pos2index(int x, int y, int cx, int cy) { return (x + y*cx); }
inline int index2x(int idx, int cx, int cy) { return (idx % cy); }
inline int index2y(int idx, int cx, int cy) { return (idx / cy); }
inline void pos2lt(POINT* pTarget, const POINT& pos, int nRange) { pTarget->x = pos.x - nRange; pTarget->y = pos.y - nRange; }
inline void posadd(POINT* pTarget, int nOffsetX, int nOffsetY) { pTarget->x += nOffsetX; pTarget->y += nOffsetY; }
inline void possub(POINT* pTarget, int nOffsetX, int nOffsetY) { pTarget->x -= nOffsetX; pTarget->y -= nOffsetY; }

class CMySingleLock
{
public:
	CMySingleLock(CRITICAL_SECTION* lock) : m_pLock(NULL)
	{
		CHECK(lock);
		m_pLock	= lock;
		::EnterCriticalSection(m_pLock);
	}
	~CMySingleLock()		{ if(m_pLock) ::LeaveCriticalSection(m_pLock); }
protected:
	CRITICAL_SECTION*	m_pLock;
};

#endif
