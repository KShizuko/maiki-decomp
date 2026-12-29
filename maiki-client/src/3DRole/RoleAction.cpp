#pragma warning(disable:4786)
#include "basefunc.H"
#include "3dgamemap.H"
#include "role.H"
#include "gameplayerset.H"
#include "hero.H"
#include "GameMsg.h"
#include "3droledata.H"
#include "AutoRun.h"
#include "3DMapEffect.h"

#define _USE_ASTAR
const DWORD _TIME_FAINT	=150;

void CRole::StaticAction(int nAction, int nDir )
{
	m_Info.posActionBegin.x	=m_Info.posWorld.x;
	m_Info.posActionBegin.y	=m_Info.posWorld.y;
	m_Info.posActionEnd.x	=m_Info.posWorld.x;
	m_Info.posActionEnd.y	=m_Info.posWorld.y;

	if (nDir != -1)
		m_Info.iDirection = nDir;

	m_Info.iActType = nAction;

	if (m_Info.iActType >= _ACTION_ATTACK0 && m_Info.iActType <= _ACTION_ATTACK2)
		m_tmLastAtk = ::TimeGet();
}

BOOL CRole::StandBy(void)
{
	m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
	m_Info.iActType	=_ACTION_STANDBY;
	if(this->IsFlying())
		m_Info.iActType	=_ACTION_FLY_STANDBY;
	if(::TimeGet() - m_tmLastAtk < TIME_INBATTLE && this->IsPlayer())
		m_Info.iActType	=_ACTION_ALERT;

	m_Info.posActionBegin.x	=m_Info.posWorld.x;
	m_Info.posActionBegin.y	=m_Info.posWorld.y;
	m_Info.posActionEnd.x	=m_Info.posWorld.x;
	m_Info.posActionEnd.y	=m_Info.posWorld.y;

	return true;
}

BOOL CRole::Mine(void)
{
	MYASSERT (_COMMAND_MINE == m_Info.cmdProc.iType);

	m_Info.cmdProc.iStatus	= _CMDSTATUS_ACCOMPLISH;
	m_Info.iActType			= _ACTION_MINE;

	m_Info.posActionBegin.x	= m_Info.posWorld.x;
	m_Info.posActionBegin.y	= m_Info.posWorld.y;
	m_Info.posActionEnd.x	= m_Info.posWorld.x;
	m_Info.posActionEnd.y	= m_Info.posWorld.y;

	return true;
}

BOOL CRole::Bump(void)
{
	MYASSERT (m_Info.cmdProc.iType == _COMMAND_BUMP);

	if (m_Info.cmdProc.iStatus == _CMDSTATUS_BEGIN)
		m_Info.cmdProc.iStatus = _CMDSTATUS_PROGRESS;

	if (m_Info.cmdProc.iStatus == _CMDSTATUS_PROGRESS ||
			m_Info.cmdProc.iStatus == _CMDSTATUS_CONTINUE)
	{
		m_Info.objPath.ClearStep();

		CPlayer* pTarget = g_objPlayerSet.GetPlayer(m_Info.cmdProc.idTarget);
		if (pTarget)
		{
			CMyPos posTarget;
			pTarget->GetPos(posTarget);

			CMyPos posMyself;
			this->GetPos(posMyself);

			int nAtkRange = 1;
			if (abs(posMyself.x-posTarget.x) <= nAtkRange
					&& abs(posMyself.y-posTarget.y) <= nAtkRange)
			{
				if (!(posMyself.x == posTarget.x && posMyself.y == posTarget.y))
				{
					this->SetDir(this->GetDir(posTarget));

					m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
					m_Info.iActType	        =_ACTION_BUMP;

					m_Info.posActionBegin.x	=m_Info.posWorld.x;
					m_Info.posActionBegin.y	=m_Info.posWorld.y;

					CMyPos posDes = { posTarget.x+_DELTA_X[m_Info.iDirection],
						posTarget.y+_DELTA_Y[m_Info.iDirection] };

					if (g_objGameMap.TestPath(pTarget, posDes, 20) && pTarget->IsBumpBackEnable())
					{
						g_objGameMap.Cell2World(posTarget.x,
							posTarget.y,
							m_Info.posActionEnd.x,
							m_Info.posActionEnd.y);
					}
					else
						m_Info.posActionEnd = m_Info.posActionBegin;

					m_tmLastAtk = ::TimeGet();
					return true;
				}
			}
		}
		else
		{
			m_Info.objPath.ClearStep();

			StandBy();
			m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
			return false;
		}

		CMyPos posTarget;
		pTarget->GetPos(posTarget);

		g_objGameMap.FindPath(m_Info.objPath, m_Info.posMap, posTarget, 20, NULL);
		if (m_Info.objPath.GetStepAmount() > 0)
		{
			StepInfo infoStep;
			m_Info.iDirection = m_Info.objPath.GetNextStep(infoStep);
			this->Step();

			if (m_Info.cmdProc.iStatus == _CMDSTATUS_PROGRESS)
			{
				m_Info.iActType	=_ACTION_RUNL;
				m_Info.cmdProc.iStatus =_CMDSTATUS_CONTINUE;
			}
			else if (m_Info.cmdProc.iStatus == _CMDSTATUS_CONTINUE)
			{
				m_Info.iActType	=_ACTION_RUNR;
				m_Info.cmdProc.iStatus =_CMDSTATUS_PROGRESS;
			}
		}
		else
		{
			m_Info.objPath.ClearStep();

			this->StandBy();

			m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
			return false;
		}
	}

	return true;
}

BOOL CRole::Action(void)
{
	m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
	m_Info.iActType	        =m_Info.cmdProc.nData;
	if (_ACTION_POPOFF != m_Info.iActType)
		this->SetDir(m_Info.cmdProc.nDir);
	else
		this->SetDir((m_Info.cmdProc.nDir));

	m_Info.posActionBegin.x	=m_Info.posWorld.x;
	m_Info.posActionBegin.y	=m_Info.posWorld.y;

	m_Info.nPosActionBeginZ = m_Info.nZ;
	m_Info.nPosActionEndZ = m_Info.cmdProc.nTargetZ;
	if (m_Info.cmdProc.dwData == 0)
	{
		m_Info.posActionEnd.x	=m_Info.posWorld.x;
		m_Info.posActionEnd.y	=m_Info.posWorld.y;
	}
	else if (m_Info.cmdProc.dwData == 1)
	{
		g_objGameMap.Cell2World(m_Info.posMap.x+_DELTA_X[m_Info.cmdProc.nDir],
								m_Info.posMap.y+_DELTA_Y[m_Info.cmdProc.nDir],
								m_Info.posActionEnd.x,
								m_Info.posActionEnd.y);
	}
	else if (m_Info.cmdProc.dwData == 2)
	{
		g_objGameMap.Cell2World(m_Info.cmdProc.posTarget.x,
								m_Info.cmdProc.posTarget.y,
								m_Info.posActionEnd.x,
								m_Info.posActionEnd.y);
	}

	if (m_Info.iActType == _ACTION_ATTACK0
			|| m_Info.iActType == _ACTION_ATTACK1
			|| m_Info.iActType == _ACTION_ATTACK2
			|| m_Info.iActType == _ACTION_BUMP
			|| m_Info.iActType == _ACTION_JUMP_ATK)
	{
		m_tmLastAtk = ::TimeGet();
		if(this->GetID() == g_objHero.GetID())
			g_objHero.StampData631C();
	}
	if(this->GetID() == g_objHero.GetID())
	{
		CMyPos posCell;
		g_objGameMap.World2Cell(m_Info.posActionBegin.x, m_Info.posActionBegin.y, posCell.x, posCell.y);
		::DebugMsg("BeginPos(%d, %d)\n", posCell.x, posCell.y);
		g_objGameMap.World2Cell(m_Info.posActionEnd.x, m_Info.posActionEnd.y, posCell.x, posCell.y);
		::DebugMsg("EndPos(%d, %d)\n", posCell.x, posCell.y);
	}

	return true;
}

BOOL CRole::Pose(void)
{
	this->SetDir(m_Info.cmdProc.nDir);

	m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
	m_Info.iActType	        =m_Info.cmdProc.nData;

	m_Info.posActionBegin.x	=m_Info.posWorld.x;
	m_Info.posActionBegin.y	=m_Info.posWorld.y;
	m_Info.posActionEnd.x	=m_Info.posWorld.x;
	m_Info.posActionEnd.y	=m_Info.posWorld.y;

	return false;
}
BOOL CRole::Kongfu(void)
{
	if(_CMDSTATUS_BEGIN == m_Info.cmdProc.iStatus)
	{
		m_Info.cmdProc.dwData = 0;
		m_Info.cmdProc.iStatus = _CMDSTATUS_CONTINUE;
	}
	if(m_Info.cmdProc.iStatus == _CMDSTATUS_CONTINUE)
	{
		KongfuAction actionKongfu = m_setKongfu[m_Info.cmdProc.dwData];
		m_Info.iActType = actionKongfu.nAction;
		m_Info.cmdProc.nDir = (actionKongfu.cDir + this->GetDir())%8;
		m_Info.iDirection = (actionKongfu.cDir + this->GetDir())%8;
		m_Info.cmdProc.dwData ++;

		m_Info.posActionBegin.x	=m_Info.posWorld.x;
		m_Info.posActionBegin.y	=m_Info.posWorld.y;

		CMyPos posEnd = m_Info.posMap;
		for(unsigned int i = 0; i < actionKongfu.setStep.size(); i ++)
		{
			posEnd.x += _DELTA_X[(actionKongfu.setStep[i] + this->GetDir())%8];
			posEnd.y += _DELTA_Y[(actionKongfu.setStep[i] + this->GetDir())%8];
		}
		g_objGameMap.Cell2World(posEnd.x, posEnd.y, m_Info.posActionEnd.x, m_Info.posActionEnd.y);
		this->m_objEffect.Add(actionKongfu.szEffect,false,0,this->GetLook());
		if(m_Info.cmdProc.dwData >= m_setKongfu.size())
		{
			m_Info.cmdProc.iStatus = _CMDSTATUS_ACCOMPLISH;
			return true;
		}
		this->SetDir(m_Info.cmdProc.nDir);
	}
	return false;
}

BOOL CRole::Emotion(void)
{
	this->SetDir(m_Info.cmdProc.nDir);

	BOOL bAccomplished	=false;
	const SocialityActionInfo* pInfo = this->GetActionSociality(m_Info.cmdProc.nData);
	if (pInfo)
	{
		if (m_pIRoleView)
			m_pIRoleView->PrepareAction(m_Info.cmdProc.nData);
		if (pInfo->wData0 != 0)
		{
			if (m_pIRoleView)
				m_pIRoleView->PrepareAction(pInfo->wData0);
			m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
			m_Info.iActType	        =m_Info.cmdProc.nData;
			if (this->IsPet())
			{
				((CPet*)this)->SetSocialityId(pInfo->wData0);
				const SocialityActionInfo* pNext = RoleDataQuery()->GetSocialityAction(pInfo->wData0);
				if (pNext)
				{
					if (m_pIRoleView)
						m_pIRoleView->PrepareAction(pNext->nData);
					m_Info.cmdProc.nData = pNext->nData;
				}
			}
			else
				m_Info.cmdProc.nData = pInfo->wData0;
		}
		else if (pInfo->ucData2 != 0)
		{
			m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
			m_Info.iActType	        =m_Info.cmdProc.nData;
		}
		else if (pInfo->ucData3 != 0)
		{
			m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
			m_Info.iActType	        =m_Info.cmdProc.nData;
		}
		else
		{
			m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
			m_Info.iActType	        =m_Info.cmdProc.nData;
			bAccomplished           =true;
		}
	}
	else
	{
		switch(m_Info.cmdProc.nData)
		{
		case _ACTION_SITDOWN:
			if(_CMDSTATUS_BEGIN == m_Info.cmdProc.iStatus)
			{
				m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
				m_Info.iActType	        =_ACTION_SITDOWN;
			}
			else if(_CMDSTATUS_PROGRESS == m_Info.cmdProc.iStatus)
			{
				if (m_pIRoleView)
					m_pIRoleView->PrepareAction(_ACTION_SITDOWN_STATIC);
				m_Info.cmdProc.iStatus	=_CMDSTATUS_CONTINUE;
				m_Info.iActType	        =_ACTION_SITDOWN_STATIC;
			}
			break;
		case _ACTION_SITDOWN_STATIC:
			if (m_pIRoleView)
				m_pIRoleView->PrepareAction(_ACTION_SITDOWN_STATIC);
			m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
			m_Info.iActType	        =_ACTION_SITDOWN_STATIC;
			break;
		default:
			m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
			m_Info.iActType	        =_ACTION_STANDBY;
			bAccomplished           =true;
			break;
		}
	}

	m_Info.posActionBegin.x	=m_Info.posWorld.x;
	m_Info.posActionBegin.y	=m_Info.posWorld.y;
	m_Info.posActionEnd.x	=m_Info.posWorld.x;
	m_Info.posActionEnd.y	=m_Info.posWorld.y;

	return bAccomplished;
}

BOOL CRole::Attack(void)
{
	m_Info.posActionBegin.x	=m_Info.posWorld.x;
	m_Info.posActionBegin.y	=m_Info.posWorld.y;
	m_Info.posActionEnd.x	=m_Info.posWorld.x;
	m_Info.posActionEnd.y	=m_Info.posWorld.y;
	if(m_Info.idRWeaponType/1000 == 470)
		m_Info.iActType = _ACTION_MINE;
	else
		m_Info.iActType	        =(_ACTION_ATTACK0+::RandGet(3));
	m_Info.iDirection		=m_Info.cmdProc.nDir;
	m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;

	m_tmLastAtk = ::TimeGet();
	return true;
}

BOOL CRole::RushAtk(void)
{
	if (_CMDSTATUS_BEGIN == m_Info.cmdProc.iStatus)
	{
		CPlayer* pTarget	=g_objPlayerSet.GetPlayer(m_Info.cmdProc.idTarget);
		if (!pTarget)
		{
			if(g_objHero.GetID() == (OBJID)m_Info.cmdProc.idTarget)
				pTarget	=&g_objHero;
			else
			{
				this->StandBy();
				return true;
			}
		}

		m_Info.iDirection	=m_Info.cmdProc.nDir;

		CMyPos posTarget;
		pTarget->GetPos(posTarget);
		posTarget.x	-=_DELTA_X[m_Info.cmdProc.nDir];
		posTarget.y	-=_DELTA_Y[m_Info.cmdProc.nDir];

		m_Info.posActionBegin.x	=m_Info.posWorld.x;
		m_Info.posActionBegin.y	=m_Info.posWorld.y;

		g_objGameMap.Cell2World(posTarget.x, posTarget.y, m_Info.posActionEnd.x, m_Info.posActionEnd.y);

		m_Info.cmdProc.iStatus	=_CMDSTATUS_DEPART;
		m_Info.cmdProc.posTarget=posTarget;

		m_Info.iActType			=_ACTION_JUMP2;
		m_Info.iDirection		=this->GetDir(m_Info.cmdProc.posTarget);

		return false;
	}
	else if (m_Info.cmdProc.iStatus	== _CMDSTATUS_DEPART)
	{
		this->Attack();
		return true;
	}

	return true;
}

BOOL CRole::LockBooth(void)
{
	assert(m_Info.cmdProc.iType==_COMMAND_LOCKBOOTH);

	if (m_Info.cmdProc.iStatus == _CMDSTATUS_BEGIN)
		m_Info.cmdProc.iStatus = _CMDSTATUS_PROGRESS;

	if (m_Info.cmdProc.iStatus == _CMDSTATUS_PROGRESS ||
			m_Info.cmdProc.iStatus == _CMDSTATUS_CONTINUE)
	{
		m_Info.objPath.ClearStep();

		CPlayer* pTarget = g_objPlayerSet.GetPlayer(m_Info.cmdProc.idTarget);
		if (!pTarget)
		{
			m_Info.objPath.ClearStep();
			StandBy();
			this->SetDir(m_Info.cmdProc.nDir);
			m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
			return false;
		}

		CMyPos posTarget;
		pTarget->GetPos(posTarget);

		CMyPos posBooth;
		posBooth.x = posTarget.x + _DELTA_X[6];
		posBooth.y = posTarget.y + _DELTA_Y[6];
		g_objGameMap.FindPath(m_Info.objPath, m_Info.posMap, posBooth, 20, NULL);
		if(m_Info.objPath.GetStepAmount() > 0)
		{
			StepInfo infoStep;
			m_Info.objPath.GetNextStep(infoStep);
			m_Info.iDirection = infoStep.cStepDir;
			Step();

			if (m_Info.cmdProc.iStatus == _CMDSTATUS_PROGRESS)
			{
				m_Info.cmdProc.iStatus	=_CMDSTATUS_CONTINUE;
				if(m_Info.iActType == _ACTION_RUNR || m_Info.iActType == _ACTION_RUNL)
					m_Info.iActType	=_ACTION_RUNL;
				else
					m_Info.iActType	=_ACTION_WALKL;
			}
			else
			{
				m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
				if(m_Info.iActType == _ACTION_RUNR || m_Info.iActType == _ACTION_RUNL)
					m_Info.iActType	=_ACTION_RUNR;
				else
					m_Info.iActType	=_ACTION_WALKR;
			}
		}
		else
		{
			StandBy();
			m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
		}
	}


	return true;
}
BOOL CRole::LockAtk(void)
{
	assert(m_Info.cmdProc.iType==_COMMAND_LOCKATK);

	if (m_Info.cmdProc.iStatus == _CMDSTATUS_BEGIN)
	{
		m_Info.cmdProc.iStatus = _CMDSTATUS_PROGRESS;
	}

	if (m_Info.cmdProc.iStatus == _CMDSTATUS_PROGRESS ||
			m_Info.cmdProc.iStatus == _CMDSTATUS_CONTINUE)
	{
		m_Info.objPath.ClearStep();

		CPlayer* pTarget = g_objPlayerSet.GetPlayer(m_Info.cmdProc.idTarget, true);
		if (pTarget)
		{
			CMyPos posTarget;
			pTarget->GetPos(posTarget);

			CMyPos posMyself;
			this->GetPos(posMyself);

			int nAtkRange = (this->GetAddSize()+pTarget->GetAddSize()+1)/2+this->GetAtkRange();
			BOOL bCheck = false;
			if(!this->IsMyPet())
				bCheck = true;
			else
			{
				CPlayer* pStandPlayer = g_objPlayerSet.GetPlayer(posMyself.x, posMyself.y);
				if(!pStandPlayer || pStandPlayer == this)
					bCheck = true;
			}

			if (abs(posMyself.x-posTarget.x) <= nAtkRange &&
					abs(posMyself.y-posTarget.y) <= nAtkRange && bCheck)
			{
				m_Info.cmdProc.nDir = this->GetDir(posTarget);
				if(this->HaveBow())
				{
					this->Attack();
					CMyPos posTargetWorld;
					g_objGameMap.Cell2World(posTarget.x, posTarget.y, posTargetWorld.x, posTargetWorld.y);
					m_Info.posDir.x = posTargetWorld.x;
					m_Info.posDir.y = posTargetWorld.y;
					m_Info.bAdjustDir	=	true;
					if(pTarget)
					{
						CMagicEffect* pEffect = CMagicEffect::CreateNew(g_objHero.GetID(), pTarget->GetID(), g_objHero.GetRWeapon(), 0);
						g_objGameMap.AddMagicEffect(pEffect);
					}
				}
				else
				{
					if(this->IsMyPet())
					{
						CPlayer* pStandPlayer = g_objPlayerSet.GetPlayer(posMyself.x, posMyself.y);
						if(!pStandPlayer || pStandPlayer == this)
							this->Attack();
						else
						{
							StandBy();
							m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
							return false;
						}
					}
					this->Attack();
				}
				return true;
			}
		}
		else
		{
			m_Info.objPath.ClearStep();

			StandBy();
			m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
			return false;
		}

		CMyPos posTarget;
		pTarget->GetPos(posTarget);

		if(this->IsMyPet())
		{
			CMyPos posMyTarget;
			int nDir = ::RandGet(8);
			posMyTarget.x = posTarget.x + _DELTA_X[nDir];
			posMyTarget.y = posTarget.y + _DELTA_Y[nDir];
			CPlayer* pStandPlayer = g_objPlayerSet.GetPlayer(posMyTarget.x, posMyTarget.y);
			if(!pStandPlayer || pStandPlayer == this)
				g_objGameMap.FindPath(m_Info.objPath, m_Info.posMap, posMyTarget, 20, NULL);
			else
			{
				m_Info.objPath.ClearStep();

				StandBy();
				m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
				return false;
			}
		}
		else
		{
			g_objGameMap.FindPath(m_Info.objPath, m_Info.posMap, posTarget, 20, NULL);
		}
		if (m_Info.objPath.GetStepAmount() > 0)
		{
			StepInfo infoStep;
			m_Info.objPath.GetNextStep(infoStep);
			m_Info.iDirection = infoStep.cStepDir;
			Step();

			if (m_Info.cmdProc.iStatus == _CMDSTATUS_PROGRESS)
			{
				m_Info.cmdProc.iStatus	=_CMDSTATUS_CONTINUE;
				if(m_Info.iActType == _ACTION_RUNR || m_Info.iActType == _ACTION_RUNL)
					m_Info.iActType	=_ACTION_RUNL;
				else
					m_Info.iActType	=_ACTION_WALKL;
			}
			else
			{
				m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
				if(m_Info.iActType == _ACTION_RUNR || m_Info.iActType == _ACTION_RUNL)
					m_Info.iActType	=_ACTION_RUNR;
				else
					m_Info.iActType	=_ACTION_WALKR;
			}
		}
		else
		{
			m_Info.objPath.ClearStep();

			StandBy();
			m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
			return false;
		}
	}

	return true;
}

BOOL CRole::TeamFollow	(void)
{
	assert(_COMMAND_TEAMFOLLOW == m_Info.cmdProc.iType);
	CMyPos posOffset = m_Info.cmdProc.posTarget;

	CRole*	pTarget	=g_objPlayerSet.GetPlayer(m_Info.cmdProc.idTarget);
	if(!pTarget)
	{
		if(g_objHero.GetID() == m_Info.cmdProc.idTarget)
			pTarget	=&g_objHero;
		else
		{
			m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
			StandBy();
			m_Info.cmdProc.posTarget = posOffset;
			return false;
		}
	}
	if(!g_objHero.GetTeamMemberInfoByID(m_Info.cmdProc.idTarget))
	{
		m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
		StandBy();
		m_Info.cmdProc.posTarget = posOffset;
		return false;
	}
	CMyPos posTarget;
	pTarget->GetPos(posTarget);
	int nDir = pTarget->GetDir(this);

	m_Info.cmdProc.posTarget.x = posTarget.x + _DELTA_X[nDir] * m_Info.cmdProc.dwData;
 	m_Info.cmdProc.posTarget.y = posTarget.y + _DELTA_Y[nDir] * m_Info.cmdProc.dwData;

	if(m_Info.posMap.x != m_Info.cmdProc.posTarget.x ||
			m_Info.posMap.y != m_Info.cmdProc.posTarget.y)
	{
		m_Info.cmdProc.iStatus		=_CMDSTATUS_BEGIN;
	}

	if(m_Info.cmdProc.iStatus==_CMDSTATUS_BEGIN)
	{
		g_objGameMap.FindPath(m_Info.objPath, m_Info.posMap, m_Info.cmdProc.posTarget, 20, NULL);

		BOOL bHavePath = false;
		if(m_Info.objPath.GetStepAmount() > 0)
			bHavePath =true;

		if (bHavePath)
			m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
		else
		{
			m_Info.objPath.ClearStep();
			StandBy();
			m_Info.cmdProc.iStatus	=_CMDSTATUS_CONTINUE;
			m_Info.cmdProc.posTarget = posOffset;
			return false;
		}
	}

	if(m_Info.cmdProc.iStatus==_CMDSTATUS_PROGRESS)
	{
		if(m_Info.objPath.GetStepAmount() > 0)
		{
			StepInfo infoStep;
			m_Info.objPath.GetNextStep(infoStep);
			m_Info.iDirection = infoStep.cStepDir;
			Step();
		}
		else
		{
			StandBy();
			m_Info.cmdProc.iStatus	=_CMDSTATUS_CONTINUE;
		}
	}


	if(m_Info.cmdProc.iStatus==_CMDSTATUS_ACCOMPLISH)
	{
		m_Info.cmdProc.posTarget = posOffset;
		return true;
	}
	else
	{
		m_Info.cmdProc.posTarget = posOffset;
		return false;
	}
}

BOOL CRole::PickUp(void)
{
	MYASSERT (m_Info.cmdProc.iType == _COMMAND_PICKUP);
	CMyPos posMyself;
	this->GetPos(posMyself);
	CMyPos posTarget = m_Info.cmdProc.posTarget;

	int nRange = 0;
	if (m_Info.cmdProc.iStatus==_CMDSTATUS_BEGIN)
	{
		m_Info.objPath.ClearStep();

		g_objGameMap.FindPath(m_Info.objPath, m_Info.posMap, m_Info.cmdProc.posTarget, 20, NULL);

		if (abs(posMyself.x-posTarget.x) <= nRange &&
			abs(posMyself.y-posTarget.y) <= nRange)
		{
			StandBy();
			m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
			this->StaticAction(_ACTION_PICKUP, this->GetDir());
			if(this->IsFlying())
				m_objEffect.Add("fly_pickup");
			return true;
		}
		else if (m_Info.objPath.GetStepAmount() > 0)
			m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
		else
		{
			m_Info.objPath.ClearStep();
			m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;

			this->StandBy();
			return false;
		}
	}

	if (m_Info.cmdProc.iStatus == _CMDSTATUS_PROGRESS ||
		m_Info.cmdProc.iStatus == _CMDSTATUS_CONTINUE)
	{
		if (abs(posMyself.x-posTarget.x) <= nRange &&
			abs(posMyself.y-posTarget.y) <= nRange)
		{
			m_Info.cmdProc.iStatus = _CMDSTATUS_ACCOMPLISH;
			this->StaticAction(_ACTION_PICKUP, this->GetDir());
			if(this->IsFlying())
				m_objEffect.Add("fly_pickup");
			return true;
		}
		else
		{
			if(m_Info.objPath.GetStepAmount() > 0)
			{
				StepInfo infoStep;
				m_Info.objPath.GetNextStep(infoStep);
				m_Info.iDirection = infoStep.cStepDir;
				Step();

				if (m_Info.cmdProc.iStatus == _CMDSTATUS_PROGRESS)
				{
					m_Info.cmdProc.iStatus	=_CMDSTATUS_CONTINUE;
					if(m_Info.iActType == _ACTION_RUNR || m_Info.iActType == _ACTION_RUNL)
						m_Info.iActType	=_ACTION_RUNL;
					else
						m_Info.iActType	=_ACTION_WALKL;
				}
				else
				{
					m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
					if(m_Info.iActType == _ACTION_RUNR || m_Info.iActType == _ACTION_RUNL)
						m_Info.iActType	=_ACTION_RUNR;
					else
						m_Info.iActType	=_ACTION_WALKR;
				}
			}
			else
			{
				StandBy();
				m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
			}
		}
	}

	return false;
}

BOOL CRole::Jump(void)
{
	m_Info.objPath.ClearStep();

	m_lstStepDir.clear();

	m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
	m_Info.iActType			=_ACTION_JUMP2;
	if(this->IsFlying())
		m_Info.iActType			=_ACTION_FLY_MOVE;
	m_Info.iDirection		=this->GetDir(m_Info.cmdProc.posTarget);

	m_Info.posActionBegin.x	=m_Info.posWorld.x;
	m_Info.posActionBegin.y	=m_Info.posWorld.y;

	g_objGameMap.Cell2World(m_Info.cmdProc.posTarget.x, m_Info.cmdProc.posTarget.y, m_Info.posActionEnd.x, m_Info.posActionEnd.y);

	return true;
}
BOOL CPlayer::IsJump2(void)
{
	if(this->GetProfession() == 30 && this->TestStatus(USERSTATUS_XPFULL))
		return false;
	return m_Info.iActType == _ACTION_JUMP2;
}
BOOL CRole::IsFlying(void)
{
	if(this->TestStatus(USERSTATUS_SLOWDOWN2))
		return true;
	if(this->TestStatus(RoleStatusLow(0x20)))	return true;
	return false;
}
BOOL	CRole::TakeOff(void)
{
	m_Info.objPath.ClearStep();

	for(LIST_DIR::iterator it = m_lstStepDir.begin(); it != m_lstStepDir.end(); )
		m_lstStepDir.erase(it++);

	m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
	m_Info.iActType			=_ACTION_FLY_UP;
	if(m_Info.dwData90)
	{
		CInteractiveLayer* pLayer = g_objGameMap.GetInteractiveLayer();
		if(pLayer)
		{
			CMyPos posWorld;
			this->GetWorldPos(posWorld);
			C3DMapEffect* pEffect = C3DMapEffect::CreateNew(posWorld, (char*)"CallbackPet", true, false, false);
			if(pEffect)
				pLayer->AddMapObj(pEffect);
		}
	}
	if(m_Info.id != g_objHero.GetID() && m_Info.idMountType)
	{
		m_Info.dwDataD4 = m_Info.idMountType;
		this->SetMount(0);
	}
	m_pIRoleView->SetVariable(_VAR_EFFECT_HEIGHT, 50);
	return true;
}
BOOL	CRole::Landing(void)
{
	if (_CMDSTATUS_BEGIN == m_Info.cmdProc.iStatus)
	{
		m_Info.objPath.ClearStep();

		m_lstStepDir.clear();

		m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
		m_Info.iActType			=_ACTION_FLY_DOWN;
		this->SetFlyOffsetGoal(0);
		m_pIRoleView->SetVariable(_VAR_EFFECT_HEIGHT, 0);
		this->RestoreMount();
	}
	return true;
}
BOOL	CRole::Float(void)
{
	m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
	if(this->GetCommandType() == _COMMAND_FLOAT)
		m_Info.iActType		=_ACTION_FLY_STANDBY;
	if(::TimeGet() - m_tmLastAtk < 10000)
		m_Info.iActType		=_ACTION_FLY_ALERT;
	m_Info.posActionBegin	=m_Info.posWorld;
	m_Info.posActionEnd		=m_Info.posWorld;
	return true;
}
BOOL CRole::Die(void)
{
	enum
	{
			DIE_NORMAL			= 1,
			DIE_CRITICALHIT		= 2,
			DIE_MAGIC			= 3,
			DIE_FLOAT			= 4,
			DIE_ARROWSHOOT		= 5,
	};

	BOOL bReturn = false;
	if(m_Info.nFlyOffset != 0)
		m_Info.cmdProc.dwData = DIE_FLOAT;
	switch(m_Info.cmdProc.dwData)
	{
	case DIE_MAGIC:
		bReturn = this->DieDelay();
		break;
	case DIE_FLOAT:
		bReturn = this->DieFloat();
		break;
	case DIE_ARROWSHOOT:
		bReturn = this->DieDelay();
		break;
	default:
		bReturn = this->DieNormal();
		break;
	}

	return bReturn;
}

BOOL CRole::DieNormal(void)
{
	if (_CMDSTATUS_BEGIN == m_Info.cmdProc.iStatus)
	{
		m_Info.iActType		=_ACTION_DIE0;
		if (m_pIRoleView)
			m_pIRoleView->PrepareAction(_ACTION_DIE0);
		m_Info.iDirection	=m_Info.cmdProc.nDir;

		m_Info.cmdProc.iStatus	=_CMDSTATUS_CONTINUE;
	}
	else if (m_Info.cmdProc.iStatus	== _CMDSTATUS_CONTINUE)
	{
		if (m_Info.iActType == _ACTION_DIE0)
			m_Info.iActType = _ACTION_BODY0;
		else
			m_Info.iActType = _ACTION_BODY1;
		if (m_pIRoleView)
			m_pIRoleView->PrepareAction(m_Info.iActType);

		m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
	}

	m_Info.posActionBegin.x	=m_Info.posWorld.x;
	m_Info.posActionBegin.y	=m_Info.posWorld.y;
	m_Info.posActionEnd.x	=m_Info.posWorld.x;
	m_Info.posActionEnd.y	=m_Info.posWorld.y;

	return false;
}

BOOL CRole::DieFloat(void)
{
	if (_CMDSTATUS_BEGIN == m_Info.cmdProc.iStatus)
	{
		m_Info.iActType		=_ACTION_FLY_DIE;
		if (m_pIRoleView)
			m_pIRoleView->PrepareAction(_ACTION_FLY_DIE);

		m_Info.iDirection	=m_Info.cmdProc.nDir;
		m_Info.nFlyOffsetGoal = 0;

		m_Info.cmdProc.iStatus	=_CMDSTATUS_CONTINUE;
	}
	else if (m_Info.cmdProc.iStatus	== _CMDSTATUS_CONTINUE)
	{
		m_Info.iActType = _ACTION_BODY0;
		if (m_pIRoleView)
			m_pIRoleView->PrepareAction(_ACTION_BODY0);
		m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
	}

	m_Info.posActionBegin.x	=m_Info.posWorld.x;
	m_Info.posActionBegin.y	=m_Info.posWorld.y;
	m_Info.posActionEnd.x	=m_Info.posWorld.x;
	m_Info.posActionEnd.y	=m_Info.posWorld.y;

	return false;
}

BOOL CRole::DieDelay(void)
{
	if (_CMDSTATUS_BEGIN == m_Info.cmdProc.iStatus)
	{
		m_Info.iActType		=_ACTION_BRUISE0;
		if (m_pIRoleView)
			m_pIRoleView->PrepareAction(_ACTION_BRUISE0);
		m_Info.iDirection	=m_Info.cmdProc.nDir;

		m_Info.cmdProc.iStatus	=_CMDSTATUS_DEPART;
	}
	else if (m_Info.cmdProc.iStatus	== _CMDSTATUS_DEPART)
	{
		m_Info.iActType		=_ACTION_DIE0;
		if (m_pIRoleView)
			m_pIRoleView->PrepareAction(_ACTION_DIE0);
		m_Info.iDirection	=m_Info.cmdProc.nDir;

		m_Info.cmdProc.iStatus	=_CMDSTATUS_CONTINUE;
	}
	else if (m_Info.cmdProc.iStatus	== _CMDSTATUS_CONTINUE)
	{
		m_Info.iActType = _ACTION_BODY0;
		if (m_pIRoleView)
			m_pIRoleView->PrepareAction(_ACTION_BODY0);
		m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
	}

	m_Info.posActionBegin.x	=m_Info.posWorld.x;
	m_Info.posActionBegin.y	=m_Info.posWorld.y;
	m_Info.posActionEnd.x	=m_Info.posWorld.x;
	m_Info.posActionEnd.y	=m_Info.posWorld.y;

	return false;
}

void CRole::ResetStepDir()
{
	if (true)
		return;

	this->ResetActionData();

	int nSteps	=m_lstStepDir.size();
	if (nSteps <= 0)
		return;

	CMyPos posRole;
	this->GetPos(posRole);

	for (int i=0; i<nSteps; i++)
	{
		int nDirection	=m_lstStepDir.front();
		posRole.x	+=_DELTA_X[nDirection];
		posRole.y	+=_DELTA_Y[nDirection];

		m_lstStepDir.pop_front();
	}

	this->SetPos(posRole.x, posRole.y);
}

BOOL CRole::Step(void)
{
	if(m_Info.id == g_objHero.GetID())
	{
		CMyPos posHero, posAligne;
		g_objHero.GetPos(posHero);
		g_objHero.GetPos(posAligne);
		if(abs(posAligne.x - posHero.x) >= 2 || abs(posAligne.x - posHero.x) >= 2)
		{
			if(m_nWhichLeg == 1)
			{
				m_Info.iActType	=_ACTION_WALKL;
				m_nWhichLeg = 0;
			}
			else
			{
				m_Info.iActType	=_ACTION_WALKR;
				m_nWhichLeg = 1;
			}
			m_Info.posActionBegin.x	=m_Info.posWorld.x;
			m_Info.posActionBegin.y	=m_Info.posWorld.y;
			m_Info.posActionEnd.x =m_Info.posWorld.x;
			m_Info.posActionEnd.y =m_Info.posWorld.y;
			return true;
		}
	}
	BOOL bDoubleStep = false;
	if(m_Info.objPath.TestNextStep() != -1)
		bDoubleStep = true;
	int nStepAmount = 1;
	if(m_Info.bAdjustRun)
		bDoubleStep = false;
	BOOL bFollowRun = false;
	{
		CMyPos posHero, posAligne;
		this->GetPos(posHero);
		this->GetPos(posAligne);

		if(_COMMAND_TEAMFOLLOW == m_Info.cmdProc.iType && m_Info.objPath.GetStepAmount() >= 4)
			bFollowRun = true;
	}
	if(_COMMAND_FOLLOW == m_Info.cmdProc.iType)
		bFollowRun = true;
	if(m_nCmdRepeat < 2 && _COMMAND_FASTRUN == m_Info.cmdProc.iType)
		m_nCmdRepeat ++;
	if(bDoubleStep && (m_Info.cmdProc.iType == _COMMAND_RUNFORWARD || _COMMAND_RUN == m_Info.cmdProc.iType
		|| _COMMAND_PICKUP == m_Info.cmdProc.iType || _COMMAND_LOCKATK ==  m_Info.cmdProc.iType
		|| (_COMMAND_FASTRUN == m_Info.cmdProc.iType && m_nCmdRepeat < 2) || bFollowRun))
	{
		if(m_nWhichLeg == 1)
		{
			m_Info.iActType	=_ACTION_RUNL;
			m_nWhichLeg = 0;
		}
		else
		{
			m_Info.iActType	=_ACTION_RUNR;
			m_nWhichLeg = 1;
		}
		nStepAmount = 2;
	}
	else if(!(_COMMAND_FASTRUN == m_Info.cmdProc.iType && m_nCmdRepeat >= 2))
	{
		if(m_nWhichLeg == 1)
		{
			m_Info.iActType	=_ACTION_WALKL;
			m_nWhichLeg = 0;
		}
		else
		{
			m_Info.iActType	=_ACTION_WALKR;
			m_nWhichLeg = 1;
		}
	}
	m_Info.posActionBegin.x	=m_Info.posWorld.x;
	m_Info.posActionBegin.y	=m_Info.posWorld.y;

	if(nStepAmount == 2)
	{
		StepInfo info;
		m_Info.objPath.GetNextStep(info);
		m_Info.nNextStep = info.cStepDir%8;
		g_objGameMap.Cell2World(m_Info.posMap.x+_DELTA_X[m_Info.iDirection]+_DELTA_X[m_Info.nNextStep],
			m_Info.posMap.y+_DELTA_Y[m_Info.iDirection]+_DELTA_Y[m_Info.nNextStep],
			m_Info.posActionEnd.x,
			m_Info.posActionEnd.y);
		const int RUNDIRIDADDITION = 20;
		m_Info.nNextStep += RUNDIRIDADDITION;

		m_Info.bAdjustDir = true;
		m_Info.posDir.x = m_Info.posActionEnd.x;
		m_Info.posDir.y = m_Info.posActionEnd.y;
	}
	else
	{

		g_objGameMap.Cell2World(m_Info.posMap.x+_DELTA_X[m_Info.iDirection],
			m_Info.posMap.y+_DELTA_Y[m_Info.iDirection],
			m_Info.posActionEnd.x,
			m_Info.posActionEnd.y);
	}


	return true;
}

BOOL CRole::Walk(void)
{
	assert(m_Info.cmdProc.iType==_COMMAND_WALK);

#ifdef	_USE_ASTAR
	if (m_Info.cmdProc.iStatus==_CMDSTATUS_BEGIN)
	{
		m_Info.objPath.ClearStep();

		g_objGameMap.FindPath(m_Info.objPath, m_Info.posMap, m_Info.cmdProc.posTarget, 20, NULL);

		if(m_Info.objPath.GetStepAmount() > 0)
		{
			m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
		}
		else
		{
			m_Info.objPath.ClearStep();
			m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;

			StandBy();
			return false;
		}
	}

	if (m_Info.cmdProc.iStatus == _CMDSTATUS_PROGRESS ||
		m_Info.cmdProc.iStatus == _CMDSTATUS_CONTINUE)
	{
		if(m_Info.objPath.GetStepAmount() > 0)
		{
			StepInfo infoStep;
			m_Info.objPath.GetNextStep(infoStep);
			m_Info.iDirection = infoStep.cStepDir;
			Step();

			if (m_Info.cmdProc.iStatus == _CMDSTATUS_PROGRESS)
			{
				m_Info.cmdProc.iStatus	=_CMDSTATUS_CONTINUE;
				if(m_Info.iActType == _ACTION_WALKR)
					m_Info.iActType	=_ACTION_WALKL;
				else
					m_Info.iActType = _ACTION_WALKR;
			}
			else
			{
				m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
				if(m_Info.iActType == _ACTION_WALKR)
					m_Info.iActType	=_ACTION_WALKL;
				else
					m_Info.iActType = _ACTION_WALKR;
			}
		}
		else
		{
			m_Info.objPath.ClearStep();
			m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;

			StandBy();
		}
	}

#else
	if(m_Info.cmdProc.iStatus==_CMDSTATUS_BEGIN)
	{
		m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
	}

	if(m_Info.cmdProc.iStatus == _CMDSTATUS_PROGRESS ||
		m_Info.cmdProc.iStatus == _CMDSTATUS_CONTINUE)
	{
		if(IsMapReached())
		{
			m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
			StandBy();
		}
		else
		{
			int iStepDir	=GetStepDir();
			if(iStepDir==-1)
				StandBy();
			else
			{
				m_Info.iDirection	=iStepDir;
				Step();

				if (m_Info.cmdProc.iStatus == _CMDSTATUS_PROGRESS)
				{
					m_Info.cmdProc.iStatus	=_CMDSTATUS_CONTINUE;
					m_Info.iActType	=_ACTION_WALKL;
				}
				else
				{
					m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
					m_Info.iActType	=_ACTION_WALKR;
				}
			}
		}
	}

#endif

	if(m_Info.cmdProc.iStatus==_CMDSTATUS_ACCOMPLISH)
		return true;
	else
		return false;
}

BOOL CRole::WalkForward(void)
{
	assert(m_Info.cmdProc.iType == _COMMAND_WALKFORWARD);

	m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;

	this->SetDir(m_Info.cmdProc.nDir);
	this->Step();

	return true;
}

void	CRole::AddStep(CMyPos posCell)
{
	CPath objPath;
	objPath.ClearStep();
	m_Info.objPath.ClearStep();
	CMyPos posHero;
	g_objGameMap.World2Cell(m_Info.posActionEnd.x, m_Info.posActionEnd.y, posHero.x, posHero.y);
	g_objGameMap.FindPath(objPath, posHero, posCell, 20, NULL);
	int nAmount = objPath.GetStepAmount();
	for(int i= 0; i < nAmount; i ++)
	{
		StepInfo infoStep;
		objPath.GetNextStep(infoStep);
		m_Info.objPath.AddStep(infoStep.posStep, infoStep.cStepDir);
	}
}
BOOL CRole::FastRun(void)
{
	if (m_Info.id != g_objHero.GetID() && m_Info.cmdProc.iStatus == _CMDSTATUS_BEGIN)
		m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;

	if (m_Info.cmdProc.iStatus == _CMDSTATUS_BEGIN)
	{
		m_Info.objPath.ClearStep();

		g_objGameMap.FindPath(m_Info.objPath, m_Info.posMap, m_Info.cmdProc.posTarget, 20, NULL);

		if(m_Info.objPath.GetStepAmount() > 0)
		{
			m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
			return true;
		}
		m_Info.objPath.ClearStep();
		m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;

		StandBy();
		return false;
	}

	if (m_Info.cmdProc.iStatus == _CMDSTATUS_PROGRESS ||
			m_Info.cmdProc.iStatus == _CMDSTATUS_CONTINUE)
	{
		if(m_Info.objPath.GetStepAmount() > 0)
		{
			StepInfo infoStep;
			m_Info.objPath.GetNextStep(infoStep);
			m_Info.iDirection = infoStep.cStepDir;
			Step();

			if (m_Info.cmdProc.iStatus == _CMDSTATUS_PROGRESS)
				m_Info.cmdProc.iStatus	=_CMDSTATUS_CONTINUE;
			else
				m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
			return true;
		}
		m_Info.objPath.ClearStep();
		m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
		m_Info.cmdProc.iType	=_COMMAND_STANDBY;

		StandBy();
	}

	return true;
}

BOOL CRole::Run(void)
{
	assert(m_Info.cmdProc.iType==_COMMAND_RUN);

#ifdef	_USE_ASTAR
	CAutoRun* pAutoRun = g_objHero.QueryAutoRun();
	if (m_Info.cmdProc.iStatus==_CMDSTATUS_BEGIN)
	{
		if (!(m_Info.id == g_objHero.GetID() && pAutoRun->IsRunning()))
		{
			m_Info.objPath.ClearStep();

			g_objGameMap.FindPath(m_Info.objPath, m_Info.posMap, m_Info.cmdProc.posTarget, m_Info.cmdProc.bData ? 5 : 20, NULL);
		}

		if(m_Info.objPath.GetStepAmount() > 0)
		{
			m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
		}
		else
		{
			m_Info.objPath.ClearStep();
			m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;

			StandBy();
			if (m_Info.id == g_objHero.GetID() && pAutoRun->IsRunning() && pAutoRun->CheckArrive())
				pAutoRun->Stop();
			return false;
		}
	}

	if (m_Info.cmdProc.iStatus == _CMDSTATUS_PROGRESS ||
			m_Info.cmdProc.iStatus == _CMDSTATUS_CONTINUE)
	{
		if(m_Info.objPath.GetStepAmount() > 0)
		{
			StepInfo infoStep;
			m_Info.objPath.GetNextStep(infoStep);
			if (m_Info.id == g_objHero.GetID() && pAutoRun->IsRunning())
			{
				BOOL bBlocked = (g_objGameMap.GetGroundMask(infoStep.posStep.x, infoStep.posStep.y) == 1);
				if (!bBlocked && m_Info.objPath.TestNextStep() != -1)
				{
					StepInfo infoNext;
					m_Info.objPath.GetNextStep(infoNext, TRUE);
					bBlocked = (g_objGameMap.GetGroundMask(infoNext.posStep.x, infoNext.posStep.y) == 1);
				}
				if (bBlocked)
				{
					m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
					m_Info.objPath.CopyStep(pAutoRun->ResetStep());
					m_Info.objPath.ClearStep();
					StandBy();
					CMyPos posHero, posNext;
					g_objGameMap.World2Cell(g_objHero.m_Info.posActionEnd.x, g_objHero.m_Info.posActionEnd.y, posHero.x, posHero.y);
					pAutoRun->GetNextPos(posNext);
					if (posNext.x == posHero.x && posNext.y == posHero.y)
					{
						m_Info.objPath.ClearStep();
						m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
						StandBy();
						pAutoRun->Stop();
					}
					else
					{
						if (!g_objGameMap.FindPath(m_Info.objPath, posHero, posNext, 50, NULL))
						{
							pAutoRun->CheckArrive();
							return true;
						}
						pAutoRun->InsertPath(posHero.x, posHero.y, m_Info.objPath);
						m_Info.objPath.ClearStep();
						pAutoRun->FillPath(m_Info.objPath);
						m_Info.objPath.GetNextStep(infoStep);
						m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
					}
				}
			}
			m_Info.iDirection = infoStep.cStepDir;
			Step();

			if (m_Info.cmdProc.iStatus == _CMDSTATUS_PROGRESS)
				m_Info.cmdProc.iStatus	=_CMDSTATUS_CONTINUE;
			else
				m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
		}
		else
		{
			m_Info.objPath.ClearStep();
			m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;

			StandBy();
			if (m_Info.id == g_objHero.GetID() && pAutoRun->IsRunning() && pAutoRun->CheckArrive())
				pAutoRun->Stop();
		}
	}

#else
	if(m_Info.cmdProc.iStatus==_CMDSTATUS_BEGIN)
	{
		m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
	}

	if(m_Info.cmdProc.iStatus == _CMDSTATUS_PROGRESS ||
			m_Info.cmdProc.iStatus == _CMDSTATUS_CONTINUE)
	{
		if(IsMapReached())
		{
			m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
			StandBy();
		}
		else
		{
			int iStepDir	=GetStepDir();
			if(iStepDir==-1)
				StandBy();
			else
			{
				m_Info.iDirection	=iStepDir;
				Step();

				if (m_Info.cmdProc.iStatus == _CMDSTATUS_PROGRESS)
				{
					m_Info.cmdProc.iStatus	=_CMDSTATUS_CONTINUE;
					if(!m_Info.bAdjustRun)
						m_Info.iActType	=_ACTION_RUNL;
					else
						m_Info.iActType	=_ACTION_WALKL;
				}
				else
				{
					m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
					if(!m_Info.bAdjustRun)
						m_Info.iActType	=_ACTION_RUNR;
					else
						m_Info.iActType	=_ACTION_WALKR;
				}
			}
		}
	}

#endif

	if(m_Info.cmdProc.iStatus==_CMDSTATUS_ACCOMPLISH)
		return true;
	else
		return false;
}

BOOL CRole::RunForward(void)
{
	assert(m_Info.cmdProc.iType == _COMMAND_RUNFORWARD);

	m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;

	int nStepDir = m_Info.cmdProc.dwData & 7;
	int nDir = m_Info.cmdProc.nDir % 8;
	CMyPos posStep;
	this->GetPos(posStep.x, posStep.y);
	posStep.x += _DELTA_X[nStepDir] + _DELTA_X[nDir];
	posStep.y += _DELTA_Y[nStepDir] + _DELTA_Y[nDir];
	if (m_Info.id != g_objHero.GetID()
			&& (posStep.x != m_Info.cmdProc.posTarget.x || posStep.y != m_Info.cmdProc.posTarget.y))
	{
		posStep.x = m_Info.cmdProc.posTarget.x - _DELTA_X[nStepDir] - _DELTA_X[nDir];
		posStep.y = m_Info.cmdProc.posTarget.y - _DELTA_Y[nStepDir] - _DELTA_Y[nDir];
		this->SetPos(posStep.x, posStep.y);
	}

	this->SetDir(m_Info.cmdProc.nDir);
	m_Info.objPath.AddStep(posStep, (char)m_Info.cmdProc.dwData);
	this->Step();

	return true;
}

BOOL CRole::Follow(void)
{
	assert(_COMMAND_FOLLOW == m_Info.cmdProc.iType);

	CRole*	pTarget	=g_objPlayerSet.GetPlayer(m_Info.cmdProc.idTarget);
	if(!pTarget)
	{
		if(g_objHero.GetID() == m_Info.cmdProc.idTarget)
			pTarget	=&g_objHero;
		else
		{
			m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;
			StandBy();
			return false;
		}
	}

	int nTargetX=0, nTargetY=0;
	pTarget->GetPrePos(nTargetX, nTargetY, m_Info.cmdProc.nData);

	if(nTargetX != m_Info.cmdProc.posTarget.x ||
			nTargetY != m_Info.cmdProc.posTarget.y)
	{
		m_Info.cmdProc.iStatus		=_CMDSTATUS_BEGIN;
		m_Info.cmdProc.posTarget.x	=nTargetX;
		m_Info.cmdProc.posTarget.y	=nTargetY;
	}

#ifdef	_USE_ASTAR
	if (m_Info.cmdProc.iStatus==_CMDSTATUS_BEGIN)
	{
		m_Info.objPath.ClearStep();

		g_objGameMap.FindPath(m_Info.objPath, m_Info.posMap, m_Info.cmdProc.posTarget, 20, NULL);

		if(m_Info.objPath.GetStepAmount() > 0)
		{
			m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
		}
		else
		{
			m_Info.objPath.ClearStep();
			m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;

			StandBy();
			return false;
		}
	}

	if (m_Info.cmdProc.iStatus == _CMDSTATUS_PROGRESS ||
			m_Info.cmdProc.iStatus == _CMDSTATUS_CONTINUE)
	{
		if(m_Info.objPath.GetStepAmount() > 0)
		{
			StepInfo infoStep;
			m_Info.objPath.GetNextStep(infoStep);
			m_Info.iDirection = infoStep.cStepDir;
			if (m_Info.cmdProc.iStatus == _CMDSTATUS_PROGRESS)
				m_Info.cmdProc.iStatus	=_CMDSTATUS_CONTINUE;
			else
				m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
			Step();
		}
		else
		{
			m_Info.objPath.ClearStep();
			m_Info.cmdProc.iStatus	=_CMDSTATUS_ACCOMPLISH;

			StandBy();
		}
	}

#else
	if(m_Info.cmdProc.iStatus == _CMDSTATUS_BEGIN)
	{
		m_Info.cmdProc.iStatus	=_CMDSTATUS_PROGRESS;
	}

	if(m_Info.cmdProc.iStatus == _CMDSTATUS_PROGRESS)
	{
		if(m_Info.posMap.x == m_Info.cmdProc.posData.x &&
				m_Info.posMap.y == m_Info.cmdProc.posData.y)
		{
			m_Info.cmdProc.iStatus	=_CMDSTATUS_CONTINUE;
			StandBy();
		}
		else
		{
			int iStepDir	=GetStepDir();
			if(iStepDir==-1)
				StandBy();
			else
			{
				m_Info.iDirection	=iStepDir;
				Step();
			}
		}
	}

#endif

	if(m_Info.cmdProc.iStatus==_CMDSTATUS_ACCOMPLISH)
		return true;
	else
		return false;
}

void CRole::SetActionCmd(int nAction, int nDir , DWORD dwType , BOOL bData )
{
	CCommand cmd;
	cmd.iType	= _COMMAND_ACTION;
	cmd.iStatus	= _CMDSTATUS_BEGIN;
	cmd.nData	= nAction;
	cmd.nDir	= (-1 == nDir) ? this->GetDir() : nDir;
	cmd.dwData	= dwType;
	cmd.bData	= bData;
	this->SetCommand(&cmd);
}

void CRole::SetIntoneCmd(int nAction, int nDir , DWORD dwType , BOOL bData )
{
	CCommand cmd;
	cmd.iType	= _COMMAND_INTONE;
	cmd.iStatus	= _CMDSTATUS_BEGIN;
	cmd.nData	= nAction;
	cmd.nDir	= (-1 == nDir) ? this->GetDir() : nDir;
	cmd.dwData	= dwType;
	cmd.bData	= bData;
	this->SetCommand(&cmd);
}
