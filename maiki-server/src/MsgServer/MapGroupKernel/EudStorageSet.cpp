#include "EudStorageSet.h"
#include "MapGroup.h"
#include "User.h"
#include "Npc.h"
#include "RoleManager.h"
#include "Eudemon.h"
#include "UserEudPackage.h"
#include "EudPackage.h"
#include "MsgEudPackage.h"
CEudStorageSet::CEudStorageSet()
{
	m_pOwner	= NULL;
}
#include "GameLogicFunc.h"
CEudStorageSet::~CEudStorageSet()
{
	DestroyAll();
}

bool CEudStorageSet::Create(CUser* pUser)
{
	CHECKF(pUser);

	m_pOwner	= pUser;
	SQLBUF	szSQL;
	sprintf(szSQL, "SELECT owner_id,player_id,position FROM %s WHERE player_id=%u AND (position=%d OR position=%d OR position=%d) GROUP BY owner_id",
				_TBL_EUDEMON, pUser->GetID(), ITEMPOSITION_EUDEMON_STORAGE, ITEMPOSITION_EUDEMON_TRUSTEESHIP, ITEMPOSITION_EUDEMON_STORAGE_VIP);
	IRecordset* pRes = Database()->CreateNewRecordset(szSQL, true);
	CAutoPtr<IRecordset>	pAutoRes(pRes);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++, pRes->MoveNext())
		{
			OBJID idNpc		= pRes->GetInt(0);
			OBJID idPlayer	= pRes->GetInt(1);
			int nType		= pRes->GetInt(2);
			IF_OK(m_mapEudPackage.find(idNpc) == m_mapEudPackage.end())
				CreatePackage(nType, idNpc, idPlayer);
		}
	}
	return true;
}

CEudPackage* CEudStorageSet::CreatePackage(int nType, OBJID idNpc, OBJID idPlayer)
{
	CHECKF(m_pOwner);
	CHECKF(nType == ITEMPOSITION_EUDEMON_STORAGE || nType == ITEMPOSITION_EUDEMON_TRUSTEESHIP || nType == ITEMPOSITION_EUDEMON_STORAGE_VIP);

	CNpc* pNpc = NULL;
	IRole* pRole = RoleManager()->QueryRole(idNpc);
	IF_OK(pRole && pRole->QueryObj(OBJ_NPC, IPP_OF(pNpc)))
	{
		int nSize = pNpc->GetData(0x17 - NPCDATA_DATA0);
		CEudPackage* pPackage = new CEudPackage(nSize);
		IF_NOT(pPackage && pPackage->Create(nType, idNpc, idPlayer, Database()))
		{
			SAFE_RELEASE(pPackage);
			return NULL;
		}
		m_mapEudPackage[idNpc]	= pPackage;
		return pPackage;
	}
	return NULL;
}

void CEudStorageSet::DestroyAll()
{
	for(PACKAGE_MAP::iterator it = m_mapEudPackage.begin(); it != m_mapEudPackage.end(); it++)
	{
		CEudPackage* pPackage = it->second;
		SAFE_RELEASE(pPackage);
	}
	m_mapEudPackage.clear();
}

CEudPackage* CEudStorageSet::QueryPackage(OBJID idNpc, int nType)
{
	CHECKF(m_pOwner);

	PACKAGE_MAP::iterator it = m_mapEudPackage.find(idNpc);
	if(it != m_mapEudPackage.end())
		return it->second;
	return CreatePackage(nType, idNpc, m_pOwner->GetID());
}

CItem* CEudStorageSet::QueryItem(OBJID idItem, OBJID idStore)
{
	CHECKF(m_pOwner);

	if(idStore == ID_NONE || idStore == m_pOwner->GetID())
	{
		CEudemonPackage* pPackage = m_pOwner->QueryEudemonPackage();
		IF_OK(pPackage)
		{
			int nAmount = pPackage->Size();
			for(int i = 0; i < nAmount; i++)
			{
				CEudemon* pEudemon = pPackage->QueryEudemonByIndex(i);
				if(pEudemon && pEudemon->GetID() == idItem)
					return pEudemon->QueryItem();
			}
		}
	}

	for(PACKAGE_MAP::iterator it = m_mapEudPackage.begin(); it != m_mapEudPackage.end(); it++)
	{
		if(idStore == ID_NONE || idStore == it->first)
		{
			CEudPackage* pEudPackage = it->second;
			if(pEudPackage)
			{
				CItem* pItem = pEudPackage->GetItemByID(idItem);
				if(pItem)
					return pItem;
			}
		}
	}
	return NULL;
}

CItem* CEudStorageSet::GetItem(OBJID idItem, OBJID idNpc)
{
	CHECKF(m_pOwner);

	for(PACKAGE_MAP::iterator it = m_mapEudPackage.begin(); it != m_mapEudPackage.end(); it++)
	{
		if(idNpc == ID_NONE || idNpc == it->first)
		{
			CEudPackage* pEudPackage = it->second;
			if(pEudPackage)
			{
				CItem* pItem = pEudPackage->GetItemByID(idItem);
				if(pItem)
					return pItem;
			}
		}
	}
	return NULL;
}

void CEudStorageSet::SendRebornList()
{
	CHECK(m_pOwner);

	::TimeGet(TIME_DAY, 0);
	std::vector<CItem*>	vecEudItem;
	CEudemonPackage* pPackage = m_pOwner->QueryEudemonPackage();
	IF_OK(pPackage)
	{
		int nAmount = pPackage->Size();
		for(int i = 0; i < nAmount; i++)
		{
			CEudemon* pEudemon = pPackage->QueryEudemonByIndex(i);
			if(pEudemon && pEudemon->QueryItem() && pEudemon->GetStarLevel() >= 30 && pEudemon->GetInt(EUD_REBORN_TIMES) + 10 <= pEudemon->GetRebornLimit())
				vecEudItem.push_back(pEudemon->QueryItem());
		}
	}

	bool	bFirst	= true;
	if(vecEudItem.size())
	{
		bool bSent = SendList(vecEudItem, m_pOwner->GetID(), MSGPACKAGE_QUERYLIST);
		vecEudItem.clear();
		bFirst	= !bSent;
	}
	for(PACKAGE_MAP::iterator it = m_mapEudPackage.begin(); it != m_mapEudPackage.end(); it++)
	{
		OBJID		idNpc		= it->first;
		CEudPackage* pEudPackage	= it->second;
		int nAmount = pEudPackage->GetAmount();
		for(int i = 0; i < nAmount; i++)
		{
			CItem* pItem = pEudPackage->GetItemByIndex(i);
			if(!pItem || !pItem->QueryEudemonData())
				continue;
			CEudemonData* pData = pItem->QueryEudemonData();
			if(pData && pData->GetInt(EUDEMONDATA_STAR_LEV) / 100 >= 30 && pData->GetInt(EUDEMONDATA_REBORN_TIMES) + 10 <= pData->GetRebornLimit())
				vecEudItem.push_back(pItem);
		}
		if(vecEudItem.size())
		{
			bool bSent = SendList(vecEudItem, idNpc, bFirst ? MSGPACKAGE_QUERYLIST : 3);
			vecEudItem.clear();
			if(bFirst)
				bFirst	= !bSent;
		}
	}
}

bool CEudStorageSet::SendList(std::vector<CItem*>& vecEudItem, OBJID idOwner, int nListType)
{
	CHECKF(m_pOwner);
	CHECKF(vecEudItem.size() > 0);

	bool	bSent	= false;
	CMsgEudPackage	msg;
	IF_OK(msg.CreateHead(nListType, idOwner, MSGPACKAGE_TYPE_EUDEMON_REBORNTIMES_INC))
	{
		int nHatchSecs = ::GetHatchSecs(m_pOwner, 0);
		for(UINT i = 0; i < vecEudItem.size(); i++)
		{
			CItem* pItem = vecEudItem[i];
			if(!pItem)
				continue;
			EUDPACKAGE_RECORD	info;
			if(::FillEudPackageRecord(&info, pItem, nHatchSecs, false))
			{
				msg.Append(&info);
				bSent	= true;
			}
			else
			{
				ASSERT(!"[CEudStorageSet]: EudPackage item is not eud type.");
			}
		}
		if(bSent)
			m_pOwner->SendMsg(&msg);
	}
	return bSent;
}
