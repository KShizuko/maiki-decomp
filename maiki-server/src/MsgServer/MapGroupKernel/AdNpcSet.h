#if !defined(MK_ADNPCSET_H)
#define MK_ADNPCSET_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include <vector>

class CAdNpcSet
{
public:
	void	Release()		{ delete this; }

public:
	int		GetAmount	();
	OBJID	GetByIndex	(int idx);
	void	AddNpc		(OBJID idNpc);

protected:
	std::vector<OBJID>	m_setNpc;
};

#endif
