#include "PKItemData.h"
#include "MapGroup.h"
#include "Item.h"
#include "GameConfig.h"
char	szPkItemTable[] = "cq_pk_item";
CPkItemDataSet::CPkItemDataSet()		{ m_pDb = NULL; }
CPkItemDataSet::~CPkItemDataSet()
{
	for(UINT i = 0; i < m_setData.size(); i++)
		if(m_setData[i])
			m_setData[i]->Release();
}
bool CPkItemDataSet::Create(IDatabase* pDb)
{
	CHECKF(pDb);
	m_pDb	= pDb;

	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_pk_item");
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			CPkItemData* pData = CPkItemData::CreateNew();
			if(!pData)
				return false;
			if(!pData->Create(pRes))
				return false;

			m_setData.push_back(pData);
			pRes->MoveNext();
		}
	}

	return true;
}

CPkItemData* CPkItemDataSet::GetData(OBJID id)
{
	for(UINT i = 0; i < m_setData.size(); i++)
	{
		CPkItemData* pData = m_setData[i];
		if(pData && pData->GetInt(PKITEMDATA_ID_) == id)
			return pData;
	}

	return NULL;
}

int CPkItemDataSet::GetAmount()
{
	return m_setData.size();
}

CPkItemData* CPkItemDataSet::GetDataByIndex(int idx)
{
	if(idx >= 0 && idx < (int)m_setData.size())
		return m_setData[idx];

	return NULL;
}

CPkItemData* CPkItemDataSet::QueryData(OBJID id)		{ return GetData(id); }
bool CPkItemDataSet::IsHunter(OBJID idHunter)
{
	if(!idHunter)
		return false;

	for(UINT i = 0; i < m_setData.size(); i++)
	{
		CPkItemData* pData = m_setData[i];
		if(pData && pData->GetInt(PKITEMDATA_HUNTER_ID) == idHunter)
			return true;
	}

	return false;
}

bool CPkItemDataSet::IsTarget(OBJID idTarget)
{
	if(!idTarget)
		return false;

	for(UINT i = 0; i < m_setData.size(); i++)
	{
		CPkItemData* pData = m_setData[i];
		if(pData && pData->GetInt(PKITEMDATA_TARGET_ID) == idTarget)
			return true;
	}

	return false;
}

bool CPkItemDataSet::SetTargetFlag(OBJID idTarget, DWORD dwFlag, bool bUpdate)
{
	if(!idTarget)
		return false;

	for(UINT i = 0; i < m_setData.size(); i++)
	{
		CPkItemData* pData = m_setData[i];
		if(pData && pData->GetInt(PKITEMDATA_TARGET_ID) == idTarget)
		{
			pData->SetInt((PKITEMDATA)8, pData->GetInt((PKITEMDATA)8) | dwFlag);
			if(bUpdate)
				pData->Update();
		}
	}

	return true;
}

CPkItemData* CPkItemDataSet::AddData(const PKITEMINFO* pInfo)
{
	if(!pInfo || !m_pDb)
		return NULL;

	CPkItemData* pData = CPkItemData::CreateNew();
	if(!pData)
		return NULL;
	if(!pData->Create(m_pDb, ID_NONE))
		return NULL;

	pData->SetInt(PKITEMDATA_ITEM_ID, pInfo->idItem);
	pData->SetInt(PKITEMDATA_TARGET_ID, pInfo->idTarget);
	pData->SetStr(PKITEMDATA_TARGET_NAME, pInfo->szTargetName, _MAX_NAMESIZE);
	pData->SetInt(PKITEMDATA_HUNTER_ID, pInfo->idHunter);
	pData->SetStr(PKITEMDATA_HUNTER_NAME, pInfo->szHunterName, _MAX_NAMESIZE);
	pData->SetInt(PKITEMDATA_MANHUNT_TIME, pInfo->dwManhuntTime);
	pData->SetInt(PKITEMDATA_BONUS, pInfo->nBonus);
	pData->InsertRecord();
	m_setData.push_back(pData);
	return pData;
}

void CPkItemDataSet::DeleteData(OBJID id)
{
	if(!id)
		return;

	for(PKITEM_SET::iterator it = m_setData.begin(); it != m_setData.end(); it++)
	{
		CPkItemData* pData = *it;
		if(pData && pData->GetInt(PKITEMDATA_ID_) == id)
		{
			pData->DeleteRecord();
			SAFE_RELEASE(pData);
			m_setData.erase(it);
			return;
		}
	}
}
MYHEAP_IMPLEMENTATION(CPKItemDataDetail,s_heap)
CPKItemDataDetail::CPKItemDataDetail()		{ m_setItem = NULL; m_idOwner = 0; }
CPKItemDataDetail::~CPKItemDataDetail()
{
	if(m_setItem)
		m_setItem->Release();
}
bool CPKItemDataDetail::Create(IDatabase* pDb)
{
	CHECKF(pDb);

	if(m_setItem)
		m_setItem->Release();
	m_idOwner	= 0;

	CConfigData* pConfig = ConfigSet()->QueryConfig(8021);
	if(pConfig)
		m_idOwner	= pConfig->GetInt(CONFIGDATA_DATA1);

	char szSQL[1024];
	m_setItem	= CGameObjSet<CItem>::CreateNew(true);
	CHECKF(m_setItem);
	m_pDb	= pDb;
	sprintf(szSQL, "SELECT * FROM %s WHERE owner_id=%d", _TBL_ITEM, m_idOwner);
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			CItem* pItem = CItem::CreateNew();
			if(!pItem)
			{
				ASSERT(pItem);
				pRes->MoveNext();
				continue;
			}

			if(pItem->CreateByRes(pRes))
				m_setItem->AddObj(pItem);
			else
				pItem->ReleaseByOwner();
			pRes->MoveNext();
		}
	}

	return true;
}

CItem* CPKItemDataDetail::GetItem(OBJID idItem)		{ CHECKF(m_setItem); return m_setItem->GetObj(idItem); }
bool CPKItemDataDetail::AddItem(CItem* pItem, bool bUpdate)
{
	if(!m_idOwner || !pItem || !m_setItem)
		return false;

	pItem->SetInt(ITEMDATA_OWNERID, m_idOwner, false);
	pItem->SetInt(ITEMDATA_PLAYERID, 0, bUpdate);
	return m_setItem->AddObj(pItem);
}

CItem* CPKItemDataDetail::PopItem(OBJID idItem)
{
	if(!m_setItem)
		return NULL;

	if(!m_setItem->GetObj(idItem))
		return NULL;
	return m_setItem->PopObj(idItem);
}

bool CPKItemDataDetail::DelItem(OBJID idItem)
{
	if(!idItem)
		return false;

	CItem* pItem = GetItem(idItem);
	if(!pItem)
		return false;
	pItem->DeleteRecord();
	return m_setItem->DelObj(idItem);
}
