#ifndef	I_DBASSISTANT_H
#define	I_DBASSISTANT_H

#include "common.h"

class	IDbAssistant
{
public:
	virtual bool	Process()		PURE_VIRTUAL_FUNCTION_0
	virtual bool	AddGrowth(LPCTSTR szTblName, int nAmount, bool bProcess)		PURE_VIRTUAL_FUNCTION_0
	virtual DWORD	GetId(LPCTSTR szTblName)		PURE_VIRTUAL_FUNCTION_0
};

IDbAssistant*	DbAssistant();

#endif
