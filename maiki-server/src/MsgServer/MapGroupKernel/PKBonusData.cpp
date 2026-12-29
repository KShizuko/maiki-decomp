#include "PKBonusData.h"
#include "MapGroup.h"

char	szPkBonusTable[] = "cq_pk_bonus";
CPKBonusDataSet::CPKBonusDataSet()		{}

CPKBonusDataSet::~CPKBonusDataSet()
{
	for(MAP_BONUS::iterator it = m_setBonus.begin(); it != m_setBonus.end(); it++)
		if(it->second)
			it->second->Release();
}
bool CPKBonusDataSet::Create(IDatabase* pDb)
{
	CHECKF(pDb);
	m_pDb	= pDb;
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s", "cq_pk_bonus");
	CAutoPtr<IRecordset> pRes = pDb->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			OBJID	id = pRes->GetInt(0);
			CPkBonusData* pData = CPkBonusData::CreateNew();
			if(!pData)
				return false;
			if(!pData->Create(pRes))
				return false;
			m_setBonus[id] = pData;
			pRes->MoveNext();
		}
	}
	return true;
}
CPkBonusData* CPKBonusDataSet::GetObj(OBJID id)
{
	MAP_BONUS::iterator it = m_setBonus.find(id);
	if(it != m_setBonus.end())
		return it->second;
	return NULL;
}
CPkBonusData* CPKBonusDataSet::AddBonus(const PKBONUS_INFO* pInfo)
{
	if(!pInfo || !m_pDb)
		return NULL;
	CPkBonusData* pData = GetObj(pInfo->id);
	if(pData)
		return pData;
	pData = CPkBonusData::CreateNew();
	if(!pData)
		return NULL;
	if(!pData->Create(m_pDb, ID_NONE))
		return NULL;
	pData->SetInt(PKBONUSDATA_TARGET_ID, pInfo->idTarget);
	pData->SetStr(PKBONUSDATA_TARGET_NAME, pInfo->szTargetName, _MAX_NAMESIZE);
	pData->SetInt(PKBONUSDATA_HUNTER_ID, pInfo->idHunter);
	pData->SetStr(PKBONUSDATA_HUNTER_NAME, pInfo->szHunterName, _MAX_NAMESIZE);
	pData->SetInt(PKBONUSDATA_BONUS, pInfo->nBonus);
	OBJID	idNew = pData->InsertRecord();
	m_setBonus.insert(MAP_BONUS::value_type(idNew, pData));
	return pData;
}
bool CPKBonusDataSet::DeleteBonus(OBJID id)
{
	if(!id)
		return false;
	MAP_BONUS::iterator it = m_setBonus.find(id);
	if(it != m_setBonus.end())
	{
		CPkBonusData* pData = it->second;
		if(pData)
		{
			pData->DeleteRecord();
			SAFE_RELEASE(pData);
		}
		m_setBonus.erase(it);
	}

	return true;
}

CPkBonusData* CPKBonusDataSet::QueryByHunter(OBJID idHunter)
{
	if(!idHunter)
		return NULL;

	for(MAP_BONUS::iterator it = m_setBonus.begin(); it != m_setBonus.end(); it++)
	{
		CPkBonusData* pData = it->second;
		if(pData && pData->GetInt(PKBONUSDATA_HUNTER_ID) == idHunter && pData->GetInt(PKBONUSDATA_BONUS) > 0)
			return pData;
	}

	return NULL;
}

CPkBonusData* CPKBonusDataSet::QueryByTarget(OBJID idTarget, int nBonus)
{
	if(!idTarget)
		return NULL;

	for(MAP_BONUS::iterator it = m_setBonus.begin(); it != m_setBonus.end(); it++)
	{
		CPkBonusData* pData = it->second;
		if(pData && pData->GetInt(PKBONUSDATA_TARGET_ID) == idTarget && pData->GetInt(PKBONUSDATA_BONUS) == nBonus)
			return pData;
	}

	return NULL;
}

int CPKBonusDataSet::CountByHunter(OBJID idHunter)
{
	if(!idHunter)
		return 0;

	int nCount = 0;
	for(MAP_BONUS::iterator it = m_setBonus.begin(); it != m_setBonus.end(); it++)
	{
		CPkBonusData* pData = it->second;
		if(pData && pData->GetInt(PKBONUSDATA_HUNTER_ID) == idHunter && pData->GetInt(PKBONUSDATA_BONUS) > 0)
			nCount++;
	}

	return nCount;
}

bool CPKBonusDataSet::IsExist(OBJID id, bool bHunter, int nBonus, int nMode)
{
	if(!id)
		return false;

	PKBONUSDATA	nField = PKBONUSDATA_HUNTER_ID;
	if(!bHunter)
		nField = PKBONUSDATA_TARGET_ID;

	if(nMode == 0)
	{
		for(MAP_BONUS::iterator it = m_setBonus.begin(); it != m_setBonus.end(); it++)
		{
			CPkBonusData* pData = it->second;
			if(pData && pData->GetInt(nField) == id && pData->GetInt(PKBONUSDATA_BONUS) == nBonus)
				return true;
		}
	}
	else if(nMode == 1)
	{
		for(MAP_BONUS::iterator it = m_setBonus.begin(); it != m_setBonus.end(); it++)
		{
			CPkBonusData* pData = it->second;
			if(pData && pData->GetInt(nField) == id && pData->GetInt(PKBONUSDATA_BONUS) > nBonus)
				return true;
		}
	}

	return false;
}
