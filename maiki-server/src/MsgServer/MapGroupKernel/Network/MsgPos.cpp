#include "AllMsg.h"
#include "MsgPos.h"
CMsgPos::CMsgPos()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgPos::~CMsgPos()
{
}
BOOL CMsgPos::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_POS != this->GetType())
		return false;

	return true;
}
bool CMsgPos::Create(USHORT usType)
{
	CHECKF(usType > MSGPOS_NONE);

	this->Init();
	m_unMsgSize	=sizeof(MSG_Info)-sizeof(ROLE_POS_INFO);
	m_unMsgType	=_MSG_POS;
	m_pInfo->usType		= usType;
	m_pInfo->usAmount	= 0;
	return true;
}
bool CMsgPos::Append(OBJID idRole, USHORT usPosX, USHORT usPosY)
{
	CHECKF(m_unMsgSize + sizeof(ROLE_POS_INFO) < MAX_PACKETSIZE);

	m_unMsgSize	+= sizeof(ROLE_POS_INFO);
	m_pInfo->setInfo[m_pInfo->usAmount].idRole	= idRole;
	m_pInfo->setInfo[m_pInfo->usAmount].usPosX	= usPosX;
	m_pInfo->setInfo[m_pInfo->usAmount].usPosY	= usPosY;
	m_pInfo->usAmount++;
	return true;
}
void CMsgPos::Process(void* pInfo)
{
}
