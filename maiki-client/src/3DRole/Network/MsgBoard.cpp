#include "MsgBoard.h"

#include "Hero.h"

CMsgMessageBoard::CMsgMessageBoard()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
	m_StrPacker.SetBuf(m_pInfo->szBuf, _MAX_MSGSIZE-sizeof(MSG_Info)+1);
}

CMsgMessageBoard::~CMsgMessageBoard()
{

}

BOOL CMsgMessageBoard::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_MESSAGEBOARD != this->GetType())
		return false;
	
	return true;
}

void CMsgMessageBoard::Process(void* pInfo)
{
	switch(m_pInfo->ucAction)
	{
	case MESSAGEBOARD_LIST:
		g_objHero.m_objBulletin.SetList(m_pInfo->usIndex, m_pInfo->usChannel, m_StrPacker);
		break;

	default:
		return;
	}
}
