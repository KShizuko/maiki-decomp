#include "AllMsg.h"
#include "Hero.h"
#include "FeatureHub.h"
#include "BaseFunc.h"

CMsg2065::CMsg2065()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg2065::~CMsg2065()
{

}

BOOL CMsg2065::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE2065 == this->GetType();
}

void CMsg2065::Process(void* pInfo)
{
	switch (m_pInfo->usAction)
	{
	case VTIME_LOGIN:
		g_objHero.m_bSceneColorDirty	=1;
		if (FeatureHubQuery()->GetData4B0())
		{
			::WriteTimeLog("vt.log", "VTIME_LOGIN");
			::WriteTimeLog("vtDay.log", "=======Login=====");
		}
		break;
	case VTIME_SUNRISE:
		g_objHero.m_bSceneColorDirty	=1;
		if (FeatureHubQuery()->GetData4B0())
		{
			::WriteTimeLog("vt.log", "VTIME_SUNRISE");
			::WriteTimeLog("vtDay.log", "=======SunRise=====");
		}
		break;
	case VTIME_SUNSET:
		g_objHero.m_bSceneColorDirty	=1;
		if (FeatureHubQuery()->GetData4B0())
		{
			::WriteTimeLog("vt.log", "VTIME_SUNSET");
			::WriteTimeLog("vtDay.log", "=======SunSet=====");
		}
		break;
	case VTIME_UPDATE:
		g_objHero.m_bSceneColorDirty	=1;
		if (FeatureHubQuery()->GetData4B0())
		{
			::WriteTimeLog("vt.log", "VTIME_UPDATE");
			::WriteTimeLog("vtDay.log", "*****************New Day Star*******************");
		}
		break;
	}

	if (FeatureHubQuery()->GetData4B0())
		::WriteTimeLog("vt.log", "MsgRecv: VTime.usYear: %4u, VTime.ucMonth: %4u, VTime.ucDay: %4u, VTime.usSunrise: %4u, VTime.usSunset: %4u, usData: %4u",
			m_pInfo->usYear, m_pInfo->ucMonth, m_pInfo->ucDay, m_pInfo->usSunrise, m_pInfo->usSunset, m_pInfo->usData);

	g_objHero.SetDayTimes((BYTE)m_pInfo->usYear, m_pInfo->ucMonth, m_pInfo->ucDay, m_pInfo->ucData0C, m_pInfo->usSunrise, m_pInfo->usSunset, m_pInfo->usData);

	if (m_pInfo->usAction == VTIME_UPDATE)
		::PostCmd(CMD_NORMAL + 927, 0);
}
