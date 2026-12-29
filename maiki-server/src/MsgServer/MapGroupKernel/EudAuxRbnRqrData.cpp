#include "EudAuxRbnRqrData.h"
#include "I_mydb.h"
#include "AutoPtr.h"

MYHEAP_IMPLEMENTATION(CEudAuxRbnRqrDataSet,s_heap)
char	szEudAuxRbnRqrTable[] = "cq_eudemon_auxrbn_rqr";
CEudAuxRbnRqrDataSet::CEudAuxRbnRqrDataSet()
{
}
CEudAuxRbnRqrDataSet::~CEudAuxRbnRqrDataSet()
{
	for(Iter it = m_map.begin(); it != m_map.end(); it++)
	{
		if(it->second)
			it->second->Release();
	}
}

bool CEudAuxRbnRqrDataSet::Create(IDatabase* pDb)
{
	CHECKF(pDb);

	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_eudemon_auxrbn_rqr");
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(int i = 0; i < pRes->RecordCount(); i++)
		{
			OBJID id = pRes->GetInt(EUDAUXRBNRQRDATA_ID_);
			CEudAuxRbnRqrData* pData = CEudAuxRbnRqrData::CreateNew();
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

CEudAuxRbnRqrData* CEudAuxRbnRqrDataSet::GetObjByType(OBJID idEudemonType, int nSacrificeStarLev)
{
	if(m_map.size() == 0)
		return NULL;

	for(Iter it = m_map.begin(); it != m_map.end(); it++)
	{
		CEudAuxRbnRqrData* pData = it->second;
		if(pData && pData->GetInt(EUDAUXRBNRQRDATA_EUDEMON_TYPE) == idEudemonType && pData->GetInt(EUDAUXRBNRQRDATA_SACRIFICE_STARLEV) == nSacrificeStarLev)
			return pData;
	}
	return NULL;
}
