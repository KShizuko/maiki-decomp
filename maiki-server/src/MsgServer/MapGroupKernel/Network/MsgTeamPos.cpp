#include "AllMsg.h"
#include "MsgTeamPos.h"

CMsgTeamPos::CMsgTeamPos()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgTeamPos::~CMsgTeamPos()
{
}

BOOL CMsgTeamPos::Create()
{
	this->Init();

	m_unMsgSize	=sizeof(MSG_Info)-sizeof(TeamPosInfo);
	m_unMsgType	=_MSG_TEAMPOS;
	m_pInfo->usAmount	= 0;
	return true;
}

BOOL CMsgTeamPos::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if(!pbufMsg)
		return false;

	memcpy(this->m_bufMsg, pbufMsg, dwMsgSize);
	return true;
}

BOOL CMsgTeamPos::Append(OBJID id, USHORT usPosX, USHORT usPosY)
{
	CHECKF(m_pInfo->usAmount <= MAX_TEAM_XP_MEMBER_AMOUNT);

	m_pInfo->setTeamPos[m_pInfo->usAmount].id		= id;
	m_pInfo->setTeamPos[m_pInfo->usAmount].usPosX	= usPosX;
	m_pInfo->setTeamPos[m_pInfo->usAmount].usPosY	= usPosY;
	m_pInfo->usAmount++;
	m_unMsgSize	+= sizeof(TeamPosInfo);
	return true;
}

void CMsgTeamPos::Process(void* pInfo)
{
}
