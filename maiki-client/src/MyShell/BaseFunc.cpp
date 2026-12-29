//////////////////////////////////////////////////////////////////////
// Purpose:		base function for game
//
// WriteBy:		blacknull	10-16-2002
//
// ModifyBy:	blacknull	10-16-2002
//
// CopyRight:	Acme Entertrainment, copyright 2002
//////////////////////////////////////////////////////////////////////


#include "stdafx.h"
#include "basefunc.H"
#include <time.h>
#include <mmsystem.h>
#include <direct.h>
#include <string>
#include <vector>
#include <wininet.h>
#include <mbstring.h>
#include "GameDataSet.h"
#include "ND_Bitmap.h"
#include "StackWalk.h"

HWND g_hGameWnd = NULL;
BOOL g_bLocalVersion = false;

#ifdef _ANALYSIS_ON
	DWORD g_dwIniGetAmount = 0;
	DWORD g_dwIniSearchLineAmount = 0;
	DWORD g_dwIniGetAmountFrame = 0;
	DWORD g_dwIniSearchLineAmountFrame = 0;
#endif
int	Double2Int(double dValue)
{
	if((int)(dValue+0.5) >(int)dValue)
		return int(dValue)+1;
	else
		return int(dValue);
}

BOOL IniStrGet(const char *pszFileName, const char *pszTitle, const char *pszSubTitle, char *pszStr, BOOL bCritical )
{
#ifdef _ANALYSIS_ON
	g_dwIniGetAmount ++;
	g_dwIniGetAmountFrame++;
#endif
	if (!pszFileName || !pszTitle || !pszSubTitle || !pszStr)
		return false;

	FILE* fp = fopen(pszFileName, "r");
	if (!fp)
		return false;

	char szSection[256]	= "";
	sprintf(szSection, "[%s]", pszTitle);

	bool bSucFound	=false;
	while(true)
	{
		char szLine[1024]	="";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;

#ifdef _ANALYSIS_ON
		g_dwIniSearchLineAmount ++;
		g_dwIniSearchLineAmountFrame++;
#endif

		if (0 != stricmp(szSection, szLine))
			continue;

		char szFormat[256] = "";
		sprintf(szFormat, "%s=%s\n", pszSubTitle, "%s");

		while (true)
		{
			char szLine[1024]	="";
#ifdef _ANALYSIS_ON
			g_dwIniSearchLineAmount ++;
			g_dwIniSearchLineAmountFrame++;
#endif
			if (EOF == fscanf(fp, "%s\n", szLine))
				goto out;

			if (strrchr(szLine, '[') && strrchr(szLine, ']'))
				goto out;

			if (sscanf(szLine, szFormat, pszStr))
			{
				bSucFound = true;
				goto out;
			}
		}
	}

out:
	fclose(fp);

	if (!bSucFound)
	{
		if (bCritical)
		{
			char szMsg[1024] = "";
			sprintf(szMsg, "Error: [%s] %s not found in %s.", pszTitle, pszSubTitle, pszFileName);

			::LogMsg(szMsg);
		}
		else
			::DebugMsg("Error: [%s] %s not found in %s.", pszTitle, pszSubTitle, pszFileName);
	}

	return bSucFound;
}

BOOL IniDataGet(const char *pszFileName, const char *pszTitle, const char *pszSubTitle, int &iData, BOOL bCritical )
{
	if (!pszFileName || !pszTitle || !pszSubTitle)
		return false;

#ifdef _ANALYSIS_ON
	g_dwIniGetAmount ++;
	g_dwIniGetAmountFrame++;
#endif
	FILE* fp = fopen(pszFileName, "r");
	if (!fp)
		return false;

	char szSection[256]	= "";
	sprintf(szSection, "[%s]", pszTitle);

	bool bSucFound	=false;
	while(true)
	{
		char szLine[1024]	="";
		if (EOF == fscanf(fp, "%s\n", szLine))
			break;


		#ifdef _ANALYSIS_ON
			g_dwIniSearchLineAmount ++;
			g_dwIniSearchLineAmountFrame++;
		#endif
			if (0 != stricmp(szSection, szLine))
			continue;

		char szFormat[256] = "";
		sprintf(szFormat, "%s=%s\n", pszSubTitle, "%d");

		while (true)
		{
			#ifdef _ANALYSIS_ON
				g_dwIniSearchLineAmount ++;
				g_dwIniSearchLineAmountFrame++;
			#endif
			char szLine[1024]	="";
			if (EOF == fscanf(fp, "%s\n", szLine))
				goto out;

			if (strrchr(szLine, '[') && strrchr(szLine, ']'))
				goto out;

			if (sscanf(szLine, szFormat, &iData))
			{
				bSucFound = true;
				goto out;
			}
		}
	}

out:
	fclose(fp);

	if (!bSucFound)
	{
		if (bCritical)
		{
			char szMsg[1024] = "";
			sprintf(szMsg, "Error: [%s] %s not found in %s.", pszTitle, pszSubTitle, pszFileName);

			::LogMsg(szMsg);
		}
		else
			::DebugMsg("Error: [%s] %s not found in %s.", pszTitle, pszSubTitle, pszFileName);
	}

	return bSucFound;
}

DWORD TimeGet(void)
{
	return timeGetTime();
}

DWORD TimeGetSecond(void)
{
	time_t long_time;
	time( &long_time );
	return (DWORD)long_time;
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

void LogMsg (const char* fmt, ...)
{
	if (!fmt)
		return;

    char buffer[1024] = "";
    vsprintf( buffer, fmt, (char*) ((&fmt)+1) );

	static char s_szMsg[3][1024];
	static unsigned int s_nIndex = 0;
	int i;
	for (i = 0; i < 3; i++)
	{
		if (strcmp(s_szMsg[i], buffer) == 0)
			break;
	}
	if (i < 3)
		return;

	strcpy(s_szMsg[s_nIndex++], buffer);
	s_nIndex %= 3;

	time_t ltime;
	time( &ltime );

	struct tm *pTime;
	pTime = localtime( &ltime );

	char szLogName[256] = "debug.log";
	_mkdir("debug");
	sprintf(szLogName, "./debug/%u_%u_%u.log", pTime->tm_year+1900, pTime->tm_mon, pTime->tm_mday);

	FILE* fp	=fopen(szLogName, "a+");
	if(!fp)
		return;

	fprintf(fp, "%s -- %s", buffer, ctime(&ltime));
	fclose(fp);
}

void DebugMsg (const char* fmt, ...)
{
    char szMsg[1024];
    vsprintf( szMsg, fmt, (char*) ((&fmt)+1) );
	strcat(szMsg, "\n");

	::OutputDebugString(szMsg);
}

void ErrorOut (const char* fmt, ...)
{
    char szMsg[1024];
    vsprintf( szMsg, fmt, (char*) ((&fmt)+1) );

	LogMsg(szMsg);
}

void ErrorMsg(const char* fmt, ...)
{
    char szMsg[1024];
    vsprintf( szMsg, fmt, (char*) ((&fmt)+1) );

	LogMsg(szMsg);
}

int	RandGet(int nMax, BOOL bRealRand)
{
	if(nMax == 0)
		return 0;
	if (bRealRand)
		::srand( (unsigned)TimeGet() );

	return ::rand()%nMax;
}

BOOL StringCheck(char* pszString)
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
			if (c2 < 0x40 || (c2 > 0x7e && c2 < 0x80) || c2 > 0xfe)
				return false;
			i++;
		}
		else if (c == 0x80)
			return false;
	}
	return true;
}

void	RepairString	(char* pszString)
{
}

BOOL IsDBCSLeadByte	(const char* pszString, int idx)
{
	if (!pszString || (DWORD)idx >= strlen(pszString))
		return FALSE;
	
	BOOL bLeadByte = FALSE;
	for (int i = 0; i < idx; i++)
	{
		if (bLeadByte)
		{
			bLeadByte = FALSE;
			continue;
		}
		
		bLeadByte = ::IsDBCSLeadByte(pszString[i]);
	}
	
	
	return bLeadByte ? FALSE : IsDBCSLeadByte(pszString[idx]);
}

void	ReplaceString(char* pszString, char cFind, char cReplace)
{
	if(!pszString)
		return;
	DWORD dwLength = strlen(pszString);
	if (dwLength > 1024)
		return;
	for(DWORD i = 0; i < dwLength; i ++)
	{
		if(pszString[i] == cFind)
			pszString[i] = cReplace;
	}
}
DWORD GetDate()
{
	time_t ltime = time( NULL );
	struct tm *pTime;
	pTime = localtime( &ltime );
	return pTime->tm_mday;
}

static CMouseInfo infoMouse;

void MouseInit(void)
{
	infoMouse.iEvent	=_MOUSE_NONE;
}

void MouseSet(int x, int y, int event)
{
	infoMouse.iEvent	=event;
	infoMouse.iPosX		=x;
	infoMouse.iPosY		=y;
}

int MouseCheck(int& iMouseX, int& iMouseY)
{
	iMouseX	=infoMouse.iPosX;
	iMouseY	=infoMouse.iPosY;
	return infoMouse.iEvent;
}

void MouseProcess(void)
{
	infoMouse.iEvent	=_MOUSE_NONE;
}

#ifdef WM_MY_MESSAGE
void PostCmd(DWORD dwCommand, int nData)
{
	if(g_hGameWnd)
		::PostMessage(g_hGameWnd, WM_MY_MESSAGE, dwCommand, nData);
}
#endif

DWORD	g_dwVersion	=192;

DWORD	g_dwPingServerSecond	;
DWORD	g_dwPingLocalSecond		;
DWORD	g_dwPingServerBias		;
char	g_szFileVer[64];
char	g_szFileTime[64];
static int	s_nDumpErrorAmount	=0;
static LPCSTR	s_pszDumpAccept[1]	={ "Accept: */*" };

void StringSplitInt(const std::string& str, std::vector<int>& setData, char cSep)
{
	char szText[1024] = "";
	strcpy(szText, str.c_str());
	char* pszStart = szText;
	char* pszSep = strchr(szText, cSep);
	while (pszSep)
	{
		char szNum[255] = "";
		strncpy(szNum, pszStart, pszSep - pszStart);
		setData.push_back(atoi(szNum));
		pszStart = pszSep + 1;
		pszSep = strchr(pszStart, cSep);
	}
	setData.push_back(atoi(pszStart));
}

void StringSplit(const std::string& str, std::vector<std::string>& setStr, char cSep)
{
	char szText[1024] = "";
	strcpy(szText, str.c_str());
	char* pszStart = szText;
	char* pszSep = strchr(szText, cSep);
	while (pszSep)
	{
		char szWord[255] = "";
		strncpy(szWord, pszStart, pszSep - pszStart);
		std::string strWord(szWord);
		setStr.push_back(strWord);
		pszStart = pszSep + 1;
		pszSep = strchr(pszStart, cSep);
	}
	std::string strWord(pszStart);
	setStr.push_back(strWord);
}

int RandBetween ( int nMin, int nMax )
{
	return rand () % ( nMax - nMin + 1 ) + nMin ;
}

BOOL IniColorGet ( const char* pszFile, const char* pszSection, const char* pszKey, int* pnData )
{
	char szDir[MAX_PATH] ;
	GetCurrentDirectoryA ( MAX_PATH, szDir ) ;
	char szPath[MAX_PATH] ;
	sprintf ( szPath, "%s\\%s", szDir, pszFile ) ;
	int nData = GetPrivateProfileIntA ( pszSection, pszKey, 444444, szPath ) ;
	*pnData = nData ;
	if ( nData != 444444 )
		return TRUE ;
	char szText[MAX_PATH] ;
	sprintf ( szText, "%s [%s] %s not found.", pszFile, pszSection, pszKey ) ;
	OutputDebugStringA ( szText ) ;
	return FALSE ;
}

BOOL CheckName ( const char* pszName )
{
	const char* pszFilter[24] =
	{
		"代练",
		"外挂",
		"中奖",
		"管理",
		"客服",
		"GM",
		"Gm",
		"gm",
		"gM",
		"领奖",
		"爸",
		"爷",
		"妈",
		"爹",
		"老子",
		"邓小平",
		"泽东",
		"泽民",
		"共产",
		"锦涛",
		"法轮",
		"系统",
		"台湾",
		"台独",
	};
	for ( UINT i = 0 ; i < 24 ; i++ )
	{
		if ( strstr ( pszName, pszFilter[i] ) )
			return false ;
	}
	if ( strcmp ( GameDataSetQuery()->GetVersionInfo (), "Japanese" ) == 0 )
		return true ;
	if ( strlen ( pszName ) == 0 )
		return true ;

	char szChar[64] = "" ;
	memset ( szChar, 0, sizeof ( szChar ) ) ;
	szChar[0] = pszName[0] ;
	char szFont[32] = "" ;
	strcpy ( szFont, GameDataSetQuery()->GetStr ( 50000 ) ) ;
	if ( ( szChar[0] & 0x80 ) == 0 )
	{
		if ( !CMyBitmap::CheckStringPixels ( szChar, 5, szFont, 14 ) )
			return false ;
	}
	szChar[0] = pszName[strlen ( pszName ) - 1] ;
	if ( ( szChar[0] & 0x80 ) == 0 )
	{
		if ( !CMyBitmap::CheckStringPixels ( szChar, 5, szFont, 14 ) )
			return false ;
	}
	strcpy ( szChar, pszName ) ;
	for ( UINT j = 0 ; j < strlen ( szChar ) ; j++ )
	{
		if ( szChar[j] == '.' )
			szChar[j] = 'A' ;
	}
	if ( CMyBitmap::CheckStringPixels ( szChar, 2, szFont, 14 ) )
		return true ;
	return false ;
}

void DumpError(EXCEPTION_RECORD* pRecord, CONTEXT* pContext, const char* pszInfo)
{
	if (s_nDumpErrorAmount > 3)
		return;
	s_nDumpErrorAmount++;

	char szVersion[64] = "";
	FILE* fp = fopen("version.dat", "r");
	if (fp)
	{
		fread(szVersion, 1, 63, fp);
		fclose(fp);
	}
	char szMsg[512] = "";
	sprintf(szMsg, "ReleaseVer:%s MsgVer:%d , FileVer:%s, FileTime:%s==", szVersion, g_dwVersion, g_szFileVer, g_szFileTime);
	EXCEPTION_POINTERS info = { pRecord, pContext }; ::GetCallStack(10, szMsg + strlen(szMsg), &info);
	::LogMsg(szMsg);
	if (pszInfo)
		_mbsnbcat((unsigned char*)szMsg, (const unsigned char*)pszInfo, 0x1FF - strlen(szMsg));

	char szEnable[12];
	if (!::IniStrGet("ini/GameSetup.ini", "DumpError", "Enable", szEnable))
		return;
	if (atoi(szEnable) != 1)
		return;
	char szServer[256];
	if (!::IniStrGet("ini/GameSetup.ini", "DumpError", "Server", szServer))
		return;
	char szAction[256];
	if (!::IniStrGet("ini/GameSetup.ini", "DumpError", "Action", szAction))
		return;
	char szHost[255] = "";
	char szObject[255] = "";
	char szPost[1024] = "";
	strcpy(szHost, szServer);
	strcpy(szObject, szAction);
	strcpy(szPost, "msg=");
	strcat(szPost, szMsg);
	HINTERNET hInternet = ::InternetOpenA("MyAgent", INTERNET_OPEN_TYPE_PRECONFIG, NULL, NULL, 0);
	if (!hInternet)
		return;
	HINTERNET hConnect = ::InternetConnectA(hInternet, szHost, INTERNET_DEFAULT_HTTP_PORT, NULL, NULL, INTERNET_SERVICE_HTTP, 0, 1);
	if (!hConnect)
		return;
	HINTERNET hRequest = ::HttpOpenRequestA(hConnect, "POST", szObject, NULL, NULL, s_pszDumpAccept, 0, 1);
	::HttpSendRequestA(hRequest, "Content-Type: application/x-www-form-urlencoded", strlen("Content-Type: application/x-www-form-urlencoded"),
		szPost, strlen(szPost));
}

char* StrCopyLimit(char* pszDest, const char* pszSrc, UINT uMax)
{
	if (!pszDest || !pszSrc || !uMax)
		return pszDest;
	char* p = pszDest;
	UINT uLen = 0;
	while (*pszSrc)
	{
		if (::IsDBCSLeadByte((BYTE)*pszSrc))
		{
			if (uLen + 2 > uMax)
				break;
			*p++ = *pszSrc++;
			*p++ = *pszSrc++;
			uLen += 2;
		}
		else
		{
			if (uLen + 1 > uMax)
				break;
			*p++ = *pszSrc++;
			uLen++;
		}
	}
	return pszDest;
}

int Int64MulDiv(__int64 i64Value, __int64 i64Max, int nScale)
{
	if (nScale == 0)
		return 0;
	if (i64Max == 0)
		return 0;
	if (i64Value > 0x53E2D6238DA3)
		return (int)(i64Value / (i64Max / nScale));
	return (int)(i64Value * nScale / i64Max);
}

DWORD ServerSecond(void)
{
	return ::TimeGetSecond() - g_dwPingLocalSecond + g_dwPingServerSecond;
}

struct tm* ServerTime(void)
{
	__time32_t tNow = (__time32_t)((g_dwPingServerSecond - g_dwPingServerBias) + (::TimeGetSecond() - g_dwPingLocalSecond));
	return ::_gmtime32(&tNow);
}

struct tm* ServerTimeAfter(int nSeconds)
{
	__time32_t tNow = (__time32_t)((g_dwPingServerSecond - g_dwPingServerBias) + (::TimeGetSecond() - g_dwPingLocalSecond) + nSeconds);
	return ::_gmtime32(&tNow);
}

int ServerDaysTo(int nYear, int nMonth, int nDay, int nHour)
{
	struct tm* pTm = ServerTime();
	if (!pTm)
		return 0;
	__time32_t tNow = ::_mktime32(pTm);
	struct tm tmDate;
	memset(&tmDate, 0, sizeof(tmDate));
	tmDate.tm_year	= nYear - 1900;
	tmDate.tm_mon	= nMonth - 1;
	tmDate.tm_mday	= nDay;
	tmDate.tm_hour	= nHour;
	__time32_t tDate = ::_mktime32(&tmDate);
	return (int)(tDate - tNow) / 86400 + 1;
}

__int64 HexToInt64(const char* pszText)
{
	if (!pszText || strlen(pszText) == 0)
		return 0;
	char szLow[30] = "";
	char szHigh[30] = "";
	int nLen = strlen(pszText);
	const char* pszLow = pszText;
	if (nLen > 8)
	{
		strncpy(szHigh, pszText, nLen - 8);
		pszLow = pszText + nLen - 8;
	}
	strcpy(szLow, pszLow);
	DWORD dwLow = strtoul(szLow, NULL, 16);
	DWORD dwHigh = strtoul(szHigh, NULL, 16);
	return (__int64)((double)(__int64)dwHigh * pow(2.0, 32.0) + (double)(__int64)dwLow);
}

static char	s_szTimeLog[0x1000] ;
static char	s_szTimeLogFormat[0x400] ;
void WriteTimeLog ( const char* pszFile, const char* pszFormat, ... )
{
	time_t tNow ;
	time ( &tNow ) ;
	_snprintf ( s_szTimeLogFormat, 0x3FF, "\n%s %s", asctime ( localtime ( &tNow ) ), pszFormat ) ;
	va_list args ;
	va_start ( args, pszFormat ) ;
	_vsnprintf ( s_szTimeLog, 0xFFF, s_szTimeLogFormat, args ) ;
	va_end ( args ) ;
	FILE* fp = fopen ( pszFile, "a+" ) ;
	if ( fp )
	{
		fputs ( s_szTimeLog, fp ) ;
		fputs ( "\n", fp ) ;
		fclose ( fp ) ;
	}
}

bool SafeStrncpy ( char* pszDst, int nSize, const char* pszSrc, int nCount )
{
	if ( !pszDst || !pszSrc || nCount < 0 )
		return false ;
	if ( nCount >= nSize )
		nCount = nSize - 1 ;
	strncpy ( pszDst, pszSrc, nCount ) ;
	pszDst[nSize - 1] = 0 ;
	return true ;
}

bool SafeStrcpy ( char* pszDst, int nSize, const char* pszSrc )
{
	if ( !pszDst || !pszSrc )
		return false ;
	strncpy ( pszDst, pszSrc, nSize - 1 ) ;
	pszDst[nSize - 1] = 0 ;
	return true ;
}

bool SafeStrcat ( char* pszDst, int nSize, const char* pszSrc )
{
	if ( !pszDst || !pszSrc )
		return false ;
	int nLeft = nSize - (int)strlen ( pszDst ) - 1 ;
	if ( nLeft > 0 )
		strncat ( pszDst, pszSrc, nLeft ) ;
	pszDst[nSize - 1] = 0 ;
	return true ;
}

void PostMessage465(WPARAM wParam, LPARAM lParam)
{
	if (g_hGameWnd)
		::PostMessage(g_hGameWnd, 0x465, wParam, lParam);
}

void PostMessage466(WPARAM wParam, LPARAM lParam)
{
	if (g_hGameWnd)
		::PostMessage(g_hGameWnd, 0x466, wParam, lParam);
}

int	_SCR_WIDTH	=800;
int	_SCR_HEIGHT	=600;
