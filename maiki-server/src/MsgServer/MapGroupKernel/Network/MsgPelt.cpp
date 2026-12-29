#include "AllMsg.h"
#include "mapgroup.h"
#include "MsgPelt.h"
#include "User.h"
#include "AINpc.h"
#include "Eudemon.h"
#include "Magic.h"
#include "GameMap.h"
#include "transformation.h"
#include "RoleManager.h"

CMsgPelt::CMsgPelt()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgPelt::~CMsgPelt()
{

}

BOOL CMsgPelt::Create(char* pbufMsg, DWORD dwMsgSize)
{
	if (!CNetMsg::Create(pbufMsg, dwMsgSize))
		return false;

	if(_MSG_PELT != this->GetType())
		return false;

	return true;
}

void CMsgPelt::Process(void *pInfo)
{
	IRole* pRole	= RoleManager()->QueryRole(this, m_pInfo->idRole);
	if(!pRole)
		return ;

	DEBUG_TRY
	int nCount = m_pInfo->usCount;
	if(nCount == 0)
		return ;
	if(nCount > GetSize() - 0x10)
		return ;

	int nNewX = pRole->GetPosX();
	int nNewY = pRole->GetPosY();
	for(int i = 0; i < nCount; i++)
	{
		int nDir = m_pInfo->setDir[i] % 8;
		nNewX += _DELTA_X[nDir];
		nNewY += _DELTA_Y[nDir];
	}

	bool	bUser = false;
	CUser* pUser = NULL;
	if(pRole->QueryObj(OBJ_USER, IPP_OF(pUser)))
	{
		bUser = true;
		if(!pRole->IsAlive() && !pUser->IsGhost())
		{
			pRole->SendSysMsg(STR_DIE);
			return ;
		}
		if(!pUser->IsEnergyEnough(nCount))
		{
			pUser->SendSysMsg("Insufficient stamina. Please rest before using Dash");
			pUser->KickBack();
			return;
		}
		if(pUser->GetPosX() != m_pInfo->usPosX || pUser->GetPosY() != m_pInfo->usPosY)
			pUser->KickBack();
		if (pUser->QueryTransformation() && !pUser->QueryTransformation()->IsMoveEnable())
		{
			pUser->SendSysMsg(STR_YOUR_CANNOT_WALK);
			pUser->KickBack();
			return;
		}
		if (pUser->QueryStatus(STATUS_LOCK) || pUser->QueryStatus(STATUS_FREEZE)
			|| pRole->QueryStatus(STATUS_FAINT) || pRole->QueryStatus(125) || pRole->QueryStatus(132))
		{
			pUser->KickBack();
			return;
		}
		if (pUser->QueryMagic() && pUser->QueryMagic()->IsInLaunch())
		{
			pUser->KickBack();
			return;
		}
		if (pUser->QueryMagic() && pUser->QueryMagic()->IsIntone())
		{
			pUser->QueryMagic()->AbortMagic();
		}
		if(!pUser->GetMap()->IsMoveEnable(nNewX, nNewY))
		{
			pUser->KickBack();
			return;
		}
	}
	else
	{
		CEudemon* pEudemon = NULL;
		if (pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)) && !pEudemon->IsPart12())
			return ;
		CMonster* pMonster = NULL;
		if (pRole->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
		{
			if (!pRole->GetMap())
				return ;
			if (!pRole->GetMap()->IsMoveEnable(nNewX, nNewY))
			{
				pMonster->KickBack();
				return;
			}
		}
	}

	DEBUG_TRY
	if(m_pInfo->ucMode != MOVEMODE_SHIFT)
		pRole->ProcessOnMove(m_pInfo->ucMode);
	DEBUG_CATCH("Pelt ProcessOnMove")

	m_pInfo->usEndX	= nNewX;
	m_pInfo->usEndY	= nNewY;

	DEBUG_TRY
	pRole->BroadcastRoomMsg(this, INCLUDE_SELF);
	for(int i = 0; i < nCount; i++)
		pRole->MoveToward(m_pInfo->setDir[i] % 8, i == nCount - 1);
	if(bUser && pUser)
		pUser->SpendEnergyTimes(nCount);
	DEBUG_CATCH("Pelt MoveToward")

	DEBUG_CATCH("CMsgPelt::Process")
}
