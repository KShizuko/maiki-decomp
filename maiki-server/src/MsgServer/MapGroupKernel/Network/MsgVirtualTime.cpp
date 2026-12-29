#include "MsgVirtualTime.h"
CMsgVirtualTime::CMsgVirtualTime()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgVirtualTime::~CMsgVirtualTime()
{

}

BOOL CMsgVirtualTime::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_VIRTUALTIME != this->GetType())
		return false;

	return true;
}
bool CMsgVirtualTime::Create(USHORT usAction, const VTIME_DAY* pVTime, USHORT usData)
{
	CHECKF(pVTime);

	m_unMsgType	=_MSG_VIRTUALTIME;
	m_unMsgSize	=sizeof(MSG_Info);

	m_pInfo->usAction		= usAction;
	m_pInfo->usData			= usData;
	m_pInfo->ucDay			= pVTime->ucDay;
	m_pInfo->ucMonth		= pVTime->ucMonth;
	m_pInfo->usYear			= pVTime->usYear;
	m_pInfo->ucSolarTerm	= pVTime->ucSolarTerm;
	m_pInfo->usSunrise		= pVTime->usSunrise;
	m_pInfo->usSunset		= pVTime->usSunset;
	return true;
}
void CMsgVirtualTime::Process(void* pInfo)
{
	ASSERT(!"CMsgVirtualTime::Process");
}
