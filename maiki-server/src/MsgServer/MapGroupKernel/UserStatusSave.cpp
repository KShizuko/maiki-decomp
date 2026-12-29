#include "AllMsg.h"
#include "UserStatusSave.h"
#include "MapGroup.h"
#include "User.h"
#include "Item.h"
#include "BroodPackage.h"

MYHEAP_IMPLEMENTATION(CUserStatusSave,s_heap)

CUserStatusSave::CUserStatusSave()
{
}

CUserStatusSave::~CUserStatusSave()
{
	Clear();
}

int CUserStatusSave::GetEggTime(OBJID idUser, OBJID idItem)
{
	return QueryEggTime(idUser, idItem);
}

bool CUserStatusSave::OnLogin(CUser* pUser)
{
	return RestoreStatus(pUser);
}

bool CUserStatusSave::OnLogout(CUser* pUser)
{
	return SaveStatus(pUser);
}

bool CUserStatusSave::RestoreStatus(CUser* pUser)
{
	if(!pUser)
		return false;

	MAP_USER::iterator it = m_setUser.find(pUser->GetID());
	if(it != m_setUser.end() && it->second.setStatus.size() > 0)
	{
		for(USERSTATUS::MAP_STATUS::iterator iter = it->second.setStatus.begin(); iter != it->second.setStatus.end(); iter++)
		{
			StatusInfoStruct* pInfo = &iter->second;
			if(iter->first == 166)
			{
				int nPass = ::TimeGet(TIME_SECOND) - pUser->GetLastLogout();
				if(nPass < pInfo->nSecs)
				{
					int nSec = pInfo->nSecs - nPass;
					pUser->AttachStatus(iter->first, pInfo->nPower, nSec, pInfo->nTimes, pInfo->dwData0, pInfo->dwData1, 0);
					CMsgName msg;
					IF_OK(msg.CreateHead(NAMEACT_GODTRANSLATE_STATUS, nSec))
						pUser->SendMsg(&msg);
				}
			}
			else
			{
				pUser->AttachStatus(iter->first, pInfo->nPower, pInfo->nSecs, pInfo->nTimes, pInfo->dwData0, pInfo->dwData1, 0);
			}
		}
	}

	EraseUser(pUser->GetID());
	return false;
}

int CUserStatusSave::QueryEggTime(OBJID idUser, OBJID idItem)
{
	MAP_USER::iterator it = m_setUser.find(idUser);
	if(it == m_setUser.end())
		return -1;

	USERSTATUS::MAP_EGG::iterator iter = it->second.setEggTime.find(idItem);
	if(iter == it->second.setEggTime.end())
		return -1;

	return iter->second;
}

bool CUserStatusSave::IsSaved(OBJID idUser)
{
	return m_setUser.find(idUser) != m_setUser.end();
}

bool CUserStatusSave::SaveStatus(CUser* pUser)
{
	if(!pUser)
		return false;

	if(IsSaved(pUser->GetID()))
		return true;

	bool bSave = false;
	USERSTATUS info;
	for(int i = pUser->QueryStatusSet()->GetAmount() - 1; i >= 0; i--)
	{
		IStatus* pStatus = pUser->QueryStatusSet()->GetObjByIndex(i);
		if(pStatus)
		{
			StatusInfoStruct si;
			if(pStatus->GetInfo(&si) && IsSaveStatus(si.nStatus))
			{
				info.setStatus.insert(USERSTATUS::MAP_STATUS::value_type(si.nStatus, si));
				bSave = true;
			}
		}
	}

	CBroodPackage* pPack = pUser->QueryEudBroodPack();
	if(pPack)
	{
		for(int i = pPack->GetAmount() - 1; i >= 0; i--)
		{
			CItem* pItem = pPack->GetItemByIndex(i);
			if(pItem && CItem::IsEudemonEgg(pItem->GetInt(ITEMDATA_TYPE)))
			{
				bSave = true;
				int nLeft = CBroodPackage::GetHatchLeftTime(pItem, 3600);
				info.setEggTime.insert(USERSTATUS::MAP_EGG::value_type(pItem->GetID(), 3600 - nLeft));
			}
		}
	}

	if(bSave)
	{
		info.nKeepMS	= 900000;
		info.tSave		= clock();
		m_setUser.insert(MAP_USER::value_type(pUser->GetID(), info));
	}
	return true;
}

bool CUserStatusSave::EraseUser(OBJID idUser)
{
	MAP_USER::iterator it = m_setUser.find(idUser);
	if(it == m_setUser.end())
		return true;

	it->second.setEggTime.clear();
	it->second.setStatus.clear();
	m_setUser.erase(it);
	return true;
}

bool CUserStatusSave::Clear()
{
	for(MAP_USER::iterator it = m_setUser.begin(); it != m_setUser.end(); it++)
	{
		it->second.setEggTime.clear();
		it->second.setStatus.clear();
	}
	m_setUser.clear();
	return true;
}

bool CUserStatusSave::IsSaveStatus(int nStatus)
{
	switch(nStatus)
	{
	case 43: case 47: case 48: case 49: case 52: case 53:
	case 69: case 70: case 71: case 72: case 73:
	case 133: case 134: case 154: case 158: case 161: case 162: case 164: case 165: case 166:
	case 171: case 172: case 173: case 174: case 182: case 183:
		return true;
	}
	return false;
}

void CUserStatusSave::OnTimer(time_t tCurr)
{
	for(MAP_USER::iterator it = m_setUser.begin(); it != m_setUser.end(); )
	{
		MAP_USER::iterator itNext = it;
		itNext++;
		if(clock() >= it->second.tSave + it->second.nKeepMS)
		{
			it->second.setEggTime.clear();
			it->second.setStatus.clear();
			m_setUser.erase(it);
		}
		it = itNext;
	}
}
