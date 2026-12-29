#include "TotemTypeDataSet.h"
#include "I_mydb.h"
#include "AutoPtr.h"
#include "basefunc.h"

MYHEAP_IMPLEMENTATION(CTotemTypeDataSet,s_heap)
char	szTotemTypeTable[] = "cq_totem_pole_type";
CTotemTypeDataSet::CTotemTypeDataSet()
{
}

CTotemTypeDataSet::~CTotemTypeDataSet()
{
	for(Iter it = m_map.begin(); it != m_map.end(); it++)
	{
		if(it->second)
			it->second->Release();
	}
}

bool CTotemTypeDataSet::Create(IDatabase* pDb)
{
	CHECKF(pDb);

	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", szTotemTypeTable);
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(int i = 0; i < pRes->RecordCount(); i++)
		{
			OBJID idType = pRes->GetInt(TOTEMTYPEDATA_TYPE);
			CTotemTypeData* pData = CTotemTypeData::CreateNew();
			if(!pData)
				return false;
			if(!pData->Create(pRes))
				return false;

			bool bValid = IsValidTypeIDEx(pData->GetInt(TOTEMTYPEDATA_ID_));
			bool bExist = (GetObjByType(pData->GetInt(TOTEMTYPEDATA_TYPE)) != NULL);
			if(bValid && !bExist)
			{
				m_map[idType] = pData;
			}
			else if(!bValid)
			{
				::DataLogSave("%s: wrong configuration: id[%u],type[%u]", szTotemTypeTable, pData->GetInt(TOTEMTYPEDATA_ID_), pData->GetInt(TOTEMTYPEDATA_TYPE));
				pData->Release();
			}
			else
			{
				::DataLogSave("%s: type[%u] is repeated: id[%u],type[%u]", szTotemTypeTable, pData->GetInt(TOTEMTYPEDATA_TYPE), pData->GetInt(TOTEMTYPEDATA_ID_), pData->GetInt(TOTEMTYPEDATA_TYPE));
				pData->Release();
			}

			pRes->MoveNext();
		}
	}

	return true;
}

CTotemTypeData* CTotemTypeDataSet::GetObjByID(OBJID id)
{
	if(m_map.size() == 0)
		return NULL;

	for(Iter it = m_map.begin(); it != m_map.end(); it++)
	{
		CTotemTypeData* pData = it->second;
		if(pData && pData->GetInt(TOTEMTYPEDATA_ID_) == id)
			return pData;
	}
	return NULL;
}

CTotemTypeData* CTotemTypeDataSet::GetObjByType(OBJID idType)
{
	Iter it = m_map.find(idType);
	if(it != m_map.end())
		return it->second;
	return NULL;
}

bool CTotemTypeDataSet::IsValidID(OBJID id)
{
	CHECKF(IsValidTypeIDEx(id));

	return GetObjByID(id) != NULL;
}

bool CTotemTypeDataSet::IsValidTypeIDEx(int id)
{
	return id >= 1 && id <= 64;
}
