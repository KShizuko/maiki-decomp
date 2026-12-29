#include "Talent.h"
#include "MapGroup.h"
#include "User.h"
#include "Eudemon.h"
#include "UserEudPackage.h"
#include "TalentTypeSet.h"
#include "StatusMore.h"

MYHEAP_IMPLEMENTATION(CTalent,s_heap)

#include "TalentSub.h"
bool CTalent::Create(PROCESS_ID idProcess, CUser* pUser, CEudemon* pEudemon)
{
	CHECKF(pUser);
	CHECKF(pEudemon);

	m_pOwner	= pUser;
	m_pEudemon	= pEudemon;
	m_idProcess	= idProcess;

	OBJID setType[TALENT_AMOUNT];
	setType[0]	= pEudemon->GetInt(0x7C);
	setType[1]	= pEudemon->GetInt(0x7D);
	setType[2]	= pEudemon->GetInt(0x7E);
	setType[3]	= pEudemon->GetInt(0x82);
	setType[4]	= pEudemon->GetInt(0x83);
	for(int i = 0; i < TALENT_AMOUNT; i++)
	{
		TALENT_INFO* pInfo = GetTalentInfo(i);
		pInfo->idType	= 0;
		pInfo->nSort	= 0;
		pInfo->nPower	= 0;

		OBJID idType = setType[i];
		if(idType != ID_NONE && idType != 0xFF)
		{
			CTalentTypeData* pData = TalentTypeSet()->GetObj(idType);
			if(pData)
			{
				pInfo->idType	= idType;
				pInfo->nSort	= pData->GetInt(1);
				pInfo->nPower	= pData->GetInt(10);
			}
		}
	}

	return true;
}

bool CTalent::AttachAllStatus()
{
	if(!m_pEudemon)
		return false;

	for(int i = 0; i < TALENT_AMOUNT; i++)
	{
		TALENT_INFO* pInfo = GetTalentInfo(i);
		if(pInfo && pInfo->idType != ID_NONE && pInfo->idType != 0xFF && CanTalentWork(pInfo->idType, m_pEudemon))
			AttachTalentStatus(pInfo->idType);
	}

	return true;
}

bool CTalent::RefreshAllStatus()
{
	for(int i = 0; i < TALENT_AMOUNT; i++)
	{
		TALENT_INFO* pInfo = GetTalentInfo(i);
		if(pInfo && pInfo->idType != ID_NONE && pInfo->idType != 0xFF)
			RefreshTalentStatus(pInfo->idType);
	}

	return true;
}

bool CTalent::HasTalent(OBJID idType, CEudemon* pEudemon)
{
	if(!pEudemon)
		return false;

	return idType == pEudemon->GetInt(0x7C) || idType == pEudemon->GetInt(0x7D) || idType == pEudemon->GetInt(0x7E)
			|| idType == pEudemon->GetInt(0x82) || idType == pEudemon->GetInt(0x83);
}

bool CTalent::CanTalentWork(OBJID idType, CEudemon* pEudemon)
{
	if(!HasTalent(idType, pEudemon))
		return false;

	if(TalentToStatus(idType) == 0)
		return true;

	if((pEudemon->IsPart12() || pEudemon->IsShowAsOwner()) && pEudemon->IsAlive())
		return true;

	return false;
}

int CTalent::TalentToStatus(OBJID idType)
{
	CTalentTypeData* pData = TalentTypeSet()->GetObj(idType);
	if(!pData)
		return TALENTSTATUS_NONE;

	switch(pData->GetInt(1))
	{
	case 100:
		return 151;
	case 132:
		return 133;
	case 133:
		return 134;
	case 134:
		return 136;
	case 135:
		return 135;
	case 136:
		return 49;
	case 137:
		return 53;
	case 138:
		return 52;
	case 139:
		return 48;
	case 140:
		return 140;
	}

	return TALENTSTATUS_NONE;
}

bool CTalent::AttachTalentStatus(OBJID idType)
{
	if(!m_pEudemon || !m_pOwner || !idType)
		return false;

	CTalentTypeData* pData = TalentTypeSet()->GetObj(idType);
	if(!pData)
		return false;

	int nPower	= pData->GetInt(10);
	int nSecs	= pData->GetInt(13);
	int nTimes	= pData->GetInt(24);
	int nMode	= pData->GetInt(50);
	int nMulti	= pData->GetInt(5);
	int nStatus	= TalentToStatus(idType);
	if(nStatus != TALENTSTATUS_NONE && nMode == 0)
	{
		if(nMulti == 2)
			m_pEudemon->AttachStatus(nStatus, nPower, nSecs, nTimes, 0, 0, 0);
		else if(nMulti == 4)
			m_pOwner->AttachStatus(nStatus, nPower, nSecs, nTimes, m_pEudemon->GetID(), 0, 0);
	}

	return true;
}

bool CTalent::RefreshTalentStatus(OBJID idType)
{
	if(!m_pEudemon || !m_pOwner)
		return false;

	int nStatus = TalentToStatus(idType);
	bool bWork = CanTalentWork(idType, m_pEudemon);
	if(m_pOwner->QueryStatus(nStatus) && !bWork)
		m_pOwner->DetachStatus(nStatus);
	if(m_pEudemon->QueryStatus(nStatus) && !bWork)
		m_pEudemon->DetachStatus(nStatus);

	for(int i = 0; i < m_pOwner->QueryEudemonPackage()->Size(); i++)
	{
		CEudemon* pEudemon = m_pOwner->QueryEudemonPackage()->QueryEudemonByIndex(i);
		if(pEudemon && CanTalentWork(idType, pEudemon))
			AttachTalentStatus(idType);
	}

	return true;
}

bool CTalent::GetTalentStatusInfo(OBJID idType, StatusInfoStruct* pInfo)
{
	if(!m_pEudemon || !m_pOwner || !idType || !pInfo)
		return false;
	if(!HasTalent(idType, m_pEudemon))
		return false;

	CTalentTypeData* pData = TalentTypeSet()->GetObj(idType);
	if(!pData)
		return false;

	pInfo->nPower	= pData->GetInt(10);
	pInfo->nSecs	= pData->GetInt(13);
	pInfo->nTimes	= pData->GetInt(24);
	return true;
}

bool CTalent::UseTalent(OBJID idType, DWORD dwData1, DWORD dwData2, DWORD dwData3)
{
	if(!m_pOwner || !m_pEudemon)
		return false;

	if(!CanTalentWork(idType, m_pEudemon))
	{
		m_pOwner->SendSysMsg("Your eudemon doesn't own this talent.");
		return false;
	}

	CTalentTypeData* pData = TalentTypeSet()->GetObj(idType);
	if(!pData)
		return false;

	CTalentSub* pSub = QueryTalentSub(idType);
	if(!pSub)
	{
		pSub = CreateTalentSub();
		if(!pSub)
			return false;
		if(!pSub->Create(m_idProcess, m_pOwner, m_pEudemon, pData, idType)) return false;
		AddTalentSub(idType, pSub);
	}

	return pSub->Use(dwData1, dwData2, dwData3);
}

CTalentSub* CTalent::CreateTalentSub()
{
	return new CTalentSub;
}

bool CTalent::AddTalentSub(OBJID idType, CTalentSub* pSub)
{
	if(!pSub)
		return false;

	m_mapTalentSub.insert(TALENTSUB_MAP::value_type(idType, pSub));
	return false;
}

CTalentSub* CTalent::QueryTalentSub(OBJID idType)
{
	TALENTSUB_MAP::iterator iter = m_mapTalentSub.find(idType);
	if(iter != m_mapTalentSub.end())
		return iter->second;
	return NULL;
}

bool CTalent::ClearTalentSub()
{
	for(TALENTSUB_MAP::iterator iter = m_mapTalentSub.begin(); iter != m_mapTalentSub.end(); iter++)
	{
		if(iter->second)
		{
			iter->second->Release();
			iter->second = NULL;
		}
	}
	m_mapTalentSub.clear();
	return true;
}

bool CTalent::Part86()
{
	return true;
}

void CTalent::OnTimer(DWORD dwTimeNow)
{
	if(m_mapTalentSub.size() > 0)
	{
		for(TALENTSUB_MAP::iterator iter = m_mapTalentSub.begin(); iter != m_mapTalentSub.end(); iter++)
		{
			if(iter->second) iter->second->OnTimer(dwTimeNow);
		}
	}
}

bool CTalent::ForgetTalent(OBJID idType)
{
	CHECKF(m_pOwner && m_pEudemon);

	int nSort = 0;
	CTalentTypeData* pData = TalentTypeSet()->GetObj(idType);
	if(pData)
	{
		nSort = pData->GetInt(1);
		EFFECT_MAP::iterator iter = m_mapEffect.find(nSort);
		if(iter != m_mapEffect.end())
			m_mapEffect.erase(iter);
	}

	TALENTSUB_MAP::iterator it = m_mapTalentSub.find(idType);
	if(it != m_mapTalentSub.end())
	{
		if(it->second)
		{
			it->second->Release();
		}
		it->second = NULL;
		m_mapTalentSub.erase(it);
	}
	ClearTalentInfo(idType);

	int nPos = 0;
	if(m_pEudemon->GetInt(0x7C) == idType)	{ m_pEudemon->SetInt(0x7C, 0xFF, false);	nPos = 1; }
	if(m_pEudemon->GetInt(0x7D) == idType)	{ m_pEudemon->SetInt(0x7D, 0xFF, false);	nPos = 2; }
	if(m_pEudemon->GetInt(0x7E) == idType)	{ m_pEudemon->SetInt(0x7E, 0xFF, false);	nPos = 3; }
	if(m_pEudemon->GetInt(0x82) == idType)	{ m_pEudemon->SetInt(0x82, 0xFF, false);	nPos = 4; }
	if(m_pEudemon->GetInt(0x83) == idType)	{ m_pEudemon->SetInt(0x83, 0xFF, false);	nPos = 5; }

	::MyLogSave("gmlog/eudemon_deltalent", "eud_id:%u eud_name:%s ownerid:%u talent_type:%u talent_sort:%u talent_pos:%d",
				m_pEudemon->GetID(), m_pEudemon->GetName(), m_pOwner->GetID(), idType, nSort, nPos);
	return true;
}

TALENT_INFO* CTalent::FindTalentInfo(OBJID idType)
{
	for(int i = 0; i < TALENT_AMOUNT; i++)
	{
		TALENT_INFO* pInfo = &m_setInfo[i];
		if(pInfo && pInfo->idType == idType)
			return pInfo;
	}
	return NULL;
}

TALENT_INFO* CTalent::GetTalentInfoBySort(int nSort)
{
	if(nSort != TALENTSORT_BEST)
		return NULL;

	int nPower	= 0;
	int nIndex	= -1;
	for(int i = 0; i < TALENT_AMOUNT; i++)
	{
		TALENT_INFO* pInfo = &m_setInfo[i];
		if(pInfo && pInfo->nSort == nSort && pInfo->nPower >= nPower)
		{
			nPower	= pInfo->nPower;
			nIndex	= i;
		}
	}
	if(nIndex != -1)
		return GetTalentInfo(nIndex);

	return NULL;
}

TALENT_INFO* CTalent::GetTalentInfo(int nIndex)
{
	CHECKF(nIndex >= 0 && nIndex < 5);
	return &m_setInfo[nIndex];
}

void CTalent::SetTalent(int nIndex, OBJID idType)
{
	TALENT_INFO* pInfo = GetTalentInfo(nIndex);
	if(!pInfo)
		return;

	CTalentTypeData* pData = TalentTypeSet()->GetObj(idType);
	IF_OK(pData)
	{
		pInfo->idType	= idType;
		pInfo->nSort	= pData->GetInt(1);
		pInfo->nPower	= pData->GetInt(10);
	}
}
