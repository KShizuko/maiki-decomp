#include "windows.h"
#include "define.h"
#include "I_Role.h"
#include "TimeOut.h"
#include "myheap.h"
#include "StatusMore.h"
#include "StatusOnce.h"
#include "MapGroup.h"
#include "MsgUserAttrib.h"
#include "User.h"

MYHEAP_IMPLEMENTATION(CStatusOnce,s_heap)
CStatusOnce::CStatusOnce()
{
	m_pOwner	= NULL;
	m_nStatus	= 0;
}

CStatusOnce::~CStatusOnce()
{
	if(m_pOwner)
		m_pOwner->ClsStatus(m_nStatus);
}

int CStatusOnce::GetPower()
{
	if (m_nStatus >= STATUS_TEAM_BEGIN && m_nStatus <= STATUS_TEAM_END)
	{
		CUser* pUser = m_pOwner->QueryOwnerUser();
		if (pUser)
		{
			CTeam* pTeam = pUser->GetTeam();
			if (pTeam)
			{
				int nAddPercent = __max(0, (pTeam->GetMemberAmount()-TEAM_STATUS_REQ_ROLES)*10);
				int nPower = m_nData * (100 + nAddPercent) / 100;
				return nPower;
			}
		}
	}
	return m_nData;
}

bool CStatusOnce::GetInfo(StatusInfoStruct* pInfo)
{
	pInfo->nPower	= m_nData;
	pInfo->nStatus	= m_nStatus;
	pInfo->nSecs	= m_tKeep.GetRemain()/1000;
	pInfo->nTimes	= 0;
	pInfo->dwData0	= m_dwData0;
	pInfo->dwData1	= m_dwData1;

	return IsValid();
}

bool CStatusOnce::ChangeData(int nPower, int nSecs, int nTimes, DWORD dwData0, DWORD dwData1)
{
	CHECKF(nSecs > 0 && nTimes == 0);

			m_nData		= nPower;
			m_dwData0	= dwData0;		m_dwData1	= dwData1;
			m_tKeep.SetInterval(nSecs*1000);
			m_tKeep.Update();
		return true;
}

bool CStatusOnce::IncTime(int nMilliSecs, int nLimit)
{
	int nInterval = __min(nMilliSecs+m_tKeep.GetRemain(), nLimit);
	m_tKeep.SetInterval(nInterval);
	m_tKeep.Update();
	return true;
}

bool CStatusOnce::ToFlash()
{
	if(!IsValid())
		return false;

	if(!m_bFlash && m_tKeep.GetRemain() <= STATUS_FLASH_REMAIN_MS)
	{
		m_bFlash = true;
		return true;
	}

	return false;
}

void CStatusOnce::OnTimer(DWORD tCurr)
{
	if(!IsValid())
		return ;

	if ((m_nStatus >= STATUS_TEAM_BEGIN && m_nStatus <= STATUS_TEAM_END)
		&& m_pOwner && m_tInterval.ToNextTime())
	{
		CUser* pUser = NULL;
		m_pOwner->QueryObj(OBJ_USER, IPP_OF(pUser));
		if (pUser)
		{
			CTeam* pTeam = pUser->GetTeam();
			if (pTeam)
			{
				if (pTeam->GetLeader() == pUser->GetID())
				{
					StatusInfoStruct	info;
					this->GetInfo(&info);
					pTeam->AttachMemberStatus(info.nStatus, info.nPower, info.nSecs, info.nTimes, pUser->GetID());
				}
			}
		}

		switch (m_nStatus)
		{
		case	STATUS_TEAMHEALTH:
			{
				if (m_pOwner->GetLife() < m_pOwner->GetMaxLife(1))
					m_pOwner->AddAttrib(_USERATTRIB_LIFE, this->GetPower(), SYNCHRO_TRUE);
				if (m_pOwner->GetMana() < m_pOwner->GetMaxMana())
					m_pOwner->AddAttrib(_USERATTRIB_MANA, this->GetPower(), SYNCHRO_TRUE);
			}
			break;
		}
	}
}
