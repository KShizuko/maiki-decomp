#include "allmsg.h"
#include "Npc.h"
#include "NpcWorld.h"
#include "basefunc.h"

CMsgNpc::CMsgNpc()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgNpc::~CMsgNpc()
{

}

BOOL CMsgNpc::Create(OBJID id, int nAction, int nType , DWORD dwData )
{
	this->Init();

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_NPC;

	m_pInfo->id			= id;
	m_pInfo->usAction	= (unsigned short)nAction;
	m_pInfo->usType		= nType;
	m_pInfo->dwData		= dwData;

	return true;
}

BOOL CMsgNpc::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if(!pbufMsg)
		return false;

	memcpy(this->m_bufMsg, pbufMsg, dwMsgSize);
	return true;
}

void CMsgNpc::Process(CGameSocket* pSocket)
{
}
