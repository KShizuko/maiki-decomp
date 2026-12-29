#include "AllMsg.h"

CMsgLoginAccountEx::CMsgLoginAccountEx()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgLoginAccountEx::~CMsgLoginAccountEx()
{

}

BOOL CMsgLoginAccountEx::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_LOGINACCOUNTEX != this->GetType())
		return false;

	return true;
}

void CMsgLoginAccountEx::Process(void* pInfo)
{
}
