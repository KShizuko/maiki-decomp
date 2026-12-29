#if !defined(MK_STATISTIC_H)
#define MK_STATISTIC_H

#if _MSC_VER > 1000
#pragma once
#endif

#pragma warning(disable:4786)
#include "define.h"
#include "Myheap.h"
#include <map>

class CUser;
class IRecordset;

struct EVENTDATA
{
	int		nData;
	int		nSaveData;
	int		nAddData;
	int		nMaxAdd;
};

struct TEMPDATA
{
	int		nType;
	int		nData;
};

class CStatistic
{
public:
	CStatistic();
	virtual ~CStatistic();
	virtual void	Release()					{ delete this; }
	static CStatistic*	CreateNew()				{ return new CStatistic; }

public:
	bool	Create			(PROCESS_ID idProcess, CUser* pOwner, IRecordset* pRes);
	bool	Init			(PROCESS_ID idProcess, CUser* pUser);
	void	AddEvent		(OBJID idEvent, int nData);
	void	Part79		(int nData);
	bool	SaveInfo		();
	bool	IsValidEvent	(OBJID idEvent);
	int		GetAddData		(OBJID idEvent);
	int		GetEventData	(OBJID idEvent);
	bool	IsEventType1	(OBJID idEvent);
	bool	IsEventType2	(OBJID idEvent);
	bool	IsEventType3	(OBJID idEvent);
	bool	IsEventType4	(OBJID idEvent);
	bool	IsEventType5	(OBJID idEvent);
	bool	IsEventType6	(OBJID idEvent);
	void	SendEvent		(UCHAR ucAction, OBJID idEvent, USHORT usPage, int nType);		void	SendList	(OBJID idBegin, OBJID idEnd, UCHAR ucAction, USHORT usPage, bool bPaged);
	bool	AddData			(OBJID idEvent, int nData);
	bool	InsertEvent		(OBJID idEvent, EVENTDATA data);
	bool	ClearEvent		();
	int		GetMaxAdd		(OBJID idEvent);
	OBJID	GetEventSubType	(OBJID idEvent);
	bool	SaveEvent		(OBJID idEvent);
	bool	SaveAll			();
	bool	AddTemp			(OBJID idEvent, int nData, int nType);
	bool	FlushTemp		(int nType);
	bool	ClearTemp		(int nType);
	bool	ClearTemp		();
	void	SendTempList	(OBJID idBegin, OBJID idEnd, UCHAR ucAction, int nType, int nPerMsg);

protected:
	PROCESS_ID			m_idProcess;
	CUser*				m_pOwner;
	typedef std::map<OBJID, EVENTDATA>	EVENT_SET;
	EVENT_SET			m_setEvent;
	typedef std::map<OBJID, TEMPDATA>	TEMP_SET;
	TEMP_SET			m_setTemp;

	MYHEAP_DECLARATION(s_heap)
};

#endif
