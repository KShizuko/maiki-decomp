#include "Role.h"
#include "StatusOnce.h"
#include "StatusMore.h"
#include "MsgAction.h"
#include "User.h"
#include "MapGroup.h"
#include "MapTrap.h"
#include "RoleManager.h"
#include "Magic.h"
#include "Skill.h"
#include "GameLogicFunc.h"
#include "MsgEffectInfo.h"
CRole::CRole()
	: m_setStatus(NULL)
{
	m_idProcess		= ID_NONE;
	m_pMap			= NULL;
	m_nPosX			= 0;
	m_nPosY			= 0;
	m_nDir			= 0;
	ClearEffect();
}

CRole::~CRole()
{
	ASSERT(!m_setStatus);
	SAFE_RELEASE (m_setStatus);
}

bool CRole::IsInFan(const POINT& pos, const POINT& posSource, int nRange, int nWidth, const POINT& posCenter)
{
	CHECKF(nWidth > 0 && nWidth < 360);

	if(posCenter.x == GetPosX() && posCenter.y == GetPosY())
		return false;
	if(pos.x == posSource.x && pos.y == posSource.y)
		return false;

	if(GetDistance(pos.x, pos.y) > nRange)
		return false;

	float PI = static_cast<float>(3.1415926535);
	float fRadianDelta	= nWidth * (PI / 180) * 0.5f;
	float fCenterLine	= GetRadian(GetPosX(), GetPosY(), posCenter.x, posCenter.y);
	double fTargetLine	= GetRadianD(posSource.x, posSource.y, pos.x, pos.y);
	double fDelta	= fabs(fCenterLine - fTargetLine);
	if(fDelta <= fRadianDelta || fDelta >= (double)(2*PI) - fRadianDelta)
		return true;

	return false;
}

int	 CRole::AdjustDataEx(int nData, int nAdjust, int nMaxData )
{
	if(nAdjust>=ADJUST_PERCENT)
		return MulDiv(nData, nAdjust-ADJUST_PERCENT, 100);

	if(nAdjust<=ADJUST_SET)
		return -1*nAdjust + ADJUST_SET;

	if(nAdjust==ADJUST_FULL)
	{
		ASSERT(nMaxData != 0);
		return nMaxData;
	}

	return nData + nAdjust;
}

bool CRole::AttachStatus(int nStatus, int nPower, int nSecs, int nTimes, DWORD dwData0, DWORD dwData1, DWORD dwData2)
{
	CGameMap* pMap = GetMap();
	IF_NOT (pMap)
		return false;
	int nPosX = GetPosX();
	int nPosY = GetPosY();

	if (STATUS_CRIME == nStatus
			&& (pMap->IsPkField() || pMap->IsSynMap() || pMap->IsDeadIsland()
				|| pMap->IsInRegionType(0x10, nPosX, nPosY) || pMap->IsInRegionType(0x4000, nPosX, nPosY)))
		return false;

	if (QueryStatus(STATUS_TEAMCLEAN))
	{
		if (CRole::IsBadlyStatus(nStatus))
			return false;
	}

	if (QueryStatus(126) && (nStatus == STATUS_FAINT || nStatus == STATUS_CONFUSION))
		return false;
	if (nStatus == 62 && GetLife()*100 / GetMaxLife(1) >= 30)
		return false;

	IStatus* pStatus = QueryStatus(nStatus);
	if(pStatus)
	{
		int nKind = 1;
		if (nPower < ADJUST_SET)
			nKind = 2;
		else if (nPower > ADJUST_PERCENT)
			nKind = 0;

		bool bChangeData = false;
		if (pStatus->GetPower() < ADJUST_SET)
			bChangeData = false;
		else if (pStatus->GetPower() > ADJUST_PERCENT)
			bChangeData = true;
		else if (nKind == 1)
			bChangeData = (abs(nPower) >= abs(pStatus->GetPower()));
		else
			bChangeData = (nKind == 0);

		if (dwData2 == 1)
			bChangeData = true;

		if (nStatus == 154 || nStatus == 163)
		{
			StatusInfoStruct info;
			pStatus->GetInfo(&info);
			nSecs += info.nSecs;
		}
		else if (!bChangeData)
			return true;

		pStatus->ChangeData(nPower, nSecs, nTimes, dwData0, dwData1);

		if (nStatus == 154 || nStatus == 158 || nStatus == 161 || nStatus == STATUS_PK_PROTECT || nStatus == 163
			|| nStatus == 173 || nStatus == 172 || nStatus == 174 || nStatus == 180 || nStatus == 181 || nStatus == 182 || nStatus == 183)
		{
			int nData = nSecs;
			if (nStatus == STATUS_PK_PROTECT)
				nData = time(NULL) + nSecs;
			DWORD dwEffect[4];
			if (::GetStatusEffect(nStatus, dwEffect))
			{
				CMsgEffectInfo	msg;
				if (msg.Create(GetID(), dwEffect, nData, nPower))
					SendMsg(&msg);
			}
		}
		return true;
	}
	else
	{
		if (nStatus >= STATUS_TEAM_BEGIN && nStatus <= STATUS_TEAM_END)
		{
			for (int i=STATUS_TEAM_BEGIN; i<=STATUS_TEAM_END; i++)
				QueryStatusSet()->DelObj(i);
		}

		if(nTimes)
		{
			CStatusMore*	pNewStatus = CStatusMore::CreateNew();
			IF_OK(pNewStatus)
			{
				pNewStatus->Create(this, nStatus, nPower, nSecs, nTimes, dwData0, dwData1);
				QueryStatusSet()->AddObj(pNewStatus->QueryInterface());
				SetStatus(nStatus, SYNCHRO_TRUE);
				if (nStatus == 154)
				{
					DWORD dwEffect[4];
					if (::GetStatusEffect(nStatus, dwEffect))
					{
						CMsgEffectInfo	msg;
						if (msg.Create(GetID(), dwEffect, nSecs, nPower))
							SendMsg(&msg);
					}
				}
				return true;
			}
		}
		else
		{
			CStatusOnce*	pNewStatus = CStatusOnce::CreateNew();
			IF_OK(pNewStatus)
			{
				pNewStatus->Create(this, nStatus, nPower, nSecs, dwData0, dwData1);
				QueryStatusSet()->AddObj(pNewStatus->QueryInterface());
				SetStatus(nStatus, SYNCHRO_TRUE);
				if (nStatus == 154 || nStatus == 158 || nStatus == 161 || nStatus == STATUS_PK_PROTECT || nStatus == 163 || nStatus == 164 || nStatus == 165
					|| nStatus == 171 || nStatus == 172 || nStatus == 173 || nStatus == 174 || nStatus == 180 || nStatus == 181 || nStatus == 182 || nStatus == 183)
				{
					int nData = nSecs;
					if (nStatus == STATUS_PK_PROTECT)
						nData = time(NULL) + nSecs;
					DWORD dwEffect[4];
					if (::GetStatusEffect(nStatus, dwEffect))
					{
						CMsgEffectInfo	msg;
						if (msg.Create(GetID(), dwEffect, nData, nPower))
							SendMsg(&msg);
					}
				}
				return true;
			}
		}

	}

	return false;
}

void CRole::DetachWellStatus()
{
	for(int i = QueryStatusSet()->GetAmount() - 1; i >= 0; i--)
	{
		IStatus* pStatus =  QueryStatusSet()->GetObjByIndex(i);
		if(pStatus && pStatus->GetID() != STATUS_CRIME)
		{
			if (CRole::IsWellStatus(pStatus->GetID()))
				QueryStatusSet()->DelObj(pStatus->GetID());
		}
	}
}

void CRole::DetachBadlyStatus()
{
	for(int i =  QueryStatusSet()->GetAmount() - 1; i >= 0; i--)
	{
		IStatus* pStatus =  QueryStatusSet()->GetObjByIndex(i);
		if(pStatus && pStatus->GetID() != STATUS_CRIME)
		{
			if (CRole::IsBadlyStatus(pStatus->GetID()))
				QueryStatusSet()->DelObj(pStatus->GetID());
		}
	}
}

bool CRole::IsWellStatus(int nStatus)
{
	switch (nStatus)
	{
	case	STATUS_DEFENCE1:
	case	STATUS_DEFENCE2:
	case	STATUS_DEFENCE3:
	case	STATUS_ATTACK:
	case	STATUS_MAGICDEFENCE:
	case	STATUS_REFLECT:
	case	STATUS_REFLECTMAGIC:
	case	STATUS_MAGICDAMAGE:
	case	STATUS_ATKSPEED:
	case	STATUS_LURKER:
		return true;
		break;
	}
	return false;
}

bool CRole::IsBadlyStatus(int nStatus)
{
	switch (nStatus)
	{
	case	STATUS_POISON:
	case	STATUS_FREEZE:
	case	STATUS_PALSY:
	case	STATUS_SLOWDOWN2:
	case	STATUS_SYNCRIME:
	case	STATUS_FAINT:
	case	STATUS_CONFUSION:
		return true;
		break;
	}
	return false;
}

bool CRole::DetachStatus(int nStatus)
{
	for(int i =  QueryStatusSet()->GetAmount() - 1; i >= 0; i--)
	{
		IStatus* pStatus =  QueryStatusSet()->GetObjByIndex(i);
		if(pStatus && pStatus->GetID() == nStatus)
		{
			 QueryStatusSet()->DelObj(pStatus->GetID());
			 return true;
		}
	}

	return false;
}

void CRole::DetachAllStatus()
{
	for(int i =  QueryStatusSet()->GetAmount() - 1; i >= 0; i--)
	{
		IStatus* pStatus =  QueryStatusSet()->GetObjByIndex(i);
		if(pStatus && pStatus->GetID() != STATUS_CRIME)
			 QueryStatusSet()->DelObj(pStatus->GetID());
	}
}

void CRole::ActiveTransPos(int nPosX, int nPosY)
{
	if (!GetMap() || !GetMap()->IsStandEnable(nPosX, nPosY))
		return;

	this->ClrAttackTarget();

	CUser* pUser = NULL;
	if (this->QueryObj(OBJ_USER, IPP_OF(pUser)))
	{
		pUser->StopMine();
		pUser->DestroyBooth();
	}

	ProcessOnMove(MOVEMODE_SYNCHRO);
	TransPos(nPosX,nPosY) ;
	CMsgAction	msg;
	if(msg.Create(GetID(), GetPosX(), GetPosY(), GetDir(), actionTransPos, GetPosX(), GetPosY()))
		SendMsg(&msg);

	return;
}

bool CRole::MoveToward(int nDir, bool bSync)
{
	m_nDir	= nDir%8;
	int	nDirX	= _DELTA_X[m_nDir];
	int	nDirY	= _DELTA_Y[m_nDir];

	CGameMap* pMap = this->GetMap();
	CHECKF(pMap);

	int nNewPosX = GetPosX() + nDirX;
	int nNewPosY = GetPosY() + nDirY;
	IF_NOT(GetMap()->IsValidPoint(nNewPosX, nNewPosY))
		return false;

	CUser* pUser = NULL;
	if(GetMap() && !GetMap()->IsStandEnable(nNewPosX, nNewPosY)
		&& this->QueryObj(OBJ_USER, IPP_OF(pUser)))
	{
		SendSysMsg(STR_INVALID_COORDINATE);
		pUser->KickBack();
		return false;
	}

	DetachStatus(STATUS_HIDDEN);

	pMap->MoveTo(this, nNewPosX, nNewPosY, WITH_BLOCK, WITH_BLOCK);
	if (pUser)
	{
		pUser->StandRestart();
		pMap->ChangeRegion(pUser, nNewPosX, nNewPosY);
	}
	m_nPosX = nNewPosX;
	m_nPosY = nNewPosY;

	{
		int nEdgeX = (nDirX < 0) ? -CELLS_PER_VIEW : CELLS_PER_VIEW;
		int nEdgeY = (nDirY < 0) ? -CELLS_PER_VIEW : CELLS_PER_VIEW;
		IRole*	pRole = NULL;
		vector<CGameBlock*>	setBlock;
		pMap->CollectNewBlock(setBlock, nNewPosX, nNewPosY, nDir);
		for(UINT i = 0; i < setBlock.size(); i++)
		{
			CGameBlock* pBlock = setBlock[i];
			if(!pBlock)
				continue;
			IThingSet* pSet = pBlock->QuerySet();
			if(!pSet)
				continue;
			for(int j = 0; j < pSet->GetAmount(); j++)
			{
				IMapThing* pTarget = pSet->GetObjByIndex(j);
				if(pTarget)
				{
					int	nDistX	= pTarget->GetPosX() - this->GetPosX();
					int	nDistY	= pTarget->GetPosY() - this->GetPosY();
					if(nDirX && nDistX == nEdgeX && nDistY <= CELLS_PER_VIEW && nDistY >= -CELLS_PER_VIEW
						|| nDirY && nDistY == nEdgeY && nDistX <= CELLS_PER_VIEW && nDistX >= -CELLS_PER_VIEW)
					{
						if(IsObjType(OBJ_USER))
							pTarget->SendShow(this);

						if(pTarget->QueryRole(IPP_OF(pRole)) && pRole->IsObjType(OBJ_USER))
							this->SendShow(pRole);
					}
				}
			}
		}
	}

	ProcessAfterMove();
	return true;
}

void CRole::TransPos(int nPosX, int nPosY)
{
	if(nPosX == GetPosX() && nPosY == GetPosY())
		return;

	CGameMap* pMap = this->GetMap();
	IF_NOT(pMap && pMap->IsValidPoint(nPosX, nPosY))
		return;

	CUser* pUser = NULL;
	if(GetMap() && !GetMap()->IsStandEnable(nPosX, nPosY)
		&& this->QueryObj(OBJ_USER, IPP_OF(pUser)))
	{
		SendSysMsg(STR_INVALID_COORDINATE);
		MSGBUF	szMsg;
		sprintf(szMsg, "Player[%s] flew to illegal coordinates[%d,%d,%d].", GetName(), GetMap()->GetID(), nPosX, nPosY);
		::GmLogSave(szMsg);
		pUser->KickBack();
		return ;
	}

	DetachStatus(STATUS_HIDDEN);

	CMsgAction	msg;
	if(msg.Create(GetID(), 0, 0, 0, actionLeaveMap, 0))
		BroadcastRoomMsg(&msg, false);

	pMap->MoveTo(this, nPosX, nPosY, WITH_BLOCK, WITH_BLOCK);
	if (pUser)
	{
		pUser->StandRestart();
		pMap->ChangeRegion(pUser, nPosX, nPosY);
	}
	m_nPosX = nPosX;
	m_nPosY = nPosY;

	if (IsSendBlockInfo())
		pMap->SendBlockInfo(this);
	SendSelfToBlock();

	ProcessAfterMove();
}

void CRole::JumpPos(int nPosX, int nPosY)
{
	if(nPosX == GetPosX() && nPosY == GetPosY())
		return;

	CGameMap* pMap = this->GetMap();
	IF_NOT(pMap && pMap->IsValidPoint(nPosX, nPosY))
		return;

	CUser* pUser = NULL;
	if (this->QueryObj(OBJ_USER, IPP_OF(pUser)))
	{
		int	nDeltaX	= abs(nPosX - m_nPosX);
		int	nDeltaY	= abs(nPosY - m_nPosY);

		if(nDeltaX > CELLS_PER_BLOCK || nDeltaY > CELLS_PER_BLOCK)
		{
			return ;
		}
		if(GetMap() && !GetMap()->IsStandEnable(nPosX, nPosY))
		{
			SendSysMsg(STR_INVALID_COORDINATE);
			pUser->KickBack();
			return ;
		}
	}

	DetachStatus(STATUS_HIDDEN);

	pMap->MoveTo(this, nPosX, nPosY, WITH_BLOCK, WITH_BLOCK);
	if (pUser)
	{
		pUser->StandRestart();
		pMap->ChangeRegion(pUser, nPosX, nPosY);
	}
	int	nOldX	= m_nPosX;
	int	nOldY	= m_nPosY;
	m_nPosX = nPosX;
	m_nPosY = nPosY;

	int x,y,z;
	IRole*	pRole = NULL;
	FOR_9_BLOCKTHINGS(pMap, GetPosX(), GetPosY())
	{
		IMapThing* pTarget = pMap->QueryThingByIndex(x,y,z);
		CUser* pTargetUser = NULL;
		if(pTarget &&
			(pUser
			|| pTarget->QueryObj(OBJ_USER, IPP_OF(pTargetUser))))
		{
			if(abs(pTarget->GetPosX() - nOldX) > CELLS_PER_VIEW
				&& abs(pTarget->GetPosX() - this->GetPosX()) <= CELLS_PER_VIEW
				|| abs(pTarget->GetPosY() - nOldY) > CELLS_PER_VIEW
				&& abs(pTarget->GetPosY() - this->GetPosY()) <= CELLS_PER_VIEW )
			{
				pTarget->SendShow(this);

				if(pTarget->QueryRole(IPP_OF(pRole)))
					this->SendShow(pRole);
			}
		}
	}

	ProcessAfterMove();
}

bool CRole::SyncTrackTo(int nPosX, int nPosY, int nDir, DWORD dwAction)
{
	m_nDir	= nDir%8;

	if (GetPosX() != nPosX || GetPosY() != nPosY)
	{
		CGameMap* pMap = this->GetMap();
		IF_NOT(pMap && pMap->IsValidPoint(nPosX, nPosY))
			return false;

		if(GetMap() && !GetMap()->IsStandEnable(nPosX, nPosY))
		{
			return false;
		}

		DetachStatus(STATUS_HIDDEN);

		pMap->MoveTo(this, nPosX, nPosY, WITH_BLOCK, WITH_BLOCK);
		CUser* pUser = NULL;
		if (this->QueryObj(OBJ_USER, IPP_OF(pUser)))
		{
			pUser->StandRestart();
			pMap->ChangeRegion(pUser, nPosX, nPosY);
		}

		int	nOldX	= m_nPosX;
		int	nOldY	= m_nPosY;
		m_nPosX	= nPosX;
		m_nPosY	= nPosY;

		int x,y,z;
		IRole*	pRole = NULL;
		FOR_9_BLOCKTHINGS(pMap, GetPosX(), GetPosY())
		{
			IMapThing* pTarget = pMap->QueryThingByIndex(x,y,z);
			CUser* pTargetUser = NULL;
			if(pTarget &&
				(pUser
				|| pTarget->QueryObj(OBJ_USER, IPP_OF(pTargetUser))))
			{
				if(abs(pTarget->GetPosX() - nOldX) > CELLS_PER_VIEW
					&& abs(pTarget->GetPosX() - this->GetPosX()) <= CELLS_PER_VIEW
					|| abs(pTarget->GetPosY() - nOldY) > CELLS_PER_VIEW
					&& abs(pTarget->GetPosY() - this->GetPosY()) <= CELLS_PER_VIEW )
				{
					pTarget->SendShow(this);

					if(pTarget->QueryRole(IPP_OF(pRole)))
						this->SendShow(pRole);
				}
			}
		}
	}

	CMsgAction	msg;
	IF_OK (msg.Create(GetID(), GetPosX(), GetPosY(), GetDir(), actionMagicTrack, dwAction))
		BroadcastRoomMsg(&msg, true);

	return true;
}

bool CRole::UpdateBroadcastSet(bool bClearSet )
{
	CGameMap* pMap = GetMap();
	CHECKF (pMap);
	CUser* pUser = NULL;
	QueryObj(OBJ_USER, IPP_OF(pUser));

	bool	bIsCallPet = IsObjType(OBJ_EUDEMON);

	typedef std::vector<IRole*>		ROLE_SET;
	typedef std::vector<IMapThing*>	THING_SET;
	ROLE_SET		setNewRole;
	THING_SET		setNewMapItem;
	int nPosX = GetPosX();
	int nPosY = GetPosY();
	int x,y,z;
	IRole*	pRole = NULL;
	FOR_9_BLOCKTHINGS(pMap, nPosX, nPosY)
	{
		IMapThing* pTarget = pMap->QueryThingByIndex(x,y,z);
		if(!pTarget)
			continue;

		if (abs(pTarget->GetPosX() - nPosX) <= CELLS_PER_VIEW
			&& abs(pTarget->GetPosY() - nPosY) <= CELLS_PER_VIEW)
		{
			if (pTarget->QueryRole(IPP_OF(pRole)))
			{
				if (pRole->GetID() != this->GetID()
					&& (bIsCallPet || pUser || pRole->IsObjType(OBJ_USER|OBJ_EUDEMON)))
				{
					setNewRole.push_back(pRole);
				}
			}
			else if (pUser)
			{
				setNewMapItem.push_back(pTarget);
			}
		}
	}

	{
		BROADCAST_SET::iterator it = m_setBCRole.begin();
		for (; it!=m_setBCRole.end(); )
		{
			OBJID id = *it;
			bool  bMatch = false;
			ROLE_SET::iterator iter = setNewRole.begin();
			for (; iter!=setNewRole.end(); iter++)
			{
				IRole* pRole = *iter;
				if (pRole && pRole->GetID() == id)
				{
					bMatch = true;
					setNewRole.erase(iter);
					break;
				}
			}
			BROADCAST_SET::iterator itErase = it;
			++it;
			if (!bMatch)
			{
				m_setBCRole.erase(itErase);

				RemoveFromBCRoleSet(id);

				IRole* pRole = RoleManager()->QueryRole(id);
				if (pRole)
					pRole->RemoveFromBCRoleSet(this->GetID());
			}
		}
		for (it=m_setBCMapItem.begin(); it!=m_setBCMapItem.end(); )
		{
			OBJID id = *it;
			bool bMatch = false;
			THING_SET::iterator iter = setNewMapItem.begin();
			for (; iter!=setNewMapItem.end(); iter++)
			{
				if (*iter && (*iter)->GetID() == id)
				{
					bMatch = true;
					setNewMapItem.erase(iter);
					break;
				}
			}
			BROADCAST_SET::iterator itErase = it;
			++it;
			if (!bMatch)
			{
				m_setBCMapItem.erase(itErase);

				RemoveFromBCMapItemSet(id);
			}
		}
	}

	if (!setNewRole.empty())
	{
		ROLE_SET::iterator it=setNewRole.begin();
		for (; it!=setNewRole.end(); it++)
		{
			IRole* pRole = *it;
			if (pRole)
			{
				bool bSendSelf = (pUser || (!bIsCallPet && pRole->IsObjType(OBJ_USER|OBJ_EUDEMON)));
				AddToBCRoleSet(pRole, bSendSelf);

				bool bSendTarget = (!pRole->IsObjType(OBJ_EUDEMON)
										&& (pUser || bIsCallPet || pRole->IsObjType(OBJ_USER)));
				pRole->AddToBCRoleSet(this, bSendTarget);
			}
		}
	}
	if (!setNewMapItem.empty())
	{
		THING_SET::iterator it=setNewMapItem.begin();
		for (; it!=setNewMapItem.end(); it++)
		{
			AddToBCMapItemSet(*it);
		}
	}

	return true;
}

void CRole::ClrBroadcastSet()
{
	std::vector<OBJID>	setRole(m_setBCRole.begin(), m_setBCRole.end());
	for (UINT i = 0; i < setRole.size(); i++)
	{
		OBJID id = setRole[i];
		if (id != ID_NONE)
		{
			RemoveFromBCRoleSet(id);
			IRole* pRole = RoleManager()->QueryRole(id);
			if (pRole)
				pRole->RemoveFromBCRoleSet(this->GetID());
		}
	}
	m_setBCRole.clear();

	m_setBCMapItem.clear();
}

void CRole::AddToBCRoleSet(IRole* pRole, bool bSendMsg)
{
	OBJID idRole = pRole->GetID();
	BROADCAST_SET::iterator it=m_setBCRole.begin();
	for (; it!=m_setBCRole.end(); it++)
	{
		if (idRole == *it)
			return;
	}
	m_setBCRole.push_back(idRole);
	if (bSendMsg)
	{
		pRole->QueryMapThing()->SendShow((IRole*)this);
	}
}

void CRole::RemoveFromBCRoleSet(OBJID idRole)
{
	CUser* pUser = NULL;
	if (QueryObj(OBJ_USER, IPP_OF(pUser)))
	{
		CMsgAction msg;
		if (msg.Create(idRole, 0, 0, 0, actionDisappear, 0))
			SendMsg(&msg);
	}

	BROADCAST_SET::iterator it=m_setBCRole.begin();
	for (; it!=m_setBCRole.end(); it++)
	{
		if (idRole == *it)
		{
			m_setBCRole.erase(it);
			break;
		}
	}
}

void CRole::AddToBCMapItemSet(IMapThing* pThing)
{
	CHECK(pThing);
	OBJID idMapItem = pThing->GetID();
	if (std::find(m_setBCMapItem.begin(), m_setBCMapItem.end(), idMapItem) != m_setBCMapItem.end())
		return;
	m_setBCMapItem.push_back(idMapItem);
	pThing->SendShow(this);
}

void CRole::RemoveFromBCMapItemSet(OBJID idMapItem)
{
	CUser* pUser = NULL;
	if (QueryObj(OBJ_USER, IPP_OF(pUser)))
	{
		CMsgAction msg;
		if (msg.Create(idMapItem, 0, 0, 0, actionDisappear, 1))
			SendMsg(&msg);
	}

	BROADCAST_SET::iterator it=m_setBCMapItem.begin();
	for (; it!=m_setBCMapItem.end(); it++)
	{
		if (idMapItem == *it)
		{
			m_setBCMapItem.erase(it);
			break;
		}
	}
}

void CRole::BroadcastRoomMsg(CNetMsg* pMsg, bool bSendSelf)
{
	CHECK(pMsg);
	CGameMap* pMap = GetMap();
	CHECK (pMap);

	pMap->BroadcastBlockMsg(QueryMapThing(), pMsg, bSendSelf);
}

void CRole::BeKill(IRole* pTarget)
{
	IF_NOT(pTarget)
		return;

	ClrOwnTrap(0);
}

int CRole::MagicTypeAction(OBJID idMagicType, DWORD dw1, DWORD dw2, DWORD dw3)
{
	CHECKF(idMagicType != ID_NONE);

	if(!QueryMagic())
		return 0;

	return QueryMagic()->LearnMagic(idMagicType, dw1, (BYTE)dw2 != 0, (BYTE)dw3 != 0);
}

bool CRole::MagicQueryAction(DWORD dw0, DWORD dw1, DWORD dw2)
{
	if(QueryMagic())
		return QueryMagic()->UnlearnMagic(dw0, (BYTE)dw1 != 0, (BYTE)dw2 != 0);

	return false;
}

int CRole::SkillTypeAction(OBJID idSkillType, DWORD dw1, DWORD dw2, DWORD dw3)
{
	CHECKF(idSkillType != ID_NONE);

	CSkill* pSkill = QuerySkill();
	if(!pSkill)
		return 0;

	return pSkill->AwardSkill(idSkillType, dw1, (BYTE)dw2 != 0, (BYTE)dw3 != 0);
}

bool CRole::SkillQueryAction(DWORD dw0, DWORD dw1, DWORD dw2)
{
	CSkill* pSkill = QuerySkill();
	if(!pSkill)
		return false;

	return pSkill->DropSkill(dw0, (BYTE)dw1 != 0, (BYTE)dw2 != 0);
}

void CRole::AddOwnTrap(int nType, OBJID idTrap)
{
	CHECK(nType >= 0 && nType < OWN_SET_MAX);

	m_setOwnTrap[nType].push_back(idTrap);
}

void CRole::ClrOwnTrap(int nType)
{
	CHECK(nType >= 0 && nType < OWN_SET_MAX);

	if(m_setOwnTrap[nType].empty())
		return;

	if(nType == 0)
	{
		for(UINT i = 0; i < m_setOwnTrap[nType].size(); i++)
		{
			IRole* pRole = RoleManager()->QueryRole(m_setOwnTrap[nType][i]);
			CMapTrap* pTrap = NULL;
			if(pRole->QueryObj(OBJ_TRAP, IPP_OF(pTrap)))
			{
				ASSERT(TRAPSORT_DOMAIN == pTrap->GetSort());
				if(pTrap->IsAlive())
					pTrap->DelTrap();
			}
		}
		m_setOwnTrap[nType].clear();
	}
}

DWORD* CRole::GetEffect(DWORD* pEffect)
{
	if(pEffect)
		memcpy(pEffect, m_dwEffect, sizeof(m_dwEffect));
	return m_dwEffect;
}

void CRole::SetEffect(int nEffect)
{
	CHECK(nEffect >= 0 && nEffect <= 128);
	if(nEffect == 0)
		return;
	m_dwEffect[(nEffect-1)/32] |= (1 << ((nEffect-1)%32));
}

void CRole::ClrEffect(int nEffect)
{
	CHECK(nEffect >= 0 && nEffect <= 128);
	if(nEffect == 0)
		return;
	m_dwEffect[(nEffect-1)/32] &= ~(1 << ((nEffect-1)%32));
}

bool CRole::TestEffect(int nEffect)
{
	CHECKF(nEffect >= 0 && nEffect < 128);
	if(nEffect == 0)
		return true;
	return (m_dwEffect[(nEffect-1)/32] & (1 << ((nEffect-1)%32))) != 0;
}

bool CRole::IsEffectEqual(const DWORD* pEffect)
{
	return memcmp(pEffect, m_dwEffect, sizeof(m_dwEffect)) == 0;
}

void CRole::ClearEffect()
{
	m_dwEffect[0] = 0;
	m_dwEffect[1] = 0;
	m_dwEffect[2] = 0;
	m_dwEffect[3] = 0;
}

void CRole::KeepEffect(const int* pEffects, int nCount)
{
	DWORD dwMask[4] = { 0, 0, 0, 0 };
	for(int i = 0; i < nCount; i++)
	{
		int nEffect = pEffects[i];
		CHECK(nEffect >= 0 && nEffect <= 128);
		if(nEffect)
			dwMask[(nEffect-1)/32] |= (1 << ((nEffect-1)%32));
	}

	for(int j = 0; j < 4; j++)
		m_dwEffect[j] &= dwMask[j];
}
