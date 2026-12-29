#if !defined(MK_FAMILYMGR_H)
#define MK_FAMILYMGR_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "T_SingleMap.h"
#include <map>

class CUser;	class CFamily;
class CFamilyMgr
{
public:
	CFamilyMgr();
	virtual ~CFamilyMgr();
	static CFamilyMgr*	CreateNew	(OBJID idProcess)	{ CFamilyMgr* p = new CFamilyMgr; if(p) p->m_idProcess = idProcess; return p; }
	void	Release()				{ delete this; }

public:
	bool		Create					();
	CFamily*	QueryFamily				(OBJID idFamily);
	CFamily*	QueryFamilyByName		(LPCTSTR pszName);
	bool		IsExistFamilyName		(LPCTSTR szFamilyName);
	CFamily*	CreateFamily			(CUser* pUser, LPCTSTR szFamilyName, int nMoney, UINT nLevel, UINT nCost);
	bool		DismissFamily			(CUser* pUser);
	void		AddLeaveTimes			(OBJID idUser);
	int			GetLeaveTimes			(OBJID idUser);
	void		ClearInvalidFamilyMap	(std::map<OBJID, OBJID>* pSetMap, bool bSync);
	void		SaveAll					();

protected:
	std::map<OBJID, int>	m_mapLeaveTimes;
	OBJID					m_idProcess;
	CSingleMap<CFamily>*	m_pFamilySet;
};

#endif
