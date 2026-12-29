#include <windows.h>
#include <stdio.h>
#include <string.h>
#include <map>
#include <string>
#include <vector>
#include "common.h"
#include "BaseFunc.h"
#include "logfile.h"
#include "AutoPtr.h"
#include "I_mydb.h"
#include "GameDbCode/GameDatabase.h"
#include "I_DbAssistant.h"

struct GrowthInfo
{
	DWORD						nAmount;
	std::map<DWORD, IRecord*>	setRecord;
};

class CDbAssistant : public IDbAssistant
{
public:
	CDbAssistant() : m_pDb(NULL)	{ Load(); }
	~CDbAssistant()					{ Clear(); }

public:
	virtual bool	Process();
	virtual bool	AddGrowth(LPCTSTR szTblName, int nAmount, bool bProcess);
	virtual DWORD	GetId(LPCTSTR szTblName);

protected:
	void	Load();
	void	Fill(LPCTSTR szTblName, GrowthInfo* pGrowthInfo);
	void	Clear();

protected:
	typedef std::map<std::string, GrowthInfo*>	MAP_GROWTH;
	MAP_GROWTH		m_map;
	IDatabase*		m_pDb;
};

static struct CDbAssistantLock
{
	CDbAssistantLock()				{ ::InitializeCriticalSection(&xLock); }
	~CDbAssistantLock()				{ ::DeleteCriticalSection(&xLock); }
	CRITICAL_SECTION	xLock;
} s_lockDbAssistant;

static CDbAssistant*	s_pDbAssistant	= NULL;

static void CreateDbAssistant()
{
	CMySingleLock lock(&s_lockDbAssistant.xLock);
	if(!s_pDbAssistant)
	{
		static CDbAssistant	obj;
		s_pDbAssistant	= &obj;
		s_pDbAssistant->Process();
	}
}

IDbAssistant* DbAssistant()
{
	if(!s_pDbAssistant)
		CreateDbAssistant();
	return s_pDbAssistant;
}

void CDbAssistant::Load()
{
	DB_INFO* pInfo = GetDbInfo();
	m_pDb = CreateDatabase(pInfo->szServer, pInfo->szUser, pInfo->szPassword, pInfo->szDB, NULL);
	if(!m_pDb)
	{
		LOGERROR("CDbAssistant: database connection failed!");
		return;
	}

	char	szSQL[1024];
	sprintf(szSQL, "SELECT * FROM cq_growth_record LIMIT 50000");
	IRecordset* pRes = m_pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		UINT nCount = pRes->RecordCount();
		for(UINT i = 0; i < nCount; i++, pRes->MoveNext())
		{
			IRecord* pRecord = pRes->CreateNewRecord(NEWKEY_NONE);
			if(!pRecord)
				continue;

			DWORD		id		= pRecord->GetInt(2);
			std::string	strTbl	= pRecord->GetStr(1);
			MAP_GROWTH::iterator it = m_map.find(strTbl);
			if(it == m_map.end())
			{
				GrowthInfo* pGrowthInfo = new GrowthInfo;
				pGrowthInfo->nAmount	= 0;
				pGrowthInfo->setRecord[id]	= pRecord;
				m_map.insert(MAP_GROWTH::value_type(strTbl, pGrowthInfo));
			}
			else
			{
				GrowthInfo* pGrowthInfo = it->second;
				if(pGrowthInfo && pGrowthInfo->setRecord.find(id) == pGrowthInfo->setRecord.end())
					pGrowthInfo->setRecord[id]	= pRecord;
				else
					SAFE_RELEASE(pRecord);
			}
		}
		SAFE_RELEASE(pRes);
	}

	sprintf(szSQL, "SELECT * FROM cq_growth_table LIMIT 50");
	IRecordset* pRes2 = m_pDb->CreateNewRecordset(szSQL, true);
	if(!pRes2)
		return;

	UINT nCount2 = pRes2->RecordCount();
	for(UINT i = 0; i < nCount2; i++, pRes2->MoveNext())
	{
		IRecord* pRecord = pRes2->CreateNewRecord(NEWKEY_NONE);
		if(!pRecord)
			continue;

		std::string	strTbl	= pRecord->GetStr(1);
		int			nAmount	= pRecord->GetInt(2);
		MAP_GROWTH::iterator it = m_map.find(strTbl);
		if(it == m_map.end())
		{
			GrowthInfo* pGrowthInfo = new GrowthInfo;
			pGrowthInfo->nAmount	= nAmount;
			m_map.insert(MAP_GROWTH::value_type(strTbl, pGrowthInfo));
		}
		else
		{
			GrowthInfo* pGrowthInfo = it->second;
			if(pGrowthInfo)
			{
				int nTotal = pGrowthInfo->nAmount + pGrowthInfo->setRecord.size();
				if(nAmount > nTotal)
					pGrowthInfo->nAmount	+= nAmount - nTotal;
			}
		}

		pRecord->SetInt(2, 0);
		pRecord->UpdateRecord(true);
		SAFE_RELEASE(pRecord);
	}

	SAFE_RELEASE(pRes2);
}
void CDbAssistant::Fill(LPCTSTR szTblName, GrowthInfo* pGrowthInfo)
{
	CHECK(m_pDb);
	CHECK(pGrowthInfo);
	CHECK(szTblName && strlen(szTblName));
	if(pGrowthInfo->nAmount <= 0)
		return;

	char	szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s WHERE id=0 LIMIT 1", szTblName);
	IRecordset* pRecSet = m_pDb->CreateNewRecordset(szSQL, false);
	CAutoPtr<IRecordset>	ptrRecSet(pRecSet);
	CHECK(pRecSet);

	std::vector<DWORD>	setId;
	if((int)pGrowthInfo->nAmount > 0)
	{
		for(DWORD nCount = pGrowthInfo->nAmount; nCount != 0; nCount--)
		{
			IRecord* pRecord = pRecSet->CreateNewRecord(0);
			CAutoPtr<IRecord>	ptrRecord(pRecord);
			if(pRecord)
			{
				DWORD id = pRecord->InsertRecord();
				setId.push_back(id);
			}
		}
	}
	sprintf(szSQL, "SELECT * FROM cq_growth_record WHERE id=0 LIMIT 1");
	IRecordset* pRecSet2 = m_pDb->CreateNewRecordset(szSQL, false);
	CAutoPtr<IRecordset>	ptrRecSet2(pRecSet2);
	CHECK(pRecSet2);

	for(UINT i = 0; i < setId.size(); i++)
	{
		DWORD id = setId[i];
		if(pGrowthInfo->setRecord.find(id) == pGrowthInfo->setRecord.end())
		{
			IRecord* pNew = pRecSet2->CreateNewRecord(0);
			if(pNew)
			{
				pNew->SetStr(1, szTblName, 0x32);
				pNew->SetInt(2, id);
				pNew->InsertRecord();
				pGrowthInfo->setRecord[id]	= pNew;
			}
		}
	}
}

void CDbAssistant::Clear()
{
	for(MAP_GROWTH::iterator it = m_map.begin(); it != m_map.end(); ++it)
	{
		GrowthInfo* pGrowthInfo = it->second;
		if(!pGrowthInfo)
			continue;

		for(std::map<DWORD, IRecord*>::iterator j = pGrowthInfo->setRecord.begin(); j != pGrowthInfo->setRecord.end(); ++j)
		{
			IRecord* pRecord = j->second;
			SAFE_RELEASE(pRecord);
		}
		pGrowthInfo->setRecord.clear();
		delete pGrowthInfo;
	}
	m_map.clear();
}

bool CDbAssistant::Process()
{
	CMySingleLock lock(&s_lockDbAssistant.xLock);
	for(MAP_GROWTH::iterator it = m_map.begin(); it != m_map.end(); ++it)
	{
		std::string strTbl = it->first;
		Fill(strTbl.c_str(), it->second);
	}
	return true;
}

bool CDbAssistant::AddGrowth(LPCTSTR szTblName, int nAmount, bool bProcess)
{
	CMySingleLock lock(&s_lockDbAssistant.xLock);
	MAP_GROWTH::iterator it = m_map.find(std::string(szTblName));
	if(it != m_map.end() && it->second)
		it->second->nAmount	+= nAmount;
	if(bProcess)
		Process();
	return true;
}

DWORD CDbAssistant::GetId(LPCTSTR szTblName)
{
	CHECKF(szTblName && strlen(szTblName));
	CMySingleLock lock(&s_lockDbAssistant.xLock);

	DWORD id = 0;
	MAP_GROWTH::iterator it = m_map.find(std::string(szTblName));
	if(it != m_map.end())
	{
		GrowthInfo* pGrowthInfo = it->second;
		if(pGrowthInfo && pGrowthInfo->setRecord.size() > 0)
		{
			std::map<DWORD, IRecord*>::iterator j = pGrowthInfo->setRecord.begin();
			IRecord* pRecord = j->second;
			if(pRecord)
			{
				id = j->first;
				pRecord->DeleteRecord(true);
				SAFE_RELEASE(pRecord);
			}
			pGrowthInfo->setRecord.erase(j);
		}
	}
	return id;
}
