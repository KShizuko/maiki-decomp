#include "AllMsg.h"
#include "Hero.h"

CMsgTeamPos::CMsgTeamPos()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgTeamPos::~CMsgTeamPos()
{

}

BOOL CMsgTeamPos::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!pbufMsg)
		return false;
	if ((unsigned short)dwMsgSize != CNetMsg::GetSize(pbufMsg, dwMsgSize))
		return false;
	if (_MSG_TEAMPOS != CNetMsg::GetType(pbufMsg, dwMsgSize))
		return false;
	memcpy(m_bufMsg, pbufMsg, dwMsgSize);

	return true;
}

void CMsgTeamPos::Process(void* pInfo)
{
	int nMembers = g_objHero.GetTeamMemberAmount();
	for(int i = 0; i < nMembers; i ++)
		g_objHero.m_objTeam.SetMemberPos(g_objHero.GetTeamMemberInfo(i)->id, 0, 0, false);

	int nAmount = m_pInfo->usAmount;
	for(int n = 0; n < nAmount; n ++)
		g_objHero.m_objTeam.SetMemberPos(m_pInfo->setPos[n].idMember, m_pInfo->setPos[n].usPosX, m_pInfo->setPos[n].usPosY, true);
}
