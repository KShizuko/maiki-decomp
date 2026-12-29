#if !defined(ROLEINFOMANAGER_H)
#define ROLEINFOMANAGER_H

#include <windows.h>
#include <map>
#include "define.h"

class CRoleInfoManager
{
public:
	CRoleInfoManager()			{}
	~CRoleInfoManager()			{}
	void	Release()			{ delete this; }

public:
	bool	Find(OBJID idRole);
	void	Insert(OBJID idRole);
	void	Erase(OBJID idRole);

protected:
	std::map<OBJID, DWORD>	m_setRoleInfo;
};

extern CRoleInfoManager*	g_pRoleInfoManager;

#endif
