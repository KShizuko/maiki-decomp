#include "AllMsg.h"
#include "MsgMessageList.h"
CMsgMessageList::CMsgMessageList()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgMessageList::~CMsgMessageList()
{
}
BOOL CMsgMessageList::Create(char* pbufMsg, DWORD dwMsgSize)
{
	ASSERT(!"CMsgMessageList::Create");
	return false;
}

bool CMsgMessageList::Create(DWORD nPage, WORD nPart)
{
	this->Init();
	m_pInfo->nPage		= nPage;
	m_pInfo->usPart		= nPart;
	m_pInfo->sAmount	= 0;

	m_unMsgType	=_MSG_MESSAGELIST;
	m_unMsgSize	=sizeof(MSG_Info) - sizeof(MESSAGELIST_INFO);
	return true;
}

bool CMsgMessageList::Append(const MESSAGELIST_INFO* pInfo)
{
	m_pInfo->setInfo[m_pInfo->sAmount]	= *pInfo;
	m_pInfo->sAmount++;
	m_unMsgSize	+= sizeof(MESSAGELIST_INFO);
	CHECKF(m_unMsgSize <= _MAX_MSGSIZE);

	return true;
}

void CMsgMessageList::Process(void* pInfo)
{
	ASSERT(!"CMsgMessageList::Process");
}
