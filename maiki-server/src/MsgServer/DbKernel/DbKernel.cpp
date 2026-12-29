#include <stdio.h>
#include "DbKernel.h"
#include "I_MessagePort.h"
#include "protocol.h"
#include "logfile.h"
#include "BaseFunc.h"
#include "AutoPtr.h"
#include "I_mydb.h"
#include "GameDbCode/GameDatabase.h"
#include "MemDb/MD_Server.h"

static void	LoadUserInfo(IDatabase* pDb, OBJID idUser, OBJID idAccount, USERINFO* pInfo);

bool CDBKernel::Create(IMessagePort* pPort)
{
	m_nTimeoutRelease	= 0;
	m_pMsgPort			= pPort;
	m_idProcess			= m_pMsgPort->GetID();
	m_pMsgPort->Open();

	ASSERT(m_idProcess == MSGPORT_DB);

	DB_INFO*	pInfo	= GetDbInfo();
	m_pDb	= CreateDatabase(pInfo->szServer, pInfo->szUser, pInfo->szPassword, pInfo->szDB, NULL);
	if(!m_pDb)
	{
		LOGERROR("Database connection failed!");
		return false;
	}

	if(!CMD_Server::Instance()->Open(pInfo->szServer, pInfo->szUser, pInfo->szPassword, pInfo->szDB))
	{
		LOGERROR("MDServer: database connection failed!");
		return false;
	}

	return true;
}

bool CDBKernel::Release()
{
	LOGMSG("DbKernel release %d timeout user recordset.", m_nTimeoutRelease);

	SAFE_RELEASE (m_pDb);
	CMD_Server::Instance()->Close();

	delete this;
	return true;
}

bool CDBKernel::ProcessMsg(OBJID idPacket, void* buf, int nType, int nFrom)
{
	switch(idPacket)
	{
	case	DB_EXECUTESQL:
		{
			char	szSQL[4096] = "";
			int		nSqlLen = *(int*)buf;
			CHECKF(nSqlLen < 4096);
			SafeCopy(szSQL, (char*)buf + sizeof(int), nSqlLen);
			m_pDb->ExecuteSQL(szSQL, false);
			LOGDUMP("Execute [%s].\n", szSQL);
		}
		break;
	case	DB_USERCREATED:
		{
			DEBUG_TRY
			OBJID	idUser	= *(OBJID*)buf;
			USERINFO* pInfo = FindInfo(idUser);
			if(pInfo)
			{
				ReleaseInfo(pInfo);
				EraseInfo(idUser);
				delete pInfo;
			}
			DEBUG_CATCH("DB user create ok.")
		}
		break;
	case	DB_LOGINUSER:
		{
			DEBUG_TRY
			OnUserLogin(buf);
			DEBUG_CATCH("DB user login.")
		}
		break;
	default:
		ASSERT(!"CDBKernel::ProcessMsg()");
	}

	return true;
}

bool CDBKernel::OnTimer(time_t tCurr)
{
	DEBUG_TRY
	DWORD	dwNow	= TimeGet(TIME_SECOND);
	for(INFO_SET::iterator it = m_setInfo.begin(); it != m_setInfo.end(); )
	{
		USERINFO*	pInfo	= it->second;
		if(pInfo && dwNow - pInfo->tCreate > 600)
		{
			ReleaseInfo(pInfo);
			m_setInfo.erase(it++);
			delete pInfo;
			m_nTimeoutRelease++;
		}
		else
			++it;
	}

	if(m_setInfo.size() > 300)
		LOGERROR("CDBKernel::timeout userinfo > 300 items.");
	DEBUG_CATCH("CDBKernel::OnTimer freerecordset.")

	return true;
}

static void LoadUserInfo(IDatabase* pDb, OBJID idUser, OBJID idAccount, USERINFO* pInfo)
{
	char	szSQL[1024];

	sprintf(szSQL, "SELECT * FROM cq_user WHERE id=%u", idUser);
	CMD_Server::Instance()->Load(idUser, 0, szSQL, true);
	CAutoPtr<IRecordset>	pUser(CMD_Server::Instance()->GetRecordset(idUser, 0, pDb));
	if(pUser)
	{
		int		idPassword	= pUser->LoadInt("password_id");
		if(idPassword)
		{
			sprintf(szSQL, "SELECT * FROM cq_password WHERE id=%u LIMIT 1", idPassword);
			CMD_Server::Instance()->Load(idUser, 22, szSQL, true);
		}
		else
		{
			sprintf(szSQL, "SELECT ref_id FROM %s WHERE account_id=%u && type=729052 ORDER BY id LIMIT 1", "cq_card3", idAccount);
			CMD_Server::Instance()->Load(idUser, 23, szSQL, true);
			CAutoPtr<IRecordset>	pCard(CMD_Server::Instance()->GetRecordset(idUser, 23, pDb));
			if(pCard)
			{
				sprintf(szSQL, "SELECT * FROM cq_password WHERE id=%u LIMIT 1", pCard->GetInt(0));
				CMD_Server::Instance()->Load(idUser, 22, szSQL, true);
			}
		}
	}

	sprintf(szSQL, "SELECT * FROM %s WHERE user_id=%u LIMIT 1", _TBL_ANNOUNCE, idUser);
	CMD_Server::Instance()->Load(idUser, 1, szSQL, true);
	sprintf(szSQL, "SELECT * FROM %s WHERE userid=%u LIMIT %d", _TBL_FRIEND, idUser, 100);
	CMD_Server::Instance()->Load(idUser, 2, szSQL, true);
	sprintf(szSQL, "SELECT * FROM %s WHERE user_id=%u LIMIT %d", "cq_addresslist", idUser, 100);
	CMD_Server::Instance()->Load(idUser, 25, szSQL, true);
	sprintf(szSQL, "SELECT * FROM %s WHERE user_id=%u LIMIT 1", _TBL_TUTOR, idUser);
	CMD_Server::Instance()->Load(idUser, 3, szSQL, true);
	sprintf(szSQL, "SELECT * FROM %s WHERE tutor_id=%u LIMIT %d", _TBL_TUTOR, idUser, 15);
	CMD_Server::Instance()->Load(idUser, 4, szSQL, true);
	sprintf(szSQL, "SELECT * FROM %s WHERE userid=%d ORDER BY time", _TBL_ENEMY, idUser);
	CMD_Server::Instance()->Load(idUser, 5, szSQL, true);
	sprintf(szSQL, "SELECT * FROM %s WHERE owner_id=%u && position>=%u && position<%u", _TBL_ITEM, idUser, 50, 52);
	CMD_Server::Instance()->Load(idUser, 6, szSQL, true);
	sprintf(szSQL, "SELECT * FROM %s WHERE owner_id=%u && position >= %u && position<%u LIMIT %d", _TBL_ITEM, idUser, 1, 13, 12);
	CMD_Server::Instance()->Load(idUser, 7, szSQL, true);

	sprintf(szSQL, "SELECT * FROM %s WHERE owner_id=%u && position>=%u && position<=%u", _TBL_EUDEMON, idUser, 52, 53);
	CMD_Server::Instance()->Load(idUser, 10, szSQL, true);
	CAutoPtr<IRecordset>	pEudemon(CMD_Server::Instance()->GetRecordset(idUser, 10, pDb));
	if(pEudemon)
	{
		int		nAmount	= pEudemon->RecordCount();
		for(int i = 0; i < nAmount; i++)
		{
			OBJID	idEudemon	= pEudemon->GetInt(0);
			sprintf(szSQL, "SELECT * FROM %s WHERE ownerid=%u && unlearn=0", _TBL_MAGIC, idEudemon);
			if(CMD_Server::Instance()->Load(idEudemon, 1000, szSQL, true) && pInfo)
				pInfo->setKey.push_back(idEudemon);
			pEudemon->MoveNext();
		}
	}

	sprintf(szSQL, "SELECT * FROM %s WHERE owner_id=%u && position=%d && player_id=%u  LIMIT %d", _TBL_EUDEMON, idUser, 209, idUser, 10);
	CMD_Server::Instance()->Load(idUser, 11, szSQL, true);
	sprintf(szSQL, "SELECT * FROM %s WHERE player_id=%u && position=%d  LIMIT %d", _TBL_EUDEMON, idUser, 215, 50);
	CMD_Server::Instance()->Load(idUser, 24, szSQL, true);
	sprintf(szSQL, "SELECT * FROM %s WHERE owner_id=%u && position=%d && player_id=%u  LIMIT %d", _TBL_ITEM, 1005, 201, idUser, 100);
	CMD_Server::Instance()->Load(idUser, 19, szSQL, true);
	sprintf(szSQL, "SELECT * FROM %s WHERE owner_id=%u && unlearn=0", _TBL_WEAPONSKILL, idUser);
	CMD_Server::Instance()->Load(idUser, 12, szSQL, true);
	sprintf(szSQL, "SELECT * FROM %s WHERE ownerid=%u && unlearn=0", _TBL_MAGIC, idUser);
	CMD_Server::Instance()->Load(idUser, 13, szSQL, true);
	sprintf(szSQL, "SELECT * FROM %s WHERE owner_id=%u", "cq_skill", idUser);
	CMD_Server::Instance()->Load(idUser, 14, szSQL, true);
	sprintf(szSQL, "SELECT * FROM %s WHERE id_account=%u && flag=0", _TBL_BONUS, idAccount);
	CMD_Server::Instance()->Load(idUser, 15, szSQL, true);
	sprintf(szSQL, "SELECT * FROM %s WHERE tutor_id=%u LIMIT 1", _TBL_TUTOREXP, idUser);
	CMD_Server::Instance()->Load(idUser, 16, szSQL, true);
	sprintf(szSQL, "SELECT * FROM %s WHERE user_id=%u AND finish_time>%u", "cq_special_status", idUser, TimeGet(TIME_SECOND));
	CMD_Server::Instance()->Load(idUser, 17, szSQL, true);
	sprintf(szSQL, "SELECT * FROM %s WHERE player_id=%u ORDER BY event_type", "cq_statistic", idUser);
	CMD_Server::Instance()->Load(idUser, 18, szSQL, true);
	sprintf(szSQL, "SELECT * FROM %s WHERE userid=%d ORDER BY userid, taskid", _TBL_TASKDETAIL, idUser);
	CMD_Server::Instance()->Load(idUser, 20, szSQL, true);
	sprintf(szSQL, "SELECT * FROM %s WHERE id=%d LIMIT 1", _TBL_SYNATTR, idUser);
	CMD_Server::Instance()->Load(idUser, 21, szSQL, true);
	sprintf(szSQL, "SELECT * FROM %s WHERE account_id=%u && type >0", _TBL_USER, idAccount);
	CMD_Server::Instance()->Load(idUser, 27, szSQL, true);
	sprintf(szSQL, "SELECT * FROM %s WHERE account_id=%u && type =0 LIMIT 1", _TBL_USER, idAccount);
	CMD_Server::Instance()->Load(idUser, 26, szSQL, true);
}

bool CDBKernel::OnUserLogin(const void* pMsg)
{
	const ST_DB_LOGINUSER*	pLogin	= (const ST_DB_LOGINUSER*)pMsg;
	OBJID	idUser		= pLogin->idUser;
	OBJID	idAccount	= pLogin->idAccount;

	char	szSQL[1024];
	sprintf(szSQL, "DELETE FROM %s WHERE user_id=%u AND finish_time<=%u", "cq_special_status", idUser, TimeGet(TIME_SECOND));
	m_pDb->ExecuteSQL(szSQL, false);

	USERINFO*	pInfo	= CreateInfo(idUser);
	IF_OK(pInfo)
	{
		LoadUserInfo(m_pDb, idUser, idAccount, pInfo);
		m_pMsgPort->Send(pLogin->idProcess, MAPGROUP_LOGIN, STRUCT_TYPE(ST_DB_LOGINUSER), pMsg);
	}

	return true;
}

USERINFO* CDBKernel::CreateInfo(OBJID idUser)
{
	INFO_SET::iterator	it	= m_setInfo.find(idUser);
	if(it != m_setInfo.end())
	{
		USERINFO*	pOld	= it->second;
		ReleaseInfo(pOld);
		m_setInfo.erase(it);
		delete pOld;
	}

	USERINFO*	pInfo	= new USERINFO;
	pInfo->idUser	= idUser;
	pInfo->tCreate	= TimeGet(TIME_SECOND);
	m_setInfo.insert(INFO_SET::value_type(idUser, pInfo));
	return pInfo;
}

void CDBKernel::EraseInfo(OBJID idUser)
{
	m_setInfo.erase(idUser);
}

USERINFO* CDBKernel::FindInfo(OBJID idUser)
{
	INFO_SET::iterator	it	= m_setInfo.find(idUser);
	if(it == m_setInfo.end())
		return NULL;
	return it->second;
}

void CDBKernel::ReleaseInfo(USERINFO* pInfo)
{
	CHECK(pInfo);

	CMD_Server::Instance()->Free(pInfo->idUser);
	for(int i = 0; i < pInfo->setKey.size(); i++)
	{
		if(pInfo->setKey[i])
			CMD_Server::Instance()->Free(pInfo->setKey[i]);
	}
}

IDBService* IDBService::CreateNew()
{
	return new CDBKernel;
}
