#if !defined(MK_MERGE_H)
#define MK_MERGE_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "define.h"
class CUser;

class CMerge
{
public:
	static bool CheckMergeFly(CUser* pUser, LPCTSTR pszAccept);
	bool	Create		();
	static bool	IsLegalName			(LPCTSTR pszName);
	static bool	IsForceRenameName	(LPCTSTR pszName);

protected:
	void	UpdateNameByName	(LPCTSTR szOldName, LPCTSTR szNewName);
	void	UpdateNameByID		(OBJID idObj, LPCTSTR szName, LPCTSTR szNewName);
	void	ProcessForceRename	();

protected:
	bool	m_bMerge;
};

#endif
