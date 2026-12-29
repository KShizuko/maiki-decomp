#include "AllMsg.h"
#include "MsgTaskLog.h"
#include "MapGroup.h"
#include "UserManager.h"

CMsgTaskLog::CMsgTaskLog()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_unMsgType	=_MSG_TASKLOG;
}

CMsgTaskLog::~CMsgTaskLog()
{
}

void CMsgTaskLog::Process(void *pInfo)
{
	CUserPtr pUser = UserManager()->GetUser(this);
	CHECK(pUser);
}
