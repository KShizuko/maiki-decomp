#include <afxmt.h>
#include <windows.h>
#include <mmsystem.h>
#include <mbstring.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <math.h>
#include <time.h>
#include "common.h"
#include "BaseFunc.h"
#include "CacheFile.h"

#define	MUTEX_SYSLOG
#ifdef	MUTEX_SYSLOG
CCriticalSection	log_xSysLogCrit;
#endif

String	DumpBuffer(const char* buf, int nSize)
{
	IF_NOT(buf && nSize > 0 && nSize <= 256)
		return String();

	String str;
	for(int i = 0; i < nSize; i++)
	{
		char bufChar[255];
		sprintf(bufChar, "%02x", (*(buf++) & 0xFF));
		str	+= bufChar;
		if((i % 16) == 15 && i != nSize-1)
			str += ' ';
		else if((i % 4) == 3 && i != nSize-1)
			str	+= '-';
	}
	return str;
}

void	DateTime(char * buf20, time_t tInput )
{
	if(!buf20)
		return;

	if(tInput == 0)
		tInput = time(NULL);

	tm * pTm = localtime(&tInput);
	if(buf20)
		sprintf(buf20, "%04d-%02d-%02d %02d:%02d:%02d", 
					pTm->tm_year+1900, pTm->tm_mon+1, pTm->tm_mday, pTm->tm_hour, pTm->tm_min, pTm->tm_sec);
}

void DateTimeStamp(char * buf15, time_t tInput )
{
	if(!buf15)
		return;

	if(tInput == 0)
		tInput = time(NULL);

	tm * pTm = localtime(&tInput);
	if(buf15)
		sprintf(buf15, "%04d%02d%02d%02d%02d%02d", 
					pTm->tm_year+1900, pTm->tm_mon+1, pTm->tm_mday, pTm->tm_hour, pTm->tm_min, pTm->tm_sec);
}

int DateStamp(time_t tTime )
{
	time_t	tInput;
	if(tTime)
		tInput	= tTime;
	else
		tInput = time(NULL);

	tm * pTm = localtime(&tInput);
	return (pTm->tm_year+1900)	* 10000
			+ (pTm->tm_mon+1) * 100
			+ pTm->tm_mday;
}

int DateHourStamp(time_t tTime )
{
	time_t	tInput;
	if(tTime)
		tInput	= tTime;
	else
		tInput = time(NULL);
	tm * pTm = localtime(&tInput);
	return ((pTm->tm_year+1900)	* 10000
			+ (pTm->tm_mon+1) * 100
			+ pTm->tm_mday) * 100
			+ pTm->tm_hour;
}

int DateStampPass(int nDate, int nDays)
{
	time_t	tCurr = time(NULL);
	tm	tmComp;
	memset(&tmComp, 0, sizeof(tm));
	tmComp.tm_year	= nDate/10000 - 1900;
	tmComp.tm_mon	= (nDate/100)%100 - 1;
	tmComp.tm_mday	= nDate%100 + nDays;

	time_t	tComp	= mktime(&tmComp);
	if(tComp == -1)
		return -1;

	return DateStamp(tComp);
}

bool IsActiveTime(time_t tCurr, unsigned long nFormat)
{
	tm* pTm = localtime(&tCurr);
	CHECKF(pTm);

	if(nFormat / 100000000)
	{
		if(pTm->tm_mday == int(nFormat/100000000)
			&& pTm->tm_hour == int(nFormat/10000) % 100
			&& pTm->tm_min	== int(nFormat/100) % 100
			&& pTm->tm_sec	== int(nFormat % 100)
			)
			return true;
	}
	else if(nFormat / 1000000)
	{
		if(((pTm->tm_wday+6)%7)+1 == int(nFormat/1000000)
			&& pTm->tm_hour == int(nFormat/10000) % 100
			&& pTm->tm_min	== int(nFormat/100) % 100
			&& pTm->tm_sec	== int(nFormat % 100)
			)
			return true;
	}
	else
	{
		if(pTm->tm_hour == int(nFormat/10000) % 100
			&& pTm->tm_min	== int(nFormat/100) % 100
			&& pTm->tm_sec	== int(nFormat % 100)
			)
			return true;
	}
	return false;
}

bool IsBetween(int nCurr, int nBegin, int nEnd)
{
	if(nBegin <= nEnd)
	{
		if(nBegin <= nCurr && nCurr < nEnd)
			return true;
	}
	else
	{
		if(nCurr < nEnd || nBegin <= nCurr)
			return true;
	}
	return false;
}

bool IsTimeRange(unsigned long nBegin, unsigned long nEnd, time_t tCurr )
{
	if(tCurr == 0)
		tCurr = time(NULL);

	tm* pTm = localtime(&tCurr);
	CHECKF(pTm);

	if(nBegin / 100000000)
	{
		if(IsBetween(pTm->tm_mday*100*1000000 + pTm->tm_hour*10000 + pTm->tm_min*100 + pTm->tm_sec, nBegin, nEnd))
			return true;
	}
	else
	{
		if(IsBetween(pTm->tm_wday*1000000 + pTm->tm_hour*10000 + pTm->tm_min*100 + pTm->tm_sec, nBegin, nEnd))
			return true;
	}
	return false;
}

char*	StrStrCh(const char* string, const char* strCharSet)
{
	CHECKF(string && strCharSet);
	unsigned int	nLen	= strlen(strCharSet);
	if(nLen == 0 || strlen(string) < nLen)
		return NULL;

	char	head	= *strCharSet;
	const char* ptr = string;
	while(*ptr)
	{
		while(*ptr && *ptr != head)
		{
			unsigned char uch = static_cast<unsigned char>(*ptr);
			if(uch >= 0x81 && uch <= 0xFE && *(ptr+1))
				ptr++;
			ptr++;
		}
		if(*ptr && strncmp(ptr, strCharSet, nLen) == 0)
			return const_cast<char*>(ptr);
		ptr++;
	}

	return NULL;
}

DWORD SysTimeGet(void)
{
	time_t long_time;
	time( &long_time );

	struct tm *pTime;
	pTime = localtime( &long_time );

	DWORD dwTime	=pTime->tm_hour*100 + pTime->tm_min;
	return dwTime;
}

void LogSave (const char* fmt, ...)
{
#ifdef	MUTEX_SYSLOG
	CSingleLock(&log_xSysLogCrit, true);
#endif

	const DWORD _MAX_LOGLINE	=1000000;
	static DWORD dwLineCount	=0;

	time_t ltime;
	time( &ltime );

	struct tm *pTime;
	pTime = localtime( &ltime );

    char buffer[4096];
    vsprintf( buffer, fmt, (char*) ((&fmt)+1) );

	char szLogName[256];
	sprintf(szLogName, "syslog/sys %d-%d-%d %u.log", pTime->tm_year+1900, pTime->tm_mon+1, pTime->tm_mday, ++dwLineCount/_MAX_LOGLINE);

	FILE* fp	=fopen(szLogName, "a+");
	if(!fp)
		return;

	fprintf(fp, "%s -- %s", buffer, ctime(&ltime));
	fclose(fp);
}

void LogSaveException (_EXCEPTION_POINTERS* pException, const char* fmt, ...)
{
#ifdef	MUTEX_SYSLOG
	CSingleLock(&log_xSysLogCrit, true);
#endif

	const DWORD _MAX_LOGLINE	=1000000;
	static DWORD dwLineCount	=0;

	time_t ltime;
	time( &ltime );

	struct tm *pTime;
	pTime = localtime( &ltime );

    char buffer[4096];
    vsprintf( buffer, fmt, (char*) ((&fmt)+1) );

	char szLogName[256];
	sprintf(szLogName, "syslog/sys %d-%d-%d %u.log", pTime->tm_year+1900, pTime->tm_mon+1, pTime->tm_mday, ++dwLineCount/_MAX_LOGLINE);

	FILE* fp	=fopen(szLogName, "a+");
	if(!fp)
		return;

	char szStack[1024];
	fprintf(fp, "%s [%s] -- %s", buffer, ::DumpCallStack(6, szStack, pException), ctime(&ltime));
	fclose(fp);
}

void DataLogSave (const char* fmt, ...)
{
#ifdef	MUTEX_SYSLOG
	CSingleLock(&log_xSysLogCrit, true);
#endif

	const DWORD _MAX_LOGLINE	=1000000;
	static DWORD dwLineCount	=0;

	time_t ltime;
	time( &ltime );

	struct tm *pTime;
	pTime = localtime( &ltime );

    char buffer[4096];
    vsprintf( buffer, fmt, (char*) ((&fmt)+1) );

	char szLogName[256];
	sprintf(szLogName, "syslog/data error %d-%d-%d %u.log", pTime->tm_year+1900, pTime->tm_mon+1, pTime->tm_mday, ++dwLineCount/_MAX_LOGLINE);

	CacheFile_Write(szLogName, "%s -- %s", buffer, ctime(&ltime));
}

void MyLogSave (const char* pszName, const char* fmt, ...)
{
#ifdef	MUTEX_SYSLOG
	CSingleLock(&log_xSysLogCrit, true);
#endif

	if (!pszName || !fmt)
		return;

	time_t ltime;
	time( &ltime );

	struct tm *pTime;
	pTime = localtime( &ltime );

    char buffer[1024];
    vsprintf( buffer, fmt, (char*) ((&fmt)+1) );

	char szLogName[256];
	sprintf(szLogName, "%s %d-%d-%d.log", pszName, pTime->tm_year+1900, pTime->tm_mon+1, pTime->tm_mday);

	CacheFile_Write(szLogName, "%s -- %s", buffer, ctime(&ltime));
}

void ErrorLogSave (const char* pszName, const char* fmt, ...)
{
#ifdef	MUTEX_SYSLOG
	CSingleLock(&log_xSysLogCrit, true);
#endif

	if (!pszName || !fmt)
		return;

	time_t ltime;
	time( &ltime );

	struct tm *pTime;
	pTime = localtime( &ltime );

    char buffer[1024];
    vsprintf( buffer, fmt, (char*) ((&fmt)+1) );

	char szLogName[256];
	sprintf(szLogName, "errorlog/%d-%d/%s.log", pTime->tm_year+1900, pTime->tm_mon+1, pszName);

	CacheFile_Write(szLogName, "%s -- %s", buffer, ctime(&ltime));
}

void DLogSave (const char* pszName, const char* fmt, ...)
{
	if (!pszName || !fmt)
		return;

	time_t ltime;
	time( &ltime );

	struct tm *pTime;
	pTime = localtime( &ltime );

    char buffer[1024];
    vsprintf( buffer, fmt, (char*) ((&fmt)+1) );

	char szLogName[256];
	sprintf(szLogName, "d_log/%d-%d/%s %d-%d-%d.log", pTime->tm_year+1900, pTime->tm_mon+1, pszName, pTime->tm_year+1900, pTime->tm_mon+1, pTime->tm_mday);

	char szTime[128] = "";
	FormatTimeText(szTime, sizeof(szTime), &ltime);
	CacheFile_Write(szLogName, "%s -- %s", buffer, szTime);
}
#ifndef	MK_NPCSERVER
void FormatTimeText (char* pszBuf, int nSize, time_t* pTime)
{
	if(nSize <= 20)
		return;

	memset(pszBuf, 0, nSize);
	tm* pTm = localtime(pTime);
	sprintf(pszBuf, "%04d-%02d-%02d %02d:%02d:%02d\n",
				pTm->tm_year+1900, pTm->tm_mon+1, pTm->tm_mday, pTm->tm_hour, pTm->tm_min, pTm->tm_sec);
}
#endif
void SysLogSave (const char* pszName, const char* fmt, ...)
{
	if (!pszName || !fmt)
		return;

	time_t ltime;
	time( &ltime );

	struct tm *pTime;
	pTime = localtime( &ltime );

    char buffer[1024];
    vsprintf( buffer, fmt, (char*) ((&fmt)+1) );

	char szLogName[256];
	sprintf(szLogName, "syslog/%d-%d/%s %d-%d-%d.log", pTime->tm_year+1900, pTime->tm_mon+1, pszName, pTime->tm_year+1900, pTime->tm_mon+1, pTime->tm_mday);

	char szTime[128] = "";
	FormatTimeText(szTime, sizeof(szTime), &ltime);
	CacheFile_Write(szLogName, "%s -- %s", buffer, szTime);
}

void MsgLogSave	(const char* pszFileName, const char* fmt, ...)
{
#ifdef	MUTEX_SYSLOG
	CSingleLock(&log_xSysLogCrit, true);
#endif

	time_t ltime;
	time( &ltime );

	struct tm *pTime;
	pTime = localtime( &ltime );

    char buffer[1024];
    vsprintf( buffer, fmt, (char*) ((&fmt)+1) );

	char szLogName[256];
	sprintf(szLogName, "%s %d-%d-%d.log", pszFileName, pTime->tm_year+1900, pTime->tm_mon+1, pTime->tm_mday);

	char szTime[128] = "";
	FormatTimeText(szTime, sizeof(szTime), &ltime);
	CacheFile_Write(szLogName, "%s -- %s", buffer, szTime);
}

void GmLogSave	(const char* fmt, ...)
{
#ifdef	MUTEX_SYSLOG
	CSingleLock(&log_xSysLogCrit, true);
#endif

	time_t ltime;
	time( &ltime );

	struct tm *pTime;
	pTime = localtime( &ltime );

    char buffer[1024];
    vsprintf( buffer, fmt, (char*) ((&fmt)+1) );

	char szLogName[256];
	sprintf(szLogName, "gmlog/gm %d-%d-%d.log", pTime->tm_year+1900, pTime->tm_mon+1, pTime->tm_mday);

	FILE* fp	=fopen(szLogName, "a+");
	if(!fp)
		return;

	fprintf(fp, "%s -- %s", buffer, ctime(&ltime));
	fclose(fp);
}

DWORD MulDivDword(DWORD a, DWORD b, DWORD c)
{
	return (DWORD)((unsigned __int64)a * b / c);
}

__int64 MulDivInt64(const __int64& a, const __int64& b, const __int64& c)
{
	if(c == 0)
	{
		LOGERROR("Div 0 error.");
		return 0;
	}
	return (__int64)((double)a * (double)b / (double)c);
}

DWORD TimeGet(TIME_TYPE type , int nOffset )
{
	DWORD dwTime = 0;
	switch(type)
	{
	case TIME_SECOND:
		dwTime = ::time(NULL);
		break;

	case TIME_MINUTE:
		{
			time_t long_time;
			time( &long_time );
			long_time	+= nOffset;

			struct tm *pTime;
			pTime = localtime( &long_time );

			dwTime	=	pTime->tm_year%100*100000000 +
						(pTime->tm_mon+1)*1000000 +
						pTime->tm_mday*10000 +
						pTime->tm_hour*100 +
						pTime->tm_min;
		}
		break;

	case TIME_DAY:
		{
			time_t long_time;
			time( &long_time );

			struct tm *pTime;
			pTime = localtime( &long_time );

			dwTime	=	pTime->tm_year*10000 +
						(pTime->tm_mon+1)*100 +
						pTime->tm_mday;
		}
		break;

	case TIME_DAYTIME:
		{
			time_t long_time;
			time( &long_time );

			struct tm *pTime;
			pTime = localtime( &long_time );

			dwTime	=	pTime->tm_hour*10000 +
						pTime->tm_min *100 +
						pTime->tm_sec;
		}
		break;

	case TIME_STAMP:
		{
			time_t long_time;
			time( &long_time );

			struct tm *pTime;
			pTime = localtime( &long_time );

			dwTime	=	(pTime->tm_mon+1)*100000000 +
						pTime->tm_mday*1000000 +
						pTime->tm_hour*10000 +
						pTime->tm_min *100 +
						pTime->tm_sec;
		}
		break;

	default:
		dwTime = ::timeGetTime();
		break;
	}

	return dwTime;
}

static _int64 RandSeed = 3721 ;
int RandGet(int nMax, BOOL bReset)
{
	if (bReset)
		RandSeed = ::TimeGet(TIME_MILLISECOND, 0);

	if (nMax < 1)
		nMax	= 1;

	int nHigh	= rand();
	int nLow	= rand();
	return (int)((unsigned int)((nHigh << 15) + nLow) % (unsigned int)nMax);
}

double RandomDeviationGet(double dRange)
{
	int nRandom	=RandGet(100000, false)+1;
	if (nRandom >= 99991)
		return dRange;

	double s	=sqrt(sqrt(sin(nRandom * (3.14159265358979323846*0.00001))));
	if (nRandom >= 50000)
		return dRange - s*dRange;
	else
		return (s - 1.0) * dRange;
}

void DDALineEx(int x0, int y0, int x1, int y1, vector<POINT>& vctPoint)
{
	vctPoint.clear();
	if (x0 == x1 && y0 == y1)
		return;

	int dx = x1 - x0;
	int dy = y1 - y0;
	int abs_dx = abs(dx);
	int abs_dy = abs(dy);
	if(abs_dx > abs_dy)
	{
		int _0_5		= abs_dx * (dy>0 ? 1:-1);
		int numerator	= dy * 2;
		int denominator	= abs_dx * 2;
		if(dx > 0)
		{
			for(int i = 1; i <= abs_dx; i ++)
			{
				POINT point;
				point.x = x0 + i;
				point.y = y0 + ((numerator*i + _0_5) / denominator);
				vctPoint.push_back(point);
			}
		}
		else if(dx < 0)
		{
			for(int i = 1; i <= abs_dx; i ++)
			{
				POINT point;
				point.x = x0 - i;
				point.y = y0 + ((numerator*i + _0_5) / denominator);
				vctPoint.push_back(point);
			}
		}
	}
	else
	{
		int _0_5		= abs_dy * (dx>0 ? 1:-1);
		int numerator	= dx * 2;
		int denominator	= abs_dy * 2;
		if(dy > 0)
		{
			for(int i = 1; i <= abs_dy; i ++)
			{
				POINT point;
				point.y = y0 + i;
				point.x = x0 + ((numerator*i + _0_5) / denominator);
				int nAmount = vctPoint.size();
				vctPoint.push_back(point);
			}
		}
		else if(dy < 0)
		{
			for(int i = 1; i <= abs_dy; i ++)
			{
				POINT point;
				point.y = y0 - i;
				point.x = x0 + ((numerator*i + _0_5) / denominator);
				vctPoint.push_back(point);
			}
		}
	}
}

bool StringCheck(char* pszString, BOOL bNewLineEnable)
{
	if (!pszString)
		return false;

	int nLen	=strlen(pszString);
	for (int i=0; i < nLen; i++)
	{
		unsigned char c	=(unsigned char)pszString[i];
		if (c >= 0x81 && c <= 0xfe)
		{
			if (i+1 >= nLen)
				return false;

			unsigned char c2	=(unsigned char)pszString[i+1];
			if (c2 < 0x40 && c2 > 0x7e && c2 < 0x80 && c2 > 0xfe)
				return false;
			else
				i++;
		}
		else
		{
			if (c==0x80)
				return false;
			else
			{
				if(bNewLineEnable)
				{
					if (c < ' ' && c != 0x0A && c != 0x0D)
						return false;
				}
				else
				{
					if (c < ' ')
						return false;
				}
			}
		}
	}

	return true;
}

bool NameStrCheck(char* pszString)
{
	if (!pszString || !*pszString)
		return false;

	return ::NameWordCheck(pszString);
}

static const char*	s_setNameDisableWord[]	=
{
	"※", "\xA3\xA0", "　", "【", "】", "〖", "〗",
	"GM", "gm", "PM", "pm", "SYSTEM", "system",
	"ｐｍ", "ＰＭ", "ｇｍ", "ＧＭ", "Gm", "gM", "Ｇ", "Ｍ",
	"NPC", "npc",
	"天晴", "系统", "魔域", "策划", "服务", "管理", "客服", "公告", "领奖",
	"镶嵌", "宝石", "代练", "外挂", "中奖", "爸", "爷", "妈", "爹", "老子", "邓小平", "泽东", "共产", "台湾",
	"帮派", "卫兵", "守卫", "队伍", "好友", "大家", "张三丰",
};

bool NameWordCheck(char* pszString)
{
	int nLen	=strlen(pszString);
	if (!::NameCharCheck(pszString, nLen))
		return false;

	if (strcmp(pszString, "无") == 0 || strcmp(pszString, "None") == 0)
		return false;

	for (int i = 0; i < sizeof(s_setNameDisableWord)/sizeof(s_setNameDisableWord[0]); i++)
	{
		if (_mbsstr((const unsigned char*)pszString, (const unsigned char*)s_setNameDisableWord[i]))
			return false;
	}

	return ::DisableWordCheck(pszString, false);
}

bool NameCharCheck(const char* pszString, int nLen)
{
	if (!pszString || !*pszString || nLen <= 0)
		return false;

	for (int i=0; i < nLen; i++)
	{
		unsigned char c	=pszString[i];
		if(c < ' ')
			return false;
		switch(c)
		{
		case ' ':
		case ';':
		case ',':
		case '/':
		case '\\':
		case '=':
		case '%':
		case '@':
		case '\'':
		case '"':
		case '[':
		case ']':
			return false;
		}
	}
	return true;
}

bool QuoteCheck(const char* pszString)
{
	int nLen	=strlen(pszString);
	if (!pszString || !*pszString || nLen <= 0)
		return false;

	for (int i=0; i < nLen; i++)
	{
		switch(pszString[i])
		{
		case '\\':
		case '\'':
		case '"':
			return false;
		}
	}
	return true;
}

bool TalkStrCheck(char* pszString, BOOL bNewLineEnable)
{
	if (!pszString)
		return false;

	int nLen	=strlen(pszString);
	for (int i=0; i < nLen; i++)
	{
		unsigned char c	=pszString[i];
		if(c < ' ' && c != 0x0d && c != 0x0a)
			return false;
		switch(c)
		{
		case '\\':
		case '\'':
		case '"':
			return false;
		}
	}

	return ::DisableWordCheck(pszString, bNewLineEnable);
}

static const char*	s_setDisableWord[]	=
{
	"法轮", "台独", "独立", "民进", "宏志", "泽民", "锦涛",
	"西藏", "藏独", "达赖", "共产党", "TIBET",
};

bool DisableWordCheck(char* pszString, BOOL bNewLineEnable)
{
	for (int i = 0; i < sizeof(s_setDisableWord)/sizeof(s_setDisableWord[0]); i++)
	{
		if (strstr(pszString, s_setDisableWord[i]))
			return false;
	}

	return ::StringCheck(pszString, bNewLineEnable);
}

bool IsStrNotEmpty(const char* pszString)
{
	return pszString && *pszString;
}

DWORD TimeAddHour(DWORD nTime, int nAddHour)
{
	CHECKF(nAddHour > 0);

	int nYear	= nTime / 1000000;
	int nMonth	= (nTime % 1000000) / 10000;
	int nDay	= (nTime % 10000) / 100;
	int nHour	= nTime % 100;

	int _arrDaysLeap[13]	= { 0, 31, 29, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	int _arrDaysNormal[13]	= { 0, 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
	int* _arrDays	= (nYear % 4 == 0) ? _arrDaysLeap : _arrDaysNormal;

	CHECKF(nMonth >= 1 && nMonth <= 12 && nDay <= _arrDays[nMonth] && nHour < 24);

	nHour	+= nAddHour;
	nDay	+= nHour / 24;
	nHour	%= 24;
	while (nDay > _arrDays[nMonth])
	{
		nDay	-= _arrDays[nMonth];
		if (++nMonth > 12)
		{
			nMonth	= 0;
			nYear++;
		}
	}

	return nYear*1000000 + nMonth*10000 + nDay*100 + nHour;
}

int HourStampDiff(DWORD t1, DWORD t2)
{
	tm tm1, tm2;
	memset(&tm1, 0, sizeof(tm));
	memset(&tm2, 0, sizeof(tm));
	tm1.tm_year	= t1 / 1000000 + 100;
	tm1.tm_mon	= (t1 % 1000000) / 10000 - 1;
	tm1.tm_mday	= (t1 % 10000) / 100;
	tm1.tm_hour	= t1 % 100;
	tm2.tm_year	= t2 / 1000000 + 100;
	tm2.tm_mon	= (t2 % 1000000) / 10000 - 1;
	tm2.tm_mday	= (t2 % 10000) / 100;
	tm2.tm_hour	= t2 % 100;

	time_t tTime1	= mktime(&tm1);
	time_t tTime2	= mktime(&tm2);
	return (tTime1 - tTime2) / 3600;
}

int DateStampDiff(DWORD d1, DWORD d2)
{
	tm tm1, tm2;
	memset(&tm1, 0, sizeof(tm));
	memset(&tm2, 0, sizeof(tm));
	tm1.tm_year	= d1 / 10000 + 100;
	tm1.tm_mon	= (d1 / 100) % 100 - 1;
	tm1.tm_mday	= d1 % 100;
	tm2.tm_year	= d2 / 10000 + 100;
	tm2.tm_mon	= (d2 / 100) % 100 - 1;
	tm2.tm_mday	= d2 % 100;

	time_t tTime1	= mktime(&tm1);
	time_t tTime2	= mktime(&tm2);
	return (tTime1 - tTime2) / 86400;
}

int MonthDayDiff(DWORD a, DWORD b)
{
	time_t tNow;
	time(&tNow);
	int nYear	= localtime(&tNow)->tm_year;
	int bPrev	= (a < b) ? 1 : 0;

	tm tm1, tm2;
	memset(&tm1, 0, sizeof(tm));
	tm1.tm_year	= nYear;
	tm1.tm_mon	= (a / 100) % 100 - 1;
	tm1.tm_mday	= a % 100;
	tm1.tm_hour	= 0;
	memset(&tm2, 0, sizeof(tm));
	tm2.tm_year	= nYear - bPrev;
	tm2.tm_mon	= (b / 100) % 100 - 1;
	tm2.tm_mday	= b % 100;

	time_t tTime1	= mktime(&tm1);
	time_t tTime2	= mktime(&tm2);
	return (tTime1 - tTime2) / 86400;
}

#ifdef	MK_NPCSERVER
void FormatTimeText (char* pszBuf, int nSize, time_t* pTime)
{
	if(nSize <= 20)
		return;

	memset(pszBuf, 0, nSize);
	tm* pTm = localtime(pTime);
	sprintf(pszBuf, "%2d:%2d:%2d %4d-%2d-%2d",
				pTm->tm_hour, pTm->tm_min, pTm->tm_sec, pTm->tm_year, pTm->tm_mon+1, pTm->tm_mday);
}
#endif
