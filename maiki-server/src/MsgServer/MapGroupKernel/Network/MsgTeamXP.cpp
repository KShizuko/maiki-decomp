#include "AllMsg.h"
#include "MapGroup.h"
#include "User.h"
#include "UserManager.h"
#include "Team.h"
#include "GameMap.h"
#include "MsgTeamXP.h"
CMsgTeamXP::CMsgTeamXP()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}
CMsgTeamXP::~CMsgTeamXP()
{
}
BOOL CMsgTeamXP::Create(OBJID idUser, USHORT usAction, DWORD dwData, DWORD dwStampTimes)
{
	this->Init();
	CHECKF(m_pInfo);

	m_unMsgType	=_MSG_TEAMXP;
	m_unMsgSize	=sizeof(MSG_Info);
	m_pInfo->usAction		= usAction;
	m_pInfo->idUser			= idUser;
	m_pInfo->dwData			= dwData;
	m_pInfo->dwStampTimes	= dwStampTimes;
	return true;
}

BOOL CMsgTeamXP::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_TEAMXP != this->GetType())
		return false;

	return true;
}

void CMsgTeamXP::Process(void* pInfo)
{
	DEBUG_TRY
	switch(m_pInfo->usAction)
	{
	case TEAMXP_ANSWER_JOIN_TEAMXP:
		{
			CUser* pUser = UserManager()->GetUser(m_pInfo->idUser);
			if(!pUser)
				return;
			if(!pUser->IsAlive())
				return;
			CTeam* pTeam = pUser->GetTeam();
			if(!pTeam)
				return;
			IF_NOT(pTeam->GetMsgTeamXpStampTimes()==m_pInfo->dwStampTimes)
				return;
			CUser* pLeader = UserManager()->GetUser(pTeam->GetLeader());
			CHECK(pLeader);

			if(pLeader->GetMapID() != pUser->GetMapID())
			{
				m_pInfo->usAction	= TEAMXP_OTHER_MAP;
				pUser->SendMsg(this);
				return;
			}
			pTeam->JoinTeamXP(m_pInfo->idUser);
		}
		break;
	case TEAMXP_LEAVE_TEAMXP:
		{
			CUser* pUser = UserManager()->GetUser(m_pInfo->idUser);
			if(!pUser)
				return;
			CTeam* pTeam = pUser->GetTeam();
			if(!pTeam)
				return;
			IF_NOT(pTeam->GetMsgTeamXpStampTimes()==m_pInfo->dwStampTimes)
				return;

			pTeam->LeaveTeamXP(m_pInfo->idUser);
		}
		break;
	case TEAMXP_MOVE_MEMBER:
		{
			CUser* pLeader = UserManager()->GetUser(this);
			IF_NOT(pLeader)
				return;
			CUser* pMember = UserManager()->GetUser(m_pInfo->idUser);
			if(!pMember)
				return;
			CTeam* pTeam = pMember->GetTeam();
			if(!pTeam)
				return;
			IF_NOT(pLeader->GetID()==pTeam->GetLeader())
				return;
			LOGDUMP("StampTime=%u,StampTime`=%u\n", pTeam->GetMsgTeamXpStampTimes(), m_pInfo->dwStampTimes);
			IF_NOT(pTeam->GetMsgTeamXpStampTimes()==m_pInfo->dwStampTimes)
				return;

			if(pTeam->CheckTeamXPMemberPos(m_pInfo->idUser, (USHORT)m_pInfo->nDir, m_pInfo->nPosX, m_pInfo->nPosY))
			{
				int nPosX = m_pInfo->nPosX;
				int nPosY = m_pInfo->nPosY;
				CGameMap* pMap			= pMember->GetMap();
				CGameMap* pLeaderMap	= pLeader->GetMap();
				if(pMap && pLeaderMap && pLeaderMap->GetID() == pMap->GetID())
				{
					IMapThing*	pFound	= NULL;
					IThingSet*	pSet	= pMap->QueryBlock(nPosX, nPosY).QuerySet();
					for(int i = 0; i < pSet->GetAmount(); i++)
					{
						IMapThing* pThing = pSet->GetObjByIndex(i);
						if(pThing && pThing->GetObjType() == OBJ_NPC && pThing->GetPosX() == nPosX && pThing->GetPosY() == nPosY)
						{
							pFound	= pThing;
							break;
						}
					}
					if(!pFound)
					{
						pMember->FlyMap(ID_NONE, nPosX, nPosY);
						return;
					}
				}
			}
			m_pInfo->usAction	= TEAMXP_MOVE_FAIL;
			pLeader->SendMsg(this);
		}
		break;
	case TEAMXP_TO_LEADER:
		{
			CUser* pUser = UserManager()->GetUser(m_pInfo->idUser);
			if(!pUser)
				return;
			CTeam* pTeam = pUser->GetTeam();
			if(!pTeam)
				return;
			LOGDUMP("StampTime=%u,StampTime`=%u\n", pTeam->GetMsgTeamXpStampTimes(), m_pInfo->dwStampTimes);
			IF_NOT(pTeam->GetMsgTeamXpStampTimes()==m_pInfo->dwStampTimes)
				return;

			if(!pTeam->IsTeamXPMember(m_pInfo->idUser))
				return;
			CUser* pLeader = UserManager()->GetUser(pTeam->GetLeader());
			if(!pLeader)
				return;
			pLeader->SendMsg(this);
		}
		break;
	default:
		LOGERROR("INVALID MSG TEAMXP TYPE %d", m_pInfo->usAction);
		break;
	}
	DEBUG_CATCH2("switch(MSGTEAMXP) [%d]", m_pInfo->usAction)
}
