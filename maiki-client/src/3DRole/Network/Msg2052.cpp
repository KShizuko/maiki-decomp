#include "AllMsg.h"

CMsg2052::CMsg2052()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg2052::~CMsg2052()
{

}

BOOL CMsg2052::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE2052 == this->GetType();
}

void CMsg2052::Process(void* pInfo)
{
}
