#include "ControlCenterData.h"
#include "AutoPtr.h"
#include "User.h"
char	szControlCenterTable[]	= "cq_controlcenter";
CControlCenterData::CControlCenterData()
{
	m_pDb		= NULL;
	m_pOwner	= NULL;
}
CControlCenterData::~CControlCenterData()
{
	int nAmount = m_setData.size();
	for(int i = 0; i < nAmount; i++)
	{
		CGameControlCenterData* pData = m_setData[i];
		if(pData)
			pData->Release();
	}
	m_setData.clear();
}
bool CControlCenterData::Create(CUser* pOwner, IDatabase* pDb)
{
	CHECKF(pDb && pOwner);
	m_pOwner	= pOwner;
	m_pDb		= pDb;
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s WHERE player_id=%u", "cq_controlcenter", pOwner->GetID());
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			CGameControlCenterData* pData = CGameControlCenterData::CreateNew();
			if(!pData)
				return false;
			DWORD nType = pRes->GetInt(CONTROLCENTERDATA_TYPE);
			if(!pData->Create(pRes))
				return false;
			m_setData.insert(MAP_DATA::value_type(nType, pData));
			pRes->MoveNext();
		}
	}
	return true;
}
CGameControlCenterData* CControlCenterData::QueryData(DWORD nType)
{
	MAP_DATA::iterator it = m_setData.find(nType);
	if(it != m_setData.end())
		return it->second;
	return NULL;
}
CGameControlCenterData* CControlCenterData::AddData(const CONTROLCENTERINFO* pInfo)
{
	if(!pInfo || !m_pDb || !m_pOwner)
		return NULL;
	CGameControlCenterData* pData = QueryData(pInfo->nType);
	if(pData)
		return pData;
	pData = CGameControlCenterData::CreateNew();
	if(!pData)
		return NULL;
	if(!pData->Create(m_pDb, ID_NONE))
		return NULL;
	pData->SetInt(CONTROLCENTERDATA_PLAYERID, pInfo->idPlayer);
	pData->SetInt(CONTROLCENTERDATA_TYPE, pInfo->nType);
	pData->SetInt(CONTROLCENTERDATA_ITEMID, pInfo->idItem);
	pData->SetInt(CONTROLCENTERDATA_DATA0, pInfo->nData[0]);
	pData->SetInt(CONTROLCENTERDATA_DATA1, pInfo->nData[1]);
	pData->SetInt(CONTROLCENTERDATA_DATA2, pInfo->nData[2]);
	pData->SetInt(CONTROLCENTERDATA_DATA3, pInfo->nData[3]);
	pData->InsertRecord();
	m_setData.insert(MAP_DATA::value_type(pInfo->nType, pData));
	return pData;
}
bool CControlCenterData::DelData(DWORD nType)
{
	MAP_DATA::iterator it = m_setData.find(nType);
	if(it != m_setData.end() && it->second)
	{
		CGameControlCenterData* pData = it->second;
		pData->DeleteRecord();
		SAFE_RELEASE(pData);
		m_setData.erase(it);
		return true;
	}
	return false;
}
