#include "AllMsg.h"
#include "windows.h"
#include "define.h"
#include "I_Role.h"
#include "TimeOut.h"
#include "StatusMore.h"
#include "magic.h"
#include "Role.h"
#include "User.h"
#include "Team.h"
#include "MsgMagicEffect.h"
#include <vector>
using std::vector;

const int	MAX_POISON_LOSE_LIFE			= 200;

MYHEAP_IMPLEMENTATION(CStatusMore,s_heap)
CStatusMore::CStatusMore()
{
	m_pOwner	= NULL;
	m_nStatus	= 0;
}

CStatusMore::~CStatusMore()
{
	if(m_pOwner)
		m_pOwner->ClsStatus(m_nStatus);
}

int CStatusMore::GetPower()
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

bool CStatusMore::GetInfo(StatusInfoStruct* pInfo)
{
	pInfo->nPower	= m_nData;
	pInfo->nStatus	= m_nStatus;
	pInfo->nSecs	= m_tKeep.GetInterval();
	pInfo->nTimes	= m_nTimes;
	pInfo->dwData0	= m_dwData0;
	pInfo->dwData1	= m_dwData1;

	return IsValid();
}

void CStatusMore::OnTimer(DWORD tCurr)
{
	if(!IsValid())
		return ;

	if(!m_tKeep.ToNextTime())
		return ;
	m_nTimes--;

	if(m_nStatus == STATUS_POISON)
	{
		if(m_pOwner->IsAlive())
		{
			int nLoseLife = ::CutOverflow(m_nData, (int)m_pOwner->GetLife() - 1);
			m_pOwner->AddAttrib(_USERATTRIB_LIFE, -1*nLoseLife, SYNCHRO_TRUE);

			CMsgMagicEffect	msg;
			IF_OK(msg.Create(m_pOwner->GetID(), MAGICTYPE_POISON, 0, m_pOwner->GetID(), nLoseLife, m_pOwner->GetDir()))
				m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);

			if(!m_pOwner->IsAlive())
				m_pOwner->BeKill(NULL);
		}
	}
	else if (m_nStatus == STATUS_HEAL)
	{
		if (m_pOwner->IsAlive())
		{
			int nAddLife = ::CutOverflow(m_nData, (int)m_pOwner->GetMaxLife(1)-(int)m_pOwner->GetLife());
			m_pOwner->AddAttrib(_USERATTRIB_LIFE, nAddLife, SYNCHRO_TRUE);

			CMsgMagicEffect	msg;
			IF_OK(msg.Create(m_pOwner->GetID(), MAGICTYPE_HEAL, 0, m_pOwner->GetID(), nAddLife, m_pOwner->GetDir()))
				m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);
		}
	}
	else if (m_nStatus == 73)
	{
		if (m_pOwner->IsAlive())
		{
			vector<OBJID> setBadly;
			for (int i = m_pOwner->QueryStatusSet()->GetAmount()-1; i >= 0; i--)
			{
				IStatus* pStatus = m_pOwner->QueryStatusSet()->GetObjByIndex(i);
				if (CRole::IsBadlyStatus(pStatus->GetID()))
					setBadly.push_back(pStatus->GetID());
			}

			if (setBadly.size())
			{
				int nRand = ::RandGet(setBadly.size());
				CHECK(nRand < setBadly.size());

				m_pOwner->DetachStatus(setBadly[nRand]);

				CMsgMagicEffect	msg;
				IF_OK(msg.Create(m_pOwner->GetID(), MAGICTYPE_DETACH_BADLY_STATUS, 0 , m_pOwner->GetID() , m_pOwner->GetDir() ))
					m_pOwner->BroadcastRoomMsg(&msg, INCLUDE_SELF);
			}
		}
	}
}

bool CStatusMore::ChangeData(int nPower, int nSecs, int nTimes, DWORD dwData0, DWORD dwData1)
{
	CHECKF(nSecs > 0 && nTimes > 0);

			m_nData		= nPower;
			m_dwData0	= dwData0;		m_dwData1	= dwData1;
			m_tKeep.SetInterval(nSecs);
			m_nTimes	= nTimes;
		return true;
}

bool CStatusMore::ToFlash()
{
	if(!IsValid())
		return false;

	if(!m_bFlash && m_nTimes <= (STATUS_FLASH_REMAIN_MS/1000) / m_tKeep.GetInterval())
	{
		m_bFlash = true;
		return true;
	}

	return false;
}
