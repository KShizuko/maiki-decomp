#include "TaskDetail.h"
#include "I_Role.h"
#include "MapGroup.h"
#include "User.h"
#include "AllMsg.h"

MYHEAP_IMPLEMENTATION(CTaskDetail, s_heap)

CTaskDetail::CTaskDetail()
{

}

CTaskDetail::~CTaskDetail()
{
	TASKDETAILDATA_SET::iterator it=m_setData.begin();
	for (; it!=m_setData.end(); it++)
	{
		CTaskDetailData* pData = *it;
		SAFE_RELEASE (pData);
	}
}

bool CTaskDetail::Create(CUser *pUser, IRecordset* pRes)
{
	if (pRes)
	{
		for (int i=0; i<pRes->RecordCount(); i++)
		{
			CTaskDetailData* pData = CTaskDetailData::CreateNew();
			if (pData && pData->Create(pRes, Database()))
				m_setData.push_back(pData);
			else { SAFE_RELEASE (pData); return false; }

			pRes->MoveNext();
		}
	}

	return true;
}

bool CTaskDetail::CreateNewTaskDetailData(ST_TASKDETAILDATA *pInfo)
{
	CTaskDetailData* pData = CTaskDetailData::CreateNew();
	if (pData)
	{
		if (pData->CreateRecord(pInfo, Database()))
		{
			m_setData.push_back(pData);
			return true;
		}
		SAFE_RELEASE (pData);
	}
	return false;
}

CTaskDetailData* CTaskDetail::QueryData(OBJID idData)
{
	TASKDETAILDATA_SET::iterator it=m_setData.begin();
	for (; it!=m_setData.end(); it++)
	{
		CTaskDetailData* pData = *it;
		if (pData && pData->GetID()==idData)
			return pData;
	}
	return NULL;
}

CTaskDetailData* CTaskDetail::QueryData(OBJID idUser, OBJID idTask)
{
	TASKDETAILDATA_SET::iterator it=m_setData.begin();
	for (; it!=m_setData.end(); it++)
	{
		CTaskDetailData* pData = *it;
		if (pData && pData->GetInt(TASKDETAILDATA_USERID) == idUser	&& pData->GetInt(TASKDETAILDATA_TASKID) == idTask)
			return pData;
	}
	return NULL;

}

bool CTaskDetail::DeleteData(OBJID idUser, OBJID idTask)
{
	TASKDETAILDATA_SET::iterator it=m_setData.begin();
	for (; it!=m_setData.end(); it++)
	{
		CTaskDetailData* pData = *it;
		if (pData && pData->GetInt(TASKDETAILDATA_USERID) == idUser	&& pData->GetInt(TASKDETAILDATA_TASKID) == idTask)
		{
			pData->DeleteRecord();
			SAFE_RELEASE (pData);
			m_setData.erase(it);
			return true;
		}
	}
	return false;
}
