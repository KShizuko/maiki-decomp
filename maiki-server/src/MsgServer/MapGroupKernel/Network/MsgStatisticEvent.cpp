#include "AllMsg.h"
#include "MsgStatisticEvent.h"
#include "MapGroup.h"
#include "User.h"
#include "Statistic.h"
#include "UserManager.h"
CMsgStatisticEvent::CMsgStatisticEvent()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgStatisticEvent::~CMsgStatisticEvent()
{
}
BOOL CMsgStatisticEvent::Create(OBJID idUser, OBJID idEvent, int nData, UCHAR ucAction, USHORT usPage)
{
	if(idUser == ID_NONE)
		return false;

	this->Init();
	m_unMsgSize	=sizeof(MSG_Info)-sizeof(ST_STATT_EVENT);
	m_unMsgType	=_MSG_STATISTICEVENT;
	m_pInfo->idUser		= idUser;
	m_pInfo->ucAmount	= 0;
	m_pInfo->ucAction	= ucAction;
	m_pInfo->usPage		= usPage;
	if(idEvent > 0)
	{
		m_unMsgSize	+= sizeof(ST_STATT_EVENT);
		m_pInfo->setEvent[m_pInfo->ucAmount].idEvent	= idEvent;
		m_pInfo->setEvent[m_pInfo->ucAmount].nData		= nData;
		m_pInfo->ucAmount++;
	}
	return true;
}
BOOL CMsgStatisticEvent::Append(OBJID idEvent, int nData)
{
	CHECKF(idEvent > 0);
	CHECKF(m_unMsgSize + sizeof(ST_STATT_EVENT) < MAX_PACKETSIZE);

	m_unMsgSize	+= sizeof(ST_STATT_EVENT);
	m_pInfo->setEvent[m_pInfo->ucAmount].idEvent	= idEvent;
	m_pInfo->setEvent[m_pInfo->ucAmount].nData		= nData;
	m_pInfo->ucAmount++;
	return true;
}
BOOL CMsgStatisticEvent::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_STATISTICEVENT != this->GetType())
		return false;

	return true;
}
void CMsgStatisticEvent::Process(void* pInfo)
{
	CUser* pUser = UserManager()->GetUser(this);
	if(!pUser)
		return;

	try {
	pUser->QueryStatistic()->SendEvent(m_pInfo->ucAction, m_pInfo->setEvent[0].idEvent, m_pInfo->usPage, 0);
	}catch(...)
	{
		::LogSave("switch(MSGSTATISTICEVENT) Action [%d], id [%u] ", m_pInfo->ucAction, m_pInfo->idUser);
	}
}
