#include <windows.h>
#include <mmsystem.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "common.h"
#include "BaseFunc.h"
#include "logfile.h"
#include "Analyst.h"

struct CAnalystLock
{
	CAnalystLock()		{ ::InitializeCriticalSection(&m_cs); }
	~CAnalystLock()		{ ::DeleteCriticalSection(&m_cs); }
	CRITICAL_SECTION	m_cs;
};
static CAnalystLock			s_lock;

static AnalystStatisTbl*	s_pTbl			= NULL;
static AnalystStatis2Tbl*	s_pTbl2			= NULL;
static CAnalyst*			s_pInstance		= NULL;
static LARGE_INTEGER		s_liStart;
static DWORD				s_dwStart		= 0;
static LARGE_INTEGER		s_liFreq;
static bool					s_bHighRes		= false;

static AnalystStatis*	GetStatis		(AnalystStatisTbl* pTbl, int id);
static void				ReportTime		(const char* pszName, int nCount, DWORD dwTotal, DWORD dwMax);
static void				ReportSize		(const char* pszName, int nCount, int nTotal, DWORD dwMax);
static unsigned int		Statis2Hash		(const char* pszName);

static AnalystStatisTbl* CreateStatisTbl()
{
	AnalystStatisTbl* pTbl = (AnalystStatisTbl*)calloc(1, sizeof(AnalystStatisTbl));
	pTbl->nMax	= ANALYST_MAX_STATIS;
	return pTbl;
}

static void DestroyStatisTbl(AnalystStatisTbl* pTbl)
{
	for(int i = 0; i < pTbl->nCount; i++)
		free(pTbl->set[i].pszName);
	free(pTbl);
}

static void StatisSet(AnalystStatisTbl* pTbl, int id, DWORD dwMask, const char* pszName)
{
	if(id < 0 || id >= pTbl->nMax || !pszName || !pszName[0])
		return;
	if(!dwMask)
	{
		LOGERROR("statis_set mask error.");
		return;
	}
	AnalystStatis* pStatis = &pTbl->set[id];
	if(pStatis->dwMask)
	{
		LOGERROR("statis_set dup.");
		return;
	}
	memset(pStatis, 0, sizeof(AnalystStatis));
	pStatis->pszName	= _strdup(pszName);
	pStatis->dwMask		= dwMask;
	if(id <= pTbl->nCount)
		id = pTbl->nCount;
	pTbl->nCount	= id;
}

static void ResetStatisTbl(AnalystStatisTbl* pTbl)
{
	for(int i = 0; i < pTbl->nCount; i++)
	{
		AnalystStatis* pStatis = &pTbl->set[i];
		if(pStatis)
		{
			if(pStatis->dwMask & ANALYST_MASK_TIME)
			{
				pStatis->nTimeTotal	= 0;
				pStatis->nTimeMax	= 0;
				pStatis->nTimeCount	= 0;
			}
			if(pStatis->dwMask & ANALYST_MASK_SIZE)
			{
				pStatis->nSizeTotal	= 0;
				pStatis->nSizeMax	= 0;
				pStatis->nSizeCount	= 0;
			}
		}
	}
}

static void StatisAddTime(AnalystStatisTbl* pTbl, int id, long nTime)
{
	AnalystStatis* pStatis = GetStatis(pTbl, id);
	if(!pStatis || !(pStatis->dwMask & ANALYST_MASK_TIME))
		return;
	::InterlockedExchangeAdd(&pStatis->nTimeTotal, nTime);
	::InterlockedIncrement(&pStatis->nTimeCount);
	if(nTime > pStatis->nTimeMax)
		::InterlockedExchange(&pStatis->nTimeMax, nTime);
}

static AnalystStatis* GetStatis(AnalystStatisTbl* pTbl, int id)
{
	if(id >= 0 && id < pTbl->nCount)
		return &pTbl->set[id];
	return NULL;
}

static void StatisAddSize(AnalystStatisTbl* pTbl, int id, long nSize)
{
	AnalystStatis* pStatis = GetStatis(pTbl, id);
	if(!pStatis || !(pStatis->dwMask & ANALYST_MASK_SIZE))
		return;
	::InterlockedExchangeAdd(&pStatis->nSizeTotal, nSize);
	::InterlockedIncrement(&pStatis->nSizeCount);
}

static void ReportStatisTbl(AnalystStatisTbl* pTbl)
{
	for(int i = 0; i < pTbl->nCount; i++)
	{
		AnalystStatis* pStatis = &pTbl->set[i];
		if(!pStatis->dwMask)
			continue;
		if(pStatis->dwMask & ANALYST_MASK_TIME)
			ReportTime(pStatis->pszName, pStatis->nTimeCount, pStatis->nTimeTotal, pStatis->nTimeMax);
		if(pStatis->dwMask & ANALYST_MASK_SIZE)
			ReportSize(pStatis->pszName, pStatis->nSizeCount, pStatis->nSizeTotal, pStatis->nSizeMax);
	}
}

static void ReportTime(const char* pszName, int nCount, DWORD dwTotal, DWORD dwMax)
{
	char	szBuf[1024];
	DWORD	dwMaxMs		= CAnalyst::TickToMs(dwMax);
	int		nTotalMs	= CAnalyst::TickToMs(dwTotal);
	double	dAverage	= 0.0f;
	if(nCount > 0)
		dAverage	= (double)nTotalMs / nCount;
	sprintf(szBuf, "%s: count[%u], total[%u]ms, average[%.2f]ms, max[%u]ms.\n", pszName, nCount, nTotalMs, dAverage, dwMaxMs);
	log_Save("syslog\\analyst", szBuf);
}

static void ReportSize(const char* pszName, int nCount, int nTotal, DWORD dwMax)
{
	char	szBuf[1024];
	int		nAverage	= nTotal;
	if(nCount > 0)
		nAverage	= nTotal / nCount;
	sprintf(szBuf, "%s: count[%u], size[%u], average[%u], max[%u].\n", pszName, nCount, nTotal, nAverage, dwMax);
	log_Save("syslog\\analyst", szBuf);
}

static AnalystStatis2Tbl* CreateStatis2Tbl()
{
	AnalystStatis2Tbl* pTbl = (AnalystStatis2Tbl*)calloc(1, sizeof(AnalystStatis2Tbl));
	pTbl->nMax		= ANALYST_MAX_STATIS2;
	pTbl->pSet		= pTbl->set;
	pTbl->nCount	= 0;
	return pTbl;
}

static void DestroyStatis2Tbl(AnalystStatis2Tbl* pTbl)
{
	for(int i = 0; i < pTbl->nCount; i++)
		free(pTbl->pSet[i].pszName);
	free(pTbl);
}

static AnalystStatis2* FindStatis2(AnalystStatis2Tbl* pTbl, const char* pszName)
{
	for(AnalystStatis2* pStatis = pTbl->setBucket[Statis2Hash(pszName)]; pStatis; pStatis = pStatis->pNext)
	{
		if(_stricmp(pszName, pStatis->pszName) == 0)
			return pStatis;
	}
	return NULL;
}

static unsigned int Statis2Hash(const char* pszName)
{
	unsigned int nHash = 0;
	for(; *pszName; pszName++)
		nHash = (nHash * 0x1000193) ^ (int)*pszName;
	return nHash & (ANALYST_STATIS2_HASH-1);
}

static AnalystStatis2* AddStatis2(AnalystStatis2Tbl* pTbl, const char* pszName)
{
	if(!pszName || !pszName[0])
	{
		LOGERROR("param error.");
		return NULL;
	}
	AnalystStatis2* pStatis = FindStatis2(pTbl, pszName);
	if(pStatis)
		return pStatis;

	AnalystStatis2Tbl* pAll = s_pTbl2;
	if(pAll->nCount >= pAll->nMax)
	{
		LOGERROR("statis2 overflow.");
		return NULL;
	}
	pStatis = &pAll->pSet[pAll->nCount];
	pAll->nCount++;
	memset(pStatis, 0, sizeof(AnalystStatis2));
	pStatis->pszName	= _strdup(pszName);
	unsigned int nHash	= Statis2Hash(pszName);
	pStatis->pNext		= pTbl->setBucket[nHash];
	pTbl->setBucket[nHash]	= pStatis;
	return pStatis;
}

static void ResetStatis2Tbl(AnalystStatis2Tbl* pTbl)
{
	for(int i = 0; i < pTbl->nCount; i++)
	{
		AnalystStatis2* pStatis = &pTbl->pSet[i];
		if(pStatis)
		{
			pStatis->nTotal	= 0;
			pStatis->nCount	= 0;
			pStatis->nMax	= 0;
		}
	}
}

static void ReportStatis2Tbl(AnalystStatis2Tbl* pTbl)
{
	for(int i = 0; i < pTbl->nCount; i++)
	{
		AnalystStatis2* pStatis = &pTbl->pSet[i];
		if(pStatis)
			ReportTime(pStatis->pszName, pStatis->nCount, pStatis->nTotal, pStatis->nMax);
	}
}

CAnalyst* CAnalyst::Instance()
{
	if(!s_pInstance)
		Create();
	return s_pInstance;
}

void CAnalyst::Create()
{
	CMySingleLock lock(&s_lock.m_cs);
	if(!s_pInstance)
	{
		static CAnalyst s_obj;
		s_pInstance	= &s_obj;
	}
}

CAnalyst::CAnalyst()
{
	Init();
}

CAnalyst::~CAnalyst()
{
	DestroyStatisTbl(s_pTbl);
	DestroyStatis2Tbl(s_pTbl2);
}

bool CAnalyst::Init()
{
	s_pTbl	= CreateStatisTbl();
	s_pTbl2	= CreateStatis2Tbl();
	return true;
}

void CAnalyst::Reset()
{
	CMySingleLock lock(&s_lock.m_cs);
	ResetStatisTbl(s_pTbl);
	ResetStatis2Tbl(s_pTbl2);
}

bool CAnalyst::Register(int id, DWORD dwMask, const char* pszName)
{
	StatisSet(s_pTbl, id, dwMask, pszName);
	return true;
}

void CAnalyst::AddTime(int id, DWORD dwTicks)
{
	StatisAddTime(s_pTbl, id, dwTicks);
}

void CAnalyst::AddSize(int id, DWORD dwSize)
{
	StatisAddSize(s_pTbl, id, dwSize);
}

void CAnalyst::Report()
{
	time_t	tNow;
	time(&tNow);
	tm*		pTm = localtime(&tNow);
	char	szBuf[1024];
	sprintf(szBuf, "==============%02d:%02d:%02d==============\n", pTm->tm_hour, pTm->tm_min, pTm->tm_sec);
	log_Save("syslog\\analyst", szBuf);

	ReportStatisTbl(s_pTbl);
	ReportStatis2Tbl(s_pTbl2);

	DWORD dwTotal = 0;
	int i;
	for(i = 0; i < s_pTbl->nCount; i++)
	{
		AnalystStatis* pStatis = &s_pTbl->set[i];
		if(pStatis && (pStatis->dwMask & ANALYST_MASK_TIME))
			dwTotal	+= pStatis->nTimeTotal;
	}
	for(i = 0; i < s_pTbl2->nCount; i++)
	{
		AnalystStatis2* pStatis = &s_pTbl2->pSet[i];
		if(pStatis)
			dwTotal	+= pStatis->nTotal;
	}
	sprintf(szBuf, "Total used: %d ms.\n", TickToMs(dwTotal));
	log_Save("syslog\\analyst", szBuf);
}

void CAnalyst::AddTime(const char* pszName, DWORD dwTicks)
{
	CMySingleLock lock(&s_lock.m_cs);
	AnalystStatis2* statis = AddStatis2(s_pTbl2, pszName);
	IF_OK(statis)
	{
		statis->dwFlag	|= 1;
		statis->nTotal	+= dwTicks;
		statis->nCount++;
		statis->nMax	= (statis->nMax > (int)dwTicks) ? statis->nMax : dwTicks;
	}
}

bool CAnalyst::InitClock(bool bHighRes)
{
	if(bHighRes && ::QueryPerformanceFrequency(&s_liFreq) == TRUE)
	{
		s_bHighRes	= true;
		::QueryPerformanceCounter(&s_liStart);
		return true;
	}
	s_bHighRes	= false;
	s_dwStart	= ::timeGetTime();
	return false;
}

DWORD CAnalyst::GetTick()
{
	if(s_bHighRes)
	{
		LARGE_INTEGER	liNow;
		::QueryPerformanceCounter(&liNow);
		return (DWORD)(liNow.QuadPart - s_liStart.QuadPart);
	}
	return ::timeGetTime() - s_dwStart;
}

DWORD CAnalyst::TickToMs(DWORD dwTicks)
{
	if(s_bHighRes)
		return (DWORD)(((__int64)dwTicks * 1000) / s_liFreq.QuadPart);
	return dwTicks;
}
