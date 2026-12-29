#include "OfficialType.h"
#include "MapGroup.h"

char	szOfficialTypeTable[] = "cq_official_type";
COfficialType::COfficialType()
{
}

COfficialType::~COfficialType()
{
	for(MAP_TYPE::iterator it = m_setType.begin(); it != m_setType.end(); it++)
	{
		MAP_LEV& setLev = it->second;
		for(MAP_LEV::iterator iter = setLev.begin(); iter != setLev.end(); iter++)
		{
			if(iter->second)
				iter->second->Release();
		}
		setLev.clear();
	}
	m_setType.clear();
}

bool COfficialType::Create(IDatabase* pDb)
{
	CHECKF(pDb);

	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_official_type");
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			pRes->GetInt(1);
			COfficialTypeData* pData = COfficialTypeData::CreateNew();
			if(!pData)
				return false;
			if(!pData->Create(pRes))
				return false;

			AddData(pData);
			pRes->MoveNext();
		}
	}

	return true;
}

void COfficialType::AddData(COfficialTypeData* pData)
{
	if(!pData)
		return;

	DWORD	nType	= pData->GetInt(OFFICIALTYPEDATA_TYPE);
	int		nLev	= pData->GetInt(OFFICIALTYPEDATA_REQ_LEV);
	MAP_TYPE::iterator it = m_setType.find(nType);
	if(it != m_setType.end())
	{
		MAP_LEV::iterator iter = it->second.find(nLev);
		if(iter != it->second.end())
			return;

		it->second.insert(MAP_LEV::value_type(nLev, pData));
	}
	else
	{
		MAP_LEV	setLev;
		setLev.insert(MAP_LEV::value_type(nLev, pData));
		m_setType.insert(MAP_TYPE::value_type(nType, setLev));
	}
}

COfficialTypeData* COfficialType::GetData(DWORD nType, int nLev)
{
	MAP_TYPE::iterator it = m_setType.find(nType);
	if(it == m_setType.end())
		return NULL;

	MAP_LEV::iterator iter = it->second.find(nLev);
	if(iter != it->second.end())
		return iter->second;

	COfficialTypeData* pRet = NULL;
	for(iter = it->second.begin(); iter != it->second.end(); iter++)
	{
		COfficialTypeData* pData = iter->second;
		if(pData && pData->GetInt(OFFICIALTYPEDATA_REQ_LEV) < nLev)
			pRet = pData;
	}

	return pRet;
}

COfficialTypeData* COfficialType::GetData(DWORD nType, int nLev, int nMin)
{
	MAP_TYPE::iterator it = m_setType.find(nType);
	if(it == m_setType.end())
		return NULL;

	MAP_LEV::iterator iter = it->second.find(nLev);
	if(iter != it->second.end())
		return iter->second;

	COfficialTypeData* pRet = NULL;
	for(iter = it->second.begin(); iter != it->second.end(); iter++)
	{
		COfficialTypeData* pData = iter->second;
		if(pData && pData->GetInt(OFFICIALTYPEDATA_REQ_LEV) < nLev && pData->GetInt(OFFICIALTYPEDATA_REQ_LEV) >= nMin)
			pRet = pData;
	}

	return pRet;
}

COfficialTypeData* COfficialType::GetFirst(DWORD nType)
{
	MAP_TYPE::iterator it = m_setType.find(nType);
	if(it == m_setType.end())
		return NULL;

	MAP_LEV::iterator iter = it->second.begin();
	if(iter == it->second.end())
		return NULL;

	return iter->second;
}

COfficialTypeData* COfficialType::GetMaxData0(DWORD nType)
{
	MAP_TYPE::iterator it = m_setType.find(nType);
	if(it == m_setType.end())
		return NULL;

	COfficialTypeData* pMax = NULL;
	for(MAP_LEV::iterator iter = it->second.begin(); iter != it->second.end(); iter++)
	{
		COfficialTypeData* pData = iter->second;
		if(pData)
		{
			if(!pMax)
				pMax = pData;
			else if(pMax->GetInt(OFFICIALTYPEDATA_DATA0) < pData->GetInt(OFFICIALTYPEDATA_DATA0))
				pMax = pData;
		}
	}

	return pMax;
}
