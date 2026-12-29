#include <stdio.h>
#include "RecordCacheItem.h"
#include "I_mydb.h"
#include "AutoPtr.h"
#include "logfile.h"
#include "ItemData.h"

CRecordCacheItem::CRecordCacheItem()
{
	m_nRecycleCount	= 0;
}

CRecordCacheItem::~CRecordCacheItem()
{
	int nCount = m_setRecord.size();
	LOGMSG("Total recy %d items and remain %d items into cache", m_nRecycleCount, nCount);
	for(RECORD_SET::iterator it = m_setRecord.begin(); it != m_setRecord.end(); it++)
	{
		if(*it)
			(*it)->Release();
	}
}

bool CRecordCacheItem::Create(IDatabase* pDb)
{
	CHECKF(pDb);
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s WHERE owner_id=0 && player_id=0 && position=%d LIMIT 5000", _TBL_ITEM, ITEMPOSITION_CACHE);
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		int i = 0;
		for(; i < pRes->RecordCount(); i++)
		{
			IRecord* pRec = pRes->CreateNewRecord();
			IF_OK(pRec)
				m_setRecord.push_back(pRec);
			pRes->MoveNext();
		}
		LOGMSG("Load %d items into cache", i);
	}
	return true;
}

IRecord* CRecordCacheItem::PopRecord()
{
	if(m_setRecord.empty())
		return NULL;
	IRecord* pRec = m_setRecord.front();
	m_setRecord.pop_front();
	return pRec;
}

void CRecordCacheItem::PushRecord(IRecord* pRec)
{
	CHECK(pRec);
	pRec->SetInt(ITEMDATA_OWNERID, 0);
	pRec->SetInt(ITEMDATA_PLAYERID, 0);
	pRec->SetInt(ITEMDATA_POSITION, ITEMPOSITION_CACHE);
	pRec->SetStr(ITEMDATA_FORGENAME, "", _MAX_NAMESIZE);
	pRec->SetInt(ITEMDATA_LOCKED, 0);
	pRec->SetInt(ITEMDATA_PLUNDER, 0);
	pRec->UpdateRecord(true);
	IRecord* pRecNew = pRec->CreateNewRecord();
	IF_OK(pRecNew)
		m_setRecord.push_back(pRecNew);
	m_nRecycleCount++;
}
