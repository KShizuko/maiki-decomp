#ifndef _FIELDTIPS_H
#define _FIELDTIPS_H

#include "StatusTip.h"
#include "Realm.h"

class CRealmStatusTip : public CStatusTip
{
public:
	CRealmStatusTip();
	virtual void	ShowTip			();
	virtual ~CRealmStatusTip();

public:
	DWORD			m_dwData098;
	OBJID			m_idRealm;
};

class CRealmStatusTips : public CStatusTips, public IRealmObserver
{
public:
	CRealmStatusTips(int nType, const char* pszName);
	virtual ~CRealmStatusTips();

	virtual void	RemoveRealmTip	(__int64 i64Flag, OBJID idRealm);
	virtual BOOL	HasRealmTip		(__int64 i64Flag, OBJID idRealm);

	virtual void	OnEnter	(OBJID idType, OBJID id);
	virtual void	OnLeave	(OBJID idType, OBJID id);
	virtual void	OnReset	(void);
};

CRealmStatusTips*	RealmStatusTipsQuery	();
void				RealmStatusTipsDestroy	();

#endif
