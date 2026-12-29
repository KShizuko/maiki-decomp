#include "TutorData.h"
#include "MapGroup.h"

CTutorData::CTutorData()
{
	memset(&m_Info, 0L, sizeof(TutorInfoStruct));
	SetObjType(OBJ_TUTOR);
}

CTutorData::~CTutorData()
{

}

bool CTutorData::Create(OBJID id, IDatabase* pDb)
{
	CHECKF(id);

	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT * FROM %s WHERE id=%u LIMIT 1", _TBL_TUTOR, id);
	IRecordset* pRes = pDb->CreateNewRecordset(szSQL);
	if(pRes)
	{
		bool ret = LoadInfo(pRes);
		pRes->Release();
		return ret;
	}

	return false;
}

bool CTutorData::Create(IRecordset* pRes)
{
	CHECKF(pRes);

	return LoadInfo(pRes);
}

bool CTutorData::LoadInfo(IRecord* pRes)
{
	if (!pRes) 
		return false;

	if (m_Info.id != ID_NONE)
		return true;

	m_Info.id				= pRes->GetInt(0);
	m_Info.idUser			= pRes->GetInt(1);
	m_Info.idTutor			= pRes->GetInt(3);
	m_Info.dwBetrayalFlag	= pRes->GetInt(5);
	m_Info.dwJoinDate		= pRes->GetInt(6);
	SafeCopy(m_Info.szUserName, pRes->GetStr(2), _MAX_NAMESIZE);
	SafeCopy(m_Info.szTutorName, pRes->GetStr(4), _MAX_NAMESIZE);

	return true;
}

OBJID CTutorData::CreateRecord(OBJID idUser,  OBJID idTutor, LPCTSTR szUserName, LPCTSTR szTutorName, DWORD dwJoinDate)
{
	CHECKF(szUserName && szTutorName);
	m_Info.idUser		= idUser;
	m_Info.idTutor		= idTutor;
	m_Info.dwJoinDate	= dwJoinDate;
	SafeCopy(m_Info.szUserName, szUserName, _MAX_NAMESIZE);
	SafeCopy(m_Info.szTutorName, szTutorName, _MAX_NAMESIZE);

	SQLBUF	szSQL;
	sprintf(szSQL, "INSERT %s SET user_id='%u', tutor_id='%u', user_name='%s', tutor_name='%s', join_date=%u",
		_TBL_TUTOR, idUser, idTutor, szUserName, szTutorName, dwJoinDate);
	Database()->ExecuteSQL(szSQL);
	m_Info.id	= Database()->GetInsertId();

	return m_Info.id;
}

bool CTutorData::DeleteRecord(IDatabase* pDb)
{
	SQLBUF	szSQL;
	sprintf(szSQL, "DELETE FROM %s WHERE id='%u'", _TBL_TUTOR, m_Info.id);
	pDb->ExecuteSQL(szSQL);

	return false;
}

void CTutorData::SetBetrayalFlag(DWORD dwFlag, bool bUpdate)
{
	m_Info.dwBetrayalFlag	= dwFlag;
	if(bUpdate)
	{
		SQLBUF	szSQL;
		sprintf(szSQL, "UPDATE %s SET betrayal_flag=%u WHERE id='%u' LIMIT 1", _TBL_TUTOR, dwFlag, m_Info.id);
		Database()->ExecuteSQL(szSQL, true);
	}
}
