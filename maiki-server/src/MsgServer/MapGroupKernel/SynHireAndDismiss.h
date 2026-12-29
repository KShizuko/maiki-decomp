#if !defined(MK_SYNHIREANDDISMISS_H)
#define MK_SYNHIREANDDISMISS_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "define.h"

class CUser;
class CSynHireAndDismiss
{
public:
	CSynHireAndDismiss();
	virtual ~CSynHireAndDismiss();
	virtual void	Release()		{ delete this; }

public:
	bool	Create			(PROCESS_ID idProcess, CUser* pUser);
	bool	DemiseLeader	(CUser* pTarget);
	bool	Hire			(CUser* pTarget, int nRank);
	bool	HireViceLeader	(CUser* pTarget);
	bool	CanHire			(CUser* pTarget, int nRank);
	bool	RequestHire		(CUser* pTarget, int nRank);
	bool	AcceptHire		(CUser* pLeader);
	bool	RefuseHire		(CUser* pLeader);
	bool	HireOfficial	(CUser* pTarget, int nRank);
	bool	Renew			(OBJID idTarget);
	int		GetHireCost		(int nRank);
	bool	HireHenchman	(CUser* pTarget, int nRank);
	bool	AcceptHenchman	(CUser* pTarget);
	bool	RefuseHenchman	(CUser* pMaster);
	bool	DismissHenchman	(OBJID idHenchman);
	bool	ResignHenchman	();
	bool	Dismiss			(LPCTSTR szName);
	bool	DismissViceLeader	(LPCTSTR szName);
	bool	DismissAssistant	();
	bool	ResignAssistant	();
	bool	DismissOfficial	(LPCTSTR szName);

protected:
	CUser*			m_pUser;
	PROCESS_ID		m_idProcess;
	OBJID			m_idOfferTarget;
	int				m_nOfferRank;
	DWORD			m_dwPart18;
	DWORD			m_dwPart80;
};

#endif
