#ifndef _BASEFUNC_H
#define _BASEFUNC_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include <windows.h>

enum {CRITICAL_FALSE=false, CRITICAL_TRUE=true};
BOOL	IniStrGet	(const char *pszFileName, const char *pszTitle, const char *pszSubTitle, char *pszStr, BOOL bCritical=false);

void	ErrorMsg	(const char* fmt, ...);
void	LogMsg		(const char* fmt, ...);
void	DebugMsg	(const char* fmt, ...);

BOOL	IsDBCSLeadByte	(const char* pszString, int idx);

#define	IF_NOT(x)  if( (!(x)) ? ( LogMsg("★IF_NOT(%s)★ in %s, %d", #x, __FILE__, __LINE__),1 ) : 0 )

#endif
