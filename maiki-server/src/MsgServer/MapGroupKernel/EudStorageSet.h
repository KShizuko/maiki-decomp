#if !defined(MK_EUDSTORAGESET_H)
#define MK_EUDSTORAGESET_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include <map>
#include <vector>

class CUser;
class CItem;
class CEudPackage;

class CEudStorageSet
{
public:
	CEudStorageSet();
	virtual ~CEudStorageSet();	void Release() { delete this; }	static CEudStorageSet* CreateNew() { return new CEudStorageSet; }
	bool	Create(CUser* pUser);

public:
	CEudPackage*	QueryPackage(OBJID idNpc, int nType);
	CItem*	QueryItem(OBJID idItem, OBJID idStore = ID_NONE);
	CItem*	GetItem(OBJID idItem, OBJID idNpc);
	void	SendRebornList();

protected:
	CEudPackage*	CreatePackage(int nType, OBJID idNpc, OBJID idPlayer);
	void	DestroyAll();
	bool	SendList(std::vector<CItem*>& vecEudItem, OBJID idOwner, int nListType);

protected:
	typedef std::map<OBJID, CEudPackage*>	PACKAGE_MAP;
	PACKAGE_MAP		m_mapEudPackage;
	CUser*			m_pOwner;
};

#endif
