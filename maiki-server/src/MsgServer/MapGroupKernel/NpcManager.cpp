#include "MessagePort.h"
#include "AllMsg.h"
#include "protocol.h"
#include "MapGroup.h"
#include "MapTrap.h"
#include "NpcManager.h"
#include "RoleManager.h"
#include "MapManager.h"
#include "Eudemon.h"
#include "Npc.h"
#include "Item.h"
#include "Magic.h"
#include "MsgAiNpcInfo.h"
MYHEAP_IMPLEMENTATION(CNpcManager,s_heap)
CNpcManager::CNpcManager(PROCESS_ID idProcess) : m_idProcess(idProcess)
{
}

CNpcManager::~CNpcManager()
{
}

bool CNpcManager::Create()
{
	SQLBUF szSQL;
	sprintf(szSQL, "SELECT * FROM %s WHERE (idxserver=-1 || idxserver=%u)", _TBL_NPC, GetServerID());
	IRecordset* pRes = Database()->CreateNewRecordset(szSQL, true);
	if(!pRes)
		return false;
	for(int i = 0; i < pRes->RecordCount(); i++)
	{
		CNpcPtr pNpc = CNpc::CreateNew();
		if(!pNpc)
		{
			pRes->Release();
			return false;
		}

		if(!pNpc->Create(m_idProcess, pRes, false))
			pNpc->ReleaseByOwner();
		else
			RoleManager()->QuerySet()->AddObj(pNpc->QueryRole());

		pRes->MoveNext();
	}
	pRes->Release();

	sprintf(szSQL, "SELECT * FROM %s WHERE (idxserver=-1 || idxserver=%u)", _TBL_DYNANPC, GetServerID());
	 pRes = Database()->CreateNewRecordset(szSQL, true);
	if(!pRes)
		return true;
	for(int i = 0; i < pRes->RecordCount(); i++)
	{
		CNpcPtr pNpc = CNpc::CreateNew();
		if(!pNpc)
		{
			pRes->Release();
			return false;
		}

		if(!pNpc->Create(m_idProcess, pRes, true))
			pNpc->ReleaseByOwner();
		else
			RoleManager()->QuerySet()->AddObj(pNpc->QueryRole());

		pRes->MoveNext();
	}
	pRes->Release();

	sprintf(szSQL, "SELECT * FROM %s", _TBL_TRAP);
	 pRes = Database()->CreateNewRecordset(szSQL, true);
	if(!pRes)
		return true;
	for(int i = 0; i < pRes->RecordCount(); i++, pRes->MoveNext())
	{
		CMapTrap* pTrap = CMapTrap::CreateNew(m_idProcess, pRes);
		if(pTrap)
			RoleManager()->QuerySet()->AddObj(pTrap->QueryRole());
	}
	pRes->Release();

	return true;
}

bool CNpcManager::DelAllMonster()
{
	DEBUG_TRY
	LOGMSG("DelAllMonster() start...");
	IRoleSet::Iterator pRole = RoleManager()->QuerySet()->NewEnum();
	while(pRole.Next())
	{
		CMonster* pNpc;
		CUser* pUser;
		if(pRole && (pRole->QueryObj(OBJ_MONSTER, IPP_OF(pNpc)) && !pNpc->IsEudemon() || pRole->QueryObj(OBJ_USER, IPP_OF(pUser)) && pUser->IsAgent()))
		{
			RoleManager()->QuerySet()->DelObj(pRole);
		}
	}
	LOGMSG("DelAllMonster() ok.");
	DEBUG_CATCH("delete all npc")

	return true;
}

bool CNpcManager::CreateMonster(const ST_CREATENEWNPC* pInfo)
{
	CMonsterPtr pNpc = CMonster::CreateNew();
	if(pNpc)
	{
		CNpcType*	pType = MonsterType()->GetObj(pInfo->usType);
		if(pType)
		{
			ST_CREATENEWNPC	info;
			memcpy(&info, pInfo, sizeof(ST_CREATENEWNPC));
			info.idOwner	= ID_NONE;
			info.ucOwnerType= OWNER_NONE;
			info.usAction	= MSGAINPCINFO_CREATENEW;

			CMapPtr pMap = MapManager()->GetGameMap(pInfo->idMap);
			if(pMap && pNpc->Create(m_idProcess, pType, &info))
			{
				RoleManager()->QuerySet()->AddObj(pNpc->QueryRole());
				pNpc->EnterMapGroup();

				return true;
			}
		}
		pNpc->ReleaseByOwner();
	}
	return false;
}

bool CNpcManager::CreateMonsterEx(const ST_CREATENEWNPC* pInfo)
{
	CMapPtr pMap = MapManager()->GetGameMap(pInfo->idMap);
	if(!pMap)
		return false;

	CNpcType*	pType = MonsterType()->GetObj(pInfo->usType);
	if(!pType)
		return false;

	CMsgMonsterInfo	msg;
	if(msg.Create(pInfo))
	{
		MapGroup(PID)->QueryIntraMsg()->SendNpcMsg(ID_NONE, &msg);

		const GEN_INFO* pSetInfo = (const GEN_INFO*)(pInfo + 1);
		for(int i = 0; i < pInfo->nData; i++)
		{
			CMonsterPtr pMonster = CMonster::CreateNew();
			if(!pMonster)
				continue;

			ST_CREATENEWNPC	info;
			memcpy(&info, pInfo, sizeof(ST_CREATENEWNPC));
			info.usPosX		= pSetInfo[i].usPosX;
			info.idOwner	= ID_NONE;
			info.ucOwnerType= OWNER_NONE;
			info.usAction	= MSGAINPCINFO_CREATEMORE;
			info.id			= pSetInfo[i].id;
			info.usPosY		= pSetInfo[i].usPosY;
			ASSERT(info.id != ID_NONE);

			if(pMonster->Create(m_idProcess, pType, &info))
			{
				RoleManager()->QuerySet()->AddObj(pMonster->QueryRole());
				pMonster->EnterMapGroup();
			}
			else
				pMonster->ReleaseByOwner();
		}
	}

	return false;
}

bool CNpcManager::CreateSynPet(const ST_CREATENEWNPC* pInfo, LPCTSTR pszName )
{
	CHECKF(pInfo);

	CMonsterPtr pPet = CMonster::CreateNew();
	if(pPet)
	{
		CNpcType*	pType = MonsterType()->GetObj(pInfo->usType);
		if(pType)
		{
			ST_CREATENEWNPC	info;
			memcpy(&info, pInfo, sizeof(ST_CREATENEWNPC));
			info.id				= MapManager()->SpawnNewPetID();
			info.usAction		= MSGAINPCINFO_CREATENEW;

			CMapPtr pMap = MapManager()->QueryMap(pInfo->idMap);
			if(pMap && pPet->Create(m_idProcess, pType, &info, pszName))
			{
				RoleManager()->QuerySet()->AddObj(pPet->QueryRole());
				pPet->EnterMapGroup();

				return true;
			}
		}
		pPet->ReleaseByOwner();
	}
	return false;
}

CMonster* CNpcManager::CreateCallPet(CUser* pUser, OBJID idType, int x, int y)
{
	CHECKF(pUser);

	CMonsterPtr pPet = CMonster::CreateNew();
	if(pPet)
	{
		CNpcType*	pType = MonsterType()->GetObj(idType);
		if(pType)
		{
			ST_CREATENEWNPC	info;
			memset(&info, 0, sizeof(ST_CREATENEWNPC));
			info.id				= MapManager()->SpawnNewCallPetID();
			info.usAction		= MSGAINPCINFO_CREATENEW;
			info.usType			= idType;
			info.ucOwnerType	= OWNER_USER;
			info.idOwner		= pUser->GetID();
			info.idMap			= pUser->GetMapID();
			info.usPosX			= x;
			info.usPosY			= y;
			info.idData			= pType->GetInt(NPCTYPEDATA_AITYPE);
			info.nData			= 0;
			info.ucUnknown1D	= 0;

			CMapPtr pMap = pUser->GetMap();
			if(pMap && pPet->Create(m_idProcess, pType, &info, pUser))
			{
				RoleManager()->QuerySet()->AddObj(pPet->QueryRole());
				pPet->EnterMapGroup();

				return pPet;
			}
		}
		pPet->ReleaseByOwner();
	}
	return NULL;
}

CMonster* CNpcManager::CreateEudemon(CUser* pUser, CItem* pItem, int x, int y)
{
	CHECKF(pUser);

	CMonsterPtr pEudemon = CMonster::CreateNew();
	if(pEudemon)
	{
		CNpcType*	pType = MonsterType()->GetObj(pItem->GetInt(ITEMDATA_MONSTERTYPE));
		if(pType)
		{
			ST_CREATENEWNPC	info;
			memset(&info, 0, sizeof(ST_CREATENEWNPC));
			info.id				= pItem->QueryEudemonData() ? pItem->QueryEudemonData()->GetID() : ID_NONE;
			info.usAction		= MSGAINPCINFO_CREATENEW;
			info.usType			= pItem->GetInt(ITEMDATA_MONSTERTYPE);
			info.ucOwnerType	= OWNER_USER;
			info.idOwner		= pUser->GetID();
			info.idMap			= pUser->GetMapID();
			info.usPosX			= x;
			info.usPosY			= y;
			info.idData			= pType->GetInt(NPCTYPEDATA_AITYPE);
			info.nData			= 0;
			info.ucUnknown1D	= 0;

			CMapPtr pMap = pUser->GetMap();
			if(pMap && pEudemon->Create(m_idProcess, pType, &info, pUser, pItem->GetID()))
			{
				RoleManager()->QuerySet()->DelObj(pEudemon->GetID());
				RoleManager()->QuerySet()->AddObj(pEudemon->QueryRole());
				pEudemon->EnterMapGroup();

				if (pEudemon->QueryMagic())
					pEudemon->QueryMagic()->SendInfoToClient();

				return pEudemon;
			}
		}
		pEudemon->ReleaseByOwner();
	}
	return NULL;
}
