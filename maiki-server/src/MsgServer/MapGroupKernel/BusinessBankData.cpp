#include "BusinessBankData.h"
#include "MapGroup.h"

char	szShopPriceTable[] = "cq_sys_shop_price";
char	szBankTable[] = "cq_sys_bank";
char	szBusinessTable[] = "cq_business";
CShopPriceDataSet::CShopPriceDataSet()		{}

CShopPriceDataSet::~CShopPriceDataSet()
{
	for(MAP_DATA::iterator it = m_map.begin(); it != m_map.end(); it++)
		if(it->second)
			it->second->Release();
}
bool CShopPriceDataSet::Create(IDatabase* pDb)
{
	CHECKF(pDb);
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_sys_shop_price");
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			OBJID	id = pRes->GetInt(0);
			CShopPriceData* pData = CShopPriceData::CreateNew();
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
CShopPriceData* CShopPriceDataSet::QueryPrice(int idProvince, unsigned __int64 u64Bank)
{
	CShopPriceData* pFound = NULL;
	for(MAP_DATA::iterator it = m_map.begin(); it != m_map.end(); it++)
	{
		CShopPriceData* pData = it->second;
		if(pData && pData->GetInt(SHOPPRICEDATA_PROVINCE_ID) == idProvince)
		{
			if(u64Bank < pData->GetInt(SHOPPRICEDATA_BANK))
				break;
			pFound = pData;
		}
	}
	return pFound;
}
CBusinessBankDataSet::CBusinessBankDataSet()		{}

CBusinessBankDataSet::~CBusinessBankDataSet()
{
	for(MAP_DATA::iterator it = m_map.begin(); it != m_map.end(); it++)
	{
		if(it->second)
		{
			it->second->Update();
			it->second->Release();
		}
	}
}
bool CBusinessBankDataSet::Create(IDatabase* pDb)
{
	CHECKF(pDb);
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_sys_bank");
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			OBJID	idProvince = pRes->GetInt(1);
			CBankData* pData = CBankData::CreateNew();
			if(!pData)
				return false;
			if(!pData->Create(pRes))
				return false;
			m_map[idProvince] = pData;
			pRes->MoveNext();
		}
	}
	return true;
}
CBankData* CBusinessBankDataSet::QueryBank(OBJID idProvince)
{
	MAP_DATA::iterator it = m_map.find(idProvince);
	if(it != m_map.end())
		return it->second;
	return NULL;
}
void CBusinessBankDataSet::SaveAll()
{
	for(MAP_DATA::iterator it = m_map.begin(); it != m_map.end(); it++)
		if(it->second)
			it->second->Update();
}
CBusinessDataSet::CBusinessDataSet()		{ m_pDb = NULL; }

CBusinessDataSet::~CBusinessDataSet()
{
	for(MAP_DATA::iterator it = m_map.begin(); it != m_map.end(); it++)
		if(it->second)
			it->second->Release();
}
bool CBusinessDataSet::Create(IDatabase* pDb)
{
	CHECKF(pDb);
	m_pDb	= pDb;
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_business");
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			OBJID	id = pRes->GetInt(0);
			CBusinessData* pData = CBusinessData::CreateNew();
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
CBusinessData* CBusinessDataSet::QueryBusiness(OBJID idUser, int nType)
{
	if(!idUser)
		return NULL;
	for(MAP_DATA::iterator it = m_map.begin(); it != m_map.end(); it++)
	{
		if(it->second->GetInt(BUSINESSDATA_TYPE) == nType && it->second->GetInt(BUSINESSDATA_USER_ID) == idUser)
			return it->second;
	}
	return NULL;
}
CBusinessData* CBusinessDataSet::QueryBusiness(OBJID idUser, int nType, bool bSend)
{
	if(!idUser)
		return NULL;
	for(MAP_DATA::iterator it = m_map.begin(); it != m_map.end(); it++)
	{
		if(it->second->GetInt(BUSINESSDATA_TYPE) == nType && it->second->GetInt(BUSINESSDATA_USER_ID) == idUser && it->second->GetInt(BUSINESSDATA_SENDFLAG) == (bSend ? 1 : 0))
			return it->second;
	}
	return NULL;
}
CBusinessData* CBusinessDataSet::QuerySending(OBJID idUser)
{
	if(!idUser)
		return NULL;
	for(MAP_DATA::iterator it = m_map.begin(); it != m_map.end(); it++)
	{
		if(it->second->GetInt(BUSINESSDATA_USER_ID) == idUser && it->second->GetInt(BUSINESSDATA_SENDFLAG) == 1)
			return it->second;
	}
	return NULL;
}
CBusinessData* CBusinessDataSet::AddBusiness(const BUSINESSINFO* pInfo)
{
	if(!pInfo || !m_pDb)
		return NULL;
	CBusinessData* pData = QueryBusiness(pInfo->idUser, pInfo->nType);
	if(pData)
		return pData;
	pData = CBusinessData::CreateNew();
	if(!pData)
		return NULL;
	if(!pData->Create(m_pDb, ID_NONE))
		return NULL;
	pData->SetInt(BUSINESSDATA_TYPE, pInfo->nType);
	pData->SetInt(BUSINESSDATA_AMOUNT, pInfo->nAmount);
	pData->SetInt(BUSINESSDATA_PRICE, pInfo->nPrice);
	pData->SetInt(BUSINESSDATA_SENDFLAG, pInfo->ucSendFlag);
	pData->SetInt(BUSINESSDATA_USER_ID, pInfo->idUser);
	pData->SetInt(BUSINESSDATA_TIME, pInfo->nTime);
	OBJID	idNew = pData->InsertRecord();
	m_map.insert(MAP_DATA::value_type(idNew, pData));
	return pData;
}
bool CBusinessDataSet::DeleteBusiness(OBJID idUser, int nType)
{
	if(!idUser)
		return false;
	for(MAP_DATA::iterator it = m_map.begin(); it != m_map.end(); it++)
	{
		CBusinessData* pData = it->second;
		if(pData->GetInt(BUSINESSDATA_TYPE) == nType && it->second->GetInt(BUSINESSDATA_USER_ID) == idUser)
		{
			pData->DeleteRecord();
			SAFE_RELEASE(pData);
			m_map.erase(it);
			return true;
		}
	}
	return true;
}
