#pragma warning(disable:4786)
#include "basefunc.H"
#include "nd_bitmap.H"
#include "ani.H"
#include "3dgamemap.H"
#include "3droledata.H"
#include "role.H"
#include "Hero.H"
#include "GameMsg.H"
#include "GameDataSet.H"
#include "GamePlayerSet.h"
#include "Item.h"
#include "Physics.h"
#include "3DRoleDataEx.h"
#include "RecordMap.h"
#include "Instruct.h"
#include <math.h>

const int _MAX_ROLEDATA		=2;
const int _DEFAULT_JUMP_HEIGH = 120;

int CRole::s_nShadowType = SHADOW_REAL;
float CRole::s_fBaseScale = 0.75f;
int g_nNameOffset		= 120;
int g_nFlyOffset		= 50;
int g_nFlyOffsetAdjust	= 35;
int g_nEvocatorFlyOffset	= 0;
int g_nEvocatorFlyAdjust	= 0;
void CRole::Init(void)
{
	this->InitCommand();

	m_Info.iSize = 1;
	m_Info.iAddSize = 0;
	m_Info.iZoomPercent = 100;
	m_Info.objPath.SetSearchMethod(_ASTAR_CLOSE);
	m_pIRoleView	=NULL;
	m_dwStatus		=USERSTATUS_NORMAL;

	m_tmLastAtk		= 0;
	m_tmDisappear	= 0;
	m_dwRoleAttribute = 0;
	m_Info.nFlyOffset = 0;
	m_nWhichLeg = 0;
	m_Info.bAdjustRun = false;
	m_Info.ucSprite = 255;
	m_Info.dwSpeed = 100;
	m_setCmd.clear();
	m_dwDisappear = 0;
	m_dwDisappearLast = 0;
	m_dwCommandIndex = 0;
	m_nCmdRepeat = 0;
	m_Info.nTransformLook = 0;
	m_bFlagB64 = false;
	m_Info.dwData84 = 0;
	m_bVisible = true;
	m_dwARGB = 0xffffffff;
}

BOOL CRole::Create(UINT uLook, int nViewType)
{
	if(uLook & 1)
		m_Info.nSex = 1;
	else
		m_Info.nSex = 2;
	if(uLook > 6)
		m_Info.nRace = 0;
	else
		m_Info.nRace = (uLook+1)/2;
	m_Info.usLook = uLook;
	m_nViewType = nViewType;
	this->Disappear(500);
	if (m_pIRoleView)
		m_pIRoleView->Release();
	m_pIRoleView = NULL;
	m_pIRoleView = ::RoleViewCreate(nViewType);
	if (!m_pIRoleView)
		return false;
	switch(nViewType)
	{
	case _ROLE_VIEW_ROLE:
		m_objEffect.SetView(m_pIRoleView);
		m_pIRoleView->SetVariable(_VAR_LOOK, uLook);
		return true;
	case _ROLE_VIEW_NPCX:
		m_objEffect.SetView(m_pIRoleView);
		m_pIRoleView->SetVariable(_VAR_LOOK, uLook/10);
		return true;
	default:
		m_pIRoleView->SetVariable(_VAR_LOOK, uLook);
		return false;
	}
}

BOOL CRole::Create(UINT uLook, int nViewType, OBJID id, CMyPos pos)
{
	m_nViewType = nViewType;
	m_Info.usLook = uLook;
	m_Info.id = id;
	if(nViewType == _ROLE_VIEW_TERRAIN)
	{
		if(m_pIRoleView)
			m_pIRoleView->Release();
		m_pIRoleView = NULL;
		m_pIRoleView = ::RoleViewCreate(nViewType);
		if (!m_pIRoleView)
			return false;
		m_pIRoleView->SetVariable(_VAR_LOOK, uLook);
		m_pIRoleView->SetPos((float)pos.x, (float)pos.y, 0.0f, 0, 1.0f);
		g_objGameMap.AddTerrainNpc(uLook/10, uLook%10, id, pos);
	}
	else if(nViewType == _ROLE_VIEW_TERRAIN2)
	{
		if(m_pIRoleView)
			m_pIRoleView->Release();
		m_pIRoleView = NULL;
		m_pIRoleView = ::RoleViewCreate(nViewType);
		if (!m_pIRoleView)
			return false;
		m_pIRoleView->SetVariable(_VAR_LOOK, uLook);
		m_pIRoleView->SetPos((float)pos.x, (float)pos.y, 0.0f, 0, 1.0f);
		if (id >= 4000000002u && id <= 4000019999u)
			g_objGameMap.AddCastleMapObj(uLook, 0, id, pos.x, pos.y, 0);
		else if (id >= 4000040000u && id <= 4000049999u)
			g_objGameMap.AddCastleMapObj(uLook, 0, id, pos.x, pos.y, 1);
		else if (id >= 4000020000u && id <= 4000029999u)
			g_objGameMap.AddCastleMapObj(uLook / 10, uLook % 10, id, pos.x, pos.y, 2);
		else if (id >= 4000030000u && id <= 4000039999u)
			g_objGameMap.AddCastleMapObj(uLook / 10, uLook % 10, id, pos.x, pos.y, 3);
	}
	this->Disappear(500);
	return true;
}

void CRole::Destroy(void)
{
	if (m_pIRoleView)
		m_pIRoleView->Release();
	m_pIRoleView = NULL;

	m_objEffect.Clear();

	this->ClrAniEffect(NULL);
	int nAmount = m_setCmd.size();
	for(int i = 0; i < nAmount; i ++)
	{
		if(m_setCmd[i])
			delete m_setCmd[i];
		m_setCmd[i] = NULL;
	}
	m_setCmd.clear();
	this->Init();
}

void CRole::SetLook(USHORT usLook)
{
	m_Info.usLook	=usLook;
	if(m_pIRoleView)
		m_pIRoleView->SetVariable(_VAR_LOOK, usLook);
}

void CRole::SetHair(USHORT usHair)
{
	m_Info.usHair	=usHair;
	if(m_pIRoleView)
		m_pIRoleView->SetVariable(_VAR_HAIR, usHair);
}

void CRole::SetHead(USHORT usHead)
{
	m_Info.usFace	=usHead;
	if(m_pIRoleView)
		m_pIRoleView->SetVariable(_VAR_HEAD, usHead);
}

void CRole::Disappear(DWORD dwLast)
{
	m_dwDisappear = ::TimeGet();
	m_dwDisappearLast = dwLast;
}

void CRole::InitCommand(void)
{
	m_Info.cmdProc.iType	=_COMMAND_STANDBY;
	m_Info.cmdProc.iStatus	=_CMDSTATUS_BEGIN;
	m_Info.cmdProc.posTarget.x	=0;
	m_Info.cmdProc.posTarget.y	=0;
}

const DWORD		HEROINTERVAL_KEY[5]	= {0x12345678, 0x254AFC45, 0x6789CED3, 0x576CEF65, 0x78FCEAB6};

DWORD CRole::SetCommand(CCommand* pCommand)
{
	if (!pCommand)
		return 0;
	if(this->GetID() == g_objHero.GetID())
	{
		for(int i = 0; i < 5; i ++)
			g_objHero.m_dwCmdKey[i] = pCommand->nFrameInterval ^ HEROINTERVAL_KEY[i];
	}
	m_dwCommandIndex++;
	pCommand->dwIndex = m_dwCommandIndex;

	if(pCommand->iType == _COMMAND_INTONE || pCommand->iType == _COMMAND_EMOTION || pCommand->iType == _COMMAND_ACTION)
	{
		if(((pCommand->nData == _ACTION_BRUISE0) || (pCommand->nData == _ACTION_DODGE0)) && (this->m_Info.cmdProc.iType == _COMMAND_EMOTION) &&
			(m_Info.cmdProc.nData == _ACTION_INTONE || m_Info.cmdProc.nData == _ACTION_INTONE_DURATION))
			return m_dwCommandIndex;
	}
	memcpy(&(m_Info.cmdProc), pCommand, sizeof(CCommand));
	if(pCommand->iType == _COMMAND_EMOTION && this->IsPlayer())
	{
		CPlayer* pPlayer = g_objPlayerSet.GetPlayer(this->GetID(), false);
		if(pPlayer)
			pPlayer->SetPetSocialAction(pCommand->nData, pCommand->nDir);
	}
	return m_dwCommandIndex;
}

int	CRole::GetCommandType(void)
{
	if (_CMDSTATUS_ACCOMPLISH == this->GetCommandStatus())
		return m_Info.nFlyOffset ? _COMMAND_FLOAT : _COMMAND_STANDBY;

	return m_Info.cmdProc.iType;
}

DWORD CRole::GetFrameInterval(int nActType)
{
	DWORD dwMyIndex, dwInterval;
	switch(m_Info.iActType)
	{
	case _ACTION_RUNL:
	case _ACTION_RUNR:
	case _ACTION_RUNL_I:
	case _ACTION_RUNR_I:
		dwInterval = 33;
		goto SPEED;
	}
	if(m_pIRoleView)
	{
		dwMyIndex = (m_Info.idMountType ? 1000000000 : 0) + nActType + this->GetLook()*1000000 + (DWORD)m_pIRoleView->GetVariable(_VAR_WEAPON_ACTION_DATA)*1000;
		dwInterval = RoleDataQuery()->GetActionTimeInterval(dwMyIndex);
	}
	else
	{
		dwInterval = 33;
	}

	if (this->IsMoving())
	{
		if(this->GetActionType() == _ACTION_JUMP2)
		{
			if(this->IsXpJump())
				dwInterval = 20;
			else
			{
			double dbDicAll = sqrt(
				(double)((m_Info.posActionBegin.x- m_Info.posActionEnd.x) *
				(m_Info.posActionBegin.x - m_Info.posActionEnd.x) +
				(m_Info.posActionBegin.y - m_Info.posActionEnd.y) *
				(m_Info.posActionBegin.y - m_Info.posActionEnd.y))
				);

			dwInterval = __max(33, (DWORD) (dwInterval*dbDicAll*(1.0/300)+1));
			}
		}
		if(m_dataSpeedRate.GetValue() == 0)
			m_dataSpeedRate.SetValue(100);
		if(IsRunning())
		{
			if(this->TestStatus(USERSTATUS_TEAMLEADER)&&
				(
					this->TestStatus(USERSTATUS_TEAM_HEALTH)||
					this->TestStatus(USERSTATUS_TEAM_ATTACK)||
					this->TestStatus(USERSTATUS_TEAM_DEFENCE)||
					this->TestStatus(USERSTATUS_TEAM_SPEED)
				)
			  )
				dwInterval = dwInterval*100/80;
		}
	}
SPEED:
	if(this->TestStatus(RoleStatusLow(0x20)))
	{
		dwInterval = dwInterval*2/3;
		if((int)m_Info.dwData60 >= 9 && (int)m_Info.dwData60 <= 10)
			dwInterval = (DWORD)(dwInterval*(1.0/1.3));
		else if((int)m_Info.dwData60 >= 5 && (int)m_Info.dwData60 <= 8)
			dwInterval = (DWORD)(dwInterval*(1.0/1.2));
		else if((int)m_Info.dwData60 >= 1 && (int)m_Info.dwData60 <= 4)
			dwInterval = (DWORD)(dwInterval*(1.0/1.1));
	}
	else if(m_Info.idMountType != 0)
	{
		if((int)m_Info.dwData84 >= 25)
			dwInterval = (DWORD)(dwInterval*(1.0/1.4));
		else
			dwInterval = (DWORD)(dwInterval*(1.0/1.2));
	}
	if(g_objHero.GetID() == this->GetID() && dwInterval < 5)
		dwInterval = 5;
	return dwInterval;
}

const SocialityActionInfo* CRole::GetActionSociality(int nAction)
{
	if(!nAction)
		return NULL;
	if(this->IsPet())
		nAction = ((CPet*)this)->GetSocialityId();
	return RoleDataQuery()->GetSocialityAction(nAction);
}

void CRole::SetActionWeapon(void)
{
	const SocialityActionInfo* pInfo = NULL;
	if(m_Info.cmdProc.iType == _COMMAND_EMOTION)
		pInfo = this->GetActionSociality(m_Info.iActType);
	if(pInfo && pInfo->ucData1 == 0)
	{
		if(m_Info.idRWeaponType != 0 && m_pIRoleView->GetVariable(_VAR_RWEAPON_ID) != 0)
			m_pIRoleView->SetVariable(_VAR_RWEAPON, 0);
	}
	else if(m_Info.idRWeaponType != 0 && m_pIRoleView->GetVariable(_VAR_RWEAPON_ID) == 0
			&& m_pIRoleView->GetVariable(_VAR_LOOK) == m_Info.usLook)
		m_pIRoleView->SetVariable(_VAR_RWEAPON, m_Info.idRWeaponType);
}

void CRole::SetActionData(void)
{
	CMyPos posRole;
	g_objGameMap.World2Cell(m_Info.posWorld.x, m_Info.posWorld.y, posRole.x, posRole.y);

	BOOL bPlaySound = g_objGameMap.IsPosVisible(posRole, 4);

	m_Info.iActFrameIndex	=0;
	BOOL bAccelerate = false;
	if(this->IsFlying())
	{
		switch(m_Info.iActType)
		{
		case _ACTION_JUMP2:
			m_Info.iActType = _ACTION_FLY_MOVE;
			break;
		case _ACTION_STANDBY:
			m_Info.iActType = _ACTION_FLY_STANDBY;
			break;
		case _ACTION_WALKL:
		case _ACTION_WALKL_I:
		case _ACTION_RUNL:
			if(this->TestStatus(RoleStatusLow(0x20)))
			{
				m_Info.iActType = 0x201;
				break;
			}
			bAccelerate = true;
			m_Info.iActType = _ACTION_FLY_MOVE;
			break;
		case _ACTION_WALKR:
		case _ACTION_WALKR_I:
		case _ACTION_RUNR:
			if(this->TestStatus(RoleStatusLow(0x20)))
			{
				m_Info.iActType = 0x202;
				break;
			}
			bAccelerate = true;
			m_Info.iActType = _ACTION_FLY_MOVE;
			break;

		case _ACTION_ATTACK0:
		case _ACTION_ATTACK1:
		case _ACTION_ATTACK2:
			m_Info.iActType = _ACTION_FLY_ATTACK;
			break;
		case _ACTION_FLY_STANDBY:
		case _ACTION_FLY_ALERT:
		case _ACTION_FLY_MOVE:
		case 0x201:
		case 0x202:
		case _ACTION_FLY_ATTACK:
		case _ACTION_FLY_DOWN:
		case _ACTION_FLY_UP:
		case _ACTION_FLY_DIE:
		case _ACTION_FLY_WOUND:
		case _ACTION_BODY0:
			break;
		case _ACTION_BRUISE0:
			m_Info.iActType = _ACTION_FLY_WOUND;
			break;
		default:
			m_Info.iActType = _ACTION_FLY_STANDBY;
			break;
		}
	}
	if(m_Info.cmdProc.iStatus == _CMDSTATUS_WAITING)
		m_Info.iActFrameIndex = (int)m_Info.iActFrameAmount;

	DWORD dwTerrain = g_objGameMap.GetTerrain(m_Info.posMap.x, m_Info.posMap.y);

	this->SetActionWeapon();
	if(m_Info.cmdProc.iType != _COMMAND_EMOTION && m_Info.idMountType != 0 && m_pIRoleView->GetVariable(_VAR_MOUNT_ID) == 0
			&& m_pIRoleView->GetVariable(_VAR_LOOK) == m_Info.usLook)
		m_pIRoleView->SetVariable(_VAR_MOUNT, m_Info.idMountType);
	m_pIRoleView->SetVariable(_VAR_MISC_EFFECT_DATA, this->GetFrameInterval(m_Info.iActType));

	int nFrameAmount = m_pIRoleView->SetAction(m_Info.iActType, true, bPlaySound, m_Info.posWorld.x, m_Info.posWorld.y, true, dwTerrain);
	if(nFrameAmount == 0 && g_objHero.GetID() == this->GetID())
		nFrameAmount = 100;
	m_Info.iActFrameAmount	=nFrameAmount;
	if(m_Info.cmdProc.nFrameEnd != 0 && m_Info.cmdProc.nFrameStart < m_Info.cmdProc.nFrameEnd)
	{
		m_Info.iActFrameAmount = m_Info.cmdProc.nFrameEnd - m_Info.cmdProc.nFrameStart;
		m_pIRoleView->SetVariable(_VAR_FRAME, m_Info.cmdProc.nFrameStart);
	}
	m_Info.timeFrameInterval = this->GetFrameInterval(m_Info.iActType);
	if(m_Info.cmdProc.nFrameInterval != 0)
		m_Info.timeFrameInterval = m_Info.cmdProc.nFrameInterval;
	if(bAccelerate)
		m_Info.timeFrameInterval = m_Info.timeFrameInterval/4;
	m_Info.timeFirstFrame	=::TimeGet();

	const ActionMapEffectInfo* pInfo = RoleDataQuery()->GetActionMapEffect(m_Info.usLook, m_Info.iActType, dwTerrain);
	if (pInfo && pInfo->nShowTime == 0
		&& m_Info.nTransformLook != 98 && m_Info.nTransformLook != 99)
	{
		if (pInfo->nType == 0)
		{
			C3DMapEffect* pEffect = g_objGameMap.Add3DMapEffect(m_Info.posWorld, (char*)pInfo->szEffect);
			if(pEffect && pInfo->bRotate)
			{
				pEffect->SetDir(pInfo->bRotate);
			}
		}
		else if (pInfo->nType == 1)
		{
			m_objEffect.Add((char*)pInfo->szEffect,pInfo->bRotate,this->GetDir(),this->GetLook());
		}
	}
}

void CRole::ResetActionData(void)
{
	if(m_Info.cmdProc.iType == _COMMAND_DIE)
		return;
	if (this->IsMoving())
		return;

	if (_CMDSTATUS_BEGIN == m_Info.cmdProc.iStatus && m_Info.cmdProc.iType != _COMMAND_EMOTION)
		this->ProcessCommand();

	m_Info.iActFrameIndex	= (int)m_Info.iActFrameAmount;
	m_Info.posWorld			= m_Info.posActionEnd;
	g_objGameMap.World2Cell(m_Info.posWorld.x, m_Info.posWorld.y, m_Info.posMap.x, m_Info.posMap.y);
	g_objGameMap.World2Screen(m_Info.posWorld.x, m_Info.posWorld.y, m_Info.posScr.x, m_Info.posScr.y);
}

BOOL CRole::ProcessAction(void)
{
	int nFrameAmount = m_Info.iActFrameAmount;
	if(g_objHero.GetID() == this->GetID() && nFrameAmount == 0)
		nFrameAmount = 100;
	if(m_Info.cmdProc.iType != _COMMAND_RUN && m_Info.cmdProc.iType != _COMMAND_FASTRUN)
		m_nCmdRepeat = 0;
	if(m_Info.cmdProc.iType == _COMMAND_FASTRUN && m_nCmdRepeat >= 2)
		m_Info.iActType = _ACTION_JUMP + (m_Info.iActType == _ACTION_RUNR);
	if(m_Info.cmdProc.nFrameEnd != 0 && m_Info.cmdProc.nFrameStart < m_Info.cmdProc.nFrameEnd)
	{
		if(m_Info.iActFrameIndex >= m_Info.cmdProc.nFrameEnd)
			return true;
	}
	if(!m_pIRoleView || m_Info.iActFrameIndex >= nFrameAmount)
	{
		m_Info.bAdjustDir = false;
		return true;
	}
	if(m_Info.cmdProc.iStatus == _CMDSTATUS_WAITING)
		return true;

	this->SetActionWeapon();

	DWORD timeCurrent	=::TimeGet();
	DWORD dwInterval	=(int)m_Info.timeFrameInterval;
	if(this->GetID() == g_objHero.GetID())
	{
		dwInterval = this->GetFrameInterval(m_Info.iActType);
		BOOL bAccelerate = this->TestStatus(USERSTATUS_SLOWDOWN2) && m_Info.iActType == _ACTION_FLY_MOVE;
		DWORD dwCopy[5];
		for(int i = 0; i < 5; i ++)
			dwCopy[i] = g_objHero.m_dwCmdKey[i] ^ HEROINTERVAL_KEY[i];
		if(dwCopy[0] == 0)
		{
			if(dwCopy[1] != 0 || dwCopy[2] != 0 || dwCopy[3] != 0 || dwCopy[4] != 0)
				dwInterval = 33;
		}
		else if(dwCopy[0] == dwCopy[1] && dwCopy[1] == dwCopy[2] && dwCopy[2] == dwCopy[3] && dwCopy[3] == dwCopy[4]
				&& dwCopy[4] == (DWORD)m_Info.cmdProc.nFrameInterval)
			dwInterval = m_Info.cmdProc.nFrameInterval;
		else
			dwInterval = 33;
		if(bAccelerate)
			dwInterval /= 4;
	}
	if(dwInterval == 0)
		dwInterval = 66;
	m_Info.iActFrameIndex	=(timeCurrent-(DWORD)m_Info.timeFirstFrame+dwInterval/2)/dwInterval;
	if (m_Info.iActFrameIndex > m_Info.iActFrameAmount)
		m_Info.iActFrameIndex	=(int)m_Info.iActFrameAmount;

	if(m_Info.cmdProc.iType == _COMMAND_EMOTION && m_Info.iActFrameIndex == m_Info.iActFrameAmount)
	{
		const SocialityActionInfo* pSociality = this->GetActionSociality(m_Info.iActType);
		if(pSociality && pSociality->ucData3 != 0 && !this->IsPet())
		{
			m_Info.cmdProc.iStatus = _CMDSTATUS_WAITING;
			return false;
		}
	}

	m_Info.posWorld.x	=m_Info.posActionBegin.x;
	m_Info.posWorld.y	=m_Info.posActionBegin.y;
	m_Info.nZ = m_Info.nPosActionBeginZ;
	int nDeltaX	=m_Info.posActionEnd.x-m_Info.posActionBegin.x;
	int nDeltaY	=m_Info.posActionEnd.y-m_Info.posActionBegin.y;
	int nDeltaZ =m_Info.nPosActionEndZ-m_Info.nPosActionBeginZ;

	if (nDeltaX != 0 || nDeltaY != 0)
	{
		DWORD timeCost	=__max(1, dwInterval*nFrameAmount);
		DWORD timePass	=__min(timeCost, timeCurrent-(DWORD)m_Info.timeFirstFrame);

		__int64 dwKey = m_pIRoleView ? m_pIRoleView->GetVariable(_VAR_ACTION_DATA) : 0;
		CONST CActionCtrlInfo* pInfo = RoleDataQuery()->GetActionCtrlInfo(dwKey);
		if (pInfo)
		{
			int nTimePercent = __min(100, 100 * timePass / timeCost);
			int i = 0;
			for (; i < pInfo->nSection; i++)
			{
				if (nTimePercent < pInfo->nTimePercent[i])
					break;
			}

			if (i < pInfo->nSection)
			{
				int nPreSectionTimePercent = (i <= 0) ? 0 : pInfo->nTimePercent[i - 1];
				int nPreSectionTime = timeCost * nPreSectionTimePercent / 100;

				int nSectionTime = timeCost * pInfo->nTimePercent[i] / 100 - nPreSectionTime;

				int nSectionPassTimePercent = (int)(0.5f + 100.0f * (double)(DWORD)(timePass - nPreSectionTime) / __max(1, nSectionTime));
				if (nSectionPassTimePercent > 100)
					nSectionPassTimePercent = 100;

				int nPreSectionMovePercent = (i <= 0) ? 0 : pInfo->nMovePercent[i - 1];

				int nMovePercent = nPreSectionMovePercent + (pInfo->nMovePercent[i] - nPreSectionMovePercent) * nSectionPassTimePercent / 100;

				DOUBLE dbChangeX = 1.0 * nDeltaX * nMovePercent * 0.01;
				DOUBLE dbChangeY = 1.0 * nDeltaY * nMovePercent * 0.01;

				m_Info.posWorld.x = m_Info.posActionBegin.x + ::Double2Int(dbChangeX);
				m_Info.posWorld.y = m_Info.posActionBegin.y + ::Double2Int(dbChangeY);
			}
			else
			{
				m_Info.posWorld = m_Info.posActionEnd;
			}
		}
		else
		{
			DOUBLE dbChangeX	=1.0*nDeltaX*timePass/timeCost;
			DOUBLE dbChangeY	=1.0*nDeltaY*timePass/timeCost;

			m_Info.posWorld.x	=m_Info.posActionBegin.x + ::Double2Int(dbChangeX);
			m_Info.posWorld.y	=m_Info.posActionBegin.y + ::Double2Int(dbChangeY);
		}
		DOUBLE dbChangeZ	=1.0*nDeltaZ*timePass/timeCost;

		m_Info.nZ	=m_Info.nPosActionBeginZ + ::Double2Int(dbChangeZ);
	}

	g_objGameMap.World2Cell(m_Info.posWorld.x, m_Info.posWorld.y, m_Info.posMap.x, m_Info.posMap.y);

	g_objGameMap.World2Screen(m_Info.posWorld.x, m_Info.posWorld.y, m_Info.posScr.x, m_Info.posScr.y);

	if(m_Info.cmdProc.nFrameEnd != 0 && m_Info.cmdProc.nFrameStart < m_Info.cmdProc.nFrameEnd
		&& m_Info.iActFrameIndex >= m_Info.cmdProc.nFrameEnd)
	{
		int nTerrain = g_objGameMap.GetTerrain(m_Info.posMap.x, m_Info.posMap.y);
		if(m_nRoleType == _ROLE_FORGE_NPC && m_Info.usLook >= 1000)
			m_Info.usLook = m_Info.usLook/10;
		const ActionMapEffectInfo* pInfo = RoleDataQuery()->GetActionMapEffect(m_Info.usLook, m_Info.iActType, nTerrain);
		if (pInfo && pInfo->nShowTime == 1
			&& m_Info.nTransformLook != 98 && m_Info.nTransformLook != 99)
		{
			if (pInfo->nType == 0)
			{
				C3DMapEffect* pEffect = g_objGameMap.Add3DMapEffect(m_Info.posWorld, (char*)pInfo->szEffect);
				if(pEffect && pInfo->bRotate)
				{
					pEffect->SetDir(m_Info.iDirection);
				}
			}
			else if (pInfo->nType == 1)
			{
				m_objEffect.Add((char*)pInfo->szEffect,pInfo->bRotate,this->GetDir(),this->GetLook());
			}
		}

		{
			m_Info.bAdjustDir = false;
			return true;
		}

	}
	else
	if(m_Info.iActFrameIndex >= m_Info.iActFrameAmount)
	{
		this->AddActionEndEffect();

		{
			m_Info.bAdjustDir = false;
			return true;
		}
	}
	else
		return false;
}

void CRole::AddActionEndEffect(void)
{
	int nTerrain = g_objGameMap.GetTerrain(m_Info.posMap.x, m_Info.posMap.y);
	const ActionMapEffectInfo* pInfo = RoleDataQuery()->GetActionMapEffect(m_Info.usLook, m_Info.iActType, nTerrain);
	if (pInfo && pInfo->nShowTime == 1
		&& m_Info.nTransformLook != 98 && m_Info.nTransformLook != 99)
	{
		if (pInfo->nType == 0)
		{
			C3DMapEffect* pEffect = g_objGameMap.Add3DMapEffect(m_Info.posWorld, (char*)pInfo->szEffect);
			if(pEffect && pInfo->bRotate)
			{
				pEffect->SetDir(m_Info.iDirection);
			}
		}
		else if (pInfo->nType == 1)
		{
			m_objEffect.Add((char*)pInfo->szEffect,pInfo->bRotate,this->GetDir(),this->GetLook());
		}
	}
}

BOOL CRole::ProcessCommand(void)
{
	if (m_Info.cmdProc.iStatus == _CMDSTATUS_WAITING)
		return true;

	if (m_Info.cmdProc.iStatus == _CMDSTATUS_ACCOMPLISH)
	{
		m_Info.cmdProc.iType	= _COMMAND_STANDBY;
		m_Info.cmdProc.iStatus  = _CMDSTATUS_BEGIN;
		m_Info.iActType			= _ACTION_STANDBY;
		if(this->IsPet())
		{
			CPlayer* pOwner = g_objPlayerSet.GetPlayer(static_cast<CPlayer*>(this)->GetPetOwnerId(), true);
			if(pOwner)
				this->SetDir(pOwner->GetDir());
		}
	}

	BOOL bAccomlished	=true;
	switch(m_Info.cmdProc.iType)
	{
	case _COMMAND_WALK:
		bAccomlished	=Walk();
		break;

	case _COMMAND_RUN:
		bAccomlished	=Run();
		break;

	case _COMMAND_JUMP:
		bAccomlished	=Jump();
		break;

	case _COMMAND_FOLLOW:
		bAccomlished	=Follow();
		break;

	case _COMMAND_EMOTION:
		bAccomlished	=Emotion();
		break;

	case _COMMAND_POSE:
		bAccomlished	=Pose();
		break;
	case _COMMAND_INTONE:
	case _COMMAND_ACTION:
		bAccomlished	=Action();
		break;

	case _COMMAND_ATTACK:
	case _COMMAND_SPATTACK:
		bAccomlished	=Attack();
		break;

	case _COMMAND_LOCKBOOTH:
		bAccomlished	=LockBooth();
		break;

	case _COMMAND_LOCKATK:
		bAccomlished	=LockAtk();
		break;

	case _COMMAND_BUMP:
		bAccomlished	=Bump();
		break;

	case _COMMAND_TEAMFOLLOW:
		bAccomlished	=TeamFollow();
		break;

	case _COMMAND_RUSHATK:
		bAccomlished	=RushAtk();
		break;

	case _COMMAND_DIE:
		bAccomlished	=Die();
		break;

	case _COMMAND_WALKFORWARD:
		bAccomlished	=WalkForward();
		break;

	case _COMMAND_RUNFORWARD:
		bAccomlished	=RunForward();
		break;

	case _COMMAND_PICKUP:
		bAccomlished	=PickUp();
		break;

	case _COMMAND_MINE:
		bAccomlished	=Mine();
		break;
	case _COMMAND_TAKEOFF:
		bAccomlished	=TakeOff();
		break;
	case _COMMAND_LANDING:
		bAccomlished	=Landing();
		break;
	case _COMMAND_FLOAT:
		bAccomlished	=Float();
		break;
	case _COMMAND_FASTRUN:
		bAccomlished	=FastRun();
		break;
	case _COMMAND_KONGFU:
		bAccomlished	=Kongfu();
		break;
	default:
		bAccomlished	=StandBy();
		break;

	}

	return bAccomlished;
}

void CRole::Process(void* pInfo)
{
	if (this->ProcessAction())
	{
		this->ProcessCommand();
		this->SetActionData();
	}

	if (this->GetActionType() == _ACTION_WALKL ||
			this->GetActionType() == _ACTION_WALKR ||
				this->GetActionType() == _ACTION_RUNL ||
					this->GetActionType() == _ACTION_RUNR ||
						this->GetActionType() == _ACTION_JUMP ||
							this->GetActionType() == _ACTION_JUMP_BACK)
	{
		CMyPos posCurrent = m_Info.posMap;
		CMyPos posPreStep;
		int nDir = this->GetDir();
		if(nDir > 3)
			g_objGameMap.World2Cell(m_Info.posActionEnd.x, m_Info.posActionEnd.y, posPreStep.x, posPreStep.y);
		else
			g_objGameMap.World2Cell(m_Info.posActionBegin.x, m_Info.posActionBegin.y, posPreStep.x, posPreStep.y);

		m_Info.posMap = posPreStep;

		if (g_objGameMap.IsPosVisible(m_Info.posMap, 2))
			g_objGameMap.ApplyObjShow(this);

		m_Info.posMap = posCurrent;
	}
	else
	{
		if (g_objGameMap.IsPosVisible(m_Info.posMap, 2))
			g_objGameMap.ApplyObjShow(this);
	}

	m_objFStr.Process();
}

void CRole::Show()
{
	if(m_dwDisappear != 0 && (::TimeGet() - m_dwDisappear) < m_dwDisappearLast && m_dwDisappearLast != 0)
	{
		int nOffsetY = this->GetOffsetY();
		nOffsetY += m_Info.nFlyOffset;
		int nBgX, nBgY;
		g_objGameMap.World2Bg(m_Info.posWorld.x, m_Info.posWorld.y, nBgX, nBgY);
		m_objEffect.Show(nBgX, nBgY-nOffsetY, NULL);
		return;
	}

	if ((m_dwStatus & USERSTATUS_INVISIBLE) == USERSTATUS_INVISIBLE)
		return;

	if (!m_pIRoleView)
		return;

	{
		int nBgX, nBgY;
		g_objGameMap.World2Bg(m_Info.posWorld.x, m_Info.posWorld.y, nBgX, nBgY);

		int nOffsetY = 0;
		int nShadowY = 0;
		int nJumpHeight = 0;
		if(m_Info.iActType == _ACTION_JUMP2 && !this->IsFlying())
		{
			nJumpHeight = (int)(this->GetJumpHeight()*(2.0/3));
			nOffsetY = nJumpHeight/3;
			nShadowY = this->GetJumpShadowHeight()/3;
		}
		nOffsetY += this->GetOffsetY() + m_Info.nFlyOffset;
		nShadowY -= m_Info.nFlyOffset;
		int nRotate	= -45*m_Info.iDirection-45;
		if(m_Info.bAdjustDir && (_ACTION_FLY_MOVE == m_Info.iActType || 0x201 == m_Info.iActType || 0x202 == m_Info.iActType
			|| _ACTION_RUNR == m_Info.iActType || _ACTION_RUNL == m_Info.iActType
			|| _ACTION_JUMP == m_Info.iActType || _ACTION_JUMP_BACK == m_Info.iActType))
		{
			int nDeltaX = (m_Info.posActionEnd.x - m_Info.posDir.x);
			int nDeltaY = (m_Info.posActionEnd.y - m_Info.posDir.y);
			double dAtan = atan2((double)nDeltaX, (double)nDeltaY);
			nRotate = (int)(180.0 * dAtan*(1.0/3.1415926) + 90);
		}
		if (m_Info.bAdjustDir &&(m_Info.posActionBegin.x != m_Info.posDir.x
			|| m_Info.posActionBegin.y != m_Info.posDir.y))
		{
			if (_ACTION_RUNL != m_Info.iActType
				&& _ACTION_RUNR != m_Info.iActType &&
				_ACTION_WALKL != m_Info.iActType
				&& _ACTION_WALKR != m_Info.iActType
				&& _ACTION_JUMP != m_Info.iActType
				&& _ACTION_JUMP_BACK != m_Info.iActType)
			{
				int nDeltaX = -(m_Info.posActionEnd.x - m_Info.posDir.x);
				int nDeltaY = m_Info.posActionEnd.y - m_Info.posDir.y;

				double dAtan = atan2((double)nDeltaY, (double)nDeltaX);
				nRotate = (int)(180.0 * dAtan*(1.0/3.1415926) + 90);
			}

			if(_ACTION_RUNL == m_Info.iActType
				|| _ACTION_RUNR == m_Info.iActType
				|| _ACTION_FLY_MOVE == m_Info.iActType
				|| _ACTION_JUMP == m_Info.iActType
				|| _ACTION_JUMP_BACK == m_Info.iActType
				|| 0x201 == m_Info.iActType || 0x202 == m_Info.iActType)
			{
				int nDeltaX = -(m_Info.posActionBegin.x - m_Info.posDir.x);
				int nDeltaY = m_Info.posActionBegin.y - m_Info.posDir.y;

				double dAtan = atan2((double)nDeltaY, (double)nDeltaX);
				nRotate = (int)(180.0 * dAtan*(1.0/3.1415926) + 90);
			}
		}

		float fScale = this->GetZoomPercent()*s_fBaseScale*0.01f;

		static float rscale = s_fBaseScale;
		if(this->GetLook() == 1 && this->TestStatus(USERSTATUS_ATTACK))
		{
			if ( rscale < 0.85)
				rscale += 0.01f;
			else
				rscale = 0.85f;
			fScale = this->GetZoomPercent()*rscale*0.01f;
		}
		if (this->GetLook() == 1&& rscale > s_fBaseScale && !this->TestStatus(USERSTATUS_ATTACK))
		{
			if (rscale > s_fBaseScale)
				rscale -= 0.01f;
			else
				rscale = s_fBaseScale;
			fScale = this->GetZoomPercent()*rscale*0.01f;
		}

		if(this->GetCommandType() == _COMMAND_INTONE)
			nShadowY = -m_Info.nZ;
		else
			m_Info.nZ = 0;
		m_pIRoleView->SetPos(nBgX, nBgY-m_Info.nFlyOffset, nShadowY, nRotate, fScale);

		if (m_pIRoleView->GetVariable(_VAR_BODY_LOADED) != 0 &&
				RoleDataQuery()->IsShadowMask(this->GetLook()) &&
				s_nShadowType == SHADOW_SIMPLE &&
				!this->TestStatus(USERSTATUS_GHOST) &&
				this->GetViewType() != _ROLE_VIEW_TERRAIN &&
				this->GetRoleType() != _ROLE_SYNFLAG_NPC &&
				this->GetRoleType() != _ROLE_PLAYER)
		{
			IAni* pAni = GameDataSetQuery()->GetDataAni("ani/common.ani", "SimpleShadow");
			if (pAni)
			{
				int nShowX = 0, nShowY =0;
				g_objGameMap.World2Screen(m_Info.posWorld.x, m_Info.posWorld.y, nShowX, nShowY);

				CMyBitmap* pBmp = pAni->GetFrame(0);
				if (pBmp)
				{
					int nAlpha = 255;
					if (m_tmDisappear != 0)
					{
						DWORD dwTimeGoesBy = ::TimeGet()-m_tmDisappear;
						nAlpha = 256-50*dwTimeGoesBy/1000;
						if (nAlpha < 0)
							nAlpha = 0;
					}
					CMyPos posShadow = {nShowX-32, nShowY-16-nShadowY-nOffsetY};
					g_objGameMap.MapScaleShowPos(posShadow.x, posShadow.y);
					CMySize sizeShadow;
					pBmp->GetSize(sizeShadow.iWidth, sizeShadow.iHeight);
					sizeShadow.iWidth = sizeShadow.iWidth*g_objGameMap.GetScale()/_NORMAL_SCALE;
					sizeShadow.iHeight = sizeShadow.iHeight*g_objGameMap.GetScale()/_NORMAL_SCALE;
					pBmp->ShowEx(posShadow.x, posShadow.y, NULL, sizeShadow.iWidth, sizeShadow.iHeight, nAlpha);
				}
			}
		}

		CMyPos posView;
		g_objGameMap.GetViewPos(posView);

		int nViewportBgX, nViewportBgY;
		g_objGameMap.World2Bg(posView.x, posView.y, nViewportBgX, nViewportBgY);

		this->SetActionWeapon();

		int nFrameAmount = m_pIRoleView->SetAction(this->GetActionType(), false);
		if(nFrameAmount == 0 && g_objHero.GetID() == this->GetID())
			nFrameAmount = 100;
		m_Info.iActFrameAmount = nFrameAmount;
		m_pIRoleView->SetVariable(_VAR_FRAME, m_Info.iActFrameIndex);


		float alpha			= 1.0f;

		if (m_tmDisappear != 0)
		{
			DWORD dwTimeGoesBy = ::TimeGet()-m_tmDisappear;

			alpha = (float)(1.0-dwTimeGoesBy*(0.2/1000));
			if (alpha < 0.0)
				alpha = 0.0;
		}

		union
		{
			DWORD dwColor;
			struct
			{
				unsigned char ucAlpha;
				unsigned char ucRed;
				unsigned char ucGreen;
				unsigned char ucBlue;
			}InfoColor;
		};
		dwColor = g_objGameMap.GetARGB();
		float fColor = (float)((InfoColor.ucRed + InfoColor.ucGreen + InfoColor.ucBlue)*0.000130718954248366);

		if (!RoleDataQuery()->IsShadowMask(this->GetLook())
				|| (this->TestStatus(USERSTATUS_GHOST) && !this->IsPet())
				|| this->GetRoleType() == _ROLE_SYNFLAG_NPC)
			m_pIRoleView->SetLightOffset(SHADOW_NONE, 300, -300, -1000, 0.5f, fColor, fColor, fColor);
		else
			m_pIRoleView->SetLightOffset(CRole::s_nShadowType, 300, -300, -1000, 0.5f, fColor, fColor, fColor);


		unsigned char ucA, ucR, ucG, ucB;

		ucA = m_dwARGB >> 24;
		ucR = (m_dwARGB & 0x00ff0000) >> 16;
		ucG = (m_dwARGB & 0x0000ff00) >> 8;
		ucB = m_dwARGB & 0x000000ff;
		if ((this->TestStatus(USERSTATUS_GHOST) && !this->IsPet()) || this->TestStatus(USERSTATUS_LURKER))
			m_pIRoleView->SetRGBA(ucA/(alpha*510.0f), ucR*(1.0/255), ucG*(1.0/255), ucB*(1.0/255));
		else
			m_pIRoleView->SetRGBA(ucA*alpha*(1.0/255), ucR*(1.0/255), ucG*(1.0/255), ucB*(1.0/255));

		if(m_pIRoleView->Draw(nViewportBgX, nViewportBgY))
			m_bFlagB64 = true;

		this->ShowAniEffect(m_Info.posScr.x, m_Info.posScr.y-nOffsetY);

		int nDialogDir = this->GetDir();
		if(m_Info.posScr.x < 100)
			nDialogDir = 1;

		if(m_Info.posScr.x > CMyBitmap::GetScreenWidth() - 100)
			nDialogDir = 5;

		g_objGameMap.World2Screen(m_Info.posWorld.x, m_Info.posWorld.y, m_Info.posScr.x, m_Info.posScr.y);
		CMyPos posWords;
		posWords.x = m_Info.posScr.x;
		posWords.y = m_Info.posScr.y-nOffsetY-200;
		g_objGameMap.MapScaleShowPos(posWords.x, posWords.y);
		m_objSayHello.ShowWords(posWords.x, posWords.y, nDialogDir, 0);

		CMyPos posFStr;
		posFStr.x = m_Info.posScr.x;
		posFStr.y = m_Info.posScr.y-nOffsetY-100;
		m_objFStr.Show(posFStr);

		CMyPos posWorld;
		posWorld.x = nBgX;
		posWorld.y = nBgY-m_Info.nFlyOffset;

		int nHeight = this->GetOffsetY() - nJumpHeight;
		if(m_Info.nFlyOffsetGoal != 0)
			nHeight = this->GetOffsetY()*m_Info.nFlyOffset/m_Info.nFlyOffsetGoal;
		m_objEffect.SetHeight((float)(nShadowY - nHeight));
		m_objEffect.Show(posWorld.x, posWorld.y, NULL);
	}
}

int CRole::GetWalkHeight()
{
	CMyPos posBegin, posEnd;
	g_objGameMap.World2Cell(m_Info.posActionBegin.x, m_Info.posActionBegin.y, 
								posBegin.x, posBegin.y);
	g_objGameMap.World2Cell(m_Info.posActionEnd.x, m_Info.posActionEnd.y, 
								posEnd.x, posEnd.y);
	unsigned short* pCellBegin = g_objGameMap.GetCell(posBegin.x, posBegin.y);
	unsigned short* pCellEnd = g_objGameMap.GetCell(posEnd.x, posEnd.y);
	
	int nOffsetY = 0;
	if(pCellBegin && pCellEnd)
	{

		int nHeightDef = g_objGameMap.GetGroundAltitude(posBegin.x, posBegin.y) -
						 g_objGameMap.GetBaseAltitude(posBegin.x, posBegin.y) -
						 g_objGameMap.GetGroundAltitude(posEnd.x, posEnd.y) +
						 g_objGameMap.GetBaseAltitude(posEnd.x, posEnd.y);
		
		double dbDicAll = sqrt(
			(m_Info.posActionBegin.x- m_Info.posActionEnd.x) * 
			(m_Info.posActionBegin.x - m_Info.posActionEnd.x) +
			(m_Info.posActionBegin.y - m_Info.posActionEnd.y) * 
			(m_Info.posActionBegin.y - m_Info.posActionEnd.y)
			);
		CMyPos posWorld; 
		this->GetWorldPos(posWorld);
		double dbDicNow = sqrt(
			(m_Info.posActionBegin.x- posWorld.x) * 
			(m_Info.posActionBegin.x - posWorld.x) +
			(m_Info.posActionBegin.y - posWorld.y) * 
			(m_Info.posActionBegin.y - posWorld.y)
			);
		double dbOffsetY;
		dbOffsetY = nHeightDef * dbDicNow / dbDicAll; 
		nOffsetY = (int)dbOffsetY;
	}
	int nAltitude = g_objGameMap.GetGroundAltitude(posBegin.x, posBegin.y)-g_objGameMap.GetBaseAltitude(posBegin.x, posBegin.y) - nOffsetY;
	return nAltitude;
}

int	CRole::GetJumpHeight()
{
	if(this->IsXpJump())
		return 0;

	DEQUE_CELL setCell;
	CMyPos posHighest;

	CMyPos posBegin, posEnd;
	g_objGameMap.World2Cell(m_Info.posActionBegin.x, m_Info.posActionBegin.y,
								posBegin.x, posBegin.y);
	g_objGameMap.World2Cell(m_Info.posActionEnd.x, m_Info.posActionEnd.y,
								posEnd.x, posEnd.y);


	g_objGameMap.Sampling(setCell, posHighest, posBegin, posEnd, 32);

	if(!g_objGameMap.GetCell(posBegin.x, posBegin.y))
		return 0;

	if(!g_objGameMap.GetCell(posEnd.x, posEnd.y))
		return 0;

	if(!g_objGameMap.GetCell(posHighest.x, posHighest.y))
		return 0;

	int nBase = g_objGameMap.GetBaseAltitude(posHighest.x, posHighest.y);
	int nHightestAltitude = g_objGameMap.GetGroundAltitude(posHighest.x, posHighest.y) - nBase;

	nBase = g_objGameMap.GetBaseAltitude(posBegin.x, posBegin.y);
	int nBeginAltitude = g_objGameMap.GetGroundAltitude(posBegin.x, posBegin.y) - nBase;

	nBase = g_objGameMap.GetBaseAltitude(posEnd.x, posEnd.y);
	int nEndAltitude = g_objGameMap.GetGroundAltitude(posEnd.x, posEnd.y) - nBase;

	BOOL bHaveHighestPoint = false;
	if(nHightestAltitude > nBeginAltitude)
		bHaveHighestPoint = true;



	CMyPos posHighestWorldPos, posBeginWorldPos, posEndWorldPos;
	posBeginWorldPos = m_Info.posActionBegin;
	posEndWorldPos = m_Info.posActionEnd;
	if(bHaveHighestPoint)
	{
		g_objGameMap.Cell2World(posHighest.x, posHighest.y, posHighestWorldPos.x, posHighestWorldPos.y);
	}

	int nDis = (posBeginWorldPos.x - posEndWorldPos.x) * (posBeginWorldPos.x - posEndWorldPos.x) +
			(posBeginWorldPos.y - posEndWorldPos.y) * (posBeginWorldPos.y - posEndWorldPos.y);
	nHightestAltitude = (int)(sqrt((double)nDis)*(1.0/3) + nHightestAltitude);

	posHighestWorldPos.x = (posBeginWorldPos.x + posEndWorldPos.x)/2;
	posHighestWorldPos.y = (posBeginWorldPos.y + posEndWorldPos.y)/2;

	nHightestAltitude += 20;
	BOOL beUp = false;
	CMyPos posCurrentWorld;
	this->GetWorldPos(posCurrentWorld);

	DWORD dwB2N = (posBeginWorldPos.x - posCurrentWorld.x) *
					(posBeginWorldPos.x - posCurrentWorld.x) +
					(posBeginWorldPos.y - posCurrentWorld.y) *
					(posBeginWorldPos.y - posCurrentWorld.y);

	DWORD dwB2H = (posBeginWorldPos.x - posHighestWorldPos.x) *
					(posBeginWorldPos.x - posHighestWorldPos.x) +
					(posBeginWorldPos.y - posHighestWorldPos.y) *
					(posBeginWorldPos.y - posHighestWorldPos.y);
	if(dwB2H > dwB2N)
		beUp = true;

	int nHeight = 0;
	if(beUp)
	{
		int nHeightDef =  nHightestAltitude - nBeginAltitude;
		double dbDisNow = sqrt((double)(int)dwB2N);
		double dbDisEnd = sqrt((double)(int)dwB2H);
		if(dbDisEnd == 0)
			dbDisEnd = 1;
		double pi = 3.1415926535;
		double dbAngle = dbDisNow*pi/dbDisEnd*0.5;
		nHeight = (int)(sin(dbAngle)*nHeightDef + nBeginAltitude);

	}
	else
	{
		int nHeightDef =  nHightestAltitude - nEndAltitude;
		int nDisNow = (posEndWorldPos.x - posCurrentWorld.x) * (posEndWorldPos.x - posCurrentWorld.x) +
 					   (posEndWorldPos.y - posCurrentWorld.y) * (posEndWorldPos.y - posCurrentWorld.y);
		int nDisEnd = (posEndWorldPos.x - posHighestWorldPos.x) * (posEndWorldPos.x - posHighestWorldPos.x) +
 					   (posEndWorldPos.y - posHighestWorldPos.y) * (posEndWorldPos.y - posHighestWorldPos.y);
		double dbDisNow = sqrt((double)nDisNow);
		double dbDisEnd = sqrt((double)nDisEnd);
		if(dbDisEnd == 0)
			dbDisEnd = 1;

		double pi = 3.1415926535;
		double dbAngle = dbDisNow*pi/dbDisEnd*0.5;
		nHeight = (int)(sin(dbAngle)*nHeightDef + nEndAltitude);
	}

	return nHeight;
}
BOOL CRole::IsXpJump(void)
{
	if(static_cast<CPlayer*>(this)->GetProfession() == 30 && this->TestStatus(USERSTATUS_XPFULL))
		return true;
	return false;
}
int CRole::GetJumpShadowHeight()
{
	if(this->IsXpJump())
		return 0;
	int nHeight = this->GetJumpHeight();
	CMyPos posCell;
	g_objGameMap.World2Cell(m_Info.posWorld.x, m_Info.posWorld.y,
							posCell.x, posCell.y);
	if(!g_objGameMap.GetCell(posCell.x, posCell.y))
		return 0;
	int nJumpShadowHeight = g_objGameMap.GetGroundAltitude(posCell.x, posCell.y) - nHeight - g_objGameMap.GetBaseAltitude(posCell.x, posCell.y);
	if(nJumpShadowHeight > 0)
		nJumpShadowHeight = 0;
	return nJumpShadowHeight;
}
int	CRole::GetOffsetY()
{
	int nOffsetY = 0;
	switch(this->GetActionType())
	{
	case _ACTION_WALKL:
	case _ACTION_WALKR:
	case _ACTION_RUNL:
	case _ACTION_RUNR:
		{
			nOffsetY = this->GetWalkHeight();
		}
		break;
	case _ACTION_JUMP2:
		nOffsetY = (int)(this->GetJumpHeight()*(2.0/3));
		break;
	default:
		if(m_nViewType != _ROLE_VIEW_TERRAIN && m_nViewType != _ROLE_VIEW_TERRAIN2)
			nOffsetY = g_objGameMap.GetGroundAltitude(m_Info.posMap.x, m_Info.posMap.y)- g_objGameMap.GetBaseAltitude(m_Info.posMap.x, m_Info.posMap.y);
		break;
	}
	if(m_Info.idMountType != 0)
	{
		nOffsetY += RoleDataQueryEx()->GetMountData(m_Info.idMountType);
		if(this->IsFlying())
			nOffsetY += g_nFlyOffsetAdjust;
	}
	if(this->IsFlying())
		nOffsetY += g_nFlyOffsetAdjust;
	return nOffsetY;
}
void CRole::AddFStr(char* pszStr, int nMaxHeight, DWORD dwColor, int nStepHeight, int nDelayTime)
{
	m_objFStr.AddStr(pszStr, nMaxHeight, dwColor, nStepHeight, nDelayTime);
}
void CRole::AddZoomNum(int nNum, int nType, DWORD dwColor, DWORD dwDelay, int nRandOffset)
{
	m_objZoomNum.Add(nNum, dwColor, dwDelay, nRandOffset, nType);
}
void CRole::Transform(int nIndex)
{
	CTransformInfo* pInfo = RoleDataQuery()->GetTransformInfo(nIndex);
	if(pInfo && pInfo->nLook != 0)
	{
		if(!m_pIRoleView)
			return;
		if(!this->IsNpc())
		{
			this->SetAddSize(pInfo->nAddSize);
			this->SetZoomPercent(pInfo->nScale);
		}
		m_Info.nTransformLook = pInfo->nLook;
		m_pIRoleView->SetVariable(_VAR_LOOK, pInfo->nLook);
		m_pIRoleView->SetVariable(_VAR_ARMOR, pInfo->nLook*1000000);
		m_pIRoleView->SetVariable(_VAR_ARMET, 0);
		m_pIRoleView->SetVariable(_VAR_HEAD, 0);
		m_pIRoleView->SetVariable(_VAR_HAIR, 0);
		m_pIRoleView->SetVariable(_VAR_MOUNT, 0);
		m_pIRoleView->SetVariable(_VAR_RWEAPON, 0);
		m_pIRoleView->SetVariable(_VAR_LWEAPON, 0);
		this->UpdateMisc(0);
		return;
	}
	if(!this->IsNpc() && m_Info.nTransformLook != 0)
	{
		this->SetAddSize(0);
		this->SetZoomPercent(100);
	}
	m_Info.nTransformLook = 0;
	m_pIRoleView->SetVariable(_VAR_LOOK, m_Info.usLook);
	m_pIRoleView->SetVariable(_VAR_ARMOR, m_Info.idArmorType);
	m_pIRoleView->SetVariable(_VAR_ARMET, m_Info.idArmetType);
	m_pIRoleView->SetVariable(_VAR_HEAD, m_Info.usFace);
	m_pIRoleView->SetVariable(_VAR_HAIR, m_Info.usHair);
	m_pIRoleView->SetVariable(_VAR_MOUNT, m_Info.idMountType);
	m_pIRoleView->SetVariable(_VAR_RWEAPON, m_Info.idRWeaponType);
	m_pIRoleView->SetVariable(_VAR_LWEAPON, m_Info.idLWeaponType);
	this->UpdateMisc(m_Info.dwData60);
}
void CRole::SetDir(int nDir)
{
	m_Info.iDirection=nDir%8;
	if(m_Info.cmdProc.iType == _COMMAND_EMOTION)
		m_Info.cmdProc.nDir = m_Info.iDirection;
}
void CRole::SetFlyOffset(int nOffset)
{
	m_Info.nFlyOffset = nOffset;
}
int	CRole::GetFlyOffset()
{
	return m_Info.nFlyOffset;
}
void CRole::SetFlyOffsetGoal(int nOffset)
{
	m_Info.nFlyOffsetGoal = nOffset;
}
BOOL CRole::HaveBow()
{
	if(this->m_pIRoleView->GetVariable(_VAR_LOOKCLONE) != 0)
		return false;
	if(this->GetRWeapon()/1000%1000 == 500 || this->GetRWeapon()/1000%1000 == 501)
		return true;
	else
		return false;
}
int		CRole::GetZoomNumType(CRole* pSender, int nKind)
{
	if(!pSender)
		return 1;
	OBJID idSender	= pSender->GetID();
	OBJID idSelf	= this->GetID();
	BOOL bSenderUser	= idSender >= 1000000 && idSender <= 3999999999u;
	BOOL bSelfUser		= idSelf >= 1000000 && idSelf <= 3999999999u;
	if(bSenderUser)
	{
		if(bSelfUser)
			return 5;
		switch(nKind)
		{
		case 1:	return 2;
		case 2:	return 3;
		}
		return 1;
	}
	if((idSender <= 999999 || idSender >= 4001000000u) && bSelfUser)
		return 4;
	return 1;
}
BOOL	CRole::IsGuard(void)
{
	if (this->IsNpc() && this->GetMonsterTypeId() >= 100 && this->GetMonsterTypeId() <= 199)
		return true;
	return false;
}
BOOL	CRole::IsMyPet(void)
{
	if(!this->IsPet())
		return false;
	if(g_objHero.GetPet(this->GetID(), 0))
		return true;
	return false;
}
BOOL	CRole::IsHypersensitive()
{
	int nRoleType = this->GetRoleType();
	if(nRoleType == _ROLE_SHOPKEEPER_NPC ||
		nRoleType == _ROLE_TASK_NPC ||
		nRoleType == _ROLE_STORAGE_NPC ||
		nRoleType == _ROLE_TRUNCK_NPC ||
		nRoleType == _ROLE_FACE_NPC ||
		nRoleType == _ROLE_FORGE_NPC ||
		nRoleType == _ROLE_EMBED_NPC ||
		nRoleType == _ROLE_STATUARY_NPC ||
		nRoleType == _ROLE_SYNFLAG_NPC ||
		nRoleType == _ROLE_DICE_NPC ||
		nRoleType == _TRAINPLACE_NPC ||
		nRoleType == _AUCTION_NPC ||
		nRoleType == _ROLE_STONE_MINE ||
		nRoleType == _ROLE_PKGAME_NPC ||
		nRoleType == _ROLE_BOOTH_FLAG_NPC ||
		nRoleType == 33 ||
		nRoleType == 47 ||
		nRoleType == 48
		)
	{
		return true;
	}
	CStateFlag* pFlag = g_objHero.QueryStateFlag();
	CPlayer* pPlayer = g_objPlayerSet.GetPlayer(this->GetID(), true);
	if(!pFlag->CheckState() || !pPlayer)
		return false;
	if(pPlayer->GetID() != g_objHero.GetID() && !pPlayer->IsMyPet() && !pPlayer->IsNpc()
			&& !pPlayer->TestDataDC(2) && !pPlayer->TestDataDC(1) && !pPlayer->TestDataDC(4) && !pPlayer->TestDataDC(8)
			&& !pPlayer->TestDataDC(0x20))
		return false;
	if(!g_objHero.QueryInstruct()->GetData04())
		return true;
	if(!pPlayer->IsMyPet())
		return true;
	return false;
}

void CRole::SetSpriteEffect(UCHAR ucSprite)
{
	if ( ucSprite == 255 )
	{
		if ( m_Info.ucSprite != 255 )
		{
			char strName[128] ;
			sprintf( strName, "Sprite_%u", m_Info.ucSprite ) ;
			if ( m_objEffect.TestEffect( strName ) )
			{
				m_objEffect.DeleteByName( strName ) ;
			}
			m_Info.ucSprite = 255 ;
		}
	}
	else
	{
		if ( m_Info.ucSprite == 255 )
		{
			m_Info.ucSprite = ucSprite ;
			char strName[128] ;
			sprintf( strName, "Sprite_%u", m_Info.ucSprite ) ;
			m_objEffect.Add( strName ,false,0,this->GetLook()) ;
		}
		else
		{
			if ( m_Info.ucSprite != ucSprite )
			{
				char strName[128] ;
				sprintf( strName, "Sprite_%u", m_Info.ucSprite ) ;
				if ( m_objEffect.TestEffect( strName ) )
				{
					m_objEffect.DeleteByName( strName ) ;
				}

				m_Info.ucSprite = ucSprite ;
				sprintf( strName, "Sprite_%u", m_Info.ucSprite ) ;
				m_objEffect.Add( strName,false,0,this->GetLook() ) ;
			}
		}
	}
}
static void SetEncryptValue(CEncryptData& objData, int nValue)
{
	DWORD dwKey[4];
	dwKey[0] = ::RandGet(0x7FFFFFFF);
	dwKey[1] = ::RandGet(0x7FFFFFFF);
	dwKey[2] = ::RandGet(0x7FFFFFFF);
	dwKey[3] = ::RandGet(0x7FFFFFFF);
	objData.set_key(dwKey, 4);
	objData.SetValue(nValue);
}
void CRole::SetSpeedRate(DWORD dwSpeedRate)
{
	::SetEncryptValue(m_dataSpeedRate, dwSpeedRate);
}
void CRole::SetDataA48(DWORD dwData)
{
	::SetEncryptValue(m_dataA48, dwData);
}
void CRole::RestoreMount(void)
{
	if(!m_Info.dwDataD4)
		return;
	this->SetMount(m_Info.dwDataD4);
	int nValue = m_Info.dwData88*1000 + 300001;
	if(m_Info.dwData8C == 1)
	{
		DynaRankInfo* pRank = RoleDataQuery()->GetDynaRankInfo(nValue, 2);
		if(pRank)
			m_objEffect.Add(pRank->setStr[2].c_str(), false, 0, this->GetLook());
		pRank = RoleDataQuery()->GetDynaRankInfo(nValue, 3);
		if(pRank)
			m_objEffect.Add(pRank->setStr[3].c_str(), false, 0, this->GetLook());
	}
	m_Info.dwDataD4 = 0;
}
void CRole::ClearMount(void)
{
	this->SetMount(0);
	m_Info.dwData84 = 0;
	m_Info.dwData8C = 0;
	m_Info.dwData88 = 0;
	m_Info.dwData90 = 0;
	m_Info.dwDataD4 = 0;
}
void CRole::UpdateMisc(DWORD dwData)
{
	this->SetMisc(MyGameDataImpQuery()->GetMiscType(dwData));
}
void CRole::SetDataB4(DWORD dwData)
{
	if(this->GetID() == g_objHero.GetID())
	{
		if(m_Info.dwData60 == 0 && dwData != 0)
		{
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(110143));
			if(g_objHero.m_bLunarTask && !g_objHero.m_bLunarTold)
			{
				::PostMessage466(MyGameDataImpQuery()->GetCardShowIdByMask(0x4000), 0);
				g_objHero.m_bLunarTold = 1;
			}
		}
		if(m_Info.dwData60 != 0 && dwData == 0)
			g_objGameMsg.AddMsg(GameDataSetQuery()->GetStr(110144));
	}
	m_Info.dwData60 = dwData;
	this->UpdateMisc(dwData);
}
