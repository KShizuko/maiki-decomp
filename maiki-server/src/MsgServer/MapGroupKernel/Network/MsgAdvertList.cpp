#include "AllMsg.h"
#include "MsgAdvertList.h"

CMsgAdvertList::CMsgAdvertList()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgAdvertList::~CMsgAdvertList()
{
}
BOOL CMsgAdvertList::Create(char* pbufMsg, DWORD dwMsgSize)
{
	ASSERT(!"CMsgAdvertList::Create");
	return false;
}

bool CMsgAdvertList::Create(DWORD nPage, WORD nPart, WORD nBoard)
{
	this->Init();
	m_pInfo->usBoard	= nBoard;
	m_pInfo->nPage		= nPage;
	m_pInfo->usPart		= nPart;
	m_pInfo->sAmount	= 0;

	m_unMsgType	=_MSG_ADVERTLIST;
	m_unMsgSize	=sizeof(MSG_Info) - sizeof(ADVERTLIST_INFO);
	return true;
}

bool CMsgAdvertList::Append(const ADVERTLIST_INFO* pInfo)
{
	m_pInfo->setInfo[m_pInfo->sAmount]	= *pInfo;
	m_pInfo->sAmount++;
	m_unMsgSize	+= sizeof(ADVERTLIST_INFO);
	CHECKF(m_unMsgSize <= _MAX_MSGSIZE);

	return true;
}

void CMsgAdvertList::Process(void* pInfo)
{
	ASSERT(!"CMsgMessageList::Process");
}
