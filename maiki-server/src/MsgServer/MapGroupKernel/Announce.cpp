#include "mapgroup.h"
#include "Announce.h"
#include "I_Role.h"
#include "AllMsg.h"
#include "MsgAnnounceList.h"
#include "MsgAnnounceInfo.h"
#include "UserManager.h"
CAnnounce::CAnnounce(PROCESS_ID idProcess)
{
	m_idProcess	= idProcess;
}
CAnnounce::~CAnnounce()
{
	ANNOUNCEDATA_SET::iterator it=m_setData.begin();
	for (; it!=m_setData.end(); it++)
	{
		CAnnounceData* pData = *it;
		SAFE_RELEASE (pData);
	}
	m_setData.clear();
}
bool CAnnounce::Create(IRecordset* pRes,OBJID id)
{
	if(QueryAnnounceDataByOwner(id))
		return true;

	DEBUG_TRY
	if (pRes)
	{
		CAnnounceData* pData = CAnnounceData::CreateNew();
		if (pData && pData->Create(pRes))
		{
			m_setData.push_back(pData);
			return true;
		}
		else
		{
			SAFE_RELEASE (pData);
			return false;
		}
	}
    DEBUG_CATCH("CAnnounce::Create(IDatabase* pDb, OBJID idUser)");
	return true;
}
bool CAnnounce::Create(IDatabase* pDb)
{
	CHECKF (pDb);

	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT * FROM %s", _TBL_ANNOUNCE);
	IRecordset* pRes = pDb->CreateNewRecordset(szSQL);
	if (pRes)
	{
		for (int i=0; i<pRes->RecordCount(); i++)
		{
			CAnnounceData* pData = CAnnounceData::CreateNew();
			if (pData && pData->Create(pRes))
			{
				m_setData.push_back(pData);
			}
			else
			{
				SAFE_RELEASE (pData);
				SAFE_RELEASE (pRes);
				return false;
			}

			pRes->MoveNext();
		}
		SAFE_RELEASE (pRes);
	}

	return true;
}
bool	CAnnounce::CreateNewAnnounce(const ST_ANNOUNCE_DATA* pInfo, IDatabase* pDb)
{
	CAnnounceData* pData = CAnnounceData::CreateNew();
	if (pData)
	{
		if (pData->CreateRecord(pInfo, pDb))
		{
			m_setData.push_back(pData);
			return true;
		}
		SAFE_RELEASE (pData);
	}
	return false;
}
bool	CAnnounce::DeleteAnnounceByObjID(OBJID idAnnounce)
{
	ANNOUNCEDATA_SET::iterator it=m_setData.begin();
	for (; it!=m_setData.end(); it++)
	{
		CAnnounceData* pData = *it;
		if (pData->GetID() == idAnnounce)
		{
			if (!pData->DeleteRecord())
				return false;
			m_setData.erase(it);
			SAFE_RELEASE (pData);
			return true;
		}
	}
	return false;
}
bool    CAnnounce::DeleteAnnounceByUserID(OBJID id,bool isDelete)
{
	ANNOUNCEDATA_SET::iterator it=m_setData.begin();
	for (; it!=m_setData.end(); it++)
	{
		CAnnounceData* pData = *it;
		if (pData && pData->GetInt(ANNOUNCEDATA_USER_ID) == id)
		{
			if(isDelete)
				if (!pData->DeleteRecord())
					return false;
			m_setData.erase(it);
			SAFE_RELEASE (pData);
			return true;
		}
	}
	return false;
}
CAnnounceData*	CAnnounce::QueryAnnounceDataByIndex(int nIdx)
{
	if (nIdx >= m_setData.size())
		return NULL;
	return m_setData[nIdx];
}
CAnnounceData*	CAnnounce::QueryAnnounceDataByID(OBJID idAnnounce)
{
	ANNOUNCEDATA_SET::iterator it=m_setData.begin();
	for (; it!=m_setData.end(); it++)
	{
		CAnnounceData* pData = *it;
		if (pData && pData->GetID() == idAnnounce)
			return pData;
	}
	return NULL;
}
CAnnounceData*	CAnnounce::QueryAnnounceDataByOwner(OBJID idUser)
{
	ANNOUNCEDATA_SET::iterator it=m_setData.begin();
	for (; it!=m_setData.end(); it++)
	{
		CAnnounceData* pData = *it;
		if (pData && pData->GetInt(ANNOUNCEDATA_USER_ID) == idUser)
			return pData;
	}
	return NULL;
}
bool	CAnnounce::SendAnnounceList(CUser* pUser, UCHAR usType, int nIndexBegin)
{
	CHECKF (pUser);
	if (GetAnnounceAmount() < nIndexBegin)
		return false;

	CMsgAnnounceList	msg;
	if (!msg.Create(usType))
		return false;
    if(usType == CHECK_BY_INDEX)
	{
		int i; for (i=0; i<_MAX_ANNOUNCE_PER_PAGE; i++)
		{
			CAnnounceData* pData = this->QueryAnnounceDataByIndex(nIndexBegin+i);
			if (!pData)
				break;
			if (!msg.Append(pData->GetID(), pData->GetStr(ANNOUNCEDATA_USER_NAME)))
				return false;
		}
		if(i == 0)
			pUser->SendSysMsg(STR_NOANY_ANNOUNCE);
	}
	else if(usType == CHECK_BY_ID)
	{
		CAnnounceData* pData = this->QueryAnnounceDataByID(nIndexBegin);
		if(!pData||!msg.Append(pData->GetID(),pData->GetStr(ANNOUNCEDATA_USER_NAME)))
			return false;
	}
	else if(usType == CHECK_BY_OWNER)
	{
		for(int i=0; i < nIndexBegin ;i++)
		{
			CAnnounceData* pData = this->QueryAnnounceDataByIndex(nIndexBegin+i);
			if (!pData)
				break;
			if (!msg.Append(pData->GetID(), pData->GetStr(ANNOUNCEDATA_USER_NAME)))
				return false;
			break;
		}
	}
	return pUser->SendMsg(&msg);
}
bool    CAnnounce::SendAnnounceSelf(CUser* pUser )
{
	CHECKF (pUser);

	CAnnounceData* pData = this->QueryAnnounceDataByOwner(pUser->GetID());
	if (!pData)
		return false;
	CUser* pOwner = UserManager()->GetUser(pData->GetInt(ANNOUNCEDATA_USER_ID));
	CMsgAnnounceInfo	msg;
	if (!msg.Create(pOwner, pData,_ANNOUNCE_USER_INFO))
		return false;
	return pUser->SendMsg(&msg);
}
bool	CAnnounce::SendAnnounceInfo(CUser* pUser, OBJID idAnnounce)
{
	CHECKF (pUser);

	CAnnounceData* pData = this->QueryAnnounceDataByID(idAnnounce);
	if (!pData)
		return false;
	CUser* pOwner = UserManager()->GetUser(pData->GetInt(ANNOUNCEDATA_USER_ID));
	CMsgAnnounceInfo	msg;
	if (!msg.Create(pOwner, pData,_ANNOUNCE_USER_INFO))
		return false;
	return pUser->SendMsg(&msg);
}
