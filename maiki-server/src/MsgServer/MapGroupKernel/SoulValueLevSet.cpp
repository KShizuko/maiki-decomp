#include "SoulValueLevSet.h"
#include "MapGroup.h"

char	szSoulValueLevTable[] = "cq_soul_value_lev";
CSoulValueLevSet::CSoulValueLevSet()
{
}

CSoulValueLevSet::~CSoulValueLevSet()
{
	for(MAP_DATA::iterator it = m_map.begin(); it != m_map.end(); it++)
	{
		CSoulValueLevData* pData = it->second;
		SAFE_RELEASE(pData);
	}
}

bool CSoulValueLevSet::Create()
{
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_soul_value_lev");
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			CSoulValueLevData* pData = CSoulValueLevData::CreateNew();
			CHECKF(pData);

			IF_NOT(pData->Create(pRes))
				return false;

			m_map[pRes->GetInt(1)] = pData;
			pRes->MoveNext();
		}
	}

	return true;
}

CSoulValueLevData* CSoulValueLevSet::GetObj(int nSoulLev)
{
	MAP_DATA::iterator it = m_map.find(nSoulLev);
	if(it != m_map.end())
		return it->second;

	return NULL;
}

CSoulValueLevData* CSoulValueLevSet::FindByReqLev(int nLev)
{
	for(MAP_DATA::iterator it = m_map.begin(); it != m_map.end(); it++)
	{
		CSoulValueLevData* pData = it->second;
		if(pData && pData->GetInt(SOULVALUELEVDATA_REQ_LEV) == nLev)
			return pData;
	}

	return NULL;
}

int CSoulValueLevSet::GetMaxSoulLev()
{
	int nMax = 0;
	for(MAP_DATA::iterator it = m_map.begin(); it != m_map.end(); it++)
	{
		CSoulValueLevData* pData = it->second;
		if(pData && pData->GetInt(SOULVALUELEVDATA_SOUL_LEV) > nMax)
			nMax = pData->GetInt(SOULVALUELEVDATA_SOUL_LEV);
	}

	return nMax;
}
