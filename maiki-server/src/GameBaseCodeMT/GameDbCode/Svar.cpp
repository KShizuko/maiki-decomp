#include <string.h>
#include "common.h"
#include "DbCommon/DbCommon.h"
#include "Svar.h"

static SVAR*	s_pSvarList = NULL;
static SVAR		s_setSvar[MAX_SVARS];
static SVAR*	s_setSvarHash[SVAR_HASHSIZE];
static int		s_nSvars = 0;

static unsigned int	Svar_Hash	(const char* szName);
static SVAR*		Svar_Find	(const char* szName);

SVAR* Svar_Get(const char* szName, const char* szValue)
{
	if(!szName || !szValue)
	{
		LOGERROR("Svar_Get: NULL parameter");
		return NULL;
	}

	SVAR* pVar = Svar_Find(szName);
	if(pVar)
		return pVar;

	if(s_nSvars >= MAX_SVARS)
	{
		LOGERROR("MAX_CVARS");
		return NULL;
	}

	pVar = &s_setSvar[s_nSvars++];
	pVar->szName	= solidString(szName);
	if(szName == szValue)
		pVar->szValue	= pVar->szName;
	else
		pVar->szValue	= solidString(szValue);
	pVar->pNext		= s_pSvarList;
	s_pSvarList		= pVar;

	unsigned int nHash = Svar_Hash(szName);
	pVar->pHashNext	= s_setSvarHash[nHash];
	s_setSvarHash[nHash]	= pVar;
	return pVar;
}

static unsigned int Svar_Hash(const char* szName)
{
	unsigned int nHash = 0;
	for(; *szName; szName++)
		nHash = (nHash * 0x1000193) ^ (int)*szName;
	return nHash & (SVAR_HASHSIZE-1);
}

static SVAR* Svar_Find(const char* szName)
{
	for(SVAR* pVar = s_setSvarHash[Svar_Hash(szName)]; pVar; pVar = pVar->pHashNext)
	{
		if(_stricmp(szName, pVar->szName) == 0)
			return pVar;
	}
	return NULL;
}

const char* Svar_GetString(const char* szName)
{
	SVAR* pVar = Svar_Get(szName, szName);
	if(!pVar)
	{
		LOGERROR("Svar_GetString: NULL var");
		return NULL;
	}
	return pVar->szValue;
}
