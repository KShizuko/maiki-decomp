#include <map>
#include <vector>
#include <windows.h>
#include "common.h"
#include "BaseFunc.h"
#include "logfile.h"
#include "DbCommon/DbCommon.h"
#include "GameDbCode/DbFieldDef.h"
#include "GameDbCode/DbRecord.h"
#include "GameDbCode/GameRecord.h"
#include "MD_Lock.h"
#include "MD_Table.h"
#include "MD_Server.h"
#include "GameDbCode/MkCountField.h"

bool CMD_Server::Open(const char* szHost, const char* szUser, const char* szPasswd, const char* szDB)
{
	CHECKF(!m_handle);
	m_handle	= mysql_init(NULL);
	if(!m_handle)
		return false;
	mysql_options(m_handle, MYSQL_SET_CHARSET_NAME, "latin1");	my_bool bReconnect = 1;	mysql_options(m_handle, MYSQL_OPT_RECONNECT, &bReconnect);	mysql_options(m_handle, MYSQL_INIT_COMMAND, "SET SESSION sql_mode=''");
	if(!mysql_real_connect(m_handle, szHost, szUser, szPasswd, szDB, MYSQL_PORT, NULL, 0))
		return false;

	m_lock	= LockCreate();
	CHECKF(m_lock);
	return true;
}

void CMD_Server::Close()
{
	if(m_handle)
		{ mysql_close(m_handle); m_handle = NULL; }
	if(m_lock)
		{ LockDestroy(m_lock); m_lock = NULL; }
}
CMD_Server* CMD_Server::Instance()
{
	static CMD_Server*	s_pInstance = NULL;
	if(s_pInstance)
		return s_pInstance;
	static CMD_Server	s_server;
	s_pInstance	= &s_server;
	return s_pInstance;
}
CMD_Server::~CMD_Server()		{ Close(); }
I_MemDb* CreateMemDb(I_MDatabase* pServer, IDatabase* pDb)
{
	CMemDb* p = new CMemDb;
	if(!p)
		return NULL;
	p->m_pDb		= pDb;
	p->m_pServer	= pServer;
	return p;
}
void CMemDb::Release()								{ delete this; }
IRecordset* CMemDb::GetRecordset(int id, int type)	{ return m_pServer->GetRecordset(id, type, m_pDb); }

bool CMD_Server::Load(int id, int type, const char* szSQL, bool bNoEmpty)
{
	CHECKF(m_handle);
	LOGDUMP("Server Load:%s.\n", szSQL);
	char	szTable[128];
	if(!GetTableName(szSQL, szTable, sizeof(szTable)))
		return false;

	CLockGuard	guard(m_lock);
	if(mysql_query(m_handle, szSQL))
	{
		::MsgLogSave("gmlog/DbError", "%s", szSQL);
		return false;
	}
	MYSQL_RES* res = mysql_store_result(m_handle);
	if(!res)
		return false;

	int				nf		= mysql_num_fields(res);
	int				num		= (int)mysql_num_rows(res);
	MYSQL_FIELD*	fields	= mysql_fetch_field(res);	MkCountFieldsAsLong(fields, nf, szSQL);
	char	szSQLBuf[2048];
	SafeCopy(szSQLBuf, szSQL, sizeof(szSQLBuf));
	DbFieldDef* def = NULL;
	if(IsSelectAll(szSQLBuf))
		def	= FindFieldDef(szTable);

	RECSET* recset = NULL;
	int recIndex = 0;
	MYSQL_ROW row;
	if(num > 0 && fields)
	{
		recset	= RECSET_Create(num);
		IF_OK(recset)
		{	mysql_data_seek(res, 0);
			while((row = mysql_fetch_row(res)) != NULL)
			{	DbRecord* rec = CreateRecord(szTable, row, fields, nf, def);
				IF_OK(rec && recIndex < recset->numRecs)
					recset->recs[recIndex++]	= rec;
			}
		}
	}
	else if(!bNoEmpty)
	{
		recset	= RECSET_Create(1);
		IF_OK(recset)
		{	MYSQL_RES* resField = mysql_list_fields(m_handle, szTable, NULL);
			if(resField)
			{	MYSQL_FIELD* pField = mysql_fetch_field(resField);
				if(pField)
				{	DbRecord* rec = CreateEmptyRecord(szTable, pField, nf, def);
					IF_OK(rec)
						recset->recs[0]	= rec;
				}
				mysql_free_result(resField);
			}
		}
	}
	mysql_free_result(res);

	Erase(id, type);
	if(recset)
		m_mapRecset.insert(MAP_RECSET::value_type(MAP_RECSET::key_type(id, type), recset));
	return recset != NULL;
}

IRecordset* CMD_Server::GetRecordset(int id, int type, IDatabase* pConnect)
{
	CHECKF(pConnect);
	CLockGuard	guard(m_lock);
	MAP_RECSET::iterator it = m_mapRecset.find(MAP_RECSET::key_type(id, type));
	if(it == m_mapRecset.end())
		return NULL;
	RECSET* recset = it->second;
	if(!recset || recset->numRecs == 0)
		return NULL;

	std::vector<IRecord*>	setRec;
	for(int i = 0; i < recset->numRecs; i++)
	{
		IRecord* pRec = CGameRecord::CreateNew(CloneRecord(recset->recs[i], -1), pConnect);
		IF_OK(pRec)
			setRec.push_back(pRec);
	}
	CGameRecordset* pSet = new CGameRecordset(pConnect);
	if(pSet)
	{
		if(!pSet->Create(setRec))
		{
			pSet->Release();
			pSet	= NULL;
		}
	}
	return pSet;
}

void CMD_Server::Free(int id, int type)
{
	CLockGuard	guard(m_lock);
	Erase(id, type);
}

void CMD_Server::Erase(int id, int type)
{
	MAP_RECSET::iterator it = m_mapRecset.find(MAP_RECSET::key_type(id, type));
	if(it != m_mapRecset.end())
	{
		if(it->second)
			RECSET_Free(it->second);
		m_mapRecset.erase(it);
	}
}

void CMD_Server::Free(int id)
{
	CLockGuard	guard(m_lock);
	for(MAP_RECSET::iterator it = m_mapRecset.begin(); it != m_mapRecset.end(); )
	{
		if(it->first.first == id)
		{
			if(it->second)
				RECSET_Free(it->second);
			m_mapRecset.erase(it++);
		}
		else
			it++;
	}
}
