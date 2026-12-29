#include "AllMsg.h"
#include "MsgTrapKill.h"

CMsgTrapKill::CMsgTrapKill()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgTrapKill::~CMsgTrapKill()
{

}

BOOL CMsgTrapKill::Create(OBJID idMonster, USHORT usAction, OBJID idTrap, int nPosX, int nPosY)
{
	this->Init();

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_TRAPKILL;

	m_pInfo->idNpc		= idMonster;
	m_pInfo->usAction	= usAction;
	m_pInfo->idTarget	= idTrap;
	m_pInfo->usPosX		= nPosX;
	m_pInfo->usPosY		= nPosY;

	return true;
}

BOOL CMsgTrapKill::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if(!pbufMsg)
		return false;

	memcpy(this->m_bufMsg, pbufMsg, dwMsgSize);
	return true;
}

void CMsgTrapKill::Process(void *pInfo)
{
}
