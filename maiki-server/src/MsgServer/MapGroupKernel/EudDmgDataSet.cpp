#include "EudDmgDataSet.h"
#include "MapGroup.h"

char	szEudDmgTable[] = "cq_eudemon_pk_type";
CEudDmgDataSet::CEudDmgDataSet()
{
}

CEudDmgDataSet::~CEudDmgDataSet()
{
	for(MAP_MST::iterator it = m_setMst.begin(); it != m_setMst.end(); it++)
		if(it->second)
			it->second->Release();
}

bool CEudDmgDataSet::Create(IDatabase* pDb)
{
	CHECKF(pDb);

	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_eudemon_pk_type");
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			OBJID idMstType = pRes->GetInt(EUDDMGDATA_MST_TYPE_ID);
			OBJID idEudType = pRes->GetInt(EUDDMGDATA_EUD_TYPE_ID);
			if(m_setMst.find(idMstType) != m_setMst.end())
			{
				LOGERROR("eudemon_pk_type:dup key[%u]", idMstType);
				pRes->MoveNext();
				continue;
			}

			CEudDmgData* pData = CEudDmgData::CreateNew();
			if(!pData)
				return false;
			if(!pData->Create(pRes))
				return false;

			m_setMst[idMstType] = pData;
			m_setPair[(__int64)idEudType * 0x100000000 + idMstType] = pData;
			pRes->MoveNext();
		}
	}

	return true;
}

CEudDmgData* CEudDmgDataSet::QueryData(OBJID idMstType)
{
	MAP_MST::iterator it = m_setMst.find(idMstType);
	if(it != m_setMst.end())
		return it->second;

	return NULL;
}

CEudDmgData* CEudDmgDataSet::QueryData(OBJID idMstType, OBJID idEudType)
{
	CHECKF(idEudType >= 70000 && idEudType < 80000);
	OBJID idKeyEud = 71000 + (idEudType - idEudType % 10) % 1000;
	MAP_PAIR::iterator it = m_setPair.find((__int64)idKeyEud * 0x100000000 + idMstType);
	if(it != m_setPair.end())
		return it->second;

	return NULL;
}
