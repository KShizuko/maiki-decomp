#include "AllMsg.h"

CMsgGemEmbed::CMsgGemEmbed()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgGemEmbed::~CMsgGemEmbed()
{

}

BOOL CMsgGemEmbed::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_GEMEMBED != this->GetType())
		return false;

	return true;
}

void CMsgGemEmbed::Process(void* pInfo)
{
#ifdef _MSGDEBUG
	::LogSave("Process MsgItem, idUser:%u", 
								m_pInfo->idUser);
#endif
	
}