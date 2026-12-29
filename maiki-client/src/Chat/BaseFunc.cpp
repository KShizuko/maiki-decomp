//////////////////////////////////////////////////////////////////////
// Purpose:		base function for game
//
// WriteBy:		blacknull	10-16-2002
//
// ModifyBy:	blacknull	10-16-2002
//
// CopyRight:	Acme Entertrainment, copyright 2002
//////////////////////////////////////////////////////////////////////


#include "basefunc.H"
#include <list>
#include <string>

BOOL IniStrGet(const char *pszFileName, const char *pszTitle, const char *pszSubTitle, char *pszStr, BOOL bCritical )
{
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

		if (0 != _stricmp(szSection, szLine))
			continue;

		char szFormat[256] = "";
		sprintf(szFormat, "%s=%s\n", pszSubTitle, "%s");

		while (true)
		{
			char szLine[1024]	="";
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

void LogMsg (const char* fmt, ...)
{
	if (!fmt)
		return;

	char szTitle[] = "debug";
	time_t ltime;
	time( &ltime );
	localtime( &ltime );

    char buffer[1024] = "";
    vsprintf( buffer, fmt, (char*) ((&fmt)+1) );

	static std::list<std::string>* s_pLines = NULL;
	if (!s_pLines)
		s_pLines = new std::list<std::string>;

	for (std::list<std::string>::iterator it = s_pLines->begin(); it != s_pLines->end(); it++)
	{
		if (*it == buffer)
			return;
	}
	s_pLines->push_back(buffer);
	if (s_pLines->size() > 3)
		s_pLines->pop_front();

	char szLogName[256] = "";
	sprintf(szLogName, "%s.log", szTitle);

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

void ErrorMsg(const char* fmt, ...)
{
	static BOOL bShowing	=false;
	if (bShowing)
		return;

    char szMsg[1024];
    vsprintf( szMsg, fmt, (char*) ((&fmt)+1) );

	bShowing	=true;
	::MessageBox(NULL, szMsg, "Error", MB_OK|MB_ICONERROR|MB_SYSTEMMODAL);
	bShowing	=false;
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


	return bLeadByte ? FALSE : ::IsDBCSLeadByte(pszString[idx]);
}
