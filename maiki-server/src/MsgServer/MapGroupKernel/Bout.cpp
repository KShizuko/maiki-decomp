#include "windows.h"
#include "Bout.h"
#include "BoutThing.h"
#include "MapGroup.h"
#include "User.h"
#include "UserManager.h"
#include "Eudemon.h"
#include "GameMap.h"
#include "AllMsg.h"
#include "MsgBout.h"
#include "MsgEudemonAttrib.h"

const char	STR_BOUT_TARGET_FAR[]		= "The target is too far away. Unable to duel.";
const char	STR_BOUT_TARGET_CRIME[]		= "The target is the wanted criminal. Unable to duel.";
const char	STR_BOUT_TARGET_BOUTING[]	= "The target is dueling. Unable to duel with you.";
const char	STR_BOUT_TARGET_DEAD[]		= "The target is dead. Unable to duel.";
const char	STR_BOUT_WIN[]				= "%s showed superior skill in the duel and defeated %s.";
const char	STR_BOUT_LEAVE_AREA[]		= "%s left the dueling area and lost the chance to win. %s is the winner.";

MYHEAP_IMPLEMENTATION(CBout,s_heap)
CBout::CBout()
{
}

CBout::~CBout()
{
	ClearBout();
	ClearUserState();
}

bool CBout::Create(PROCESS_ID idProcess)
{
	m_idProcess	= idProcess;
	return true;
}

bool CBout::CanBout(CUser* pUser1, CUser* pUser2)
{
	if(!pUser1 || !pUser2)
		return false;
	if(!pUser1->IsAlive())
		{ pUser2->SendSysMsg(STR_BOUT_TARGET_DEAD); return false; }
	if(!pUser2->IsAlive())
		{ pUser1->SendSysMsg(STR_BOUT_TARGET_DEAD); return false; }
	if(pUser1->GetMap()->GetType() & BOUT_DISABLE_MASK)
		return false;
	if(pUser1->GetMap()->IsInRegionType(BOUT_DISABLE_MASK, pUser1->GetPosX(), pUser1->GetPosY())
			|| pUser2->GetMap()->IsInRegionType(BOUT_DISABLE_MASK, pUser2->GetPosX(), pUser2->GetPosY()))
		return false;
	if(pUser1->QueryStatus(STATUS_BOUT))
		{ pUser2->SendSysMsg(STR_BOUT_TARGET_BOUTING); return false; }
	if(pUser2->QueryStatus(STATUS_BOUT))
		{ pUser1->SendSysMsg(STR_BOUT_TARGET_BOUTING); return false; }
	if(pUser1->QueryStatus(STATUS_CRIME))
		{ pUser2->SendSysMsg(STR_BOUT_TARGET_CRIME); return false; }
	if(pUser2->QueryStatus(STATUS_CRIME))
		{ pUser1->SendSysMsg(STR_BOUT_TARGET_CRIME); return false; }
	if(pUser1->GetMapID() == pUser2->GetMapID()
			&& abs(pUser2->GetPosX() - pUser1->GetPosX()) < BOUT_MAX_DISTANCE && abs(pUser2->GetPosY() - pUser1->GetPosY()) < BOUT_MAX_DISTANCE)
		return true;
	pUser1->SendSysMsg(STR_BOUT_TARGET_FAR);
	pUser2->SendSysMsg(STR_BOUT_TARGET_FAR);
	return false;
}

bool CBout::Invite(OBJID idInviter, OBJID idBeInviter)
{
	if(idInviter == ID_NONE || idBeInviter == ID_NONE)
		return false;
	CUser* pInviter		= UserManager()->GetUser(idInviter);
	CUser* pBeInviter	= UserManager()->GetUser(idBeInviter);
	if(!pInviter || !pBeInviter)
		return false;
	if(!CanBout(pInviter, pBeInviter))
		return false;
	CMsgBout msg;
	IF_OK(msg.Create(idInviter, idBeInviter, BOUT_MSG_INVITE))
		pBeInviter->SendMsg(&msg);
	return true;
}

bool CBout::Accept(OBJID idInviter, OBJID idBeInviter)
{
	if(idInviter == ID_NONE || idBeInviter == ID_NONE)
		return false;
	CUser* pInviter		= UserManager()->GetUser(idInviter);
	CUser* pBeInviter	= UserManager()->GetUser(idBeInviter);
	if(!pInviter || !pBeInviter)
		return false;
	CMsgBout msg;
	IF_OK(msg.Create(idInviter, idBeInviter, BOUT_MSG_ACCEPT))
		pInviter->SendMsg(&msg);
	if(!CanBout(pInviter, pBeInviter))
		return false;
	CGameMap* pMap = pInviter->GetMap();
	if(!pMap)
		return false;
	int nInviterX = pInviter->GetPosX();	int nInviterY = pInviter->GetPosY();	int nBeInviterX = pBeInviter->GetPosX();	int nBeInviterY = pBeInviter->GetPosY();
	POINT ptCentre = { 0, 0 };
	if(!FindCentre(pMap, nInviterX, nInviterY, nBeInviterX, nBeInviterY, &ptCentre))
		return false;
	POINT pos00, pos10, pos01, pos11;
	GetCorners(pMap->GetWidth(), pMap->GetHeight(), ptCentre.x, ptCentre.y, &pos00, &pos10, &pos01, &pos11);
	if(!IsInArea(pInviter->GetPosX(), pInviter->GetPosY(), pos00.x, pos00.y, pos11.x, pos11.y)
			|| !IsInArea(pBeInviter->GetPosX(), pBeInviter->GetPosY(), pos00.x, pos00.y, pos11.x, pos11.y))
	{
		pInviter->SendSysMsg(STR_BOUT_TARGET_FAR);
		pBeInviter->SendSysMsg(STR_BOUT_TARGET_FAR);
		return false;
	}
	CBoutThing* pBoutThing00 = new CBoutThing;	CBoutThing* pBoutThing10 = new CBoutThing;
	CBoutThing* pBoutThing01 = new CBoutThing;	CBoutThing* pBoutThing11 = new CBoutThing;
	if(!pBoutThing00 || !pBoutThing10 || !pBoutThing01 || !pBoutThing11)
		return false;
	IF_NOT(pBoutThing00->Create(m_idProcess, pMap, pos00.x, pos00.y, pos11.x, pos11.y))
		return false;
	IF_NOT(pBoutThing10->Create(m_idProcess, pMap, pos10.x, pos10.y, pos01.x, pos01.y))
		return false;
	IF_NOT(pBoutThing01->Create(m_idProcess, pMap, pos01.x, pos01.y, pos10.x, pos10.y))
		return false;
	IF_NOT(pBoutThing11->Create(m_idProcess, pMap, pos11.x, pos11.y, pos00.x, pos00.y))
		return false;

	BOUT_INFO info;
	info.idBeInviter	= idBeInviter;
	info.idMap			= pMap->GetID();
	info.pBoutThing00	= pBoutThing00;
	info.pBoutThing10	= pBoutThing10;
	info.pBoutThing01	= pBoutThing01;
	info.pBoutThing11	= pBoutThing11;
	AddBout(idInviter, info);

	SaveUserState(pInviter);
	SaveUserState(pBeInviter);
	pInviter->SetBoutInfo(pMap->GetID(), pos00.x, pos00.y, pos11.x, pos11.y, idBeInviter, true);
	pBeInviter->SetBoutInfo(pMap->GetID(), pos00.x, pos00.y, pos11.x, pos11.y, idInviter, false);

	CMsgBout msgStart1;
	IF_OK(msgStart1.Create(idInviter, idBeInviter, BOUT_MSG_START, pos00.x, pos00.y, pos11.x, pos11.y))
		pInviter->SendMsg(&msgStart1);

	CMsgBout msgStart2;
	IF_OK(msgStart2.Create(idBeInviter, idInviter, BOUT_MSG_START, pos00.x, pos00.y, pos11.x, pos11.y))
		pBeInviter->SendMsg(&msgStart2);

	pInviter->AttachStatus(STATUS_BOUT, 0, BOUT_STATUS_SECS, 0, 0, 0, 0);
	pBeInviter->AttachStatus(STATUS_BOUT, 0, BOUT_STATUS_SECS, 0, 0, 0, 0);
	int nInviterPkMode		= pInviter->GetPkMode();
	int nBeInviterPkMode	= pBeInviter->GetPkMode();
	if(nInviterPkMode)
		SetPkMode(pInviter, 0);
	if(nBeInviterPkMode)
		SetPkMode(pBeInviter, 0);
	PlaceEudemons(pInviter, NULL);
	PlaceEudemons(pBeInviter, NULL);
	return true;
}

bool CBout::SetPkMode(CUser* pUser, int nMode)
{
	CHECKF(pUser);
	pUser->SetPkMode(nMode);
	return true;
}

bool CBout::Refuse(OBJID idInviter, OBJID idBeInviter)
{
	if(idInviter == ID_NONE)
		return false;
	CUser* pInviter		= UserManager()->GetUser(idInviter);
	if(!pInviter)
		return false;
	CMsgBout msg;
	IF_OK(msg.Create(idInviter, idBeInviter, BOUT_MSG_REFUSE))
		pInviter->SendMsg(&msg);
	return true;
}
bool CBout::Finish(OBJID idFail, OBJID idWin, bool bFailIsInviter, bool bRestoreFail, int nType)
{
	if(idFail == ID_NONE || idWin == ID_NONE)
		return false;
	CUser* pUserFail	= UserManager()->GetUser(idFail);
	CUser* pUserWin		= UserManager()->GetUser(idWin);
	CHECKF(pUserFail && pUserWin);

	if(!pUserWin->QueryStatus(STATUS_BOUT) || !pUserFail->QueryStatus(STATUS_BOUT))
		return false;
	pUserWin->ClearBoutInfo();
	pUserFail->ClearBoutInfo();
	if(pUserFail->QueryStatus(STATUS_BOUT))
		pUserFail->DetachStatus(STATUS_BOUT);
	if(pUserWin->QueryStatus(STATUS_BOUT))
		pUserWin->DetachStatus(STATUS_BOUT);
	DelBout(bFailIsInviter ? idFail : idWin);
	pUserWin->AttachStatus(STATUS_PK_PROTECT, 0, 1, 0, 0, 0, 0);
	pUserFail->AttachStatus(STATUS_PK_PROTECT, 0, 1, 0, 0, 0, 0);

	char szMsg[1024];
	if(nType == 4)
	{
		::wsprintf(szMsg, STR_BOUT_LEAVE_AREA, pUserFail->GetName(), pUserWin->GetName());
		pUserWin->BroadcastRoomMsg(szMsg, true);
	}
	if(nType != 2)
	{
		::wsprintf(szMsg, STR_BOUT_WIN, pUserWin->GetName(), pUserFail->GetName());
		pUserWin->BroadcastRoomMsg(szMsg, true);
	}
	if(nType == 2)
	{
		CMsgBout msgHalt1;
		if(msgHalt1.Create(pUserWin->GetID(), pUserFail->GetID(), BOUT_MSG_HALT))
			pUserWin->SendMsg(&msgHalt1);
		CMsgBout msgHalt2;
		if(msgHalt2.Create(pUserFail->GetID(), pUserWin->GetID(), BOUT_MSG_HALT))
			pUserFail->SendMsg(&msgHalt2);
	}
	else
	{
		CMsgBout msgResult1;
		if(msgResult1.Create(pUserWin->GetID(), pUserFail->GetID(), BOUT_MSG_RESULT))
			pUserWin->BroadcastRoomMsg(&msgResult1, true);
		CMsgBout msgResult2;
		if(msgResult2.Create(pUserWin->GetID(), pUserFail->GetID(), BOUT_MSG_RESULT))
			pUserFail->BroadcastRoomMsg(&msgResult2, true);
	}
	if(!bRestoreFail)
		DelUserState(idFail);
	RestoreUserState(pUserFail, nType);
	RestoreUserState(pUserWin, nType);
	return true;
}

bool CBout::OnEudemonDie(CUser* pUser, CEudemon* pEudemon, bool bFlag)
{
	CHECKF(pEudemon && pUser);

	if(!bFlag)
	{
		pEudemon->ClrAttackTarget();
		DelEudemonState(pUser->GetID(), pEudemon->GetID());
	}
	pUser->CallBackEudemon(pEudemon->GetItemID(), 1);
	SetEudemonFlag(pUser->GetID(), pEudemon->GetID(), true);
	CMsgBout msg;
	if(msg.Create(pEudemon->GetID(), 1, BOUT_MSG_EUDEMON))
		pUser->SendMsg(&msg);
	return true;
}

bool CBout::OnEudemonCallOut(CEudemon* pEudemon)
{
	CHECKF(pEudemon);
	CUser* pUser = pEudemon->QueryOwnerUser();
	CHECKF(pUser);
	if(pEudemon->IsAlive())
	{
		EUD_STATE state;
		state.idMaster	= pEudemon->GetMasterID();
		state.bOut		= false;
		state.nLife		= pEudemon->GetLife();
		AddEudemonState(pUser->GetID(), pEudemon->GetID(), state);
	}
	PlaceEudemons(pUser, pEudemon);
	return true;
}

bool CBout::OnEudemonReborn(CEudemon* pEudemon)
{
	CHECKF(pEudemon);
	CUser* pUser = pEudemon->QueryOwnerUser();
	CHECKF(pUser);
	if(pEudemon->IsPart12() && pEudemon->IsAlive())
	{
		EUD_STATE state;
		state.idMaster	= pEudemon->GetMasterID();	state.bOut = false;	state.nLife = pEudemon->GetLife();
		AddEudemonState(pUser->GetID(), pEudemon->GetID(), state);
		return true;
	}
	return false;
}

bool CBout::SaveUserState(CUser* pUser)
{
	CHECKF(pUser);

	pUser->ClrAttackTarget();
	USER_BOUT_STATE state;
	state.nLife		= pUser->GetLife();
	state.nMana		= pUser->GetMana();
	state.nEnergy	= pUser->GetInfoWord14A();
	state.nPkMode	= pUser->GetPkMode();
	int nAmount = pUser->GetEudemonAmount();
	for(int i = 0; i < nAmount; i++)
	{
		CEudemon* pEudemon = pUser->GetEudemonByIndex(i);
		if(pEudemon && pEudemon->IsAlive() && (pEudemon->IsShowAsOwner() || pEudemon->IsPart12()))
		{
			pEudemon->ClrAttackTarget();
			EUD_STATE stateEud;
			stateEud.idMaster	= pUser->GetID();
			stateEud.bOut		= false;
			stateEud.nLife		= pEudemon->GetLife();
			state.setEudemon.insert(EUD_STATE_SET::value_type(pEudemon->GetID(), stateEud));
		}
	}
	AddUserState(pUser->GetID(), state);
	return true;
}

bool CBout::PlaceEudemons(CUser* pOwner, CEudemon* pEudemon)
{
	CHECKF(pOwner);

	OBJID idMap = ID_NONE;
	POINT pos00 = { 0, 0 };
	POINT pos11 = { 0, 0 };
	pOwner->GetBoutArea(idMap, pos00, pos11);
	POINT pos;
	if(pEudemon)
	{
		if(!FindPosInArea(pOwner->GetMap(), pOwner->GetPosX(), pOwner->GetPosY(), pos00.x, pos00.y, pos11.x, pos11.y, &pos))
			return false;
		pEudemon->TransPos(pos.x, pos.y);
		return true;
	}

	int nAmount = pOwner->GetEudemonAmount();
	for(int i = 0; i < nAmount; i++)
	{
		CEudemon* pEud = pOwner->GetEudemonByIndex(i);
		if(pEud && pEud->IsPart12() && !IsInArea(pEud->GetPosX(), pEud->GetPosY(), pos00.x, pos00.y, pos11.x, pos11.y))
		{
			if(FindPosInArea(pOwner->GetMap(), pOwner->GetPosX(), pOwner->GetPosY(), pos00.x, pos00.y, pos11.x, pos11.y, &pos))
				pEud->TransPos(pos.x, pos.y);
		}
	}
	return true;
}

bool CBout::FindPosInArea(CGameMap* pMap, int x, int y, int x0, int y0, int x1, int y1, POINT* pPos)
{
	CHECKF(pMap);

	int nMinX = __min(x0, x1);	int nMinY = __min(y0, y1);
	int nMaxX = __max(x0, x1);	int nMaxY = __max(y0, y1);
#define	BOUT_TRY_POS	if(pPos->x > nMinX && pPos->x < nMaxX && pPos->y > nMinY && pPos->y < nMaxY && pMap->IsStandEnable(pPos->x, pPos->y)) return true;
	pPos->x = x;
	pPos->y = y;
	for(int d = 1; d <= 100; d++)
	{
		BOUT_TRY_POS
		pPos->x += d;					BOUT_TRY_POS
		pPos->x += d;	pPos->y += d;	BOUT_TRY_POS
		pPos->y -= d;					BOUT_TRY_POS
		pPos->x -= d;	pPos->y -= d;	BOUT_TRY_POS
		pPos->x -= d;					BOUT_TRY_POS
		pPos->x -= d;	pPos->y += d;	BOUT_TRY_POS
		pPos->y += d;					BOUT_TRY_POS
		pPos->x += d;	pPos->y += d;	BOUT_TRY_POS
	}
#undef	BOUT_TRY_POS
	return false;
}

bool CBout::IsInArea(int x, int y, int x0, int y0, int x1, int y1)
{
	if(x >= __min(x0, x1) && x <= __max(x0, x1) && y >= __min(y0, y1) && y <= __max(y0, y1))
		return true;
	return false;
}

bool CBout::RestoreUserState(CUser* pUser, int nType)
{
	CHECKF(pUser);

	USER_STATE_SET::iterator iter = m_setUserState.find(pUser->GetID());
	if(iter == m_setUserState.end())
		return false;
	CUserData* pData = pUser->QueryUserData();
	if(!pData)
		return false;
	int nLife = iter->second.nLife;	int nMana = iter->second.nMana;	int nEnergy = iter->second.nEnergy;	int nPkMode = iter->second.nPkMode;
	pData->SetLife(nLife, false);
	pData->SetMana(nMana, true);
	pUser->SetEnergy(nEnergy);

	CMsgUserAttrib msg;
	IF_NOT(msg.Create(pUser->GetID(), _USERATTRIB_NONE, 0))
		return false;
	if(!msg.Append(_USERATTRIB_LIFE, nLife) || !msg.Append(_USERATTRIB_MANA, nMana) || !msg.Append(_USERATTRIB_ENERGY, nEnergy))
		return false;
	pUser->SendMsg(&msg);

	SetPkMode(pUser, nType == 2 ? 3 : nPkMode);
	pUser->ClrAttackTarget();

	EUD_STATE_SET& setEudemon = iter->second.setEudemon;
	for(EUD_STATE_SET::iterator it = setEudemon.begin(); it != setEudemon.end(); it++)
	{
		CEudemon* pEudemon = pUser->QueryEudemonByID(it->first);
		if(pEudemon)
		{
			if(!pEudemon->IsAlive())
				pEudemon->Reborn(false);
			pEudemon->ClrAttackTarget();
			int nEudLife = it->second.nLife;
			pEudemon->SetInt(EUD_LIFE, nEudLife, true);
			CMsgEudemonAttrib msgEud;
			if(msgEud.Create(pEudemon->GetItemID(), EUDATTR_LIFE, nEudLife, EUDATTRI_QUERY_SELF))
				pUser->SendMsg(&msgEud);
		}
	}
	setEudemon.clear();
	m_setUserState.erase(iter);
	return true;
}

bool CBout::FindCentre(CGameMap* pMap, int x1, int y1, int x2, int y2, POINT* pPos)
{
	CHECKF(pMap);

	pPos->x = __min(x1, x2) + abs(x1 - x2);
	pPos->y = __min(y1, y2) + abs(y1 - y2);
	if(pMap->IsStandEnable(pPos->x, pPos->y))
		return true;

	for(int i = 0; i <= 100; i++)
	{
		pPos->x++;					if(pMap->IsStandEnable(pPos->x, pPos->y)) return true;
		pPos->x--;					if(pMap->IsStandEnable(pPos->x, pPos->y)) return true;
		pPos->y++;					if(pMap->IsStandEnable(pPos->x, pPos->y)) return true;
		pPos->y--;					if(pMap->IsStandEnable(pPos->x, pPos->y)) return true;
		pPos->x++;	pPos->y++;		if(pMap->IsStandEnable(pPos->x, pPos->y)) return true;
		pPos->x--;	pPos->y--;		if(pMap->IsStandEnable(pPos->x, pPos->y)) return true;
		pPos->x--;	pPos->y++;		if(pMap->IsStandEnable(pPos->x, pPos->y)) return true;
		pPos->x++;	pPos->y--;		if(pMap->IsStandEnable(pPos->x, pPos->y)) return true;
	}
	return false;
}

bool CBout::GetCorners(int nWidth, int nHeight, int x, int y, POINT* pPos00, POINT* pPos10, POINT* pPos01, POINT* pPos11)
{
	pPos00->x = x - BOUT_AREA_RADIUS;	if(pPos00->x < 0) pPos00->x = 0;
	pPos00->y = y - BOUT_AREA_RADIUS;	if(pPos00->y < 0) pPos00->y = 0;
	pPos10->x = x + BOUT_AREA_RADIUS;	if(pPos10->x > nWidth) pPos10->x = nWidth;
	pPos10->y = y - BOUT_AREA_RADIUS;	if(pPos10->y < 0) pPos10->y = 0;
	pPos01->x = x - BOUT_AREA_RADIUS;	if(pPos01->x < 0) pPos01->x = 0;
	pPos01->y = y + BOUT_AREA_RADIUS;	if(pPos01->y > nHeight) pPos01->y = nHeight;
	pPos11->x = x + BOUT_AREA_RADIUS;	if(pPos11->x > nWidth) pPos11->x = nWidth;
	pPos11->y = y + BOUT_AREA_RADIUS;	if(pPos11->y > nHeight) pPos11->y = nHeight;
	return true;
}

bool CBout::IsCallOutForbidden(CEudemon* pEudemon)
{
	CHECKF(pEudemon);
	CUser* pUser = pEudemon->QueryOwnerUser();
	CHECKF(pUser);

	USER_STATE_SET::iterator iter = m_setUserState.find(pUser->GetID());
	if(iter == m_setUserState.end())
		return false;
	EUD_STATE_SET::iterator it = iter->second.setEudemon.find(pEudemon->GetID());
	if(it == iter->second.setEudemon.end())
		return false;
	return it->second.bOut;
}

bool CBout::AddUserState(OBJID idUser, USER_BOUT_STATE state)
{
	if(idUser == ID_NONE)
		return false;
	if(m_setUserState.find(idUser) != m_setUserState.end())
		return true;
	m_setUserState.insert(USER_STATE_SET::value_type(idUser, state));
	return true;
}

bool CBout::DelUserState(OBJID idUser)
{
	if(idUser == ID_NONE)
		return false;
	USER_STATE_SET::iterator iter = m_setUserState.find(idUser);
	if(iter != m_setUserState.end())
	{
		iter->second.setEudemon.clear();
		m_setUserState.erase(iter);
	}
	return true;
}

bool CBout::ClearUserState()
{
	for(USER_STATE_SET::iterator iter = m_setUserState.begin(); iter != m_setUserState.end(); iter++)
		iter->second.setEudemon.clear();
	m_setUserState.clear();
	return true;
}

bool CBout::AddEudemonState(OBJID idUser, OBJID idEudemon, EUD_STATE state)
{
	if(idUser == ID_NONE || idEudemon == ID_NONE)
		return false;
	USER_STATE_SET::iterator iter = m_setUserState.find(idUser);
	if(iter == m_setUserState.end())
		return false;
	if(iter->second.setEudemon.find(idEudemon) != iter->second.setEudemon.end())
		return true;
	iter->second.setEudemon.insert(EUD_STATE_SET::value_type(idEudemon, state));
	return true;
}

bool CBout::DelEudemonState(OBJID idUser, OBJID idEudemon)
{
	if(idUser == ID_NONE || idEudemon == ID_NONE)
		return false;
	USER_STATE_SET::iterator iter = m_setUserState.find(idUser);
	if(iter == m_setUserState.end())
		return false;
	EUD_STATE_SET::iterator it = iter->second.setEudemon.find(idEudemon);
	if(it != iter->second.setEudemon.end())
		iter->second.setEudemon.erase(it);
	return true;
}

bool CBout::SetEudemonFlag(OBJID idUser, OBJID idEudemon, bool bOut)
{
	if(idUser == ID_NONE || idEudemon == ID_NONE)
		return false;
	USER_STATE_SET::iterator iter = m_setUserState.find(idUser);
	if(iter == m_setUserState.end())
		return false;
	EUD_STATE_SET::iterator it = iter->second.setEudemon.find(idEudemon);
	if(it != iter->second.setEudemon.end())
		it->second.bOut	= bOut;
	return true;
}

bool CBout::AddBout(OBJID idInviter, BOUT_INFO info)
{
	if(idInviter == ID_NONE)
		return false;
	if(m_setBout.find(idInviter) != m_setBout.end())
		return true;
	m_setBout.insert(BOUT_SET::value_type(idInviter, info));
	return true;
}

bool CBout::DelBout(OBJID idInviter)
{
	if(idInviter == ID_NONE)
		return false;
	BOUT_SET::iterator iter = m_setBout.find(idInviter);
	if(iter != m_setBout.end())
	{
		if(iter->second.pBoutThing00)
			iter->second.pBoutThing00->ReleaseByOwner();
		if(iter->second.pBoutThing10)
			iter->second.pBoutThing10->ReleaseByOwner();
		if(iter->second.pBoutThing01)
			iter->second.pBoutThing01->ReleaseByOwner();
		if(iter->second.pBoutThing11)
			iter->second.pBoutThing11->ReleaseByOwner();
		m_setBout.erase(iter);
	}
	return true;
}

bool CBout::ClearBout()
{
	for(BOUT_SET::iterator iter = m_setBout.begin(); iter != m_setBout.end(); iter++)
	{
		if(iter->second.pBoutThing00)
			iter->second.pBoutThing00->ReleaseByOwner();
		if(iter->second.pBoutThing10)
			iter->second.pBoutThing10->ReleaseByOwner();
		if(iter->second.pBoutThing01)
			iter->second.pBoutThing01->ReleaseByOwner();
		if(iter->second.pBoutThing11)
			iter->second.pBoutThing11->ReleaseByOwner();
	}
	m_setBout.clear();
	return true;
}
