#ifndef	I_MDATABASE_H
#define	I_MDATABASE_H

#include "I_mydb.h"

class I_MDatabase
{
public:
	virtual bool		Open(const char* szHost, const char* szUser, const char* szPasswd, const char* szDB)	PURE_VIRTUAL_FUNCTION_0
	virtual void		Close()														PURE_VIRTUAL_FUNCTION

	virtual IRecordset*	GetRecordset(int id, int type, IDatabase* pConnect)		PURE_VIRTUAL_FUNCTION_0
	virtual bool		Load(int id, int type, const char* szSQL, bool bNoEmpty)	PURE_VIRTUAL_FUNCTION_0
	virtual void		Free(int id, int type)										PURE_VIRTUAL_FUNCTION
	virtual void		Free(int id)												PURE_VIRTUAL_FUNCTION
};

class I_MemDb
{
public:
	virtual void		Release()							= 0;
	virtual IRecordset*	GetRecordset(int id, int type)		= 0;
};

#endif
