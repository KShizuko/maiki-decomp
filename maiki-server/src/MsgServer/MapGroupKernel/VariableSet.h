#if !defined(MK_VARIABLESET_H)
#define MK_VARIABLESET_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include <map>

class CVariableSet
{
public:
	void	Release()		{ delete this; }

public:
	bool	SetCoolDown	(OBJID idUser, DWORD dwType, int nData);
	bool	AddCoolDown	(OBJID idUser, DWORD dwType, int nData);
	int		GetCoolDown	(OBJID idUser, DWORD dwType);

protected:
	typedef std::pair<OBJID, DWORD>		VAR_KEY;
	typedef std::map<VAR_KEY, int>		VAR_MAP;
	VAR_MAP		m_setVar;
};

inline CVariableSet*	VariableSet()		{ extern CVariableSet* g_pVariableSet; return g_pVariableSet; }

#endif
