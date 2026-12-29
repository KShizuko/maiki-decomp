#include "AllMsg.h"
#include "BeautyManager.h"

CMsgBeauty::CMsgBeauty()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgBeauty::~CMsgBeauty()
{

}

BOOL CMsgBeauty::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_NPCSERVER3 != this->GetType())
		return false;

	return true;
}

void CMsgBeauty::Process(void *pInfo)
{
	g_pBeautyManager->CreateBeauty(m_pInfo);
}
