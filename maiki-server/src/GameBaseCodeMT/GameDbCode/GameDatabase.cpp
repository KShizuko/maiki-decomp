#include <map>
#include <vector>
#include <windows.h>
#include <stdio.h>
#include <time.h>
#include "common.h"
#include "BaseFunc.h"
#include "logfile.h"
#include "Analyst.h"
#include "DbCommon/DbCommon.h"
#include "Svar.h"
#include "DbFieldDef.h"
#include "DbRecord.h"
#include "GameRecord.h"
#include "GameDatabase.h"
#include "MkCountField.h"

extern	long	s_nDatabaseTimeSum;
#define	LOCKADD_TIMESUM		::InterlockedExchangeAdd(&s_nDatabaseTimeSum, clock() - tStart)

static	int		g_nMyDBError;

extern	char*	GetServerSetting();
const	int		SETTING_DBSERVER	= 0x44;
const	int		SETTING_DBUSER		= 0x54;
const	int		SETTING_DBPASSWORD	= 0x74;
const	int		SETTING_DBNAME		= 0x94;
const	int		SETTING_MAXPLAYER	= 0xA4;

DWORD	g_dwServerID	= 1;
DWORD	g_dwMaxPlayer	= 800;

static bool	ScanTables	(MYSQL* hdbc);

bool CGameDatabase::Open(IMessagePort* pPort, const char* szHost, const char* szUser, const char* szPasswd, const char* szDB,
							unsigned int uiPort, const char* szSocket, unsigned int uiFlag)
{
	if (m_bIsOpen)
	{	g_nMyDBError = 1000;
		return false;
	}

	m_hdbc = mysql_init(NULL);
	if (m_hdbc == NULL)
	{	g_nMyDBError = 1001;
		return false;
	}

	if (szDB != NULL)
	{
		strncpy(m_szDBName, szDB, sizeof(m_szDBName));
		m_szDBName[sizeof(m_szDBName)-1]	= 0;
	}

	mysql_options(m_hdbc, MYSQL_SET_CHARSET_NAME, "latin1");	my_bool bReconnect = 1;	mysql_options(m_hdbc, MYSQL_OPT_RECONNECT, &bReconnect);	mysql_options(m_hdbc, MYSQL_INIT_COMMAND, "SET SESSION sql_mode=''");
	if ( mysql_real_connect(m_hdbc, szHost, szUser, szPasswd,
			szDB, uiPort, szSocket , uiFlag) == NULL )
	{	g_nMyDBError = 1002;
		return false;
	}
	m_pMsgPort	= pPort;
	m_bIsOpen	= true;
	ScanTables(m_hdbc);
	return true;
}

static bool ScanTables(MYSQL* hdbc)
{
	static int	s_bScan	= 0;
	if(s_bScan)
		return true;

	char	szSQL[1024] = "show tables";
	s_bScan	= 1;
	if(mysql_query(hdbc, szSQL) != 0)
		return false;
	MYSQL_RES* res = mysql_store_result(hdbc);
	if(!res)
		return false;

	int nFields = mysql_num_fields(res);
	mysql_fetch_field(res);
	if((int)mysql_num_rows(res) > 0)
	{
		mysql_data_seek(res, 0);
		MYSQL_ROW row = mysql_fetch_row(res);
		while(row)
		{
			const char* pszTable = Svar_GetString(row[0]);
			sprintf(szSQL, "SELECT * FROM %s LIMIT 1", pszTable);
			if(mysql_query(hdbc, szSQL) != 0)
				return false;
			MYSQL_RES* resTable = mysql_store_result(hdbc);
			if(!resTable)
				LOGERROR("select %s failed.", pszTable);
			else
			{
				int nTableFields = mysql_num_fields(resTable);
				MYSQL_FIELD* pField = mysql_fetch_field(resTable);
				if(nFields > 0 && pField)
				{
					DbFieldDef* def = CreateFieldDef(pszTable, pField, nTableFields);
					if(def)
						AddFieldDef(pszTable, def);
				}
				mysql_free_result(resTable);
			}
			row = mysql_fetch_row(res);
		}
	}
	mysql_free_result(res);
	return true;
}

void CGameDatabase::Destroy()
{
	if ( m_hdbc != NULL )
		mysql_close( m_hdbc );
	m_hdbc		= NULL;
	m_bIsOpen	= false;

	DumpStatis();
	std::vector<DbStatis*>	setStatis;
	for(MAP_STATIS::iterator it = m_mapStatis.begin(); it != m_mapStatis.end(); it++)
	{
		if(it->second)
			setStatis.push_back(it->second);
	}
	for(int i = setStatis.size()-1; i >= 0; i--)
		delete setStatis[i];
}

bool CGameDatabase::CheckSQL(const char* pszSQL)
{
	if (!pszSQL)
		return false;

	if (strstr(pszSQL, "UPDATE"))
	{
		if (!strstr(pszSQL, "WHERE") || !strstr(pszSQL, "LIMIT"))
		{
			::LogSave("Invalid update SQL [%s], since not found WHERE or LIMIT.", pszSQL);
			return false;
		}
	}

	if (strstr(pszSQL, "DELETE"))
	{
		if (!strstr(pszSQL, "WHERE"))
		{
			::LogSave("Invalid SQL delete [%s].", pszSQL);
			return false;
		}
	}

	return true;
}

bool CGameDatabase::ExecuteSQL(char* szSQL, bool bFlag)
{
	if(bFlag && m_pMsgPort)
	{
		char	buf[4096];
		memset(buf, 0, sizeof(buf));
		*(int*)buf	= strlen(szSQL) + 1;
		SafeCopy(buf + sizeof(int), szSQL, sizeof(buf));
		return m_pMsgPort->Send(1, 0xC418, (VAR_TYPE)(*(int*)buf + sizeof(int)), buf);
	}
	return ExecuteSQLDirect(szSQL);
}
#ifndef	MK_NPCSERVER
bool CGameDatabase::ExecuteSQLDirect(const char* szSQL)
{
	if (!CGameDatabase::CheckSQL(szSQL))
		return false;

	if (m_hdbc == NULL)
	{
		g_nMyDBError = 1003;
		return false;
	}

	try {
		time_t	tStart = clock();
		CAnalystTimer	timer(ANALYST_DB_EXECUTE);
		CTimeCostChk chk(szSQL, 500);

		if (mysql_query(m_hdbc, szSQL) != NULL)
		{
			LOCKADD_TIMESUM;
			g_nMyDBError = 1004;

			::MsgLogSave("gmlog/DbError", "%s", szSQL);
			return false;
		}
		LOCKADD_TIMESUM;
		return true;
	}
	catch (...)
	{
		::LogSave("MyDataBase Exe Sql error: %s", szSQL);
		return false;
	}
}
#endif
int	CGameDatabase::CountRecord (const char* szSQL)
{
	if (!szSQL)
		return -1;

	if (NULL == strstr(szSQL, "SELECT"))
	{
		::LogSave("Error: invalid count record Sql: %s", szSQL);
		return -1;
	}

	if (m_hdbc == NULL)
	{
		g_nMyDBError = 1003;
		return -1;
	}

	CTimeCostChk chk("CMyDatabase::CountRecord", 500);

	if (mysql_query(m_hdbc, szSQL) != NULL)
	{
		g_nMyDBError = 1004;

		::MsgLogSave("gmlog/DbError", "%s", szSQL);
		return -1;
	}

	MYSQL_RES* res = mysql_store_result(m_hdbc);
	if (res == NULL)
		return -1;
	else
	{
		int rval = (int)mysql_num_rows(res);
		mysql_free_result(res);
		return rval;
	}
}

int CGameDatabase::GetInsertId()
{
	if (m_hdbc)
		return (int)mysql_insert_id(m_hdbc);
	else
		return 0;
}
#ifndef	MK_NPCSERVER
IRecordset* CGameDatabase::CreateNewRecordset(LPCTSTR szSQL, bool bNoEmpty )
{
	CAnalystTimer	timer(ANALYST_SQL_SELECT);
	char	szTable[128];
	if(!GetTableName(szSQL, szTable, sizeof(szTable)))
		return NULL;
	LOGDUMP("execute[%s].\n", szSQL);

	if(mysql_query(m_hdbc, szSQL) != 0)
	{
		g_nMyDBError = 1004;
		::MsgLogSave("gmlog/DbError", "%s", szSQL);
		return NULL;
	}
	MYSQL_RES* res = mysql_store_result(m_hdbc);
	if(!res)
	{
		g_nMyDBError = 1005;
		return NULL;
	}

	DbStatis* pStatis = QueryStatis(szTable);
	if(pStatis)
		pStatis->dwSelect++;

	CGameRecordset* pRes = NULL;
	std::vector<IRecord*>	setRec;
	int			nFields	= mysql_num_fields(res);
	int			nRows	= (int)mysql_num_rows(res);
	MYSQL_FIELD* pField	= mysql_fetch_field(res);	MkCountFieldsAsLong(pField, nFields, szSQL);
	DbFieldDef*	pDef	= NULL;
	char	szSQLBuf[1024];
	SafeCopy(szSQLBuf, szSQL, 2048);
	if(IsSelectAll(szSQLBuf))
		pDef	= FindFieldDef(szTable);

	if(nRows > 0 && pField)
	{
		mysql_data_seek(res, 0);
		MYSQL_ROW row = mysql_fetch_row(res);
		while(row)
		{
			DbRecord* pRec = CreateRecord(szTable, row, pField, nFields, pDef);
			IF_OK(pRec)
			{
				IRecord* pRecord = CGameRecord::CreateNew(pRec, this);
				IF_OK(pRecord)
					setRec.push_back(pRecord);
			}
			row = mysql_fetch_row(res);
		}
	}
	else if(!bNoEmpty)
	{
		MYSQL_RES* resField = mysql_list_fields(m_hdbc, szTable, NULL);
		if(resField)
		{
			MYSQL_FIELD* pListField = mysql_fetch_field(resField);
			if(pListField)
			{
				DbRecord* pRec = CreateEmptyRecord(szTable, pListField, nFields, pDef);
				IF_OK(pRec)
				{
					IRecord* pRecord = CGameRecord::CreateNew(pRec, this);
					IF_OK(pRecord)
						setRec.push_back(pRecord);
				}
			}
			mysql_free_result(resField);
		}
	}
	mysql_free_result(res);

	if(setRec.size())
	{
		pRes	= new CGameRecordset(this);
		IF_OK(pRes)
		{
			IF_NOT(pRes->Create(setRec))
			{
				pRes->Release();
				pRes	= NULL;
			}
		}
	}
	return pRes;
}
#endif
DbStatis* CGameDatabase::QueryStatis(LPCTSTR table)
{
	CHECKF(table);
	MAP_STATIS::iterator it = m_mapStatis.find(table);
	if(it != m_mapStatis.end())
		return it->second;

	DbStatis* pStatis = new DbStatis;
	CHECKF(pStatis);
	memset(pStatis, 0, sizeof(DbStatis));
	SafeCopy(pStatis->szTable, table, sizeof(pStatis->szTable));
	m_mapStatis.insert(MAP_STATIS::value_type(pStatis->szTable, pStatis));
	return pStatis;
}

static const char*	s_pszDbAnalyst	= "syslog/DbAnalyst";

void CGameDatabase::DumpStatis()
{
	char	szBuf[1024];
	sprintf(szBuf, "\nstart ==========================\n");
	log_Save(s_pszDbAnalyst, szBuf);
	for(MAP_STATIS::iterator it = m_mapStatis.begin(); it != m_mapStatis.end(); it++)
	{
		DbStatis* pStatis = it->second;
		if(pStatis)
		{
			sprintf(szBuf, "[%s] select:%u update:%u delete:%u insert:%u\n", pStatis->szTable,
						pStatis->dwSelect, pStatis->dwUpdate, pStatis->dwDelete, pStatis->dwInsert);
			log_Save(s_pszDbAnalyst, szBuf);
		}
	}
}

static DB_INFO	s_infoDb;
#ifndef	MK_NPCSERVER
DB_INFO* GetDbInfo()
{
	if(s_infoDb.bInit)
		return &s_infoDb;

	SafeCopy(s_infoDb.szServer,		GetServerSetting() + SETTING_DBSERVER,		sizeof(s_infoDb.szServer));
	SafeCopy(s_infoDb.szUser,		GetServerSetting() + SETTING_DBUSER,		sizeof(s_infoDb.szUser));
	SafeCopy(s_infoDb.szPassword,	GetServerSetting() + SETTING_DBPASSWORD,	sizeof(s_infoDb.szPassword));
	SafeCopy(s_infoDb.szDB,			GetServerSetting() + SETTING_DBNAME,		sizeof(s_infoDb.szDB));

	time_t	tNow;
	time(&tNow);
	tm*		pTm = localtime(&tNow);
	DWORD	dwMaxPlayer = ((DWORD*)(GetServerSetting() + SETTING_MAXPLAYER))[pTm->tm_wday % 7];
	s_infoDb.bInit	= true;
	g_dwMaxPlayer	= dwMaxPlayer;
	return &s_infoDb;
}
#endif
void ReadGameServerCfg(DWORD* pdwMaxPlayer, DWORD* pdwServerID, char* pszDbInfo)
{
	if(!pdwMaxPlayer && !pdwServerID && !pszDbInfo)
		return;
	FILE* fp	=fopen("gameserver.cfg", "r");
	if(!fp)
		return;

	DWORD	setMaxPlayer[7];
	DWORD	dwServerID;
	if(fscanf(fp, "%u %u %u %u %u %u %u %u ", &setMaxPlayer[1], &setMaxPlayer[2], &setMaxPlayer[3], &setMaxPlayer[4],
				&setMaxPlayer[5], &setMaxPlayer[6], &setMaxPlayer[0], &dwServerID) < 8)
	{
		::DataLogSave("gameserver.cfg: too few settings!");
		return;
	}
	if(pdwMaxPlayer)
	{
		time_t	tNow;
		time(&tNow);
		tm*		pTm = localtime(&tNow);
		*pdwMaxPlayer	= setMaxPlayer[pTm->tm_wday % 7];
	}
	if(pdwServerID)
		*pdwServerID	= dwServerID;
	if(pszDbInfo)
	{
		if(fscanf(fp, "%s %s %s %s\n", pszDbInfo, pszDbInfo + 0x20, pszDbInfo + 0x40, pszDbInfo + 0x60) < 4)
		{
			::DataLogSave("gameserver.cfg: too few settings!");
			return;
		}
	}
	fclose(fp);
}

IDatabase* CreateDatabase(const char* pszDBServer, const char* pszDBUser, const char* pszPassword, const char* pszDBName,
							IMessagePort* pMsgPort)
{
	CHECKF(pszDBServer && pszDBUser && pszPassword && pszDBName);
	CHECKF(pszDBServer[0] && pszDBUser[0] && pszPassword[0] && pszDBName[0]);

	CGameDatabase* pDb = CGameDatabase::CreateNew();
	if(!pDb)
		return NULL;

	if(pDb->Open(pMsgPort, pszDBServer, pszDBUser, pszPassword, pszDBName, MYSQL_PORT, NULL, 0))
		return pDb;

	::MessageBox(NULL, "The database object could not be opened.", "Error",MB_OK|MB_ICONERROR);
	delete pDb;
	return NULL;
}

#ifdef	MK_NPCSERVER
#include "IniFile.h"

bool CGameDatabase::SendMsg(const void* buf, int nVarType)
{
	CHECKF(m_pMsgPort);
	return m_pMsgPort->Send(2, 0x7540, (VAR_TYPE)nVarType, buf);
}

bool CGameDatabase::ExecuteSQLDirect(const char* szSQL)
{
	if (!CGameDatabase::CheckSQL(szSQL))
		return false;

	if (m_hdbc == NULL)
	{
		g_nMyDBError = 1003;
		return false;
	}

	try {
		time_t	tStart = clock();
		CTimeCostChk chk(szSQL, 500);

		if (mysql_query(m_hdbc, szSQL) != NULL)
		{
			LOCKADD_TIMESUM;
			g_nMyDBError = 1004;

			::MsgLogSave("gmlog/DbError", "%s: %s", mysql_error(m_hdbc), szSQL);
			return false;
		}
		LOCKADD_TIMESUM;
		return true;
	}
	catch (...)
	{
		::LogSave("MyDataBase Exe Sql error: %s", szSQL);
		return false;
	}
}

IRecordset* CGameDatabase::CreateNewRecordset(LPCTSTR szSQL, bool bNoEmpty )
{
	char	szTable[128];
	if(!GetTableName(szSQL, szTable, sizeof(szTable)))
		return NULL;

	if(mysql_query(m_hdbc, szSQL) != 0)
	{
		g_nMyDBError = 1004;
		::MsgLogSave("gmlog/DbError", "%s", szSQL);
		return NULL;
	}
	MYSQL_RES* res = mysql_store_result(m_hdbc);
	if(!res)
	{
		g_nMyDBError = 1005;
		return NULL;
	}

	DbStatis* pStatis = QueryStatis(szTable);
	if(pStatis)
		pStatis->dwSelect++;

	CGameRecordset* pRes = NULL;
	std::vector<IRecord*>	setRec;
	int			nFields	= mysql_num_fields(res);
	int			nRows	= (int)mysql_num_rows(res);
	MYSQL_FIELD* pField	= mysql_fetch_field(res);	MkCountFieldsAsLong(pField, nFields, szSQL);
	DbFieldDef*	pDef	= NULL;
	char	szSQLBuf[1024];
	SafeCopy(szSQLBuf, szSQL, 2048);
	if(IsSelectAll(szSQLBuf))
		pDef	= FindFieldDef(szTable);

	if(nRows > 0)
	{
		mysql_data_seek(res, 0);
		MYSQL_ROW row = mysql_fetch_row(res);
		while(row)
		{
			if(pField)
			{
				DbRecord* pRec = CreateRecord(szTable, row, pField, nFields, pDef);
				IF_OK(pRec)
				{
					IRecord* pRecord = CGameRecord::CreateNew(pRec, this);
					IF_OK(pRecord)
						setRec.push_back(pRecord);
				}
			}
			row = mysql_fetch_row(res);
		}
	}
	else if(!bNoEmpty)
	{
		MYSQL_RES* resField = mysql_list_fields(m_hdbc, szTable, NULL);
		if(resField)
		{
			MYSQL_FIELD* pListField = mysql_fetch_field(resField);
			if(pListField)
			{
				DbRecord* pRec = CreateEmptyRecord(szTable, pListField, nFields, pDef);
				IF_OK(pRec)
				{
					IRecord* pRecord = CGameRecord::CreateNew(pRec, this);
					IF_OK(pRecord)
						setRec.push_back(pRecord);
				}
			}
			mysql_free_result(resField);
		}
	}
	mysql_free_result(res);

	if(setRec.size())
	{
		pRes	= new CGameRecordset(this);
		IF_OK(pRes)
		{
			if(!pRes->Create(setRec))
			{
				pRes->Release();
				pRes	= NULL;
			}
		}
	}
	return pRes;
}

DB_INFO* GetDbInfo()
{
	if(s_infoDb.bInit)
		return &s_infoDb;

	CIniFile	ini("shell.ini", "Database");
	ini.GetString(s_infoDb.szServer,	"DB_IP",	32);
	ini.GetString(s_infoDb.szUser,		"DB_USER",	32);
	ini.GetString(s_infoDb.szPassword,	"DB_PW",	32);
	ini.GetString(s_infoDb.szDB,		"DB_DB",	32);
	ReadGameServerCfg(&g_dwMaxPlayer, &g_dwServerID, (char*)&s_infoDb);
	s_infoDb.bInit	= true;
	return &s_infoDb;
}
#endif
