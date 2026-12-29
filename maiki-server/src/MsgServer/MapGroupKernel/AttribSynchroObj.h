#if !defined(MK_ATTRIBSYNCHROOBJ_H__INCLUDED_)
#define MK_ATTRIBSYNCHROOBJ_H__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif

#include <vector>

class CAttribSynchroObj
{
public:
	void	Add			(int nAttrib);
	int		Get			(int nIndex);
	int		GetAmount	()				{ return m_setAttrib.size(); }

protected:
	std::vector<int>	m_setAttrib;
};

#endif
