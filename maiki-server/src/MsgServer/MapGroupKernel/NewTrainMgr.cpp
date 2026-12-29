#include "MsgTrain.h"
#include "NewTrainMgr.h"
#include "AllMsg.h"
#include "MapGroup.h"
#include "User.h"
#include "UserManager.h"
#include "RoleManager.h"
#include "GameMap.h"
#include "GameConfig.h"
#include "Magic.h"
#include "Eudemon.h"
#include "T_StlSort.h"
const OBJID NEWTRAIN_CONFIG = 8010;	const int NEWTRAIN_SORT_SECS = 600;	const int NEWTRAIN_NPC_DISTANCE = 18;
CNewTrainMgr::CNewTrainMgr()
{
	m_setTrain.clear();
}
CNewTrainMgr::~CNewTrainMgr()
{
}
bool CNewTrainMgr::Create()
{
	m_tSort.Startup(NEWTRAIN_SORT_SECS);
	return true;
}
void CNewTrainMgr::OnTimer(DWORD tCurr)
{
	if(m_tSort.ToNextTime())
		RefreshSort();
}
bool CNewTrainMgr::RequestEnter(CUser* pUser)
{
	if(!pUser)		return false;
	if(!pUser->GetMap()->IsWingEnable())
		return false;
	pUser->m_bNewTrain			= true;
	pUser->m_dwNewTrainStamp	= TimeGet(TIME_MILLISECOND, 0);
	return true;
}
void CNewTrainMgr::CancelEnter(CUser* pUser)
{
	if(pUser && pUser->GetMap()->IsWingEnable())
	{
		pUser->m_bNewTrain			= false;
		pUser->m_dwNewTrainStamp	= TimeGet(TIME_MILLISECOND, 0);
	}
}
bool CNewTrainMgr::Enter(CUser* pUser)
{
	if(!pUser)		return false;
	if(!pUser->NewTrainEnter())
		return false;
	AddUser(pUser);
	pUser->m_bNewTrain			= false;
	pUser->m_dwNewTrainStamp	= TimeGet(TIME_MILLISECOND, 0);
	return true;
}
void CNewTrainMgr::Leave(CUser* pUser)
{
	if(pUser)
	{
		pUser->NewTrainLeave();
		StopTrain(pUser);
		DelUser(pUser->GetID());
	}
}

bool CNewTrainMgr::ProcTrain(CUser* pUser, OBJID idMagicType, OBJID idNpc)
{
	if(!pUser || !idMagicType)
		return false;
	if(pUser->GetMap()->IsWingEnable())
		return false;
	CMagic* pMagic = pUser->QueryMagic();
	if(!pMagic)
		return false;
	IMagicData* pMagicData = pMagic->FindMagic(idMagicType);
	if(!pMagicData)
		return false;
	IRole* pRole = RoleManager()->QueryRole(idNpc);
	if(!pRole)
		return false;
	CNpc* pNpc = NULL;
	if(!pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
		return false;
	if(pRole->GetDistance(pUser->GetPosX(), pUser->GetPosY()) > NEWTRAIN_NPC_DISTANCE)
		return false;

	StopTrain(pUser);
	CMsgName	msg;
	IF_OK(msg.CreateHead(NAMEACT_NEWTRAIN_PROC_TRAIN, idMagicType))
		pUser->SendMsg(&msg);
	pUser->m_idNewTrainMagicType	= idMagicType;
	pUser->m_idNewTrainNpc			= idNpc;
	pUser->m_bNewTraining			= true;

	CMsgTrain msgAttack;
	IF_OK(msgAttack.Create(MSG_TRAIN_ATTACK, pUser->GetID(), idMagicType, pMagicData->GetInt(MAGICDATA_LEVEL), idNpc))
		pUser->BroadcastRoomMsg(&msgAttack, true);

	int nAmount = pUser->GetEudemonAmount();
	for(int i = 0; i < nAmount; i++)
	{
		CEudemon* pEudemon = pUser->QueryEudemonByIndex(i);
		if(pEudemon && pEudemon->IsPart12() && pEudemon->IsAlive() && pEudemon->QueryMagic())
		{
			IMagicData* pEudMagicData = pEudemon->QueryMagic()->FindMagic(idMagicType);
			if(pEudMagicData)
			{
				CMsgTrain msgAttack;
				IF_OK(msgAttack.Create(MSG_TRAIN_ATTACK, pEudemon->GetID(), idMagicType, pEudMagicData->GetInt(MAGICDATA_LEVEL), idNpc))
					pEudemon->BroadcastRoomMsg(&msgAttack, true);
				pEudemon->m_dwPart30	= idMagicType;
				pEudemon->m_dwPart31	= idNpc;
				pEudemon->m_bPart29	= true;
			}
		}
	}
	return true;
}
void CNewTrainMgr::OnUserLogout(CUser* pUser)
{
	if(pUser)
	{
		StopTrain(pUser);
		DelUser(pUser->GetID());
	}
}
void CNewTrainMgr::StopTrain(CUser* pUser)
{
	if(!pUser)		return;
	if(pUser->m_bNewTraining)
	{		CMsgTrain msg;
		IF_OK(msg.Create(MSG_TRAIN_STOP, pUser->GetID(), 0, 0, 0))
			pUser->BroadcastRoomMsg(&msg, true);
		pUser->m_bNewTraining			= false;
		pUser->m_idNewTrainMagicType	= 0;
		pUser->m_idNewTrainNpc			= 0;
	}
	int nAmount = pUser->GetEudemonAmount();
	for(int i = 0; i < nAmount; i++)
	{
		CEudemon* pEudemon = pUser->QueryEudemonByIndex(i);
		if(pEudemon && pEudemon->m_bPart29)
		{		CMsgTrain msg;
			IF_OK(msg.Create(MSG_TRAIN_STOP, pEudemon->GetID(), 0, 0, 0))
				pEudemon->BroadcastRoomMsg(&msg, true);
			pEudemon->m_bPart29	= false;
			pEudemon->m_dwPart30	= 0;
			pEudemon->m_dwPart31	= 0;
		}
	}
}

void CNewTrainMgr::OnUnlearnMagic(IRole* pRole, int nType)
{
	if(!pRole || !nType)
		return;

	CUser* pUser = NULL;
	if(pRole->QueryObj(OBJ_USER, IPP_OF(pUser)))
	{
		if(pUser->m_idNewTrainMagicType == nType)
			StopTrain(pUser);
		return;
	}

	CEudemon* pEudemon = NULL;
	if(pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)) && pEudemon->m_dwPart30 == nType)
	{
		CMsgTrain msg;
		IF_OK(msg.Create(MSG_TRAIN_STOP, pEudemon->GetID(), 0, 0, 0))
			pEudemon->BroadcastRoomMsg(&msg, true);
		pEudemon->m_bPart29	= false;
		pEudemon->m_dwPart30	= 0;
		pEudemon->m_dwPart31	= 0;
	}
}

void CNewTrainMgr::OnEudemonCallBack(CEudemon* pEudemon)
{
	if(pEudemon && pEudemon->m_bPart29)
	{
		CMsgTrain msg;
		IF_OK(msg.Create(MSG_TRAIN_STOP, pEudemon->GetID(), 0, 0, 0))
			pEudemon->BroadcastRoomMsg(&msg, true);
		pEudemon->m_bPart29	= false;
		pEudemon->m_dwPart30	= 0;
		pEudemon->m_dwPart31	= 0;
	}
}

void CNewTrainMgr::ResetPos(CUser* pUser)
{
	if(!pUser)
		return;
	CConfigData* pConfig = ConfigSet()->QueryConfig(NEWTRAIN_CONFIG);
	if(!pConfig)
		return;
	if(pConfig->GetInt(CONFIGDATA_DATA1) == pUser->GetMapID())
	{
		StopTrain(pUser);
		pUser->FlyMap(pConfig->GetInt(CONFIGDATA_DATA1), pConfig->GetInt(CONFIGDATA_DATA2), pConfig->GetInt(CONFIGDATA_DATA3));
	}
}

void CNewTrainMgr::PassTo(CUser* pUser, OBJID idTarget)
{
	if(!pUser || !idTarget)
		return;
	if(pUser->GetMap()->IsWingEnable())
		return;
	CUser* pTarget = UserManager()->GetUser(idTarget);
	if(!pTarget || pTarget->GetMap()->IsWingEnable())
		return;
	StopTrain(pUser);
	pUser->FlyNearUser(pTarget);
}

void CNewTrainMgr::RefreshSort()
{
	int nAmount = m_setTrain.size();
	for(int i = 0; i < nAmount; i++)
	{
		CUser* pUser = UserManager()->GetUser(m_setTrain[i].idUser);
		if(pUser)
		{
			m_setTrain[i].nLevTotal		= pUser->GetLevTotal(0);
			m_setTrain[i].dwLookFace	= pUser->GetLookFace();
		}
	}
	if(nAmount > 1)
		StlSort(m_setTrain.begin(), m_setTrain.end(), SortGreater);
}

void CNewTrainMgr::SendUserList(CUser* pUser, int nPage)
{
	if(!pUser)
		return;
	int nAmount = m_setTrain.size();
	CMsgName	msg;
	IF_NOT(msg.CreateHead(NAMEACT_NEWTRAIN_USER_LIST, nAmount))
		return;

	int nFirst = 0, nLast = 0;
	if(!GetPageRange(nPage, nAmount, &nFirst, &nLast))
		return;
	char szBuf[1024];
	for(int i = nFirst; i <= nLast; i++)
	{
		MK_NEWTRAIN_INFO& info = m_setTrain[i];
		sprintf(szBuf, "%u %d %s %u", info.idUser, info.nLevTotal, info.szName, info.dwLookFace);
		IF_NOT(msg.AppendStr(szBuf))
			return;
	}
	pUser->SendMsg(&msg);
}

bool CNewTrainMgr::AddUser(CUser* pUser)
{
	if(!pUser)
		return false;
	MK_NEWTRAIN_INFO	info;
	info.nLevTotal	= pUser->GetLevTotal(0);
	info.idUser		= pUser->GetID();
	SafeCopy(info.szName, pUser->GetName(), sizeof(info.szName));
	info.dwLookFace	= pUser->GetLookFace();

	TRAIN_SET::iterator it = m_setTrain.begin();
	for(; it != m_setTrain.end(); it++)
	{
		if(info.nLevTotal > it->nLevTotal)
			break;
	}
	m_setTrain.insert(it, info);
	return true;
}

void CNewTrainMgr::DelUser(OBJID idUser)
{
	for(TRAIN_SET::iterator it = m_setTrain.begin(); it != m_setTrain.end(); it++)
	{
		if(it->idUser == idUser)
		{
			m_setTrain.erase(it);
			return;
		}
	}
}
