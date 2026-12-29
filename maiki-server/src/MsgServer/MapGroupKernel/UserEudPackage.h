#if !defined(MK_USEREUDPACKAGE_H)
#define MK_USEREUDPACKAGE_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "AutoLinkSet.h"

class CUser;
class CEudemon;
class CItem;

const int	EUDEMONPACKAGE_SIZE		= 12;

class CEudemonPackage
{
public:
	CEudemonPackage();
	~CEudemonPackage();	void Release() { delete this; }
	bool	Create(PROCESS_ID idProcess, CUser* pOwner);

public:
	int			Size()							{ return m_setEudemon.Size(); }
	CEudemon*	QueryEudemonByIndex(int nIdx)	{ return m_setEudemon.GetObjByIndex(nIdx); }
	int			GetCallOutAmount();
	CEudemon*	QueryDeadCallOutEudemon();
	CEudemon*	QueryEudemon(OBJID idEudemon);
	CEudemon*	QueryEudemonByItemID(OBJID idItem);
	void		DelEudemonByItemID(OBJID idItem);
	void		DeleteAll();
	void		AddEudemon(CEudemon* pEudemon);
	bool		AddEudemonByItem(CItem* pItem);
	bool		IsFull();

protected:
	CAutoLinkSet<CEudemon>	m_setEudemon;
	CUser*					m_pOwner;
	PROCESS_ID				m_idProcess;
};

#endif
