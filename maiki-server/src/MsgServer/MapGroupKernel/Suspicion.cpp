#include "windows.h"
#include "define.h"
#include "Suspicion.h"
#include "SuspicionMgr.h"
#include "I_mydb.h"
#include "User.h"
#include "MapGroup.h"

char	szSusEventTable[]		= "cq_suspicion_event";
char	szPunishStatusTable[]	= "cq_punish_status";
MYHEAP_IMPLEMENTATION(CSuspicion,s_heap)
CSuspicion::CSuspicion()
{
	m_nTimerSecs	= 0;	m_nTimerStamp	= 0;	m_pIpEvent	= NULL;
}
CSuspicion::~CSuspicion()
{
	ReleaseEvents();
	ReleaseStatus();
	if(m_pIpEvent)
	{ delete m_pIpEvent; m_pIpEvent = NULL; }
}

bool CSuspicion::Create(CUser* pUser)
{
	CHECKF(pUser);

	m_pOwner = pUser;
	IF_NOT(this->LoadSusEvent())
		return false;
	IF_NOT(this->LoadPunishStatus())
		return false;

	return true;
}

bool CSuspicion::LoadSusEvent()
{
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s WHERE user_id=%u", "cq_suspicion_event", m_pOwner->GetID());
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			CSusEventData* pEvent = CSusEventData::CreateNew();
			CHECKF(pEvent);

			IF_NOT(pEvent->Create(pRes))
				return false;

			AddSusEvent(pEvent);
			pRes->MoveNext();
		}
	}

	ClearOverdueEvents();
	return true;
}

bool CSuspicion::LoadPunishStatus()
{
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s WHERE (owner_type=0 AND owner_id=%u) OR (owner_type=1 AND owner_id=%u)", "cq_punish_status", m_pOwner->GetID(), m_pOwner->GetAccountID());
	CAutoPtr<IRecordset> pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			CPunishStatusData* pData = CPunishStatusData::CreateNew();
			CHECKF(pData);

			IF_NOT(pData->Create(pRes))
				return false;

			m_setStatus.push_back(pData);
			pRes->MoveNext();
		}
	}

	ClearOverdueStatus(false);
	CheckAllStatus();
	return true;
}

void CSuspicion::ReleaseEvents()
{
	for(int i = 0; i < m_setEvent.size(); i++)
	{
		CSusEventData* pEvent = m_setEvent[i];
		SAFE_RELEASE(pEvent);
	}
}
void CSuspicion::ReleaseStatus()
{
	for(int i = 0; i < m_setStatus.size(); i++)
	{
		CPunishStatusData* pData = m_setStatus[i];
		SAFE_RELEASE(pData);
	}
}

void CSuspicion::OnTimer()
{
	if(m_nTimerStamp == 0)
	{
		m_nTimerSecs	= 600;	m_nTimerStamp	= clock()/1000;
		return;
	}
	if(clock()/1000 >= m_nTimerStamp + m_nTimerSecs)
	{	m_nTimerStamp	= clock()/1000;	ClearOverdueEvents();	ClearOverdueStatus(true);	}
}

bool CSuspicion::AddSuspicion(OBJID idUser, OBJID idTarget, int nType, DWORD dwSeconds, LPCTSTR lpcszMsg)
{
	CHECKF(m_pOwner);
	CHECKF(m_pOwner->GetID() == idUser);
	CHECKF(dwSeconds);
	CHECKF(lpcszMsg);

	if(nType == SUSPICION_IP)
	{
		if(!m_pIpEvent)
			m_pIpEvent = new SUS_EVENT_INFO;
		m_pIpEvent->idUser		= idUser;
		m_pIpEvent->idTarget	= idTarget;
		m_pIpEvent->usType		= SUSPICION_IP;
		m_pIpEvent->dwEndTime	= 0;
		SafeCopy(m_pIpEvent->szMsg, lpcszMsg, 255);
		return true;
	}

	bool bNew = true;
	CSusEventData* pEvent = NULL;
	if(nType == SUSPICION_TRADE_SUM || nType == SUSPICION_PARTNER || nType == SUSPICION_ACTION2 || nType == SUSPICION_EMONEY || nType == SUSPICION_SUSPECT_IP)
	{
		pEvent = TakeEvent(nType, idTarget);
		if(pEvent)
			bNew = false;
	}

	if(!pEvent)
	{
		pEvent = CSusEventData::CreateNew();
		CHECKF(pEvent);

		IF_NOT(pEvent->Create( Database(), ID_NONE))
		{
			SAFE_RELEASE(pEvent);
			return false;
		}
	}

	DWORD dwEndTime = ::TimeGet(TIME_MINUTE, dwSeconds);
	pEvent->SetInt(SUSEVENTDATA_UserID, idUser);
	pEvent->SetInt(SUSEVENTDATA_TargetID, idTarget);
	pEvent->SetInt(SUSEVENTDATA_Suspicion, nType);
	pEvent->SetInt(SUSEVENTDATA_EndTime, dwEndTime);
	pEvent->SetStr(SUSEVENTDATA_Msg, lpcszMsg, 255);
	if(bNew)
	{
		if(!pEvent->InsertRecord())
		{
			SAFE_RELEASE(pEvent);
			return false;
		}
	}
	else
	{
		pEvent->Update();
	}
	IF_NOT(this->AddSusEvent(pEvent))
	{
		SAFE_RELEASE(pEvent);
		return false;
	}
	return true;
}

bool CSuspicion::HasEvent(int nType, OBJID idTarget)
{
	if(nType == SUSPICION_IP)
		return m_pIpEvent != NULL;
	return FindEvent(nType, idTarget) != NULL;
}

bool CSuspicion::AddSusEvent(CSusEventData* pEvent)
{
	CHECKF(pEvent);

	EVENT_SET::iterator it = m_setEvent.begin();
	for(; it != m_setEvent.end(); it++)
	{
		if((*it)->GetInt(SUSEVENTDATA_Suspicion) > pEvent->GetInt(SUSEVENTDATA_Suspicion))
			break;
		if((*it)->GetInt(SUSEVENTDATA_Suspicion) == pEvent->GetInt(SUSEVENTDATA_Suspicion)
				&& (*it)->GetInt(SUSEVENTDATA_EndTime) > pEvent->GetInt(SUSEVENTDATA_EndTime))
			break;
	}
	m_setEvent.insert(it, pEvent);
	return true;
}

CSusEventData* CSuspicion::TakeEvent(int nType, OBJID idTarget)
{
	for(int i = 0; i < m_setEvent.size(); i++)
	{
		CSusEventData* pEvent = m_setEvent[i];
		if(pEvent && pEvent->GetInt(SUSEVENTDATA_Suspicion) == nType
				&& (idTarget == ID_NONE || pEvent->GetInt(SUSEVENTDATA_TargetID) == idTarget))
		{
			m_setEvent.erase(m_setEvent.begin() + i);
			return pEvent;
		}
	}
	return NULL;
}

CSusEventData* CSuspicion::FindEvent(int nType, OBJID idTarget)
{
	for(int i = 0; i < m_setEvent.size(); i++)
	{
		CSusEventData* pEvent = m_setEvent[i];
		if(pEvent && pEvent->GetInt(SUSEVENTDATA_Suspicion) == nType
				&& (idTarget == ID_NONE || pEvent->GetInt(SUSEVENTDATA_TargetID) == idTarget))
			return pEvent;
	}
	return NULL;
}

bool CSuspicion::CheckTradeSum(OBJID idTarget, DWORD* pSum)
{
	DWORD dwSum = 0;
	DWORD dwMax = 0;
	for(int i = 0; i < m_setEvent.size(); i++)
	{
		CSusEventData* pEvent = m_setEvent[i];
		if(pEvent && pEvent->GetInt(SUSEVENTDATA_Suspicion) == SUSPICION_TRADE_IP && pEvent->GetInt(SUSEVENTDATA_TargetID) == idTarget)
		{
			DWORD dwValue = 0, dwData = 0;
			if(sscanf(pEvent->GetStr(SUSEVENTDATA_Msg), "%u,%u", &dwValue, &dwData) == 2)
			{
				dwSum += dwValue;
				dwMax = (dwData < dwMax) ? dwMax : dwData;
			}
		}
	}

	if(dwSum >= 100)
	{
		*pSum = dwSum;
		return true;
	}
	if(dwMax > 0 && dwSum*100/dwMax > 75)
	{
		*pSum = dwSum;
		return true;
	}
	return false;
}

void CSuspicion::CollectTypes(CSusPunishSet::SUS_SET& setSus)
{
	if(m_pIpEvent)
		setSus[m_pIpEvent->usType]++;

	for(int i = 0; i < m_setEvent.size(); i++)
	{
		CSusEventData* pEvent = m_setEvent[i];
		if(pEvent)
			setSus[pEvent->GetInt(SUSEVENTDATA_Suspicion)]++;
	}
}

bool CSuspicion::FillPunishInfo(CSusPunishData* pPunishData, SUSPICION_PUNISH_INFO* pOutInfo)
{
	CHECKF(pPunishData);
	CHECKF(pOutInfo);

	int nIndex = -1;
	for(int i = 0; i < SUSPICION_PUNISH_PAIRS; i++)
	{
		USHORT usType = pPunishData->GetInt((SUSPUNISHDATA)(SUSPUNISHDATA_SUSPICION1 + i));
		if(usType > SUSPICION_NONE && usType < SUSPICION_LIMIT)
		{
			if(usType == SUSPICION_IP)
			{
				if(m_pIpEvent)
				{
					nIndex++;
					pOutInfo->setSus[nIndex].usType = usType;
					SafeCopy(pOutInfo->setSus[nIndex].szMsg, m_pIpEvent->szMsg, 255);
				}
			}
			else
			{
				CSusEventData* pData = TakeEvent(usType, ID_NONE);
				if(pData)
				{
					nIndex++;
					pOutInfo->setSus[nIndex].usType = usType;
					SafeCopy(pOutInfo->setSus[nIndex].szMsg, pData->GetStr(SUSEVENTDATA_Msg), 255);
					pData->DeleteRecord();
					SAFE_RELEASE(pData);
				}
			}
		}
	}

	if(nIndex == -1)
		return false;

	pOutInfo->idUser	= m_pOwner->GetID();
	pOutInfo->idAccount	= m_pOwner->GetAccountID();
	SafeCopy(pOutInfo->szName, m_pOwner->GetName(), _MAX_NAMESIZE);
	return true;
}

bool CSuspicion::AddPunishStatus(int nPunishStatus, DWORD dwSeconds, bool bSend)
{
	CHECKF(m_pOwner);
	CHECKF(dwSeconds);

	DWORD dwYYMMDDHHmm = ::TimeGet(TIME_MINUTE, dwSeconds);
	bool bNew = true;
	CPunishStatusData* pStatus = TakeStatus(nPunishStatus);
	if(pStatus)
	{
		bNew = false;
		dwYYMMDDHHmm = __max(dwYYMMDDHHmm, (DWORD)pStatus->GetInt(PUNISHSTATUS_EndTime));
	}
	else
	{
		pStatus = CPunishStatusData::CreateNew();
		CHECKF(pStatus);

		IF_NOT(pStatus->Create( Database(), ID_NONE))
		{
			SAFE_RELEASE(pStatus);
			return false;
		}
	}

	OBJID idAccount = m_pOwner->GetAccountID();
	pStatus->SetInt(PUNISHSTATUS_OwnerType, 1);
	pStatus->SetInt(PUNISHSTATUS_OwnerID, idAccount);
	pStatus->SetInt(PUNISHSTATUS_PunishStatus, nPunishStatus);
	pStatus->SetInt(PUNISHSTATUS_EndTime, dwYYMMDDHHmm);
	if(bNew)
	{
		if(!pStatus->InsertRecord())
		{
			SAFE_RELEASE(pStatus);
			return false;
		}
	}
	else
	{
		pStatus->Update();
	}
	m_setStatus.push_back(pStatus);

	if(bSend && IsSendStatus(nPunishStatus))
	{
	}

	CheckStatus(pStatus);
	return true;
}

DWORD CSuspicion::GetStatusMask()
{
	DWORD dwMask = 0;
	for(int i = 0; i < m_setStatus.size(); i++)
	{
		CPunishStatusData* pStatus = m_setStatus[i];
		if(pStatus && pStatus->GetInt(PUNISHSTATUS_PunishStatus) > 0)
			dwMask |= 1 << (pStatus->GetInt(PUNISHSTATUS_PunishStatus) - 1);
	}
	return dwMask;
}

CPunishStatusData* CSuspicion::TakeStatus(int nPunishStatus)
{
	for(int i = 0; i < m_setStatus.size(); i++)
	{
		CPunishStatusData* pStatus = m_setStatus[i];
		if(pStatus && pStatus->GetInt(PUNISHSTATUS_PunishStatus) == nPunishStatus)
		{
			m_setStatus.erase(m_setStatus.begin() + i);
			return pStatus;
		}
	}
	return NULL;
}

CPunishStatusData* CSuspicion::FindStatus(int nPunishStatus)
{
	for(int i = 0; i < m_setStatus.size(); i++)
	{
		CPunishStatusData* pStatus = m_setStatus[i];
		if(pStatus && pStatus->GetInt(PUNISHSTATUS_PunishStatus) == nPunishStatus)
			return pStatus;
	}
	return NULL;
}

void CSuspicion::CheckStatus(CPunishStatusData* pStatus)
{
	CHECK(m_pOwner);
	CHECK(pStatus);

	if(pStatus->GetInt(PUNISHSTATUS_PunishStatus) == 1)
		SuspicionMgr()->KickOut(m_pOwner, false);
}

void CSuspicion::CheckAllStatus()
{
	for(int i = 0; i < m_setStatus.size(); i++)
		CheckStatus(m_setStatus[i]);
}

bool CSuspicion::IsSendStatus(int nPunishStatus)
{
	return nPunishStatus != 1;
}

void CSuspicion::ClearOverdueEvents()
{
	DWORD dwNow = ::TimeGet(TIME_MINUTE);
	for(int i = m_setEvent.size() - 1; i >= 0; i--)
	{
		CSusEventData* pData = m_setEvent[i];
		if(pData && dwNow >= (DWORD)pData->GetInt(SUSEVENTDATA_EndTime))
		{
			m_setEvent.erase(m_setEvent.begin() + i);
			pData->DeleteRecord();
			SAFE_RELEASE(pData);
		}
	}
}

void CSuspicion::ClearOverdueStatus(bool bSend)
{
	CHECK(m_pOwner);

	DWORD dwNow = ::TimeGet(TIME_MINUTE);
	STATUS_SET	setDel;
	for(int i = m_setStatus.size() - 1; i >= 0; i--)
	{
		CPunishStatusData* pStatus = m_setStatus[i];
		if(pStatus && dwNow >= (DWORD)pStatus->GetInt(PUNISHSTATUS_EndTime))
		{
			setDel.push_back(pStatus);
			m_setStatus.erase(m_setStatus.begin() + i);
		}
	}

	if(setDel.size() == 0)
		return;

	for(int j = 0; j < setDel.size(); j++)
	{
		CPunishStatusData* pStatus = setDel[j];
		if(pStatus)
		{
			pStatus->DeleteRecord();
			SAFE_RELEASE(pStatus);
		}
	}
}
