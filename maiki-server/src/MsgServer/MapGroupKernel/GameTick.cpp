#include "windows.h"
#include "GameTick.h"
#include "MsgTick.h"
#include "User.h"
#include "UserManager.h"
#include "MapGroup.h"

bool CGameTick::Create(CUser* pUser, DWORD dwData)
{
	CHECKF(pUser);
	m_pUser		= pUser;
	m_dwPart2	= dwData;
	Reset();
	return true;
}

void CGameTick::Reset()
{
	m_dwLastSend	= 0;
	m_dwLastStamp	= 0;
	m_nPunish		= 0;
}

void CGameTick::SendTick()
{
	CHECK(m_pUser);

	DWORD	dwTime	= ::TimeGet(TIME_MILLISECOND, 0);
	m_setTick.push_back(dwTime);
	m_dwLastSend	= dwTime;

	CMsgTick	msg;
	if(msg.Create(m_pUser->GetID()))
		m_pUser->SendMsg(&msg);
}

void CGameTick::OnTimer()
{
	if(m_nPunish)
		return;

	if(m_dwLastSend == 0)
	{
		SendTick();
		return;
	}

	DWORD	dwDelay	= ::TimeGet(TIME_MILLISECOND, 0) - m_dwLastSend;
	if(dwDelay < 10000)
		return;

	if(dwDelay < 20000)
	{
		if(m_setTick.size() < 6)
			SendTick();
		else
		{
			m_nPunish	= 1;
			Punish(1);
		}
		return;
	}

	Reset();
	LOGWARNING("Server too slow, player [%s]'s TICK cleared.", m_pUser->GetName());
	SendTick();
}

void CGameTick::ProcessTick(DWORD dwClientStamp)
{
	DWORD	dwNow		= ::TimeGet(TIME_MILLISECOND, 0);
	DWORD	dwOldStamp	= m_dwLastStamp;
	m_dwLastStamp		= dwClientStamp;
	if(dwOldStamp == 0)
		return;

	if(dwClientStamp < dwOldStamp)
	{
		m_nPunish	= 3;
		Punish(3);
		return;
	}

	CHECK(m_setTick.size() >= 2);

	DWORD	dwSpan	= dwNow - m_setTick[0];
	if(dwSpan + dwSpan*5/100 < dwClientStamp - dwOldStamp)
	{
		m_nPunish	= 2;
		Punish(2);
		return;
	}

	m_setTick.pop_front();
}

void CGameTick::Punish(int nType)
{
	CHECK(m_pUser);
	switch(nType)
	{
	case 1:
		UserManager()->KickOutSocket(m_pUser->GetSocketID(), "tick not feedback");
		break;
	case 2:
		::GmLogSave("Player (%s) uses a speed hack.", m_pUser->GetName());
		m_pUser->SendSysMsg("The client network connection is abnormal; the system has closed the connection.");
		UserManager()->KickOutSocket(m_pUser->GetSocketID(), "speed hack");
		break;
	case 3:
		UserManager()->KickOutSocket(m_pUser->GetSocketID(), "Ridiculous time stamp");
		break;
	}
}
