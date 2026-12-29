#include "MsgTeamMember.h"
#include "allmsg.h"
#include "team.h"
#include "mapgroup.h"
#include <memory.h>
#include "GameMap.h"
#include "SynManager.h"

CMsgTeamMember::CMsgTeamMember()
{
	this->Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgTeamMember::~CMsgTeamMember()
{

}

BOOL CMsgTeamMember::Create(int nAction, const TeamMemberInfo& setInfo)
{
	this->Init();

	m_unMsgSize	=sizeof(MSG_Info) - sizeof(TeamMemberInfo)*(_MAX_TEAMMEMBER-1);
	m_unMsgType	=_MSG_TEAMMEMBER;

	m_pInfo->ucAction	= nAction;
	m_pInfo->ucAmount	= 1;
	memcpy(m_pInfo->setMember, &setInfo, sizeof(TeamMemberInfo));
	return true;
}

BOOL CMsgTeamMember::Create(int nAction)
{
	this->Init();

	m_unMsgSize	=sizeof(MSG_Info) - sizeof(TeamMemberInfo)*_MAX_TEAMMEMBER;
	m_unMsgType	=_MSG_TEAMMEMBER;

	m_pInfo->ucAction	= nAction;
	m_pInfo->ucAmount	= 0;
	return true;
}

BOOL CMsgTeamMember::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if(!pbufMsg)
		return false;

	memcpy(this->m_bufMsg, pbufMsg, dwMsgSize);
	return true;
}

bool CMsgTeamMember::Append(CUser* pMember)
{
	CHECKF(pMember && pMember->GetTeam());

	TeamMemberInfo info;
	memset(&info, 0L, sizeof(TeamMemberInfo));
	info.id			= pMember->GetID();
	info.dwLookFace	= pMember->GetLookFace();
	info.usHp		= pMember->GetLife();
	info.usMaxHp	= pMember->GetMaxLife(1);
	SafeCopy(info.szName, pMember->GetName(), _MAX_NAMESIZE);
	info.usLevel		= pMember->GetLev();
	info.usProfession	= pMember->GetProfession();
	info.dwJoinTeamTime	= pMember->GetJoinTeamTime();
	info.usMana			= pMember->GetMana();
	info.usMaxMana		= pMember->GetMaxMana();
	info.ucNobilityRank	= pMember->GetNobilityRank();
	memset(info.szSynName, 0L, sizeof(info.szSynName));

	OBJID idSyn = pMember->GetMasterSynID();
	if (idSyn != ID_NONE)
	{
		CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
		IF_OK(pSyn)
			SafeCopy(info.szSynName, pSyn->GetStr(SYNDATA_NAME), _MAX_NAMESIZE);
	}

	memcpy(&m_pInfo->setMember[m_pInfo->ucAmount], &info, sizeof(TeamMemberInfo));
	m_pInfo->ucAmount++;
	m_unMsgSize	+= sizeof(TeamMemberInfo);
	return true;
}

void CMsgTeamMember::Process(void* pInfo)
{
}
