#include "AllMsg.h"
#include "3dGameMap.h"
#include "GamePlayerSet.h"
#include "Hero.h"
#include "GameDataSet.h"
#include "GameMsg.h"
#include "MagicData.h"
#include "NDsound.h"
#include "Pet.h"
#include "Magic.h"
#include "3DRoleData.h"
#include "AutoRun.h"
#include "MateInTeam.h"
#include "MonsterFace.h"
#include "PkGame.h"

CMsgInteract::CMsgInteract()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgInteract::~CMsgInteract()
{

}

BOOL CMsgInteract::Create(USHORT usType, OBJID idSender, OBJID idTarget, USHORT usPosX, USHORT usPosY, USHORT usData0, USHORT usData1, OBJID idCopy)
{
	if (idSender == ID_NONE)
		return false;

	m_pInfo->unMsgSize		=sizeof(MSG_Info);
	m_pInfo->unMsgType		=_MSG_INTERACT;

	m_pInfo->dwTimeStamp	=::TimeGet();
	m_pInfo->usData0		=usData0;
	m_pInfo->usData1		=(usData1+0x100*(m_pInfo->dwTimeStamp%0x100))^0x3721;
	m_pInfo->idSender		=idSender;
	m_pInfo->idTarget		=idTarget;
	m_pInfo->unPosX			=usPosX;
	m_pInfo->unPosY			=usPosY;
	m_pInfo->unType			=usType;

	switch(usData0)
	{
	case 1000:
	case 1001:
	case 1002:
	case 1030:
	case 1125:
	case 1150:
	case 1165:
	case 1160:
		{
			m_pInfo->usData1 ^= 0x6279;
		}
		break;
	}

	return true;
}

BOOL CMsgInteract::Create(USHORT usType, OBJID idSender, OBJID idTarget, OBJID idBullet)
{
	if (idSender == ID_NONE || idTarget == ID_NONE)
		return false;

	m_pInfo->unMsgSize		=sizeof(MSG_Info);
	m_pInfo->unMsgType		=_MSG_INTERACT;

	m_pInfo->dwTimeStamp	=::TimeGet();
	m_pInfo->idSender		=idSender;
	m_pInfo->idTarget		=idTarget;
	m_pInfo->unType			=usType;
	m_pInfo->idBullet		=idBullet;

	return true;
}

BOOL CMsgInteract::Create(USHORT usType, OBJID idSender, OBJID idTarget, USHORT usPosX, USHORT usPosY, DWORD dwData)
{
	if (idSender == ID_NONE || idTarget == ID_NONE)
		return false;

	m_pInfo->unMsgSize		=sizeof(MSG_Info);
	m_pInfo->unMsgType		=_MSG_INTERACT;

	m_pInfo->dwTimeStamp	=::TimeGet();
	m_pInfo->idSender		=idSender;
	m_pInfo->idTarget		=idTarget;
	m_pInfo->unPosX			=usPosX;
	m_pInfo->unPosY			=usPosY;
	m_pInfo->unType			=usType;
	m_pInfo->dwData			=dwData;

	return true;
}

BOOL CMsgInteract::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;
	if(_MSG_INTERACT != this->GetType())
		return false;

	return true;
}

void CMsgInteract::Process(void* pInfo)
{
#ifdef _MSGDEBUG
	::LogSave("Process MsgSteal, idStealer:%u, idTarget:%u, CurPos:(%d,%d)",
						m_pInfo->idSender,
						m_pInfo->idTarget,
						m_pInfo->unPosX,
						m_pInfo->unPosY);
#endif
	BOOL bIncludeHero = true;
	CPlayer* pSender = g_objPlayerSet.GetPlayer(m_pInfo->idSender, bIncludeHero);
	if (!pSender)
	{
		CMyPos posHero = g_objHero.GetAlignPos();
		{
			CMsgAction msg;
			if (msg.Create(g_objHero.GetID(), posHero.x, posHero.y, g_objHero.GetDir(), actionQueryPlayer, m_pInfo->idSender))
				msg.Send();
		}

	}

	CPlayer* pTarget	=g_objPlayerSet.GetPlayer(m_pInfo->idTarget, bIncludeHero);

	if (!pTarget && m_pInfo->unType != INTERACT_KILL)
	{
		for (int i = 0; i < g_objHero.GetPetItemAmount(); i++)
		{
			CPet* pPet = g_objHero.GetPetByItem(g_objHero.GetPetItemID(i), 0);
			if (pPet && pPet->GetID() == m_pInfo->idTarget)
			{
				g_objHero.SetIDWhoAttackMe(m_pInfo->idSender);
				break;
			}
		}
	}

	switch(m_pInfo->unType)
	{
	case INTERACT_MAGICATTACK:
		{
			MagicTypeInfo infoMagicType;
			if(!CMagic::s_objMagicData.GetMagicTypeInfo(m_pInfo->usData0, m_pInfo->usData1, infoMagicType))
				return;
			if(m_pInfo->idSender == g_objHero.GetID())
			{
				if(infoMagicType.dwCrime)
					g_objHero.FlashLastAttackTime();
				g_objHero.StartMagicBusy(infoMagicType.dwIntoneDuration + infoMagicType.dwMagicBreak + infoMagicType.dwDelay);
				return;
			}
			{
				CCommand cmd;
				cmd.iType		=_COMMAND_EMOTION;
				cmd.iStatus		=_CMDSTATUS_BEGIN;
				cmd.nData		=_ACTION_STANDBY;
				if(pSender)
				{
					if(pTarget)
					{
						CMyPos posSender, posTarget;
						pSender->GetPos(posSender);
						if(infoMagicType.dwCrime)
						{
							pSender->FlashLastAttackTime();
							pTarget->FlashLastAttackTime();
						}
						pTarget->GetPos(posTarget);
						cmd.nDir = (g_objGameMap.GetDirection(posSender.x, posSender.y, posTarget.x, posTarget.y)+1)%7;
					}
					if(!pTarget)
					{
						CMyPos posSender, posTarget;
						pSender->GetPos(posSender);
						if(infoMagicType.dwCrime)
							pSender->FlashLastAttackTime();
						posTarget.x = m_pInfo->unPosX;
						posTarget.y = m_pInfo->unPosY;

						cmd.nDir = (g_objGameMap.GetDirection(posSender.x, posSender.y, posTarget.x, posTarget.y)+1)%7;
					}
					pSender->SetCommand(&cmd);
					pSender->m_objEffect.Add(infoMagicType.szIntoneEffect,false,0,pSender->GetLook());
				}
			}
		}
		break;

	case INTERACT_COURT:
		{
			if (g_objPlayerSet.GetPlayer(m_pInfo->idSender))
				::PostCmd(CMD_BECOURT, m_pInfo->idSender);
		}
		break;

	case INTERACT_BUMP:
		{
			if(pSender && pTarget )
			{
				if ( pTarget->GetID() == g_objHero.GetID())
					g_objHero.SetIDWhoAttackMe(pSender->GetID());
				else
					pTarget->SetIDWhoAttackMe(pSender->GetID());
			}
			if(pSender && pTarget && pSender->GetID() == g_objHero.GetID())
				g_objHero.SetIDMyTarget(pTarget->GetID());
			int nForward	= m_pInfo->dwData/0x10000000;
			int	nDir		= (m_pInfo->dwData/0x01000000)%0x0f;
			CMyPos posTarget = { m_pInfo->unPosX, m_pInfo->unPosY };

			if (pSender)
			{
				if (pSender->GetID() != g_objHero.GetID())
				{
					pSender->ResetStepDir();

					CMyPos posSender;
					pSender->GetPos(posSender);

					if (nDir >= _MAX_DIRECTION)
					{
						pSender->SetPos(posTarget.x, posTarget.y);
					}
					else
					{
						DWORD dwType = 1;
						if (nForward > 0)
							dwType = 0;
						pSender->SetActionCmd(_ACTION_BUMP, nDir, dwType);
						if (posSender.x != posTarget.x-_DELTA_X[nDir]
								|| posSender.y != posTarget.y-_DELTA_Y[nDir])
						{
							pSender->SetPos(posTarget.x-_DELTA_X[nDir], posTarget.y-_DELTA_Y[nDir]);
						}
					}
				}
				else
				{
					g_objHero.SetAlignPos(posTarget.x, posTarget.y);
				}
			}
			if (pTarget)
			{
				DWORD dwDamage	= m_pInfo->dwData&0x00ffffff;
				DWORD dwColor	= _COLOR_YELLOW;
				if (pTarget->GetID() == g_objHero.GetID())
				{
					dwColor = _COLOR_RED;
					if (dwDamage > 0)
					{
						if (nDir < _MAX_DIRECTION)
						{
							CMyPos posHero;
							g_objHero.GetPos(posHero);
							if (posHero.x == posTarget.y
									|| posHero.y == posTarget.y)
							{
								if (!g_objHero.IsMoving())
									g_objHero.ResetActionData();
								g_objHero.SetActionCmd(_ACTION_POPOFF, nDir, 1);
								g_objHero.SetAlignPos(posHero.x+_DELTA_X[nDir], posHero.y+_DELTA_Y[nDir]);
							}
							else
							{
								CMsgAction msg;
								IF_SUC (msg.Create(g_objHero.GetID(), 0, 0, g_objHero.GetDir(), actionSynchro, posHero.x, posHero.y))
									msg.Send();
							}
						}
						else
						{
							if (!g_objHero.IsMoving())
							{
								g_objHero.ResetActionData();
								g_objHero.SetActionCmd(_ACTION_BRUISE0, g_objHero.GetDir(pSender));
							}
						}
					}
					g_objHero.AddZoomNum(dwDamage, 1, dwColor, 300, 30);
				}
				else
				{
					if (dwDamage > 0)
					{
						pTarget->ResetStepDir();

						if (nDir < _MAX_DIRECTION)
							pTarget->SetActionCmd(_ACTION_POPOFF, nDir, 1);
						else
							pTarget->SetActionCmd(_ACTION_BRUISE0, pTarget->GetDir(pSender));

						if (pTarget->IsNpc())
						{
							int nLife = (int)pTarget->GetData(CPlayer::_PLAYER_LIFE)-(int)dwDamage;
							pTarget->SetData(CPlayer::_PLAYER_LIFE, __max(0, nLife));
						}
					}
					pTarget->AddZoomNum(dwDamage, 1, dwColor, 300, 30);
				}
			}
		}
		break;
	case INTERACT_MINE:
		{
			if(pSender && pTarget)
			{
				int nDr	= g_objHero.GetDir(pTarget);
				pSender->SetActionCmd(_ACTION_MINE, nDr);
				pSender->FlashLastAttackTime();
			}
			else if(pSender)
			{
				pSender->SetActionCmd(_ACTION_MINE);
				pSender->FlashLastAttackTime();
			}
		}
		break;
	case INTERACT_ATTACK:
		{
			if(pSender && pTarget )
			{
				if ( pTarget->GetID() == g_objHero.GetID())
					g_objHero.SetIDWhoAttackMe(pSender->GetID());
				else
					pTarget->SetIDWhoAttackMe(pSender->GetID());
			}
			OBJID idMyAttackTarget = 0;
			if(pSender && pTarget && (pSender->GetID() == g_objHero.GetID() || pTarget->IsMyPet()))
			{
				idMyAttackTarget = g_objHero.GetIDMyTarget();
				if(pSender->GetID() == g_objHero.GetID() && !pTarget->IsMyPet())
				   g_objHero.SetIDMyTarget(pTarget->GetID());
			}
			if (pSender && pTarget && pSender->IsMyPet() && !pTarget->IsMyPet())
			{
				CPet* pPet = (CPet*)g_objHero.GetPetRole(pSender->GetID());
				if (pPet)
					pPet->SetAtkTarget(pTarget->GetID());
			}
			if (pSender)
			{
				pSender->FlashLastAttackTime();
				if (g_objHero.GetID() == pSender->GetID())
				{

					if (g_objHero.m_bFirstAtk)
					{
						g_objHero.m_bFirstAtk = false;
						g_objHero.SetAttackTimes(0);
						if(idMyAttackTarget && g_objHero.GetCallPetAmount() && g_objHero.GetProfession() == PROFESSIONAL_WARRIOR)
						{
							for(int i = 0;i < g_objHero.GetCallPetAmount();i++)
							{
							    CPet* pPet = g_objHero.GetPetByIndex(i);
								if(pPet&& !pPet->IsGhost())
								{
									pPet->LockAttack(pTarget);
								}
							}
						}
					}
					else
					{
						int nAction = 0;
						if(idMyAttackTarget && g_objHero.GetCallPetAmount() && g_objHero.GetProfession() == PROFESSIONAL_WARRIOR)
						{
							int nAttackTime = pSender->GetAttackTimes();
							nAction = _ACTION_ATTACK0+nAttackTime;
							if(!pSender->IsMoving() && !pSender->IsAttacking())
							{
								g_objHero.SetAttackTimes(nAttackTime >= 2?0:nAttackTime+1);
							}
						}
						else
						    nAction = _ACTION_ATTACK0+::RandGet(3);
						int nDir	= g_objHero.GetDir(pTarget);
						if (!g_objHero.IsMoving()
							&& !g_objHero.IsAttacking())
						{
							g_objHero.SetActionCmd(nAction, nDir);
						}
					}

				}
				else
				{
					pSender->ResetStepDir();

					int nAction = _ACTION_ATTACK0+::RandGet(3);
					int nDir	= pSender->GetDir(pTarget);
					if(!pSender->IsMyPet())
						pSender->SetActionCmd(nAction, nDir);
					else if(!pSender->IsMoving() && !pSender->IsAttacking())
					{
						CPet* pPet = (CPet*)pSender;
						if(pSender->IsMyPet() && g_objHero.GetIDMyTarget() == pPet->GetIDMyTarget() && g_objHero.GetProfession() == PROFESSIONAL_WARRIOR)
						{
							int nAttackTime = pSender->GetAttackTimes();
							nAction = _ACTION_ATTACK0 + nAttackTime;
							if(!pSender->IsMoving() && !pSender->IsAttacking())
							    pSender->SetAttackTimes(nAttackTime >= 2?0:nAttackTime+1);
						}
						pSender->SetActionCmd(nAction, nDir);
					}
				}
			}

			if (pTarget)
			{
				int nDir = pTarget->GetDir();
				if(pSender)
					nDir = pTarget->GetDir(pSender);
				DWORD dwColor = _COLOR_YELLOW;
				if (pTarget->GetID() == g_objHero.GetID())
				{
					if (pSender && pSender->IsPlayer())
						g_objHero.QueryAutoRun()->Interrupt();
					g_objHero.FlashLastAttackTime();
					CAutoRun* pAutoRun = g_objHero.QueryAutoRun();
					if (m_pInfo->dwData > 0)
					{
						dwColor = _COLOR_RED;
						g_objHero.AddZoomNum(m_pInfo->dwData, pTarget->GetZoomNumType(pSender, 0), dwColor, 300, 30);

						if (!g_objHero.IsMoving()
								&& !g_objHero.IsAttacking()
								&& !(m_pInfo->dwData1C & 0x04)
								&& !(pAutoRun->IsRunning() && pSender->IsMonster()))
							g_objHero.SetActionCmd(_ACTION_BRUISE0, nDir);

						if (pSender && pSender->TestStatus(USERSTATUS_ADJUST_XP))
							g_objHero.m_objEffect.Add("Xattack05",false,0,g_objHero.GetLook());

						if (g_objHero.QueryMateInTeam()->IsMateNear())
							::PostCmd(CMD_NORMAL + 605, 0);
					}
					else
					{
						g_objHero.AddZoomNum(m_pInfo->dwData, pTarget->GetZoomNumType(pSender, 0), dwColor, 300, 30);
						if (!g_objHero.IsMoving()
								&& !g_objHero.IsAttacking()
								&& !(pAutoRun->IsRunning() && pSender->IsMonster()))
							g_objHero.SetActionCmd(_ACTION_DODGE0, nDir);
					}
				}
				else
				{
					pTarget->FlashLastAttackTime();
					if (m_pInfo->dwData > 0)
					{
						if (pTarget->IsGuard())
							dwColor = _COLOR_BLUE;

						CCommand cmd;
						cmd.iType	= _COMMAND_ACTION;
						cmd.iStatus	= _CMDSTATUS_BEGIN;
						cmd.nDir	= pTarget->GetDir(pSender);
						cmd.nData	= _ACTION_BRUISE0;

						CONST CActionDelayInfo* pInfoDelay = NULL;
 						CONST CWeaponInfo* pInfoWeapon = NULL;

						if (pSender)
						{
							DWORD dwKey = pSender->GetActionDelayInfoKey(pTarget);
							pInfoDelay = RoleDataQuery()->GetActionDelayInfo(dwKey);

							dwKey = pSender->GetWeaponInfoKey(pTarget);
							pInfoWeapon = RoleDataQuery()->GetWeaponInfo(dwKey);
						}

						DWORD tmDelay = 200;
						if (pInfoDelay)
							tmDelay = pInfoDelay->tmWoundDelay;


						CONST CHAR* pszEffect	= NULL;
						CONST CHAR* pszSound	= NULL;
						if (pInfoWeapon)
						{
							pszEffect	= pInfoWeapon->strHitEffect.c_str();
							pszSound	= pInfoWeapon->strHitSound.c_str();
						}

						pTarget->AddZoomNum(m_pInfo->dwData, pTarget->GetZoomNumType(pSender, 0), dwColor, tmDelay, 30);

						pTarget->SetTimerCommand(cmd, ::TimeGet() + tmDelay, pszEffect, pszSound);

						if (pTarget->IsNpc())
						{
							int nLife = (int)pTarget->GetData(CPlayer::_PLAYER_LIFE)-(int)m_pInfo->dwData;
							pTarget->SetData(CPlayer::_PLAYER_LIFE, __max(0, nLife));
						}
						if (pSender && pSender->TestStatus(USERSTATUS_ADJUST_XP))
							pTarget->m_objEffect.Add("Xattack05",false,0,pTarget->GetLook());

						if (g_objHero.QueryMateInTeam()->IsMateNear() && strcmp(pTarget->GetName(), g_objHero.GetMate()) == 0)
							::PostCmd(CMD_NORMAL + 605, 0);
					}
					else
					{
						CCommand cmd;
						cmd.iType	= _COMMAND_ACTION;
						cmd.iStatus	= _CMDSTATUS_BEGIN;
						cmd.nData	= _ACTION_DODGE0;
						cmd.nDir	= nDir;

						CONST CActionDelayInfo* pInfoDelay = NULL;
						CONST CWeaponInfo* pInfoWeapon = NULL;

						if (pSender)
						{
							DWORD dwKey = pSender->GetActionDelayInfoKey(pTarget);
							pInfoDelay = RoleDataQuery()->GetActionDelayInfo(dwKey);

							dwKey = pSender->GetWeaponInfoKey(pTarget);
							pInfoWeapon = RoleDataQuery()->GetWeaponInfo(dwKey);
						}


						DWORD tmDelay = 200;
						if (pInfoDelay)
							tmDelay = pInfoDelay->tmBlockDelay;

						CONST CHAR* pszEffect	= NULL;
						CONST CHAR* pszSound	= NULL;
						if (pInfoWeapon)
						{
							pszEffect	= pInfoWeapon->strBlkEffect.c_str();
							pszSound	= pInfoWeapon->strBlkSound.c_str();
						}
						pTarget->AddZoomNum(m_pInfo->dwData, pTarget->GetZoomNumType(pSender, 0), dwColor, tmDelay, 30);

						pTarget->SetTimerCommand(cmd, ::TimeGet() + tmDelay, pszEffect, pszSound);
					}
				}

				if (m_pInfo->dwData1C & 0x01)
				{
					if (!pTarget->m_objEffect.TestEffect("defshareget"))
						pTarget->m_objEffect.Add("defshareget", false, 0, pTarget->GetLook(), false);
				}
				else if (m_pInfo->dwData1C & 0x04)
				{
					if (!pTarget->m_objEffect.TestEffect("harm1"))
						pTarget->m_objEffect.Add("harm1", false, 0, pTarget->GetLook(), false);
				}
			}
		}
		break;

	case INTERACT_RUSHATK:
		{
			if (pSender)
			{
			}
		}
		break;

	case INTERACT_KILL:
		{
			if (pTarget)
			{
				pTarget->SetData(CPlayer::_PLAYER_LIFE, 0);
				pTarget->ResetStepDir();

				if (g_objHero.GetID() == m_pInfo->idTarget)
				{
					pTarget->SetPos(m_pInfo->unPosX, m_pInfo->unPosY);
					::PostCmd(CMD_DIE);
				}

				if (pTarget->IsPlayer())
				{
					CCommand cmd;
					cmd.iType	= _COMMAND_DIE;
					cmd.iStatus	= _CMDSTATUS_BEGIN;
					cmd.nDir		=pTarget->GetDir(pSender);
					cmd.dwData		=m_pInfo->usData0;

					pTarget->SetCommand(&cmd);
				}
				else
				{
					CONST CActionDelayInfo* pInfoDelay = NULL;
 					CONST CWeaponInfo* pInfoWeapon = NULL;

					if (pSender)
					{
						DWORD dwKey = pSender->GetActionDelayInfoKey(pTarget);
						pInfoDelay = RoleDataQuery()->GetActionDelayInfo(dwKey);

						dwKey = pSender->GetWeaponInfoKey(pTarget);
						pInfoWeapon = RoleDataQuery()->GetWeaponInfo(dwKey);
					}


					DWORD tmDelay = 200;
					if (pInfoDelay)
						tmDelay = pInfoDelay->tmDieDelay;


					CONST CHAR* pszEffect	= NULL;
					CONST CHAR* pszSound	= NULL;
					if (pInfoWeapon)
					{
						pszEffect	= pInfoWeapon->strBlkEffect.c_str();
						pszSound	= pInfoWeapon->strBlkSound.c_str();
					}

					pTarget->ResetActionData();
					pTarget->ClrTimerCommand();

					CCommand cmd;
					cmd.iType	= _COMMAND_DIE;
					cmd.iStatus	= _CMDSTATUS_BEGIN;
					cmd.nDir	=pTarget->GetDir();
					cmd.dwData	=m_pInfo->usData0;

					pTarget->SetTimerCommand(cmd, ::TimeGet() + tmDelay, pszEffect, pszSound);
				}

				if (pSender && !pTarget->IsNpc() && !pTarget->IsMyPet())
				{
					const OBJID idMsgDie = 100123;
					g_objGameMsg.AddMsg(_TXTATR_TALK, GameDataSetQuery()->GetStr(idMsgDie), pTarget->GetName());
				}
			}

			if (!pSender)
			{
				pSender = g_objHero.GetPet(m_pInfo->idSender, 0);
				if (!pSender || !g_objHero.HasPetItem(((CPet*)pSender)->GetItemID()))
					return;
			}

			if (pSender)
			{
				if ((pSender->GetID() == g_objHero.GetID() || pSender->IsMyPet()) && pTarget && pTarget->IsMonster())
				{
					if (g_objHero.TestStatus(USERSTATUS_XPFULL))
					{
						g_objHero.AddKoCount();
					}
					if (!pTarget->IsGuard())
					{
						const CMonsterInfo* pMonsterInfo = RoleDataQuery()->GetMonsterInfoByType(pTarget->GetMonsterTypeId());
						if (pMonsterInfo)
						{
							int nCount = g_objHero.QueryMonsterFace()->GetCount(pMonsterInfo->dwReserved[2], 0);
							if (nCount != -1)
								g_objHero.QueryMonsterFace()->SetCount(pMonsterInfo->dwReserved[2], nCount + 1);
							else
								g_objHero.QueryMonsterFace()->SetCount(pMonsterInfo->dwReserved[2], 1);
							g_objHero.QueryMonsterFace()->SetCount(999999, g_objHero.QueryMonsterFace()->GetCount(999999, 0) + 1);
							g_objHero.QueryMonsterFace()->AddFace(pMonsterInfo->dwReserved[2], g_objHero.QueryMonsterFace()->GetCount(pMonsterInfo->dwReserved[2], 0), false);
						}
					}
				}
				if (pTarget && pTarget->IsPet())
					pTarget->m_objEffect.Add("baby_d2");

				if (pTarget && (pTarget->IsPlayer() || pTarget->IsPet()))
				{
					if (pSender->GetID() == g_objHero.GetID() || pSender->IsMyPet())
					{
						OBJID idMyTarget = g_objHero.GetIDMyTarget();
						BOOL bOwner = false;
						CPlayer* pPlayer = g_objPlayerSet.GetPlayer(idMyTarget, false);
						if (pPlayer && pPlayer->IsPet() && pPlayer->GetPetOwnerId() == pTarget->GetID())
							bOwner = true;
						if (idMyTarget == pTarget->GetID() || bOwner)
							g_objHero.SetIDMyTarget(ID_NONE);

						OBJID idWhoAttackMe = g_objHero.GetIDWhoAttackMe();
						bOwner = false;
						pPlayer = g_objPlayerSet.GetPlayer(idWhoAttackMe, false);
						if (pPlayer && pPlayer->IsPet() && pPlayer->GetPetOwnerId() == pTarget->GetID())
							bOwner = true;
						if (idWhoAttackMe == pTarget->GetID() || bOwner)
							g_objHero.SetIDWhoAttackMe(ID_NONE);

						g_objHero.ClearPetTargets(pTarget->GetID());
					}
					if (pSender->GetID() == g_objHero.GetID() && pTarget->IsPlayer())
					{
						IPkGame* pPkGame = g_objHero.QueryPkGame();
						if (pPkGame->IsActive())
							pPkGame->AddKill();
					}
				}
			}
		}
		break;
	case INTERACT_SOUL:
		if(pSender && !pSender->IsNpc() && pSender->IsPet())
		{
			if (m_pInfo->usData0 >= 20)
			{
				::LogMsg("ERROR::Soul Data Error");
				return;
			}
			CPet* pPet = (CPet*)pSender;
			if (pPet->IsMyPet())
			{
				pPet->AddPetSoul(m_pInfo->usData1);
			}
			for(int i=0;i<m_pInfo->usData0;i++)
			{
				CMagicEffect* pEffect =
					CMagicEffect::CreateNew(m_pInfo->idTarget, m_pInfo->idSender,
					0, 0, MAGICEFFECT_SOUL,i);
				if(pEffect)
				{
					g_objGameMap.AddMagicEffect(pEffect);
				}
			}
		}
		break;

	case 35:
		{
			CMagicEffect* pEffect = CMagicEffect::CreateNew(m_pInfo->idTarget, m_pInfo->idSender, 0, 0, MAGICEFFECT_SOUL, 0);
			if(pEffect)
				g_objGameMap.AddMagicEffect(pEffect);
			if(g_objHero.GetID() == m_pInfo->idSender)
			{
				if(!g_objHero.TestStatus(USERSTATUS_XPFULL) || g_objHero.GetTeamMemberAmount() <= 1)
					::PostCmd(CMD_NORMAL + 483, 0);
			}
		}
		break;

	case INTERACT_ABORTMAGIC:
		{
			if(pSender && !pSender->IsMoving() && pSender->GetID() == g_objHero.GetID())
				g_objHero.SetActionCmd(_ACTION_STANDBY);
		}
		break;
	case INTERACT_SHOOT:
		{
			if(pSender && pTarget )
			{
				if ( pTarget->GetID() == g_objHero.GetID())
					g_objHero.SetIDWhoAttackMe(pSender->GetID());
				else
					pTarget->SetIDWhoAttackMe(pSender->GetID());
			}
			if(pSender && pTarget && (pTarget->GetID() == g_objHero.GetID() || pTarget->IsMyPet()))
				g_objHero.SetIDMyTarget(pTarget->GetID());
			BOOL bFirst = g_objHero.m_bFirstAtk;
			if (pSender && g_objHero.GetID() == pSender->GetID())
			{
				if (g_objHero.m_bFirstAtk)
				{
					g_objHero.m_bFirstAtk = false;
				}
				else
				{
					int nAction = _ACTION_ATTACK0+::RandGet(3);
					int nDir	= g_objHero.GetDir(pTarget);
					g_objHero.SetActionCmd(nAction, nDir);

					CMagicEffect* pEffect = CMagicEffect::CreateNew(pSender->GetID(), pTarget->GetID(), pSender->GetRWeapon(), 0);
					g_objGameMap.AddMagicEffect(pEffect);
					pEffect->AddRoleInfo(m_pInfo->idTarget, m_pInfo->dwData);
					return;
				}
			}
			else
			{
				pSender->ResetStepDir();

				int nAction = _ACTION_ATTACK0+::RandGet(3);
				int nDir	= pSender->GetDir(pTarget);
				pSender->SetActionCmd(nAction, nDir);
			}
			if (g_objHero.GetID() == pSender->GetID() && bFirst)
			{
				if (m_pInfo->dwData > 0)
				{
					if (!pTarget->IsAttacking())
						pTarget->SetActionCmd(_ACTION_BRUISE0, pTarget->GetDir(pSender));

					DWORD dwColor = _COLOR_YELLOW;
					if (g_objHero.GetID() == pTarget->GetID())
						dwColor = _COLOR_RED;
					pTarget->AddZoomNum(m_pInfo->dwData, pTarget->GetZoomNumType(pSender, 0), dwColor, 300, 30);

					if (pTarget->IsNpc() )
					{
						int nLife = (int)pTarget->GetData(CPlayer::_PLAYER_LIFE)-(int)m_pInfo->dwData;
						pTarget->SetData(CPlayer::_PLAYER_LIFE, __max(0, nLife));
						pTarget->SetLife(__max(0, nLife));
					}
				}
				else
				{
					pTarget->AddZoomNum(m_pInfo->dwData, pTarget->GetZoomNumType(pSender, 0), _COLOR_YELLOW, 300, 30);
					if (!pTarget->IsAttacking() && pTarget->IsPlayer())
						pTarget->SetActionCmd(_ACTION_DODGE0, pTarget->GetDir(pSender));
				}

			}
			else
			{
				pSender->ResetStepDir();

				if (!pSender->IsMoving())
				{
					pSender->ResetActionData();
				}

				int nAction = _ACTION_ATTACK0+::RandGet(3);
				int nDir	= pSender->GetDir(pTarget);
				pSender->SetActionCmd(nAction, nDir);
				if(pSender && pTarget)
				{
					CMagicEffect* pEffect = CMagicEffect::CreateNew(pSender->GetID(), pTarget->GetID(), pSender->GetRWeapon(), 0);
					g_objGameMap.AddMagicEffect(pEffect);
					pEffect->AddRoleInfo(m_pInfo->idTarget, m_pInfo->dwData);
				}
			}
		}
		break;
	default:
		break;
	}
}
