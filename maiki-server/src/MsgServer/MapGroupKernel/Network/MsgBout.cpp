#include "AllMsg.h"
#include "MsgBout.h"
#include "MapGroup.h"
#include "Bout.h"
#include "User.h"
#include "UserManager.h"
CMsgBout::CMsgBout()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgBout::~CMsgBout()
{
}
BOOL CMsgBout::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;
	if(_MSG_BOUT != this->GetType())
		return false;
	return true;
}
bool CMsgBout::Create(OBJID idInviter, OBJID idBeInviter, UCHAR ucAction, int nPos00X, int nPos00Y, int nPos11X, int nPos11Y)
{
	CHECKF(ucAction);

	this->Init();

	m_pInfo->ucAction		= ucAction;
	m_pInfo->idInviter		= idInviter;
	m_pInfo->idBeInviter	= idBeInviter;
	m_pInfo->nPos00X		= nPos00X;
	m_pInfo->nPos00Y		= nPos00Y;
	m_pInfo->nPos11X		= nPos11X;
	m_pInfo->nPos11Y		= nPos11Y;

	m_unMsgType	=_MSG_BOUT;
	m_unMsgSize	=sizeof(MSG_Info);

	return true;
}

void CMsgBout::Process(void* pInfo)
{
	CUser* pUser = UserManager()->GetUser(this);
	if(!pUser)
		return;

	try {
	switch(m_pInfo->ucAction)
	{
	case BOUT_MSG_INVITE:
		MapGroup(m_idProcess)->GetBout()->Invite(m_pInfo->idInviter, m_pInfo->idBeInviter);
		break;
	case BOUT_MSG_ACCEPT:
		MapGroup(m_idProcess)->GetBout()->Accept(m_pInfo->idBeInviter, m_pInfo->idInviter);
		break;
	case BOUT_MSG_REFUSE:
		MapGroup(m_idProcess)->GetBout()->Refuse(m_pInfo->idBeInviter, m_pInfo->idInviter);
		break;
	case BOUT_MSG_GIVEUP:
		MapGroup(m_idProcess)->GetBout()->Finish(pUser->GetID(), pUser->GetBoutTargetID(), pUser->GetBoutType(), 1, 3);
		break;
	}
	}catch(...)
	{
		::LogSave("switch(MSGBOUT) Action [%d], id [%u], data [%u] ", m_pInfo->ucAction, m_pInfo->idInviter, m_pInfo->idBeInviter);
	}
}
