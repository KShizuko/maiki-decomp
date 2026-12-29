#include "EudemonRbnRqrSet.h"
#include "MapGroup.h"
CEudemonRbnRqrSet::~CEudemonRbnRqrSet()
{
	for(MAP_SET::iterator it = m_map.begin(); it != m_map.end(); it++)
	{
		IRbnRqrSet* pSet = it->second;
		SAFE_RELEASE(pSet);
	}
	m_map.clear();
}
char	szRbnRqrTable[] = "cq_eudemon_rbn_rqr";
bool CEudemonRbnRqrSet::Create()
{
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s ORDER BY rbn_rqr_type, id", "cq_eudemon_rbn_rqr");
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(!pRes)
		return false;

	for(UINT i = 0; i < pRes->RecordCount(); i++)
	{
		CRbnRqrData* pData = CRbnRqrData::CreateNew();
		IF_NOT(pData)
			return false;

		IF_NOT(pData->Create(pRes))
			return false;

		OBJID idType = pData->GetInt(RBNRQRDATA_RBN_RQR_TYPE);
		IRbnRqrSet* pSet = QuerySet(idType);
		if(!pSet)
		{
			pSet = CGameObjOrderSet<CRbnRqrData>::CreateNew(true);
			CHECKF(pSet);
			m_map[idType] = pSet;
		}
		pSet->AddObj(pData);
		pRes->MoveNext();
	}

	return true;
}

IRbnRqrSet* CEudemonRbnRqrSet::QuerySet(OBJID idType)
{
	MAP_SET::iterator it = m_map.find(idType);
	if(it != m_map.end())
		return it->second;

	return NULL;
}

CRbnRqrData* CEudemonRbnRqrSet::QueryRbnRqr(OBJID idType, OBJID idValue)
{
	IRbnRqrSet* pSet = QuerySet(idType);
	if(!pSet)
	{
		::DataLogSave("RbnRqr cannot find %d type data.", idType);
		return NULL;
	}

	int nAmount = pSet->GetAmount();
	if(nAmount <= 0)
		return NULL;

	CRbnRqrData* pData = pSet->GetObj(idValue);
	if(pData)
		return pData;

	pData = pSet->GetObjByIndex(0);
	if(pData && idValue < pData->GetID())
		return pData;

	pData = pSet->GetObjByIndex(nAmount - 1);
	if(pData && idValue > pData->GetID())
		return pData;

	ASSERT(!"QueryRbnRqr");
	return NULL;
}
