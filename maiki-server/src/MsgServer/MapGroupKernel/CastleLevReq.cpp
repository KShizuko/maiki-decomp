#include "CastleLevReq.h"
#include "MapGroup.h"
char	szCastleLevReqTable[] = "cq_castle_lev_req";
CCastleLevReqSet::CCastleLevReqSet()		{}
CCastleLevReqSet::~CCastleLevReqSet()
{
	for(MAP_LEVREQ::iterator it = m_setLevReq.end(); it != m_setLevReq.end(); it++)
	{
		CCastleLevReqData* pData = it->second;
		if(pData)
		{
			pData->Update();
			SAFE_RELEASE(pData);
		}
	}
	m_setLevReq.clear();
}

bool CCastleLevReqSet::Create(IDatabase* pDb)
{
	CHECKF(pDb);

	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_castle_lev_req");
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			int nLevel = pRes->GetInt(CASTLELEVREQDATA_LEVEL);
			CCastleLevReqData* pData = CCastleLevReqData::CreateNew();
			if(!pData)
				return false;
			if(!pData->Create(pRes))
				return false;

			m_setLevReq[nLevel] = pData;
			pRes->MoveNext();
		}
	}

	return true;
}

CCastleLevReqData* CCastleLevReqSet::QueryLevReq(int nLevel)
{
	MAP_LEVREQ::iterator it = m_setLevReq.find(nLevel);
	if(it != m_setLevReq.end())
		return it->second;

	return NULL;
}
