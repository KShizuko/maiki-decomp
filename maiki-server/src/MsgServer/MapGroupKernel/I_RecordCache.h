#ifndef _I_RECORDCACHE_H_
#define _I_RECORDCACHE_H_

#include "common.h"
class IDatabase;
class IRecord;
class IRecordCache
{ public:
	virtual void		Release()					PURE_VIRTUAL_FUNCTION
	virtual bool		Create(IDatabase* pDb)		PURE_VIRTUAL_FUNCTION_0
	virtual IRecord*	PopRecord()					PURE_VIRTUAL_FUNCTION_0
	virtual void		PushRecord(IRecord* pRec)	PURE_VIRTUAL_FUNCTION
	virtual bool		IsEmpty()					PURE_VIRTUAL_FUNCTION_0
};
#endif
