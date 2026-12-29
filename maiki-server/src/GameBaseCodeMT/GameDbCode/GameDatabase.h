#ifndef	GAMEDATABASE_H
#define	GAMEDATABASE_H

#include <map>
#include <string.h>
#include "mysql.h"
#include "I_mydb.h"
#include "I_MessagePort.h"

struct DB_INFO
{
	DB_INFO()		{ bInit = false; }
	char	szServer[32];
	char	szUser[32];
	char	szPassword[32];
	char	szDB[32];
	bool	bInit;
};

class CGameDatabase : public IDatabase
{
public:
	static CGameDatabase*	CreateNew()		{ return new CGameDatabase; }
	bool	Open(IMessagePort* pPort, const char* szHost, const char* szUser, const char* szPasswd, const char* szDB,
					unsigned int uiPort = MYSQL_PORT, const char* szSocket = NULL, unsigned int uiFlag = 0);
public:
	virtual IRecordset*	CreateNewRecordset(LPCTSTR szSQL, bool bNoEmpty = true);
	virtual	void		Release()			{ delete this; }
	virtual bool		ExecuteSQL	(char* szSQL, bool bFlag = false);
	virtual int			GetInsertId	();
	virtual int			CountRecord	(const char* szSQL);
	virtual DbStatis*	QueryStatis	(LPCTSTR szTable);
	virtual void		DumpStatis	();
#ifdef	MK_NPCSERVER
	virtual bool		SendMsg		(const void* buf, int nVarType);
#endif
public:
	CGameDatabase()			{ m_hdbc = NULL; m_bIsOpen = false; m_pMsgPort = NULL; m_szDBName[0] = 0; }
	virtual ~CGameDatabase()	{ Destroy(); }
protected:
	virtual void		Destroy		();
	bool				ExecuteSQLDirect(const char* szSQL);
	static bool			CheckSQL	(const char* pszSQL);

protected:
	struct STATIS_LESS
	{
		bool operator()(const char* a, const char* b) const		{ return strcmp(a, b) < 0; }
	};
	typedef std::map<const char*, DbStatis*, STATIS_LESS>	MAP_STATIS;
	MAP_STATIS		m_mapStatis;
	MYSQL*			m_hdbc;
	bool			m_bIsOpen;
	char			m_szDBName[32];
	IMessagePort*	m_pMsgPort;
};

IDatabase*	CreateDatabase		(const char* pszDBServer, const char* pszDBUser, const char* pszPassword, const char* pszDBName,
								 IMessagePort* pMsgPort);
DB_INFO*	GetDbInfo			();
void		ReadGameServerCfg	(DWORD* pdwMaxPlayer, DWORD* pdwServerID, char* pszDbInfo);

extern DWORD	g_dwServerID;
extern DWORD	g_dwMaxPlayer;

#endif
