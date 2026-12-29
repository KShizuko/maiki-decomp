#include "AllMsg.h"
#include "MsgBegTradeList.h"
CMsgBegTradeList::CMsgBegTradeList()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgBegTradeList::~CMsgBegTradeList()
{
}
BOOL CMsgBegTradeList::Create(char* pbufMsg, DWORD dwMsgSize)
{
	ASSERT(!"CMsgBegTradeList::Create");
	return false;
}
bool CMsgBegTradeList::Create(int nPageNo, int nType, int nMode)
{
	this->Init();
	m_pInfo->usMode		= nMode;
	m_pInfo->nPageNo	= nPageNo;
	m_pInfo->nType		= nType;
	m_pInfo->sAmount	= 0;

	m_unMsgType	=_MSG_BEGTRADELIST;
	m_unMsgSize	=16;
	return true;
}
bool CMsgBegTradeList::Append(const BEGTRADE_LIST_INFO* pInfo)
{
	memcpy(&m_pInfo->setInfo[m_pInfo->sAmount], pInfo, sizeof(BEGTRADE_LIST_INFO));
	m_pInfo->sAmount++;
	m_unMsgSize	+= sizeof(BEGTRADE_LIST_INFO);
	CHECKF(m_unMsgSize <= _MAX_MSGSIZE);
	return true;
}
void CMsgBegTradeList::Process(void* pInfo)
{
	ASSERT(!"CMsgBegTradeList::Process");
}
