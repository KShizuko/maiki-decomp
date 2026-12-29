#ifndef	SVAR_H
#define	SVAR_H

const int	MAX_SVARS			= 0x1000;
const int	SVAR_HASHSIZE		= 0x400;

struct SVAR
{
	char*		szName;
	char*		szValue;
	SVAR*		pNext;
	SVAR*		pHashNext;
};

SVAR*		Svar_Get		(const char* szName, const char* szValue);
const char*	Svar_GetString	(const char* szName);

#endif
