#include <windows.h>
#include "define.h"
#include "BoothMgr.h"
#include "MapGroup.h"
#include "UserManager.h"
#include "SynManager.h"
#include "Syndicate.h"
#include "User.h"
#include "MsgBoothOwnerInfo.h"
MYHEAP_IMPLEMENTATION(CBoothMgr,s_heap)
CBoothOwnerInfo::CBoothOwnerInfo(BYTE btOwnerType, OBJID idOwner)
{
	m_idOwner		= idOwner;
	m_btOwnerType	= btOwnerType;
}

CBoothOwnerInfo::~CBoothOwnerInfo()
{
}

MK_BOOTH_ENTRY* CBoothOwnerInfo::Add(OBJID idNpc, BYTE btStatus)
{
	CHECKF(btStatus);

	MK_BOOTH_ENTRY* pEntry = Find(idNpc);
	if(pEntry)
	{
		pEntry->btFlags	|= btStatus;
		return pEntry;
	}

	MK_BOOTH_ENTRY	info;
	info.id			= idNpc;
	info.btFlags	= btStatus;
	m_setEntry.push_back(info);
	if(m_setEntry.size() > 0)
		pEntry = &m_setEntry[m_setEntry.size()-1];
	return pEntry;
}

bool CBoothOwnerInfo::Del(OBJID idNpc, BYTE btStatus, MK_BOOTH_ENTRY* pOut)
{
	for(ENTRY_SET::iterator iter = m_setEntry.begin(); iter != m_setEntry.end(); iter++)
	{
		if(iter->id == idNpc)
		{
			MK_BOOTH_ENTRY* pEntry = &(*iter);
			pEntry->btFlags	&= ~btStatus;
			if(pEntry->btFlags == BOOTH_STATUS_NONE)
				m_setEntry.erase(iter);

			if(pOut)
			{
				pOut->id		= pEntry->id;
				pOut->btFlags	= pEntry->btFlags;
			}
			return true;
		}
	}
	return false;
}

bool CBoothOwnerInfo::Clear()
{
	m_setEntry.clear();
	return true;
}

MK_BOOTH_ENTRY* CBoothOwnerInfo::Find(OBJID idNpc)
{
	for(int i = 0; i < m_setEntry.size(); i++)
	{
		if(m_setEntry[i].id == idNpc)
			return &m_setEntry[i];
	}
	return NULL;
}

void CBoothOwnerInfo::SendInfo(CUser* pTarget)
{
	CHECK(pTarget);
	CHECK(NPC_OWNER_PERSON == m_btOwnerType || NPC_OWNER_SYN == m_btOwnerType);

	int nMsgAction = (m_btOwnerType != NPC_OWNER_PERSON);
	int nAmount = m_setEntry.size();
	int i = 0;
	while(i < nAmount)
	{
		CMsgBoothOwnerInfo	msg;
		IF_OK(msg.Create(nMsgAction, m_idOwner))
		{
			for(int j = 0; i < nAmount && j < 10; j++, i++)
				msg.Append(&m_setEntry[i]);
			pTarget->SendMsg(&msg);
		}
	}
}

CBoothMgr::CBoothMgr()
{
}

CBoothMgr::~CBoothMgr()
{
	ReleaseAll();
}

bool CBoothMgr::AddBooth(int nOwnerType, OBJID idOwner, OBJID idNpc, BYTE btBoothStatus)
{
	CHECKF(NPC_OWNER_PERSON == nOwnerType || NPC_OWNER_SYN == nOwnerType);
	CHECKF(btBoothStatus != BOOTH_STATUS_NONE);

	if(NPC_OWNER_PERSON == nOwnerType)
		return AddUserEntry(idOwner, idNpc, btBoothStatus) != NULL;
	else
		return AddSynEntry(idOwner, idNpc, btBoothStatus) != NULL;
}

bool CBoothMgr::SetOwnerFlag(int nOwnerType, OBJID idOwner, OBJID idNpc, BYTE btBoothStatus)
{
	CHECKF(NPC_OWNER_PERSON == nOwnerType || NPC_OWNER_SYN == nOwnerType);

	MK_BOOTH_ENTRY* pEntry = NULL;
	if(NPC_OWNER_PERSON == nOwnerType)
	{
		BYTE btOld = BOOTH_STATUS_NONE;
		CBoothOwnerInfo* pOwnerInfo = QueryUserInfo(idOwner);
		if(pOwnerInfo)
		{
			MK_BOOTH_ENTRY* pOld = pOwnerInfo->Find(idNpc);
			if(pOld)
				btOld = pOld->btFlags;
		}

		pEntry = AddUserEntry(idOwner, idNpc, btBoothStatus);
		if(pEntry && pEntry->btFlags != btOld)
		{
			CUser* pUser = UserManager()->GetUser(idOwner);
			if(pUser)
			{
				CMsgBoothOwnerInfo	msg;
				IF_OK(msg.Create(_BOOTHOWNER_USER_BOOTH_INFO, idOwner))
				{
					msg.Append(pEntry);
					pUser->SendMsg(&msg);
				}
			}
		}
	}
	else
	{
		BYTE btOld = BOOTH_STATUS_NONE;
		CBoothOwnerInfo* pOwnerInfo = QuerySynInfo(idOwner);
		if(pOwnerInfo)
		{
			MK_BOOTH_ENTRY* pOld = pOwnerInfo->Find(idNpc);
			if(pOld)
				btOld = pOld->btFlags;
		}

		pEntry = AddSynEntry(idOwner, idNpc, btBoothStatus);
		if(pEntry && pEntry->btFlags != btOld)
		{
			CSyndicate* pSyn = SynManager()->QuerySyndicate(idOwner);
			if(pSyn)
			{
				CMsgBoothOwnerInfo	msg;
				IF_OK(msg.Create(_BOOTHOWNER_SYN_BOOTH_INFO, idOwner))
				{
					msg.Append(pEntry);
					pSyn->BroadcastSynMsg(&msg);
				}
			}
		}
	}
	return pEntry != NULL;
}

bool CBoothMgr::ClrOwnerFlag(int nOwnerType, OBJID idOwner, OBJID idNpc, BYTE btBoothStatus)
{
	CHECKF(NPC_OWNER_PERSON == nOwnerType || NPC_OWNER_SYN == nOwnerType);

	bool	bRet = false;
	MK_BOOTH_ENTRY	entry;
	if(NPC_OWNER_PERSON == nOwnerType)
	{
		BYTE btOld = BOOTH_STATUS_NONE;
		CBoothOwnerInfo* pOwnerInfo = QueryUserInfo(idOwner);
		if(pOwnerInfo)
		{
			MK_BOOTH_ENTRY* pOld = pOwnerInfo->Find(idNpc);
			if(pOld)
				btOld = pOld->btFlags;
		}

		bRet = DelUserEntry(idOwner, idNpc, btBoothStatus, &entry);
		if(bRet && btOld != entry.btFlags)
		{
			CUser* pUser = UserManager()->GetUser(idOwner);
			if(pUser)
			{
				CMsgBoothOwnerInfo	msg;
				IF_OK(msg.Create(_BOOTHOWNER_USER_BOOTH_INFO, idOwner))
				{
					msg.Append(&entry);
					pUser->SendMsg(&msg);
				}
			}
		}
	}
	else
	{
		BYTE btOld = BOOTH_STATUS_NONE;
		CBoothOwnerInfo* pOwnerInfo = QuerySynInfo(idOwner);
		if(pOwnerInfo)
		{
			MK_BOOTH_ENTRY* pOld = pOwnerInfo->Find(idNpc);
			if(pOld)
				btOld = pOld->btFlags;
		}

		bRet = DelSynEntry(idOwner, idNpc, btBoothStatus, &entry);
		if(bRet && btOld != entry.btFlags)
		{
			CSyndicate* pSyn = SynManager()->QuerySyndicate(idOwner);
			if(pSyn)
			{
				CMsgBoothOwnerInfo	msg;
				IF_OK(msg.Create(_BOOTHOWNER_SYN_BOOTH_INFO, idOwner))
				{
					msg.Append(&entry);
					pSyn->BroadcastSynMsg(&msg);
				}
			}
		}
	}
	return bRet;
}

MK_BOOTH_ENTRY* CBoothMgr::AddUserEntry(OBJID idUser, OBJID idNpc, BYTE btStatus)
{
	CHECKF(idUser);

	CBoothOwnerInfo* pOwnerInfo = QueryUserInfo(idUser);
	if(!pOwnerInfo)
	{
		pOwnerInfo = new CBoothOwnerInfo(NPC_OWNER_PERSON, idUser);
		m_setUser.insert(OWNER_SET::value_type(idUser, pOwnerInfo));
	}
	return pOwnerInfo->Add(idNpc, btStatus);
}

bool CBoothMgr::DelUserEntry(OBJID idUser, OBJID idNpc, BYTE btStatus, MK_BOOTH_ENTRY* pOut)
{
	CHECKF(idUser);

	bool bRet = false;
	CBoothOwnerInfo* pOwnerInfo = QueryUserInfo(idUser);
	if(pOwnerInfo)
	{
		bRet = pOwnerInfo->Del(idNpc, btStatus, pOut);
		if(pOwnerInfo->GetAmount() <= 0)
		{
			OWNER_SET::iterator iter = m_setUser.find(idUser);
			if(iter != m_setUser.end())
				m_setUser.erase(iter);
			SAFE_RELEASE(pOwnerInfo);
		}
	}
	return bRet;
}

MK_BOOTH_ENTRY* CBoothMgr::AddSynEntry(OBJID idSyn, OBJID idNpc, BYTE btStatus)
{
	CHECKF(idSyn);

	CBoothOwnerInfo* pOwnerInfo = QuerySynInfo(idSyn);
	if(!pOwnerInfo)
	{
		pOwnerInfo = new CBoothOwnerInfo(NPC_OWNER_SYN, idSyn);
		m_setSyn.insert(OWNER_SET::value_type(idSyn, pOwnerInfo));
	}
	return pOwnerInfo->Add(idNpc, btStatus);
}

bool CBoothMgr::DelSynEntry(OBJID idSyn, OBJID idNpc, BYTE btStatus, MK_BOOTH_ENTRY* pOut)
{
	CHECKF(idSyn);

	bool bRet = false;
	CBoothOwnerInfo* pOwnerInfo = QuerySynInfo(idSyn);
	if(pOwnerInfo)
	{
		bRet = pOwnerInfo->Del(idNpc, btStatus, pOut);
		if(pOwnerInfo->GetAmount() <= 0)
		{
			OWNER_SET::iterator iter = m_setSyn.find(idSyn);
			if(iter != m_setSyn.end())
				m_setSyn.erase(iter);
			SAFE_RELEASE(pOwnerInfo);
		}
	}
	return bRet;
}

CBoothOwnerInfo* CBoothMgr::QueryUserInfo(OBJID idUser)
{
	CHECKF(idUser);

	OWNER_SET::iterator iter = m_setUser.find(idUser);
	if(iter != m_setUser.end())
		return iter->second;
	return NULL;
}

CBoothOwnerInfo* CBoothMgr::QuerySynInfo(OBJID idSyn)
{
	CHECKF(idSyn);

	OWNER_SET::iterator iter = m_setSyn.find(idSyn);
	if(iter != m_setSyn.end())
		return iter->second;
	return NULL;
}

void CBoothMgr::DelSynBooth(OBJID idSyn)
{
	CHECK(idSyn);

	OWNER_SET::iterator iter = m_setSyn.find(idSyn);
	if(iter == m_setSyn.end())
		return;

	CBoothOwnerInfo* pOwnerInfo = iter->second;
	if(pOwnerInfo)
	{
		pOwnerInfo->Clear();

		CSyndicate* pSyn = SynManager()->QuerySyndicate(idSyn);
		if(pSyn)
		{
			CMsgBoothOwnerInfo	msg;
			IF_OK(msg.Create(_BOOTHOWNER_SYN_BOOTH_CLEAR, idSyn))
				pSyn->BroadcastSynMsg(&msg);
		}

		SAFE_RELEASE(pOwnerInfo);
	}
	m_setSyn.erase(iter);
}

void CBoothMgr::LeaveSyn(CUser* pUser, OBJID idSyn)
{
	CHECK(pUser);

	if(QuerySynInfo(idSyn))
	{
		CMsgBoothOwnerInfo	msg;
		IF_OK(msg.Create(_BOOTHOWNER_SYN_BOOTH_CLEAR, idSyn))
			pUser->SendMsg(&msg);
	}
}

void CBoothMgr::SendBoothInfo(CUser* pUser)
{
	CHECK(pUser);

	CBoothOwnerInfo* pOwnerInfo = QueryUserInfo(pUser->GetID());
	if(pOwnerInfo)
		pOwnerInfo->SendInfo(pUser);

	OBJID idSyn = pUser->GetSynID();
	if(idSyn != ID_NONE)
	{
		pOwnerInfo = QuerySynInfo(idSyn);
		if(pOwnerInfo)
			pOwnerInfo->SendInfo(pUser);
	}
}

void CBoothMgr::ReleaseAll()
{
	for(OWNER_SET::iterator iter = m_setUser.begin(); iter != m_setUser.end(); iter++)
	{
		CBoothOwnerInfo* pOwnerInfo = iter->second;
		SAFE_RELEASE(pOwnerInfo);
	}
	m_setUser.clear();

	for(OWNER_SET::iterator iterSyn = m_setSyn.begin(); iterSyn != m_setSyn.end(); iterSyn++)
	{
		CBoothOwnerInfo* pOwnerInfo = iterSyn->second;
		SAFE_RELEASE(pOwnerInfo);
	}
	m_setSyn.clear();
}
