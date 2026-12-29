#include "OnlineEudemonMgr.h"
#include "MapGroup.h"
#include "RoleManager.h"
#include "Item.h"
#include "Eudemon.h"

COnlineEudemonMgr::COnlineEudemonMgr()
{
	m_idProcess	= ID_NONE;
	m_mapEudByCard.clear();
	m_mapEudByItem.clear();
	m_mapItemByCard.clear();
}

COnlineEudemonMgr::~COnlineEudemonMgr()
{
	m_mapEudByCard.clear();
	m_mapEudByItem.clear();
	m_mapItemByCard.clear();
}

bool COnlineEudemonMgr::Create(PROCESS_ID idProcess)
{
	m_idProcess	= idProcess;
	return true;
}

void COnlineEudemonMgr::Add(OBJID idCard, OBJID idEudemon, OBJID idItem)
{
	if(!idCard || !idEudemon || !idItem)
		return;

	m_mapEudByCard[idCard]	= idEudemon;
	m_mapEudByItem[idItem]	= idEudemon;
	m_mapItemByCard[idCard]	= idItem;
}

void COnlineEudemonMgr::Del(OBJID idCard)
{
	MK_ID_MAP::iterator it = m_mapEudByCard.find(idCard);
	if(it != m_mapEudByCard.end())
		m_mapEudByCard.erase(it);

	OBJID idItem = ID_NONE;
	it = m_mapItemByCard.find(idCard);
	if(it != m_mapItemByCard.end())
	{
		idItem	= it->second;
		m_mapItemByCard.erase(it);
	}

	it = m_mapEudByItem.find(idItem);
	if(it != m_mapEudByItem.end())
		m_mapEudByItem.erase(it);
}

OBJID COnlineEudemonMgr::GetEudemonByCard(OBJID idCard)
{
	MK_ID_MAP::iterator it = m_mapEudByCard.find(idCard);
	if(it != m_mapEudByCard.end())
		return it->second;
	return ID_NONE;
}

CEudemon* COnlineEudemonMgr::QueryEudemonByCard(OBJID idCard)
{
	OBJID idEudemon = GetEudemonByCard(idCard);
	if(!idEudemon)
		return NULL;

	CEudemon* pEudemon = NULL;
	IRole* pRole = RoleManager()->QueryRole(idEudemon);
	if(!pRole)
		return NULL;
	if(pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
		return pEudemon;
	return NULL;
}

CItem* COnlineEudemonMgr::QueryEudemonItem(OBJID idItem)
{
	MK_ID_MAP::iterator it = m_mapEudByItem.find(idItem);
	if(it == m_mapEudByItem.end())
		return NULL;
	OBJID idEudemon = it->second;
	if(!idEudemon)
		return NULL;

	CEudemon* pEudemon = NULL;
	IRole* pRole = RoleManager()->QueryRole(idEudemon);
	if(!pRole)
		return NULL;
	if(!pRole->QueryObj(OBJ_EUDEMON, IPP_OF(pEudemon)))
		return NULL;
	return pEudemon->QueryItem();
}
