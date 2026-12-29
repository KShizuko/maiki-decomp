#include "define.h"
#include "NpcStorage.h"
#include "MapGroup.h"
#include "Package.h"
#include "EudPackage.h"

MYHEAP_IMPLEMENTATION(CNpcTrunk,s_heap)
CNpcTrunk::CNpcTrunk()
{
	m_pPackage = NULL;
}

CNpcTrunk::~CNpcTrunk()
{
	if(m_pPackage)
		m_pPackage->Release();
}

bool CNpcTrunk::Create(PROCESS_ID idProcess, OBJID idRecordNpc, int nSize, int nPosition )
{
	m_idProcess = idProcess;
	m_nSize		= nSize;
	m_nPosition	= nPosition;
	m_idRecordNpc	= idRecordNpc;

	m_pPackage	= CPackage::CreateNew();
	CHECKF(m_pPackage && m_pPackage->Create(nPosition, idRecordNpc, ID_NONE, Database()));

	return true;
}

CPackage* CNpcTrunk::QueryPackage(OBJID idPlayer )
{
	CHECKF(m_pPackage);
	IF_NOT (m_pPackage->Create(m_nPosition, m_idRecordNpc, idPlayer, Database()))
		return NULL;
	return m_pPackage;
}

#include "EudStorageSet.h"
#include "UserManager.h"
MYHEAP_IMPLEMENTATION(CNpcEudTrunk,s_heap)
CNpcEudTrunk::CNpcEudTrunk()
{
	m_pPackage = NULL;
}

CNpcEudTrunk::~CNpcEudTrunk()
{
	SAFE_RELEASE(m_pPackage);
}

bool CNpcEudTrunk::Create(PROCESS_ID idProcess, OBJID idRecordNpc, int nSize, int nPosition)
{
	m_idProcess = idProcess;
	m_nSize		= nSize;
	m_nPosition	= nPosition;
	m_idRecordNpc	= idRecordNpc;

	m_pPackage	= CEudPackage::CreateNew(nSize);
	CHECKF(m_pPackage && m_pPackage->Create(nPosition, idRecordNpc, ID_NONE, Database()));

	return true;
}

CEudPackage* CNpcEudTrunk::QueryPackage(OBJID idPlayer )
{
	if(m_nPosition == ITEMPOSITION_EUDEMON_STORAGE || m_nPosition == ITEMPOSITION_EUDEMON_TRUSTEESHIP || m_nPosition == ITEMPOSITION_EUDEMON_STORAGE_VIP)
	{
		CUser* pUser = UserManager()->GetUser(idPlayer);
		if(pUser)
		{
			CEudStorageSet* pSet = pUser->QueryEudStorageSet();
			if(pSet)
			{
				CEudPackage* pPackage = pSet->QueryPackage(m_idRecordNpc, m_nPosition);
				if(pPackage)
					return pPackage;
			}
		}
	}

	CHECKF(m_pPackage);
	IF_NOT (m_pPackage->Create(m_nPosition, m_idRecordNpc, idPlayer, Database()))
		return NULL;
	return m_pPackage;
}
