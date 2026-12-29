#include <time.h>
#include "AllMsg.h"
#include "MsgServerInfo.h"

CMsgServerInfo::CMsgServerInfo()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgServerInfo::~CMsgServerInfo()
{

}

BOOL CMsgServerInfo::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_SERVERINFO != this->GetType())
		return false;

	return true;
}

void CMsgServerInfo::Process(void *pInfo)
{
	DEBUG_TRY
	if(m_pInfo->usAction != _SERVERINFO_TIME)
	{
		char szMsg[1024];
		sprintf(szMsg, "CMsgServerInfo:Error Action=%d", m_pInfo->usAction);
		LOGWARNING(szMsg);
		return;
	}

	m_pInfo->dwServerTime	= time(NULL);
	m_pInfo->dwTimeZone		= GetZoneSecs(m_pInfo->dwServerTime);
	SendMsg(this);
	DEBUG_CATCH("CMsgServerInfo::Process")
}

long CMsgServerInfo::GetZoneSecs(time_t tServer)
{
	tm* pTm = localtime(&tServer);
	return _timezone + ((pTm && pTm->tm_isdst > 0) ? _dstbias : 0);
}
