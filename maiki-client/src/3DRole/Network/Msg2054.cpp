#include "AllMsg.h"
#include "Hero.h"

CMsg2054::CMsg2054()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsg2054::~CMsg2054()
{

}

BOOL CMsg2054::Create(char* pMsgBuf, DWORD dwSize)
{
	if (!CNetMsg::Create(pMsgBuf, dwSize))
		return false;
	return _MSG_TYPE2054 == this->GetType();
}

void CMsg2054::Process(void* pInfo)
{
	g_objHero.SetData14DC(m_pInfo->dwData);
}
