#include "AiBeast.h"
#include "BaseFunc.h"
#include "NpcWorld.h"
#include "AllMsg.h"
#include "BeautyManager.h"

CAiBeast::CAiBeast()
{
	m_nState	= STATE_FOLLOW;
	m_idMaster	= ID_NONE;
	m_idTarget	= ID_NONE;
	m_tFollow.Startup(3);
}

bool CAiBeast::Create(CNpc* pOwner, void* pInfo)
{
	CHECKF(pInfo);

	m_pOwner	= pOwner;
	m_idMaster	= *(OBJID*)pInfo;
	return true;
}

inline int	DirToMaster(int nOwnerX, int nOwnerY, int nMasterX, int nMasterY)
{
	if(nOwnerX < nMasterX)
		return nOwnerY < nMasterY ? 7 : (nOwnerY == nMasterY ? 6 : 5);
	if(nOwnerX > nMasterX)
		return nOwnerY < nMasterY ? 1 : (nOwnerY == nMasterY ? 2 : 3);
	return nOwnerY < nMasterY ? 0 : (nOwnerY == nMasterY ? 8 : 4);
}

int CAiBeast::OnTimer()
{
	if(!m_pOwner->IsAlive())
		return 1;

	INpc* pNpc = NpcManager()->QueryNpc(m_idMaster);
	CNpc* pMaster;
	if(!pNpc || !(pMaster = Cast<CNpc>(pNpc)))
		return 1;

	if(!m_tFollow.ToNextTime())
		return 0;

	int nMasterX	= pMaster->GetPosX();
	int nMasterY	= pMaster->GetPosY();
	int nDist		= m_pOwner->Distance(nMasterX, nMasterY);
	if(nDist >= 16)
	{
		POINT	posCenter;
		posCenter.x	= nMasterX;
		posCenter.y	= nMasterY;
		POINT	pos = { 0, 0 };
		::GetCirclePos(posCenter, 10, ::RandGet(6), 6, &pos);
		int nOwnerY	= m_pOwner->GetPosY();
		int nOwnerX	= m_pOwner->GetPosX();
		m_pOwner->FarJump(pos.x + posCenter.x, pos.y + posCenter.y, DirToMaster(nOwnerX, nOwnerY, nMasterX, nMasterY));
		m_nState	= STATE_FOLLOW;
		return 0;
	}

	if(m_nState == STATE_ATTACK)
	{
		if(!m_idTarget)
			return 0;
		IRole* pTarget = UserManager()->QueryRole(m_idTarget);
		if(!pTarget || !pTarget->IsAlive())
		{
			m_nState	= STATE_FOLLOW;
			return 0;
		}
		int nTargetY	= pTarget->GetPosY();
		if(m_pOwner->Distance(pTarget->GetPosX(), nTargetY) <= m_pOwner->GetAttackRange(pTarget->GetSizeAdd()))
		{
			Attack(pTarget->GetID());
			return 0;
		}
		m_pOwner->QueryMove()->RunTo(pTarget->GetPosX(), pTarget->GetPosY());
		return 0;
	}
	else if(m_nState == STATE_FOLLOW)
	{
		if(nDist >= 10)
		{
			POINT	posCenter;
			posCenter.x	= nMasterX;
			posCenter.y	= nMasterY;
			POINT	pos = { 0, 0 };
			::GetCirclePos(posCenter, 5, ::RandGet(5), 5, &pos);
			m_pOwner->QueryMove()->RunTo(pos.x + nMasterX, pos.y + nMasterY);
		}
	}
	return 0;
}

void CAiBeast::Attack(OBJID idTarget)
{
	CMsgInteract	msg;
	int nPosY	= m_pOwner->GetPosY();
	if(msg.Create(INTERACT_ATTACK, m_pOwner->GetID(), idTarget, m_pOwner->GetPosX(), nPosY, 0))
		m_pOwner->SendMsg(&msg);
}

void CAiBeast::BeAttack(IRole* pRole)
{
	m_nState	= STATE_ATTACK;
	m_idTarget	= pRole->GetID();
}
