#include "MsgMagicEffect.h"
#include "3DGameMap.h"
#include "Magic.h"
#include "Hero.h"
#include "GamePlayerSet.h"
#include "Pet.h"
#include "AutoRun.h"

CMsgMagicEffect::CMsgMagicEffect()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgMagicEffect::~CMsgMagicEffect()
{

}

BOOL CMsgMagicEffect::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_MAGICEFFECT != this->GetType())
		return false;

	return true;
}

void CMsgMagicEffect::Process(void* pInfo)
{
	MagicTypeInfo infoMagicType;
	if(!CMagic::s_objMagicData.GetMagicTypeInfo(m_pInfo->usType, m_pInfo->usLevel, infoMagicType))
		return;

	if(infoMagicType.dwActionSort == 0x4D)
	{
		CPlayer* pRole = g_objPlayerSet.GetPlayer(m_pInfo->idUser, true);
		if(!pRole)
			return;
		pRole->ResetActionData();
		CMyPos posCell;
		pRole->GetPos(posCell);
		CCommand cmd;
		cmd.iType		= _COMMAND_TAKEOFF;
		cmd.iStatus		= _CMDSTATUS_BEGIN;
		cmd.posTarget	= posCell;
		pRole->SetCommand(&cmd);
		if(pRole->GetID() == g_objHero.GetID())
		{
			CMagic* pMagic = g_objHero.GetMagic(m_pInfo->usType);
			if(pMagic)
			{
				pMagic->SetLastUse(::TimeGet());
				g_objHero.SetData13E0(m_pInfo->usType);
			}
			::PostCmd(CMD_NORMAL + 1204, 0);
		}
		return;
	}

	if(m_pInfo->idUser == g_objHero.GetID())
	{
		CMagic* pMagic = g_objHero.GetMagic(m_pInfo->usType);
		if(pMagic)
			pMagic->StartBusy();
		if(infoMagicType.dwXp == 3)
			::PostCmd(CMD_NORMAL + 175, m_pInfo->usLevel*100 + 70);
	}

	CPet* pPet = (CPet*)g_objHero.GetPetRole(m_pInfo->idUser);
	if (pPet)
	{
		CMagic* pMagic = pPet->GetMagic(m_pInfo->usType);
		if (pMagic)
			pMagic->StartBusy();
	}

	CPlayer* pTarget = g_objPlayerSet.GetPlayer(m_pInfo->idTarget, false);
	if(pTarget)
	{
		if(m_pInfo->usData12 & 0x01)
		{
			if(!pTarget->m_objEffect.TestEffect("defshareget"))
				pTarget->m_objEffect.Add("defshareget", false, 0, pTarget->GetLook(), false);
		}
		else if(m_pInfo->usData12 & 0x02)
		{
			if(!pTarget->m_objEffect.TestEffect("mdefshareget"))
				pTarget->m_objEffect.Add("mdefshareget", false, 0, pTarget->GetLook(), false);
		}
		else if(m_pInfo->usData12 & 0x04)
		{
			if(!pTarget->m_objEffect.TestEffect("harm1"))
				pTarget->m_objEffect.Add("harm1", false, 0, pTarget->GetLook(), false);
		}
	}

	if(infoMagicType.bTrack)
	{
		if(m_pInfo->idUser == g_objHero.GetID())
			g_objHero.SetIDMyTarget(m_pInfo->idTarget);
		CPlayer* pSender = g_objPlayerSet.GetPlayer(m_pInfo->idUser, true);
		if(pSender)
			pSender->m_idLocker = m_pInfo->idUser;
		for(int i = 0; i < m_pInfo->ucEffectNum; i ++)
		{
			CPlayer* pTarget;
			pTarget = g_objPlayerSet.GetPlayer(m_pInfo->setEffectRole[i].idRole, true);
			if(pTarget)
			{
				if (pTarget->GetID() == g_objHero.GetID())
				{
					g_objHero.SetIDWhoAttackMe(m_pInfo->idUser);
					g_objHero.QueryAutoRun()->Interrupt();
				}
				LifeCmdInfo info = {1, (int)m_pInfo->setEffectRole[i].dwData};
				pTarget->m_setLife.push_back(info);
				pTarget->m_idLocker = m_pInfo->idUser;
			}
			else
			{
				CPlayer* pTheTarget = g_objPlayerSet.GetPlayer(m_pInfo->idTarget, true);
				if (pTheTarget)
				{
					LifeCmdInfo info = {0, (int)m_pInfo->setEffectRole[i].dwData};
					pTheTarget->m_setLife.push_back(info);
					pTheTarget->m_idLocker = m_pInfo->idUser;
				}
				if (m_pInfo->idTarget == g_objHero.GetID())
				{
					g_objHero.SetIDWhoAttackMe(m_pInfo->idUser);
					g_objHero.QueryAutoRun()->Interrupt();
				}
			}
		}
		return;
	}

	if(m_pInfo->idUser == g_objHero.GetID())
	{
		g_objHero.EndMagicBusy();
		g_objHero.StartMagicBusy(g_objHero.GetMagicDelay());
		g_objHero.BeginTransForm(m_pInfo->usType, m_pInfo->usLevel);
		g_objHero.BeginFly(m_pInfo->usType, m_pInfo->usLevel);
	}

	CPlayer* pSender = g_objPlayerSet.GetPlayer(m_pInfo->idUser, true);
	if(!pSender)
		return;
	if(pSender->IsMyPet())
	{
		CPet* pPet = (CPet*)g_objHero.GetPetRole(pSender->GetID());
		if (pPet)
			pPet->SetAtkTarget(m_pInfo->setEffectRole[0].idRole);
	}

	const int nMagic = 1501;
	if(m_pInfo->usType == 1501)
	{
		if(m_pInfo->idTarget == m_pInfo->idUser)
		{
			pSender->FlashLastAttackTime();
			if(m_pInfo->ucEffectNum == 0)
				return;
			int nLife = (int)pSender->GetData(CPlayer::_PLAYER_LIFE)-(int)m_pInfo->setEffectRole[0].dwData;
			pSender->SetData(CPlayer::_PLAYER_LIFE, __max(0, nLife));
			DWORD dwColor = _COLOR_YELLOW;
			if (g_objHero.GetID() == pSender->GetID())
				dwColor = _COLOR_RED;
			pSender->AddZoomNum(m_pInfo->setEffectRole[0].dwData, 1, dwColor, 300, 30);
			return;
		}
	}

	if(infoMagicType.dwCrime > 0)
	{
		if(m_pInfo->idUser == g_objHero.GetID())
		{
			if(m_pInfo->ucEffectNum >= 0)
			{
				g_objHero.SetIDMyTarget(m_pInfo->setEffectRole[0].idRole);
				g_objHero.FlashLastAttackTime();
			}
		}
		else
		{
			for(int i = 0; i < m_pInfo->ucEffectNum; i ++)
			{
				if(m_pInfo->setEffectRole[i].idRole == g_objHero.GetID() && !pSender->IsMyPet())
				{
					g_objHero.SetIDWhoAttackMe(m_pInfo->idUser);
					g_objHero.FlashLastAttackTime();
					continue;
				}
				CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->setEffectRole[i].idRole);
				if(pPlayer)
				{
					if(pPlayer->IsMyPet() && !pSender->IsMyPet())
					{
						pPlayer->SetIDWhoAttackMe(m_pInfo->idUser);
						g_objHero.SetIDWhoAttackMe(m_pInfo->idUser);
						pPlayer->FlashLastAttackTime();
					}
				}
				else
				{
					for (int j = 0; j < g_objHero.GetPetItemAmount(); j++)
					{
						CPet* pThePet = g_objHero.GetPetByItem(g_objHero.GetPetItemID(j), 0);
						if (pThePet && pThePet->GetID() == m_pInfo->setEffectRole[j].idRole)
						{
							g_objHero.SetIDWhoAttackMe(m_pInfo->idUser);
							g_objHero.FlashLastAttackTime();
							break;
						}
					}
				}
			}
		}
	}

	{
		pSender->ResetStepDir();
		pSender->FlashLastAttackTime();
		if (!pSender->IsMoving())
		{
			pSender->ResetActionData();
		}
		int nDir = pSender->GetDir();
		if(pTarget)
		{
			nDir	= pSender->GetDir(pTarget);
			pTarget->FlashLastAttackTime();
		}
		if (pSender->IsMonster())
			pSender->SetDir(nDir);

		switch(infoMagicType.dwSenderAction )
		{
		case _ACTION_TM_FAST_SHOOT:
			{
				pSender->SetActionCmd(_ACTION_FAST_SHOOT, nDir);
				int nAmount = infoMagicType.dwLevel +2;
				if(m_pInfo->ucEffectNum > 0)
				{
					int nLife = m_pInfo->setEffectRole[0].dwData;
					int nLifeLost = nLife/nAmount;
					int nLastLifeLost = nLife - (nAmount-1)*nLifeLost;
					DWORD dwDelay = 0;
					for(int i = 0; i < nAmount; i ++)
					{
						CMagicEffect* pEffect = CMagicEffect::CreateNewArrow(pSender->GetID(), m_pInfo->setEffectRole[0].idRole, pSender->GetLWeapon(), dwDelay);
						if(pEffect)
						{
							pEffect->m_nDir = m_pInfo->ucDir;
							g_objGameMap.AddMagicEffect(pEffect);
							if(i != nAmount -1)
								pEffect->AddRoleInfo(m_pInfo->setEffectRole[0].idRole,
									nLifeLost);
							else
								pEffect->AddRoleInfo(m_pInfo->setEffectRole[0].idRole,
									nLastLifeLost);
						}
						dwDelay += 150;
					}
				}
			}
			return;
		case _ACTION_TM_DISPERSION_SHOOT:
			{
				pSender->SetActionCmd(_ACTION_ATTACK0+::RandGet(3), nDir);
				for(int i = 0; i < m_pInfo->ucEffectNum; i ++)
				{
					CMagicEffect* pEffect = CMagicEffect::CreateNewArrow(pSender->GetID(), m_pInfo->setEffectRole[i].idRole, pSender->GetLWeapon());
					if(pEffect)
					{
						pEffect->m_nDir = m_pInfo->ucDir;
						g_objGameMap.AddMagicEffect(pEffect);
						pEffect->AddRoleInfo(m_pInfo->setEffectRole[i].idRole,
							m_pInfo->setEffectRole[i].dwData);
					}
				}
			}
			return;
		default:
			if (pSender->IsMonster())
				pSender->SetActionCmd(_ACTION_ATTACK0+::RandGet(3), nDir);
			break;
		}
	}

	BOOL bShowBegin = true;
	if(m_pInfo->usType == 2005 && g_objHero.GetID() == m_pInfo->idUser)
		bShowBegin = false;

	CMagicEffect* pEffect = NULL;
	if(infoMagicType.dwClientRepresent == MAGICEFFECT_BODY_TERRAIN_BODY)
	{
		CMyPos posTarget;
		posTarget.x = m_pInfo->usPosX;
		posTarget.y = m_pInfo->usPosY;
		pEffect =
			CMagicEffect::CreateNewTerrain(m_pInfo->idUser,
				posTarget, m_pInfo->usType, m_pInfo->usLevel, bShowBegin);
	}
	else
	{
		pEffect =
			CMagicEffect::CreateNew(m_pInfo->idUser, m_pInfo->idTarget,
			m_pInfo->usType, m_pInfo->usLevel);
	}

	if(pEffect)
	{
			for(int i = 0; i < m_pInfo->ucEffectNum; i ++)
			{
				CPlayer* pPlayer = g_objPlayerSet.GetPlayer(m_pInfo->setEffectRole[i].idRole, true);
				OBJID idRole = m_pInfo->setEffectRole[i].idRole;
				if (!pPlayer && idRole >= CALLPETID_FIRST && idRole <= CALLPETID_LAST && m_pInfo->idTarget != ID_NONE)
				{
					pEffect->AddRoleInfo(m_pInfo->idTarget,
								m_pInfo->setEffectRole[i].dwData);
					continue;
				}
				pEffect->AddRoleInfo(m_pInfo->setEffectRole[i].idRole,
							m_pInfo->setEffectRole[i].dwData);
				if (pPlayer && pPlayer->IsRoleLock() && pPlayer->GetID() == g_objHero.GetID())
				{
					int nLife = (int)pPlayer->GetData(CPlayer::_PLAYER_LIFE)-(int)m_pInfo->setEffectRole[i].dwData;
					pPlayer->SetData(CPlayer::_PLAYER_LIFE, __max(0, nLife));
				}
			}
		pEffect->m_nDir = m_pInfo->ucDir;
		g_objGameMap.AddMagicEffect(pEffect);
	}
}
