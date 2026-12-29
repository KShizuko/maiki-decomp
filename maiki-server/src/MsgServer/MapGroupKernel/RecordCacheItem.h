#if !defined(MK_RECORDCACHEITEM_H)
#define MK_RECORDCACHEITEM_H

#if _MSC_VER > 1000
#pragma once
#endif

#include "I_RecordCache.h"
#include <list>

class CRecordCacheItem : public IRecordCache
{
public:
	CRecordCacheItem();
	virtual ~CRecordCacheItem();

public:
	virtual void		Release()		{ delete this; }
	virtual bool		Create(IDatabase* pDb);
	virtual IRecord*	PopRecord();
	virtual void		PushRecord(IRecord* pRec);
	virtual bool		IsEmpty()		{ return m_setRecord.empty(); }

protected:
	typedef	std::list<IRecord*>		RECORD_SET;
	RECORD_SET		m_setRecord;
	int				m_nRecycleCount;
};

#endif
