#include "AllMsg.h"
#include "3DGameMap.h"
#include "GamePlayerSet.h"
#include "Player.h"
#include "Hero.h"
#include "GameMsg.h"
#include "Pet.h"
#include "3DRoleData.h"

CMsgWalk::CMsgWalk()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgWalk::~CMsgWalk()
{

}

BOOL CMsgWalk::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;
	if(_MSG_WALK != this->GetType())
		return false;

	if (RoleDataQuery()->IsTqLocal())
		g_objHero.Talk("CHECK", "CMsgWalk::WALK");

	return true;
}

void CMsgWalk::Process(void *pInfo)
{
#ifdef _MSGDEBUG
	::LogMsg("Process CMsgWalk, idUser:%u, dir:%u",
		m_pInfo->idUser,
		m_pInfo->ucDir);
#endif
	m_pInfo->ucDir %= 8;
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->idUser);
	if (!pPlayer)
	{
		if (m_pInfo->idUser != g_objHero.GetID())
		{
			CMsgAction msg;
			if (msg.Create(g_objHero.GetID(), 0, 0, g_objHero.GetDir(), actionQueryPlayer, m_pInfo->idUser))
				msg.Send();
		}
		return;
	}
	if(pPlayer->IsMyPet())
		return;

	CCommand cmd;
	if(m_pInfo->ucRun >= 20)
	{
		cmd.iType		=_COMMAND_RUNFORWARD;
		cmd.iStatus		=_CMDSTATUS_BEGIN;
		cmd.nDir		=m_pInfo->ucDir;
		cmd.dwData		=m_pInfo->ucRun - 20;
	}
	else
	{
		cmd.iType		=_COMMAND_WALKFORWARD;
		cmd.iStatus		=_CMDSTATUS_BEGIN;
		cmd.nDir		=m_pInfo->ucDir;
	}
	pPlayer->SetCommand(&cmd);

	if(pPlayer->GetID() != g_objHero.GetID())
	{
		CMyPos posHeroAlign	=g_objHero.GetAlignPos();
		g_objPlayerSet.ProcessManager(posHeroAlign.x, posHeroAlign.y);
	}
}
