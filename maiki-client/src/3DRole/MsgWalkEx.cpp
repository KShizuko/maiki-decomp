#include "AllMsg.h"
#include "Hero.h"
#include "GamePlayerSet.h"
#include "Pet.h"
#include "3DGameMap.h"
#include "3DRoleData.h"

CMsgWalkEx::CMsgWalkEx()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgWalkEx::~CMsgWalkEx()
{

}
BOOL CMsgWalkEx::Create(OBJID idPlayer,int usPosX, int usPosY, int nDir, int uMode )
{
	if (idPlayer == ID_NONE)
		return false;

	this->Init();

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_WALKEX;

	m_pInfo->idUser		=idPlayer;
	m_pInfo->usPosX		=usPosX;
	m_pInfo->usPosY		=usPosY;
	m_pInfo->ucDir		=nDir;
	m_pInfo->ucMode		=uMode;
	m_pInfo->dwTimeStamp	=::TimeGet();

	if (idPlayer == g_objHero.GetID())
		g_objHero.SampleStep();
	if (RoleDataQuery()->IsTqLocal())
	{
		char szMsg[64] = "";
		int nRate = (int)g_objHero.GetSpeedRateValue();
		sprintf(szMsg, "CMsgWalkEx::WALKEx,SpeedRate =%d,SpeedInterval =%d", nRate, g_objHero.GetStepInterval());
		g_objHero.Talk("CHECK", szMsg, NULL, 0xffffff, _TXTATR_NORMAL, 0);
	}
	return true;
}
BOOL CMsgWalkEx::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_WALKEX != this->GetType())
		return false;

	return true;
}
void CMsgWalkEx::Process(void *pInfo)
{
#ifdef _MSGDEBUG
	::LogMsg("Process CMsgWalk, idUser:%u, dir:%u",
		m_pInfo->idUser,
		m_pInfo->ucDir);
#endif
	m_pInfo->ucDir %= 8;
	if (m_pInfo->idUser == g_objHero.GetID())
	{
		g_objHero.SetAlignPos(m_pInfo->usPosX, m_pInfo->usPosY);
		return;
	}

	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->idUser);
	if (!pPlayer)
	{
		if (m_pInfo->idUser == g_objHero.GetID())
		{
			return;
		}
		else
		{
			static OBJID s_idLast = ID_NONE;
			static DWORD s_tmLast = 0;
			if (s_idLast == m_pInfo->idUser && ::TimeGet() - s_tmLast < 100)
				return;
			CMsgAction msg;
			if (msg.Create(g_objHero.GetID(), 0, 0, g_objHero.GetDir(), actionQueryPlayer, m_pInfo->idUser))
				msg.Send();
			s_tmLast = ::TimeGet();
			s_idLast = m_pInfo->idUser;
		}
		return;
	}
	if(pPlayer->IsMyPet())
	{
		return;
	}


	CCommand cmd;
	if(m_pInfo->ucMode >= 20)
	{
		cmd.iType		=_COMMAND_RUNFORWARD;
		cmd.iStatus		=_CMDSTATUS_BEGIN;
		cmd.nDir		=m_pInfo->ucDir;
		cmd.dwData		=m_pInfo->ucMode - 20;
		cmd.posTarget.x	=m_pInfo->usPosX;
		cmd.posTarget.y	=m_pInfo->usPosY;
		pPlayer->SetCommand(&cmd);
		g_objHero.ProcessTeamFollow(m_pInfo->idUser, m_pInfo->ucDir);
	}
	else
	{
		cmd.iType		=_COMMAND_WALKFORWARD;
		cmd.iStatus		=_CMDSTATUS_BEGIN;
		cmd.nDir		=m_pInfo->ucDir;
		cmd.posTarget.x	=m_pInfo->usPosX;
		cmd.posTarget.y	=m_pInfo->usPosY;
		pPlayer->SetCommand(&cmd);
	}

	if(pPlayer->GetID() != g_objHero.GetID() && !pPlayer->IsMyPet())
	{
		CMyPos posHeroAlign	=g_objHero.GetAlignPos();
		CMyPos posCell = { m_pInfo->usPosX, m_pInfo->usPosY };
		if (g_objGameMap.Outof9Block(posHeroAlign, posCell))
			g_objPlayerSet.DelPlayer(pPlayer->GetID());
	}
}
