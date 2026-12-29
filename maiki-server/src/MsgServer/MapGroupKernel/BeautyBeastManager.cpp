#include "BeautyBeastManager.h"
#include "MapGroup.h"
#include "RoleManager.h"
#include "AINpc.h"
#include "GameAction.h"
#include "MsgEffect.h"
CBeautyBeast::~CBeautyBeast()
{
	if(m_pInfo)
	{
		CMonster* pMonster = NULL;
		IRole* pRole = RoleManager()->QueryRole(m_idLeader);
		if(pRole && pRole->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
			pMonster->DelMonster(false);

		int nAmount = m_setMonster.size();
		for(int i = 0; i < nAmount; i++)
		{
			IRole* pRole = RoleManager()->QueryRole(m_setMonster[i]);
			if(pRole && pRole->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)) && pRole->IsAlive())
				pMonster->DelMonster(false);
		}
		free(m_pInfo);
	}
}

void CBeautyBeast::AddMonster(OBJID idMonster)
{
	CHECK(m_pInfo);

	m_setMonster.push_back(idMonster);
	int nAmount = 0;
	for(int i = 0; i < m_pInfo->nTypeAmount; i++)
		nAmount += m_pInfo->setType[i].nAmount;
	if(nAmount == m_setMonster.size() && m_idLeader != ID_NONE)
		m_bGenOK	= true;
}

void CBeautyBeast::OnMonsterDie(IRole* pKiller, OBJID idMonster)
{
	CHECK(m_bGenOK);
	CHECK(m_pInfo);

	for(int i = 0; i < m_setMonster.size(); i++)
	{
		if(m_setMonster[i] == idMonster)
		{
			m_setMonster.erase(m_setMonster.begin() + i);
			break;
		}
	}

	if(m_setMonster.size() == 0)
	{
		LOGDUMP("Get beauty!!!!\n");
		CUser* pUser = pKiller ? pKiller->QueryOwnerUser() : NULL;
		CMsgEffect	msg;
		if(msg.Create(6, pKiller->GetID()))
			pKiller->BroadcastRoomMsg(&msg, true);
		if(m_pInfo->idAction)
			GameAction()->ProcessAction(m_pInfo->idAction, pUser, NULL, NULL, NULL, 0);

		CMonster* pMonster = NULL;
		IRole* pRole = RoleManager()->QueryRole(m_idLeader);
		if(pRole && pRole->QueryObj(OBJ_MONSTER, IPP_OF(pMonster)))
			pMonster->DelMonster(false);
	}
}

CBeautyBeastManager::CBeautyBeastManager()
{
	m_idMkNext	= 1;
}

CBeautyBeastManager::~CBeautyBeastManager()
{
	for(BEAUTY_SET::iterator it = m_setBeauty.begin(); it != m_setBeauty.end(); it++)
	{
		CBeautyBeast* p = it->second;
		SAFE_RELEASE(p);
	}
}

void CBeautyBeastManager::DelBeauty(OBJID id)
{
	BEAUTY_SET::iterator it = m_setBeauty.find(id);
	if(it == m_setBeauty.end())
		return;

	CBeautyBeast* p = it->second;
	SAFE_RELEASE(p);
	m_setBeauty.erase(it);
}

CBeautyBeast* CBeautyBeastManager::QueryBeauty(OBJID id)
{
	BEAUTY_SET::iterator it = m_setBeauty.find(id);
	if(it != m_setBeauty.end())
		return it->second;
	return NULL;
}
