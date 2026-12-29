#include "AllMsg.h"
#include "MsgItemAttrib.h"

CMsgItemAttrib::CMsgItemAttrib()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgItemAttrib::~CMsgItemAttrib()
{

}

BOOL CMsgItemAttrib::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_ITEMATTRIB != this->GetType())
		return false;

	return true;
}

void CMsgItemAttrib::Process(void* pInfo)
{
	::LogSave("invalid msg CMsgUserAttrib.");
}
