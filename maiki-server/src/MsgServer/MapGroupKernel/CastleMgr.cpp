#include "CastleMgr.h"
#include "Castle.h"
#include "MapGroup.h"
#include "User.h"
#include "UserManager.h"
#include "Npc.h"
#include "CastleLevReq.h"
#include "CastleLandPointMgr.h"
#include "MapManager.h"
#include "WorldKernel/StrChecker.h"
#include "NetStringPacker.h"
#include "Network/MsgName.h"
#include "Network/MsgAction2.h"
#include "Network/MsgUserAttrib.h"
CCastleMgr::CCastleMgr()
{
}

CCastleMgr::~CCastleMgr()
{
	ReleaseAll();
	m_mapPart3.clear();
}

bool CCastleMgr::Create()
{
	UpdateDaily();
	return true;
}

bool CCastleMgr::BuildCastle(CUser* pUser, LPCTSTR pcszCastle)
{
	CHECKF(pUser);
	CHECKF(pcszCastle);

	if(pUser->GetLev() < CASTLE_BUILD_LEVEL)
		return false;
	int nAmount = GetCastleAmount(pUser->GetID());
	if(nAmount >= CASTLE_MAX_AMOUNT)
		return false;
	if(strlen(pcszCastle) < 2 || strlen(pcszCastle) >= _MAX_NAMESIZE || !::NameStrCheck((char*)pcszCastle))
	{
		pUser->SendSysMsg("Error: invalid castle name!");
		return false;
	}
	if(!StrChecker()->IsLegal(pcszCastle))
	{
		pUser->SendMessageBox("Error: the name you chose contains forbidden words. Please try another name!");
		return false;
	}

	CCastleLevReqData* pLevReq = CastleLevReqSet()->QueryLevReq(1);
	CHECKF(pLevReq);
	DWORD	dwMoney		= pLevReq->GetInt(CASTLELEVREQDATA_MONEY);
	int		nEmoney		= pLevReq->GetInt(CASTLELEVREQDATA_EMONEY);
	DWORD	dwWood		= pLevReq->GetInt(CASTLELEVREQDATA_WOOD);
	if(pUser->GetMoney() < dwMoney || pUser->GetEmoney() < (DWORD)nEmoney || pUser->GetWood() < dwWood)
		return false;

	CCastle* pCastle = new CCastle;
	CHECKF(pCastle);
	CGameMap* pMap = MapManager()->QueryMap(pLevReq->GetInt(CASTLELEVREQDATA_MAP_ID), true);
	CHECKF(pMap);

	POINT	posPortal = pMap->GetPortal();
	CASTLE_INFO	info;
	memset(&info, 0, sizeof(info));
	SafeCopy(info.szName, pcszCastle, _MAX_NAMESIZE);
	info.idMap			= pLevReq->GetInt(CASTLELEVREQDATA_MAP_ID);
	info.nType			= (nAmount != 0);
	info.idOwner		= pUser->GetID();
	info.nPortal0X		= posPortal.x;
	info.nPortal0Y		= posPortal.y;
	info.nLevel			= 1;
	info.idLinkMap		= pMap->GetLinkMap();
	info.nLinkX			= pMap->GetLinkX();
	info.nLinkY			= pMap->GetLinkY();
	info.nPopulation	= pLevReq->GetInt(CASTLELEVREQDATA_POPULATION);
	IF_NOT(pCastle->CreateByInfo(&info))
	{
		SAFE_RELEASE(pCastle);
		return false;
	}

	pUser->AddAttrib(_USERATTRIB_EMONEY, -nEmoney, SYNCHRO_FALSE);
	pUser->SpendMoney(dwMoney, SYNCHRO_FALSE);
	pUser->SpendWood(dwWood, SYNCHRO_FALSE);
	::EmoneyCostLog(23, pUser->GetID(), nEmoney, pCastle->GetID(), 0, 0, 0, 0, 0, 0);
	::EmoneyTraceLog(29, pUser->GetID(), pCastle->GetID(), nEmoney);

	CMsgUserAttrib	msg;
	IF_OK(msg.Create(pUser->GetID(), _USERATTRIB_EMONEY, pUser->GetEmoney()))
	{
		msg.Append(_USERATTRIB_MONEY, pUser->GetMoney());
		if(msg.Append(_USERATTRIB_WOOD, pUser->GetWood()))
			pUser->SendMsg(&msg);
	}

	AddCastle(pCastle);

	CMsgName	msgName;
	IF_OK(msgName.Create(NAMEACT_CASTLE_BUILD_SUCC, pCastle->GetStr(CASTLEDATA_Name), pCastle->GetID()))
		pUser->SendMsg(&msgName);
	return true;
}

void CCastleMgr::OnUserLogin(CUser* pUser)
{
	CHECK(pUser);
	LoadUserCastle(pUser);
}

void CCastleMgr::OnUserLogout(CUser* pUser)
{
	CHECK(pUser);
	ReleaseByOwner(pUser->GetID());
}

void CCastleMgr::OnDelRole(CUser* pUser)
{
	CHECK(pUser);
	ReleaseUserCastle(pUser, true);
}

bool CCastleMgr::AddCastle(CCastle* pCastle)
{
	CHECKF(pCastle);

	OBJID idOwner = pCastle->GetInt(CASTLEDATA_OWNERID);
	OWNER_CASTLE_MAP::iterator iter = m_mapCastle.find(idOwner);
	if(iter == m_mapCastle.end())
	{
		CASTLE_SET	setCastle;
		setCastle.push_back(pCastle);
		m_mapCastle[idOwner] = setCastle;
	}
	else
		iter->second.push_back(pCastle);
	return true;
}

CCastle* CCastleMgr::QueryCastle(OBJID idCastle)
{
	for(OWNER_CASTLE_MAP::iterator iter = m_mapCastle.begin(); iter != m_mapCastle.end(); iter++)
	{
		CASTLE_SET& setCastle = iter->second;
		for(int i = 0; i < setCastle.size(); i++)
		{
			CCastle* pCastle = setCastle[i];
			if(pCastle && pCastle->GetID() == idCastle)
				return pCastle;
		}
	}
	return NULL;
}

CCastle* CCastleMgr::QueryCastle(OBJID idOwner, OBJID idCastle)
{
	OWNER_CASTLE_MAP::iterator iter = m_mapCastle.find(idOwner);
	if(iter == m_mapCastle.end())
		return NULL;
	CASTLE_SET& setCastle = iter->second;
	for(int i = 0; i < setCastle.size(); i++)
	{
		CCastle* pCastle = setCastle[i];
		if(pCastle && pCastle->GetID() == idCastle)
			return pCastle;
	}
	return NULL;
}

CCastle* CCastleMgr::QueryCastleByType(OBJID idOwner, int nType)
{
	OWNER_CASTLE_MAP::iterator iter = m_mapCastle.find(idOwner);
	if(iter == m_mapCastle.end())
		return NULL;
	CASTLE_SET& setCastle = iter->second;
	for(int i = 0; i < setCastle.size(); i++)
	{
		CCastle* pCastle = setCastle[i];
		if(pCastle && pCastle->GetInt(CASTLEDATA_TYPE) == nType)
			return pCastle;
	}
	return NULL;
}

int CCastleMgr::GetCastleAmount(OBJID idOwner)
{
	OWNER_CASTLE_MAP::iterator iter = m_mapCastle.find(idOwner);
	if(iter == m_mapCastle.end())
		return 0;
	return iter->second.size();
}

bool CCastleMgr::AppendCastleInfo(CMsgName& msg, OBJID idOwner, bool bMate)
{
	bool bAppend = false;
	OWNER_CASTLE_MAP::iterator iter = m_mapCastle.find(idOwner);
	if(iter == m_mapCastle.end())
		return bAppend;
	CASTLE_SET& setCastle = iter->second;
	for(int i = 0; i < setCastle.size(); i++)
	{
		CCastle* pCastle = setCastle[i];
		if(!pCastle)
			continue;
		char	szBuf[1024];
		sprintf(szBuf, "%d %d %u %s %d", pCastle->GetInt(CASTLEDATA_TYPE), bMate, pCastle->GetID(), pCastle->GetStr(CASTLEDATA_Name), pCastle->GetInt(CASTLEDATA_Level));
		IF_NOT(msg.AppendStr(szBuf))
			return false;
		bAppend = true;
	}
	return bAppend;
}

bool CCastleMgr::ProcessUserAction(CUser* pUser)
{
	CHECKF(pUser);

	CMsgName	msg;
	IF_NOT(msg.CreateHead(NAMEACT_CASTLE_NAME_AND_LEV, 0))
		return false;
	bool bRet = AppendCastleInfo(msg, pUser->GetID(), false);
	bRet |= AppendCastleInfo(msg, pUser->GetMateID(), true);
	if(bRet)
		pUser->SendMsg(&msg);
	else
		pUser->SendMessageBox("You have no castle you can enter!");
	return bRet;
}

bool CCastleMgr::TransPosInCastle(CUser* pUser, OBJID idCastle, int nPosX, int nPosY, int nMode)
{
	CHECKF(pUser);

	CCastle* pCastle = NULL;
	switch(nMode)
	{
	case 0:
		pCastle = QueryCastle(pUser->GetID(), idCastle);
		break;
	case 1:
		pCastle = QueryCastle(pUser->GetMateID(), idCastle);
		break;
	case 2:
		pCastle = QueryCastle(pUser->GetID(), idCastle);
		if(!pCastle)
			pCastle = QueryCastle(pUser->GetMateID(), idCastle);
		break;
	case 3:
		pCastle = QueryCastle(idCastle);
		break;
	default:
		return false;
	}
	if(!pCastle)
		return false;
	OBJID idMap = pUser->GetMapID();
	if(idMap == ID_NONE || idMap != pCastle->m_idCopyMap)
		return false;
	CGameMap* pMap = pUser->GetMap();
	if(!pMap)
		return false;
	if(!pMap->IsStandEnable(nPosX, nPosY))
		return false;
	pUser->ActiveTransPos(nPosX, nPosY);

	CMsgAction2 msg;
	IF_OK(msg.Create(action2_TransTo, pUser->GetID(), nPosX, nPosY, 0))
		pUser->SendMsg(&msg);
	return true;
}

bool CCastleMgr::EnterCastle(CUser* pUser, OBJID idCastle, int nMode)
{
	CHECKF(pUser);

	CCastle* pCastle = NULL;
	switch(nMode)
	{
	case 0:
		pCastle = QueryCastle(pUser->GetID(), idCastle);
		break;
	case 1:
		pCastle = QueryCastle(pUser->GetMateID(), idCastle);
		break;
	case 2:
		pCastle = QueryCastle(pUser->GetID(), idCastle);
		if(!pCastle)
			pCastle = QueryCastle(pUser->GetMateID(), idCastle);
		break;
	case 3:
		pCastle = QueryCastle(idCastle);
		break;
	default:
		return false;
	}
	if(!pCastle)
		return false;
	return pCastle->Enter(pUser);
}

bool CCastleMgr::LeaveCastle(CUser* pUser, OBJID idCastle)
{
	CHECKF(pUser);

	CCastle* pCastle = QueryCastle(idCastle);
	if(!pCastle)
		return false;
	OBJID idMap = pUser->GetMapID();
	if(idMap == ID_NONE || idMap != pCastle->m_idCopyMap)
		return false;
	OBJID	idLinkMap	= pCastle->GetInt(CASTLEDATA_LINK_MAP);
	int		nPosX		= pCastle->GetInt(CASTLEDATA_LINK_X);
	int		nPosY		= pCastle->GetInt(CASTLEDATA_LINK_Y);
	return pUser->FlyMap(idLinkMap, nPosX, nPosY) != FLYMAP_ERROR;
}

void CCastleMgr::QueryWhoInCastle(CUser* pUser)
{
	CHECK(pUser);

	OWNER_CASTLE_MAP::iterator iter = m_mapCastle.find(pUser->GetID());
	if(iter == m_mapCastle.end())
	{
		CMsgAction2 msg;
		IF_OK(msg.CreateHead(action2_QueryWhoInCastle, NOT_FOUND_CASTLE))
			pUser->SendMsg(&msg);
		return;
	}

	DWORD dwData = 1;
	CUser* pMate = pUser->QueryMateUser();
	CASTLE_SET& setCastle = iter->second;
	for(int i = 0; i < setCastle.size(); i++)
	{
		CCastle* pCastle = setCastle[i];
		if(!pCastle)
			continue;
		if(pMate && pMate->GetMapID() == pCastle->m_idCopyMap)
		{
			dwData = 2;
			break;
		}
		if(pCastle->GetUserAmount(false) > 0)
		{
			dwData = 3;
			if(!pMate)
				break;
		}
	}

	CMsgAction2 msg;
	IF_OK(msg.CreateHead(action2_QueryWhoInCastle, dwData))
		pUser->SendMsg(&msg);
}

void CCastleMgr::LoadUserCastle(CUser* pUser)
{
	CHECK(pUser);

	char	szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s WHERE del_flag=0 AND owner_id = %u LIMIT %d", "cq_castle", pUser->GetID(), CASTLE_MAX_AMOUNT);
	IRecordset* pRes = Database()->CreateNewRecordset(szSQL);
	if(!pRes)
		return;
	for(int i = 0; i < pRes->RecordCount(); i++, pRes->MoveNext())
	{
		CCastle* pCastle = new CCastle;
		IF_NOT(pCastle)
			break;

		IF_NOT(pCastle->CreateByRes(pRes))
		{
			SAFE_RELEASE(pCastle);
			continue;
		}
		AddCastle(pCastle);
	}
	pRes->Release();
}

void CCastleMgr::ReleaseUserCastle(CUser* pUser, bool bKeepRecord)
{
	CHECK(pUser);

	OWNER_CASTLE_MAP::iterator iter = m_mapCastle.find(pUser->GetID());
	if(iter == m_mapCastle.end())
		return;
	CASTLE_SET& setCastle = iter->second;
	for(int i = 0; i < setCastle.size(); i++)
	{
		CCastle* pCastle = setCastle[i];
		if(!bKeepRecord)
			pCastle->SetInt(CASTLEDATA_DEL_FLAG, 1, true);
		pCastle->KickOut(false, true);
		SAFE_RELEASE(pCastle);
	}
	setCastle.clear();
	m_mapCastle.erase(iter);
}

void CCastleMgr::ReleaseAll()
{
	for(OWNER_CASTLE_MAP::iterator iter = m_mapCastle.begin(); iter != m_mapCastle.end(); iter++)
	{
		CASTLE_SET& setCastle = iter->second;
		for(int i = 0; i < setCastle.size(); i++)
		{
			CCastle* pCastle = setCastle[i];
			SAFE_RELEASE(pCastle);
		}
		setCastle.clear();
	}
	m_mapCastle.clear();
}

void CCastleMgr::ReleaseByOwner(OBJID idOwner)
{
	OWNER_CASTLE_MAP::iterator iter = m_mapCastle.find(idOwner);
	if(iter == m_mapCastle.end())
		return;
	CASTLE_SET& setCastle = iter->second;
	for(int i = 0; i < setCastle.size(); i++)
	{
		CCastle* pCastle = setCastle[i];
		if(pCastle)
		{
			pCastle->KickOut(false, true);
			SAFE_RELEASE(pCastle);
		}
	}
	setCastle.clear();
	m_mapCastle.erase(iter);
}

bool CCastleMgr::RenameCastle(CUser* pUser, OBJID idCastle, LPCTSTR pcszName)
{
	CHECKF(pUser);
	CHECKF(pcszName);

	if(strlen(pcszName) < 2 || strlen(pcszName) >= _MAX_NAMESIZE || !::NameStrCheck((char*)pcszName))
	{
		pUser->SendSysMsg("Error: invalid castle name!");
		return false;
	}
	CCastle* pCastle = QueryCastle(pUser->GetID(), idCastle);
	if(!pCastle)
		return false;
	if(strcmp(pCastle->GetStr(CASTLEDATA_Name), pcszName) == 0)
		return false;

	bool bRet = pCastle->SetStr(CASTLEDATA_Name, pcszName, _MAX_NAMESIZE, true);
	if(bRet)
	{
		OBJID idNpc = CastleLandPointMgr()->GetLandNpc(pCastle->GetID());
		if(idNpc != ID_NONE)
		{
			CNpc* pNpc = NULL;
			IRole* pRole = RoleManager()->QueryRole(idNpc);
			IF_OK(pRole != NULL && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
				pNpc->SetStr(NPCDATA_DATASTR, pcszName, _MAX_NAMESIZE, true);
		}
	}
	return bRet;
}

void CCastleMgr::UpdateDaily()
{
	char	szSQL[1024];
	sprintf(szSQL, "SELECT id, population, max_population, food, max_food, happiness, count_time FROM %s WHERE del_flag=0", "cq_castle");
	IRecordset* pRes = Database()->CreateNewRecordset(szSQL);
	if(!pRes)
		return;
	int nDay = ::TimeGet(TIME_DAY) % 100;
	for(int i = 0; i < pRes->RecordCount(); i++, pRes->MoveNext())
	{
		if(pRes->GetInt(6) == nDay)
			continue;
		CASTLE_INFO	info;
		memset(&info, 0, sizeof(info));
		info.id				= pRes->GetInt(0);
		info.nPopulation	= pRes->GetInt(1);
		info.nMaxPopulation	= pRes->GetInt(2);
		info.nFood			= pRes->GetInt(3);
		info.nMaxFood		= pRes->GetInt(4);
		info.nHappiness		= pRes->GetInt(5);
		info.nCountTime		= pRes->GetInt(6);
		UpdateCastleDaily(&info, nDay);
	}
	pRes->Release();
}

bool CCastleMgr::UpdateCastleDaily(CASTLE_INFO* pInfo, int nDay)
{
	CHECKF(pInfo);

	int nPopulation = pInfo->nPopulation;
	int nUsedFood	= 0;
	if(pInfo->nPopulation != pInfo->nMaxPopulation)
	{
		if(pInfo->nPopulation < pInfo->nMaxFood)
		{
			nPopulation = pInfo->nPopulation + pInfo->nHappiness;
			if(nPopulation > pInfo->nMaxPopulation)
				nPopulation = pInfo->nMaxPopulation;
		}
		else if(pInfo->nFood <= 0)
		{
			nPopulation = pInfo->nPopulation - (pInfo->nPopulation - pInfo->nMaxFood) / 2;
		}
		else
		{
			nPopulation = pInfo->nPopulation + pInfo->nHappiness;
			if(nPopulation > pInfo->nMaxPopulation)
				nPopulation = pInfo->nMaxPopulation;
			nUsedFood = pInfo->nFood;
			if(nUsedFood >= pInfo->nPopulation - pInfo->nMaxFood)
				nUsedFood = pInfo->nPopulation - pInfo->nMaxFood;
		}
	}
	int nFood = pInfo->nFood - nUsedFood;
	if(nFood < 0)
		nFood = 0;

	char	szSQL[1024];
	sprintf(szSQL, "UPDATE %s SET population=%d, food=%d, count_time=%d, build_oper_times=0 WHERE id=%u LIMIT 1", "cq_castle", nPopulation, nFood, nDay, pInfo->id);
	Database()->ExecuteSQL(szSQL);
	return true;
}

void CCastleMgr::SetPart3(OBJID idCastle, DWORD dwData)
{
	m_mapPart3[idCastle] = dwData;
}

bool CCastleMgr::IsInPart3(OBJID idCastle)
{
	return m_mapPart3.find(idCastle) != m_mapPart3.end();
}
