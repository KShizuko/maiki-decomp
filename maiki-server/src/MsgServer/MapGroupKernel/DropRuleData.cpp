#include "DropRuleData.h"
#include "MapGroup.h"

char	szDropRuleTable[] = "drop_rule";
CDropRuleDataSet::CDropRuleDataSet()		{}

CDropRuleDataSet::~CDropRuleDataSet()
{
	for(MAP_DATA::iterator it = m_map.begin(); it != m_map.end(); it++)
		if(it->second)
			it->second->Release();
}
bool CDropRuleDataSet::Create(IDatabase* pDb)
{
	CHECKF(pDb);
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "drop_rule");
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			OBJID	id = pRes->GetInt(0);
			CDropRuleData* pData = CDropRuleData::CreateNew();
			if(!pData)
				return false;
			if(!pData->Create(pRes))
				return false;
			m_map[id] = pData;
			pRes->MoveNext();
		}
	}
	return true;
}
int CDropRuleDataSet::SumChance(int nType)
{
	int nSum = 0;
	for(MAP_DATA::iterator it = m_map.begin(); it != m_map.end(); it++)
	{
		CDropRuleData* pData = it->second;
		if(pData && pData->GetInt(DROPRULEDATA_TYPE) == nType)
			nSum += pData->GetInt(DROPRULEDATA_CHANCE);
	}
	return nSum;
}
CDropRuleData* CDropRuleDataSet::Pick(int nType, int nRand)
{
	if(m_map.size() == 0)
		return NULL;

	int nSum = 0;
	for(MAP_DATA::iterator it = m_map.begin(); it != m_map.end(); it++)
	{
		CDropRuleData* pData = it->second;
		if(pData && pData->GetInt(DROPRULEDATA_TYPE) == nType)
		{
			nSum += pData->GetInt(DROPRULEDATA_CHANCE);
			if(nRand < nSum)
				return pData;
		}
	}
	return NULL;
}
