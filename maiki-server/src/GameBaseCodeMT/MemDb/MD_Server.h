#ifndef	MD_SERVER_H
#define	MD_SERVER_H

#include <map>
#include <vector>
#include <utility>
#include "mysql.h"
#include "I_mydb.h"
#include "I_MDatabase.h"
#include "MD_Lock.h"
#include "MD_Table.h"

class CLockGuard
{
public:
	CLockGuard(LOCK* lock) : m_lock(NULL)
	{
		CHECK(lock);
		m_lock	= lock;
		LockAcquire(m_lock);
	}
	~CLockGuard()		{ if(m_lock) LockRelease(m_lock); }
protected:
	LOCK*	m_lock;
};

class CMD_Server : public I_MDatabase
{
public:
	static CMD_Server*	Instance();
public:
	virtual bool		Open(const char* szHost, const char* szUser, const char* szPasswd, const char* szDB);
	virtual void		Close();
	virtual IRecordset*	GetRecordset(int id, int type, IDatabase* pConnect);
	virtual bool		Load(int id, int type, const char* szSQL, bool bNoEmpty);
	virtual void		Free(int id, int type);
	virtual void		Free(int id);
	virtual ~CMD_Server();
protected:
	CMD_Server()		{ m_lock = NULL; m_handle = NULL; }
	void				Erase(int id, int type);

protected:
	std::vector<void*>	m_setTable;
	typedef std::map<std::pair<int, int>, RECSET*>	MAP_RECSET;
	MAP_RECSET			m_mapRecset;
	LOCK*				m_lock;
	MYSQL*				m_handle;
};

class CMemDb : public I_MemDb
{
public:
	virtual void		Release();
	virtual IRecordset*	GetRecordset(int id, int type);
public:
	IDatabase*			m_pDb;
	I_MDatabase*		m_pServer;
};

I_MemDb*	CreateMemDb		(I_MDatabase* pServer, IDatabase* pDb);

#endif
