#if !defined(MK_CONTROLCENTER_H)
#define MK_CONTROLCENTER_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "define.h"

class CUser;
class CControlCenterData;
class CControlCenter
{
public:
	CControlCenter();
	virtual ~CControlCenter();
	void	Release()		{ delete this; }
public:
	bool	Create		(CUser* pOwner);

protected:
	CControlCenterData*		m_pControlCenterDataSet;
	CUser*					m_pOwner;
};

#endif
