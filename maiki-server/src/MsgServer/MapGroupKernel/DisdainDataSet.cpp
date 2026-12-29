#include "DisdainDataSet.h"
#include "MapGroup.h"

char	szDisdainTable[] = "cq_disdain";
CDisdainDataSet::CDisdainDataSet()		{}

CDisdainDataSet::~CDisdainDataSet()
{
	for(MAP_DATA::iterator it = m_map.begin(); it != m_map.end(); it++)
		if(it->second)
			it->second->Release();
}
bool CDisdainDataSet::Create(IDatabase* pDb)
{
	CHECKF(pDb);
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_disdain");
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			__int64	i64Key	= 0;
			DWORD	dwType	= pRes->GetInt(1);
			int		nDeltaLev	= pRes->GetInt(2);
			i64Key	= nDeltaLev * (__int64)0x100000000 + dwType;
			CDisdainData* pData = CDisdainData::CreateNew();
			if(!pData)
				return false;
			if(!pData->Create(pRes))
				return false;
			m_map[i64Key] = pData;
			pRes->MoveNext();
		}
	}
	return true;
}
CDisdainData* CDisdainDataSet::QueryDisdain(DWORD dwType, int nDeltaLev)
{
	__int64	i64Key	= nDeltaLev * (__int64)0x100000000 + dwType;
	return m_map[i64Key];
}
