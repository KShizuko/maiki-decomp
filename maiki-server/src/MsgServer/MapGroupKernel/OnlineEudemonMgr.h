#if !defined(MK_ONLINEEUDEMONMGR_H)
#define MK_ONLINEEUDEMONMGR_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include <map>
class CEudemon;	class CItem;
class COnlineEudemonMgr
{
public:
	COnlineEudemonMgr();
	virtual ~COnlineEudemonMgr();	void	Release()	{ delete this; }

public:
	bool	Create		(PROCESS_ID idProcess);	void	Add(OBJID idCard, OBJID idEudemon, OBJID idItem);	void	Del(OBJID idCard);	OBJID	GetEudemonByCard(OBJID idCard);	CEudemon*	QueryEudemonByCard(OBJID idCard);	CItem*	QueryEudemonItem(OBJID idItem);

protected:
	typedef std::map<OBJID, OBJID>		MK_ID_MAP;
	MK_ID_MAP		m_mapEudByCard;
	MK_ID_MAP		m_mapEudByItem;
	MK_ID_MAP		m_mapItemByCard;
	PROCESS_ID		m_idProcess;
};

#endif
