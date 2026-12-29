#if !defined(MK_IPADDRESSSET_H)
#define MK_IPADDRESSSET_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include <vector>

struct IPADDR_INFO
{
	DWORD	dwCode;
	DWORD	dwIP1;
	DWORD	dwIP2;
};

class CIPAddrSet
{
public:
	CIPAddrSet();
	virtual ~CIPAddrSet();
	virtual void	Release();

public:
	bool	Create	();
	DWORD	GetCode	(DWORD dwIP);

protected:
	typedef std::vector<IPADDR_INFO>	IPADDR_SET;
	IPADDR_SET		m_setIP;
};

#endif
