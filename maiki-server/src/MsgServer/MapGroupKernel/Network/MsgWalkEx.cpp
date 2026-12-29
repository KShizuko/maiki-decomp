#include "AllMsg.h"
#include "mapgroup.h"
#include "User.h"
#include "AINpc.h"
#include "transformation.h"
#include "Eudemon.h"
#include "Magic.h"
#include "MagicData.h"
#include "GameMap.h"
#include "RoleManager.h"

CMsgWalkEx::CMsgWalkEx()
{
	Init();
	m_pInfo	=(MSG_Info *)m_bufMsg;
}

CMsgWalkEx::~CMsgWalkEx()
{

}

BOOL CMsgWalkEx::Create(OBJID idPlayer, int nDir, int nMode, int x, int y)
{
	if (idPlayer == ID_NONE)
		return false;

	this->Init();

	m_unMsgSize	=sizeof(MSG_Info);
	m_unMsgType	=_MSG_WALKEX;

	m_pInfo->idUser		=idPlayer;
	m_pInfo->ucDir		=nDir;
	m_pInfo->ucMode		=nMode;
	m_pInfo->usPosX		=x;
	m_pInfo->usPosY		=y;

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
	::LogMsg("Process CMsgWalk, idUser:%u, data:%u",
					m_pInfo->idUser,
					m_pInfo->dwData);
#endif

	IRole* pRole	= RoleManager()->QueryRole(this, m_pInfo->idUser);
	if(!pRole)
	{
		return ;
	}

	DEBUG_TRY
	int nDir = m_pInfo->ucDir%8;
	int nNewX = pRole->GetPosX()+_DELTA_X[nDir];
	int nNewY = pRole->GetPosY()+_DELTA_Y[nDir];

	CUser* pUser = NULL;
	if(pRole->QueryObj(OBJ_USER, IPP_OF(pUser)))
	{
		if(!pRole->IsAlive() && !pUser->IsGhost())
		{
			pRole->SendSysMsg(STR_DIE);
			return ;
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
#ifdef ZLONG_DEBUG
			pUser->SendSysMsg("Debug: cannot move.");
#endif
			return;
		}
		if (pUser->QueryMagic() && pUser->QueryMagic()->IsInLaunch())
		{
			pUser->KickBack();
#ifdef	ZLONG_DEBUG
			pUser->SendSysMsg("Debug: casting magic, kicked back.");
#endif
			return;
		}
		if (pUser->QueryMagic() && pUser->QueryMagic()->IsIntone())
		{
			pUser->QueryMagic()->AbortMagic();
		}
		if(pUser->IsAlive() && !pUser->GetMap()->IsMoveEnable(nNewX, nNewY))
		{
			pUser->KickBack();
#ifdef	LOCAL_DEBUG
			pUser->SendSysMsg("Blocked: (%d,%d)", nNewX, nNewY);
#endif
			return;
		}
		if (m_pInfo->ucMode >= MOVEMODE_RUN_DIR0 && m_pInfo->ucMode <= MOVEMODE_RUN_DIR7)
		{
			nNewX += _DELTA_X[m_pInfo->ucMode - MOVEMODE_RUN_DIR0];
			nNewY += _DELTA_Y[m_pInfo->ucMode - MOVEMODE_RUN_DIR0];

			if(pUser->IsAlive() && !pUser->GetMap()->IsMoveEnable(nNewX, nNewY))
			{
				pUser->KickBack();
#ifdef	LOCAL_DEBUG
				pUser->SendSysMsg("Blocked: (%d,%d)", nNewX, nNewY);
#endif
				return;
			}
		}
	}
	else
	{
		if(!pRole->IsObjType(OBJ_EUDEMON) && !pRole->IsAlive())
			return ;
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
#ifdef LOCAL_DEBUG
				::LogSave("Kick back monster from (%d, %d) [ID=%u].", nNewX, nNewY, pMonster->GetID());
#endif
				return;
			}
			if (m_pInfo->ucMode >= MOVEMODE_RUN_DIR0 && m_pInfo->ucMode <= MOVEMODE_RUN_DIR7)
			{
				nNewX += _DELTA_X[m_pInfo->ucMode - MOVEMODE_RUN_DIR0];
				nNewY += _DELTA_Y[m_pInfo->ucMode - MOVEMODE_RUN_DIR0];

				if (!pRole->GetMap()->IsMoveEnable(nNewX, nNewY))
				{
					pMonster->KickBack();
#ifdef LOCAL_DEBUG
					::LogSave("Kick back monster from (%d, %d) [ID=%u].", nNewX, nNewY, pMonster->GetID());
#endif
					return;
				}
			}
		}
	}

	DEBUG_TRY
	if(m_pInfo->ucMode != MOVEMODE_SHIFT)
		pRole->ProcessOnMove(m_pInfo->ucMode);
	DEBUG_CATCH("ProcessOnMove")

	DEBUG_TRY
	{
		CMsgWalkEx msg;
		IF_OK(msg.Create(m_pInfo->idUser, m_pInfo->ucDir, m_pInfo->ucMode, nNewX, nNewY))
		{
			pRole->BroadcastRoomMsg(&msg, INCLUDE_SELF);
		}
	}
	int nOldX = pRole->GetPosX();
	int nOldY = pRole->GetPosY();
	bool bRunMode = (m_pInfo->ucMode >= MOVEMODE_RUN_DIR0 && m_pInfo->ucMode <= MOVEMODE_RUN_DIR7);
	pRole->MoveToward(nDir, !bRunMode);
	if (bRunMode)
		pRole->MoveToward(m_pInfo->ucMode - MOVEMODE_RUN_DIR0);

	if(!pUser)
		return ;
	if(!pUser->IsProfession(3) || !pUser->QueryStatus(184))
		return ;
	int nNewPosX = pUser->GetPosX();
	int nNewPosY = pUser->GetPosY();
	CGameMap* pMap = pUser->GetMap();
	if(!pMap)
		return ;
	if(!pMap->IsInRegionType(0x80, nOldX, nOldY) || pMap->IsInRegionType(0x80, nNewPosX, nNewPosY))
		return ;
	CMagic* pMagic = pUser->QueryMagic();
	if(!pMagic)
		return ;
	IMagicData* pData = pMagic->FindMagic(2011);
	if(!pData)
		return ;
	int nSecs = pData->GetInt(MAGICDATA_STEP);
	int nDelay = pData->GetInt(MAGICDATA_DELAY) / 1000;
	pUser->AttachStatus(184, 0, nSecs, 0, 0, 0, 1);
	pUser->StartEvocatorDelay(nDelay);
	DEBUG_CATCH("MoveToward")

#ifdef	PALED_DEBUG_X
	MSGBUF	szMsg;
	if(IsNpcID(pRole->GetID()))
		sprintf(szMsg, "%s%06dWALK: (%d,%d)", pRole->GetName(), pRole->GetID(), pRole->GetPosX(), pRole->GetPosY());
	else
		sprintf(szMsg, "%sWALK: (%d,%d)", pRole->GetName(), pRole->GetPosX(), pRole->GetPosY());
	DebugSave(szMsg);
#endif
	DEBUG_CATCH("CMsgWalk::Process")
}
