#include "windows.h"
#include "define.h"
#include "Family.h"
#include "FamilyAttr.h"
#include "FamilyMgr.h"
#include "FamilyFightMgr.h"
#include "User.h"
#include "UserManager.h"
#include "MapGroup.h"
#include "I_mydb.h"
#include "Network/MsgTalk.h"
#include "Network/MsgDataArray.h"
#include "Network/MsgFamily.h"
char	szFamilyTable[] = "cq_family";
MYHEAP_IMPLEMENTATION(CFamily,s_heap)
CFamily::CFamily()
{
	m_pData	= NULL;
	m_link.Init(this);
}
CFamily::~CFamily()
{
	if(m_pData)
		{ m_pData->Update(); m_pData->Release(); }
}
bool CFamily::Create(IRecordset* pRes)
{
	ASSERT(!m_pData);

	m_pData = CFamilyData::CreateNew();
	CHECKF(m_pData);

	IF_NOT(m_pData->Create(pRes))
		return false;
	LoadMembers();
	return true;
}
bool CFamily::CreateRecord(const MK_FAMILY_INFO* pInfo)
{
	ASSERT(!m_pData);

	m_pData = CFamilyData::CreateNew();
	CHECKF(m_pData);

	IF_OK(m_pData->Create(Database(), ID_NONE))
	{
		m_pData->SetStr(FAMILYDATA_family_name, pInfo->szName, 16);
		m_pData->SetInt(FAMILYDATA_RANK, pInfo->nRank);
		m_pData->SetStr(FAMILYDATA_LEADER_NAME, pInfo->szLeader, 16);
		m_pData->SetInt(FAMILYDATA_LEADER_ID, pInfo->idLeader);
		m_pData->SetInt64(FAMILYDATA_MONEY, pInfo->i64Money);
		m_pData->SetInt(FAMILYDATA_REPUTE, pInfo->nRepute);
		m_pData->SetInt(FAMILYDATA_amount, pInfo->nAmount);
		m_pData->SetInt(FAMILYDATA_CREATE_DATE, pInfo->dwCreateDate);
		m_pData->SetStr(FAMILYDATA_CREATE_NAME, pInfo->szCreator, 16);
		return m_pData->InsertRecord() != ID_NONE;
	}
	return false;
}
#include "Network/MsgFamilyAttrInfo.h"
bool CFamily::GetInfo(MK_FAMILY_INFO* pInfo)
{
	CHECKF(m_pData && pInfo);
	pInfo->id			= m_pData->GetID();
	SafeCopy(pInfo->szName, m_pData->GetStr(FAMILYDATA_family_name), 16);
	pInfo->nRank		= m_pData->GetInt(FAMILYDATA_RANK);
	pInfo->idLeader		= m_pData->GetInt(FAMILYDATA_LEADER_ID);
	SafeCopy(pInfo->szLeader, m_pData->GetStr(FAMILYDATA_LEADER_NAME), 16);
	pInfo->nRepute		= m_pData->GetInt(FAMILYDATA_REPUTE);
	pInfo->i64Money		= m_pData->GetInt64(FAMILYDATA_MONEY);
	pInfo->nAmount		= m_pData->GetInt(FAMILYDATA_amount);
	pInfo->dwCreateDate	= m_pData->GetInt(FAMILYDATA_CREATE_DATE);
	SafeCopy(pInfo->szCreator, m_pData->GetStr(FAMILYDATA_CREATE_NAME), 16);
	return true;
}
void CFamily::SaveInfo()
{
	if(m_pData)
		m_pData->Update();
}
int CFamily::GetMemberAmount(bool bExceptMate)
{
	int nAmount = m_mapMember.size();
	if(bExceptMate)
	{
		for(std::map<OBJID, MK_FAMILY_MEMBER>::iterator iter = m_mapMember.begin(); iter != m_mapMember.end(); iter++)
		{
			if(iter->second.nRank == FAMILY_MBRANK_MATE)
				nAmount--;
		}
	}
	return nAmount;
}
void CFamily::SyncAllMembers()
{
	CHECK(m_pData);

	CUserManager::Iterator pUser = UserManager()->NewEnum();
	while(pUser.Next())
	{
		OBJID idFamily = pUser->QueryFamilyAttr() ? pUser->QueryFamilyAttr()->GetFamilyID() : ID_NONE;
		if(idFamily == this->GetID() && pUser->QueryFamilyAttr())
			pUser->QueryFamilyAttr()->SyncFamilyInfo(false);
	}
}
bool CFamily::SendFamilyToUser(CUser* pUser)
{
	CHECKF(pUser);
	CMsgFamily msg;
	IF_OK(msg.Create( actionFamilySet, pUser->GetID(), this->GetID(), pUser->GetFamilyMemberRank(), this->GetStr(FAMILYDATA_family_name)))
		pUser->SendMsg(&msg);

	DWORD	dwEnemyID[FAMILY_ENEMY_MAX];
	bool	bEnemy = false;
	for(int i = 0; i < FAMILY_ENEMY_MAX; i++)
	{
		dwEnemyID[i] = this->GetInt((FAMILYDATA)(FAMILYDATA_ENEMY_FAMILY0_ID + i));
		if(dwEnemyID[i] != ID_NONE)
			bEnemy = true;
	}
	if(bEnemy)
	{
		CMsgFamilyAttrInfo msg;
		IF_OK(msg.Create( actionSetEnemyID, this->GetID(), FAMILY_ENEMY_MAX, dwEnemyID ))
			pUser->SendMsg(&msg);
	}

	DWORD	dwAllyID[FAMILY_ALLY_MAX];
	bool	bAlly = false;
	for(int i = 0; i < FAMILY_ALLY_MAX; i++)
	{
		dwAllyID[i] = this->GetInt((FAMILYDATA)(FAMILYDATA_ALLY_FAMILY0_ID + i));
		if(dwAllyID[i] != ID_NONE)
			bAlly = true;
	}
	if(bAlly)
	{
		CMsgFamilyAttrInfo msg;
		IF_OK(msg.Create( actionSetAllyID, this->GetID(), FAMILY_ALLY_MAX, dwAllyID ))
			pUser->SendMsg(&msg);
	}
	return true;
}
bool CFamily::SendMemberList(CUser* pUser)
{
	CHECKF(pUser);
	CMsgFamily	msg;
	char szBuf[256];
	IF_OK(msg.Create( actionFamilySetMemberList, 0))
	{
		for(std::map<OBJID, MK_FAMILY_MEMBER>::iterator iter = m_mapMember.begin(); iter != m_mapMember.end(); iter++)
		{
			bool bOnline = UserManager()->GetUser(iter->second.idPlayer) != NULL;
			sprintf(szBuf, "%u %d %d %s", iter->second.idPlayer, iter->second.nRank, bOnline, iter->second.szName);
			CHECKF(msg.AppendString(szBuf));
		}
		pUser->SendMsg(&msg);
	}
	return false;
}
bool CFamily::LoadMembers()
{
	char szSQL[1024];
	sprintf(szSQL, "SELECT u.id, u.name, f.rank FROM %s as f LEFT JOIN %s AS u ON u.id=f.id WHERE f.family_id=%u && u.id IS NOT NULL ORDER BY f.rank DESC LIMIT %d",
				"cq_family_attr", _TBL_USER, GetID(), FAMILY_MEMBER_LOAD);
	IRecordset* pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			AddMember(pRes->GetInt(0), pRes->GetStr(1), pRes->GetInt(2));
			pRes->MoveNext();
		}
		pRes->Release();
	}
	return true;
}
bool CFamily::AddMember(OBJID idPlayer, LPCTSTR szName, int nRank)
{
	MK_FAMILY_MEMBER info;
	info.idPlayer	= idPlayer;
	SafeCopy(info.szName, szName, 16);
	info.nRank		= nRank;
	m_mapMember.insert(std::map<OBJID, MK_FAMILY_MEMBER>::value_type(idPlayer, info));
	return true;
}
bool CFamily::DelMember(OBJID idPlayer)
{
	std::map<OBJID, MK_FAMILY_MEMBER>::iterator iter = m_mapMember.find(idPlayer);
	if(iter != m_mapMember.end())
	{
		m_mapMember.erase(iter);
		return true;
	}
	return false;
}
bool CFamily::ChangeLeader(CUser* pOldLeader, CUser* pNewLeader)
{
	CHECKF(m_pData && pOldLeader && pNewLeader);
	CHECKF(pNewLeader->GetLev() >= FAMILY_NEED_LEVEL);
	CFamilyAttr* pLeaderAttr = pOldLeader->QueryFamilyAttr();
	CFamilyAttr* pMemberAttr = pNewLeader->QueryFamilyAttr();
	CHECKF(pLeaderAttr && pMemberAttr);
	CHECKF(this->GetID() == pLeaderAttr->GetFamilyID() && this->GetID() == pMemberAttr->GetFamilyID());
	CHECKF(pLeaderAttr->GetInt(FAMILYATTRDATA_rank) == FAMILY_MBRANK_LEADER && pMemberAttr->GetInt(FAMILYATTRDATA_rank) == FAMILY_MBRANK_MEMBER);

	pLeaderAttr->SetInt(FAMILYATTRDATA_rank, FAMILY_MBRANK_MEMBER, true, false);
	pMemberAttr->SetInt(FAMILYATTRDATA_rank, FAMILY_MBRANK_LEADER, true, false);
	SetInt(FAMILYDATA_LEADER_ID, pNewLeader->GetID(), true, false);
	SetStr(FAMILYDATA_LEADER_NAME, pNewLeader->GetName(), _MAX_NAMESIZE, true, false);

	MK_FAMILY_MEMBER infoLeader;
	infoLeader.idPlayer	= pOldLeader->GetID();
	infoLeader.nRank	= pOldLeader->GetFamilyMemberRank();
	SafeCopy(infoLeader.szName, pOldLeader->GetName(), 16);
	MK_FAMILY_MEMBER infoMember;
	infoMember.idPlayer	= pNewLeader->GetID();
	infoMember.nRank	= pNewLeader->GetFamilyMemberRank();
	SafeCopy(infoMember.szName, pNewLeader->GetName(), 16);
	SetMemberInfo(&infoLeader);
	SetMemberInfo(&infoMember);
	SyncAllMembers();

	char szMsg[1024];
	sprintf(szMsg, "%s has handed the task of leading this Family on to %s.", pOldLeader->GetName(), pNewLeader->GetName());
	BroadcastFamilyMsg(szMsg, NULL);

	CMsgFamily msg;
	IF_OK(msg.Create( actionFamilySetMemberInfo, 0))
	{
		char szBuf[256];
		sprintf(szBuf, "%u %d %d %s", infoLeader.idPlayer, infoLeader.nRank, 1, infoLeader.szName);
		CHECKF(msg.AppendString(szBuf));
		memset(szBuf, 0, sizeof(szBuf));
		sprintf(szBuf, "%u %d %d %s", infoMember.idPlayer, infoMember.nRank, 1, infoMember.szName);
		CHECKF(msg.AppendString(szBuf));
		BroadcastMsg(&msg, NULL);
	}
	return true;
}
int CFamily::AddMoneyLimit(__int64 i64Money, bool bUpdate, bool bSync)
{
	if(!m_pData)
		return -1;
	__int64 i64Room = (__int64)FAMILY_MONEY_MAX - m_pData->GetInt64(FAMILYDATA_MONEY);
	int nMoney = (int)i64Money;
	if(i64Money > i64Room)
		nMoney = (int)i64Room;
	if(nMoney > 0)
		AddMoney(nMoney, bUpdate, bSync);
	return nMoney;
}
bool CFamily::AddMoney(__int64 i64Money, bool bUpdate, bool bSync)
{
	CHECKF(m_pData);

	unsigned __int64 i64Cur = m_pData->GetInt64(FAMILYDATA_MONEY);
	unsigned __int64 i64Result;
	if(i64Money > 0)
		i64Result = ((unsigned __int64)i64Money < FAMILY_MONEY_MAX - i64Cur) ? i64Cur + i64Money : FAMILY_MONEY_MAX;
	else
		i64Result = (i64Cur < (unsigned __int64)(-i64Money)) ? 0 : i64Cur + i64Money;
	m_pData->SetInt64(FAMILYDATA_MONEY, i64Result);
	if(bUpdate)
		m_pData->Update();
	if(bSync)
		SyncAllMembers();
	return true;
}
I64 CFamily::GetMoney()
{
	CHECKF(m_pData);
	return m_pData->GetInt64(FAMILYDATA_MONEY);
}
bool CFamily::IsMoneyFull()
{
	CHECKF(m_pData);
	return (unsigned __int64)m_pData->GetInt64(FAMILYDATA_MONEY) >= FAMILY_MONEY_MAX;
}
bool CFamily::Dismiss()
{
	CHECKF(m_pData);

	std::vector<OBJID>	setOffline;
	for(std::map<OBJID, MK_FAMILY_MEMBER>::iterator iter = m_mapMember.begin(); iter != m_mapMember.end(); iter++)
	{
		CUser* pUser = UserManager()->GetUser(iter->second.idPlayer);
		if(pUser)
		{
			if(pUser->QueryFamilyAttr())
				pUser->QueryFamilyAttr()->OnFamilyDismiss();
		}
		else
			setOffline.push_back(iter->second.idPlayer);
	}
	for(int i = 0; i < setOffline.size(); i++)
		RemoveOfflineMember(setOffline[i]);

	m_pData->SetInt(FAMILYDATA_DEL_FLAG, 1);
	m_pData->Update();
	if(GetMapID(1) != ID_NONE)
		MapGroup(m_idProcess)->GetFamilyFightMgr()->DelChallenger(GetMapID(1), GetID());
	return true;
}
bool CFamily::RemoveOfflineMember(OBJID idPlayer)
{
	if(!QueryMember(idPlayer, NULL))
		return false;

	char szSQL[1024];
	sprintf(szSQL, "DELETE FROM %s WHERE id=%u && family_id=%u LIMIT 1", "cq_family_attr", idPlayer, GetID());
	Database()->ExecuteSQL(szSQL, false);
	DelMember(idPlayer);
	AddInt(FAMILYDATA_amount, -1, true, true);
	FamilyMgr()->AddLeaveTimes(idPlayer);
	return true;
}
bool CFamily::QueryMember(OBJID idPlayer, MK_FAMILY_MEMBER* pInfo)
{
	CHECKF(idPlayer!=ID_NONE);

	std::map<OBJID, MK_FAMILY_MEMBER>::iterator iter = m_mapMember.find(idPlayer);
	if(iter == m_mapMember.end())
		return false;
	if(pInfo)
		memcpy(pInfo, &iter->second, sizeof(MK_FAMILY_MEMBER));
	return true;
}
OBJID CFamily::QueryMemberByName(LPCTSTR pszUserName, MK_FAMILY_MEMBER* pInfo)
{
	CHECKF(pszUserName);
	if(strlen(pszUserName) == 0)
		return ID_NONE;

	for(std::map<OBJID, MK_FAMILY_MEMBER>::iterator iter = m_mapMember.begin(); iter != m_mapMember.end(); iter++)
	{
		if(strcmp(pszUserName, iter->second.szName) == 0)
		{
			if(pInfo)
				memcpy(pInfo, &iter->second, sizeof(MK_FAMILY_MEMBER));
			return iter->second.idPlayer;
		}
	}
	return ID_NONE;
}
bool CFamily::IsMember(OBJID idUser)
{
	return m_mapMember.find(idUser) != m_mapMember.end();
}
bool CFamily::SetMemberInfo(const MK_FAMILY_MEMBER* pInfo)
{
	CHECKF(pInfo && pInfo->idPlayer != ID_NONE);
	std::map<OBJID, MK_FAMILY_MEMBER>::iterator iter = m_mapMember.find(pInfo->idPlayer);
	if(iter == m_mapMember.end())
		return false;
	iter->second = *pInfo;
	return true;
}
bool CFamily::SetAnnounce(CUser* pUser, LPCTSTR pszAnnounce)
{
	CHECKF(pszAnnounce && strlen(pszAnnounce) < 255);
	CHECKF(pUser);
	CFamilyAttr* pAttr = pUser->QueryFamilyAttr();
	CHECKF(pAttr && pAttr->GetFamilyID() == this->GetID() && pAttr->GetInt(FAMILYATTRDATA_rank) == FAMILY_MBRANK_LEADER);
	if(!::TalkStrCheck((char*)pszAnnounce, true))
		return false;
	SetStr(FAMILYDATA_ANNOUNCE, pszAnnounce, 255, true, false);
	for(std::map<OBJID, MK_FAMILY_MEMBER>::iterator iter = m_mapMember.begin(); iter != m_mapMember.end(); iter++)
	{
		CUser* pMember = UserManager()->GetUser(iter->second.idPlayer);
		if(pMember)
			pUser->SendSysMsg(_TXTATR_FAMILY_ANNOUNCE, "%s", pszAnnounce);
	}
	return true;
}
void CFamily::BroadcastMsg(CNetMsg* pMsg, CUser* pExclude)
{
	CHECK(pMsg);

	for(std::map<OBJID, MK_FAMILY_MEMBER>::iterator iter = m_mapMember.begin(); iter != m_mapMember.end(); iter++)
	{
		CUser* pTarget = UserManager()->GetUser(iter->second.idPlayer);
		if(pTarget && (pTarget->QueryFamilyAttr() ? pTarget->QueryFamilyAttr()->GetFamilyID() : ID_NONE) == this->GetID()
				&& !(pExclude && pExclude->GetID() == pTarget->GetID()))
			pTarget->SendMsg(pMsg);
	}
}
void CFamily::BroadcastFamilyMsg(LPCTSTR pszWords, CUser* pExclude)
{
	CHECK(pszWords && strlen(pszWords) > 0);

	for(std::map<OBJID, MK_FAMILY_MEMBER>::iterator iter = m_mapMember.begin(); iter != m_mapMember.end(); iter++)
	{
		CUser* pTarget = UserManager()->GetUser(iter->second.idPlayer);
		if(!pTarget || (pTarget->QueryFamilyAttr() ? pTarget->QueryFamilyAttr()->GetFamilyID() : ID_NONE) != this->GetID())
			continue;
		if(pExclude && pExclude->GetID() == pTarget->GetID())
			continue;
		CMsgTalk	msg;
		IF_OK(msg.Create( SYSTEM_NAME, pTarget->GetName(), pszWords, NULL, 0xff0000, _TXTATR_FAMILY))
			pTarget->SendMsg(&msg);
	}
}
void CFamily::SendFamilyMsg(CUser* pUser, LPCTSTR pszWords)
{
	CHECK(pUser);
	CHECK(pszWords && strlen(pszWords) > 0);

	CMsgTalk	msg;
	IF_OK(msg.Create( SYSTEM_NAME, pUser->GetName(), pszWords, NULL, 0xff0000, _TXTATR_FAMILY))
		pUser->SendMsg(&msg);
}
void CFamily::BroadcastMemberChange(const MK_FAMILY_MEMBER* pInfo, CUser* pExclude, bool bJoin)
{
	CHECK(pInfo);
	CMsgFamily msg;
	if(bJoin)
	{
		char szBuf[256];
		CHECK(msg.Create( actionFamilyMemberJoin, pInfo->idPlayer, this->GetID() ));
		bool bOnline = UserManager()->GetUser(pInfo->idPlayer) != NULL;
		sprintf(szBuf, "%u %d %d %s", pInfo->idPlayer, pInfo->nRank, bOnline, pInfo->szName);
		CHECK(msg.AppendString(szBuf));
	}
	else
		CHECK(msg.Create( actionFamilyMemberLeave, pInfo->idPlayer, this->GetID() ));
	BroadcastMsg(&msg, pExclude);
}
bool CFamily::AddInt(FAMILYDATA idx, int nData, bool b1, bool b2)
{
	CHECKF(m_pData);
	m_pData->SetInt(idx, m_pData->GetInt(idx) + nData);
	if(b1)
		m_pData->Update();
	if(b2)
		SyncAllMembers();
	return true;
}
bool CFamily::SetInt(FAMILYDATA idx, int nData, bool b1, bool b2)
{
	CHECKF(m_pData);
	m_pData->SetInt(idx, nData);
	if(b1)
		m_pData->Update();
	if(b2)
		SyncAllMembers();
	return true;
}
bool CFamily::AddInt64(FAMILYDATA idx, I64 i64Data, bool b1, bool b2)
{
	CHECKF(m_pData);
	m_pData->SetInt64(idx, m_pData->GetInt64(idx) + i64Data);
	if(b1)
		m_pData->Update();
	if(b2)
		SyncAllMembers();
	return true;
}
bool CFamily::SetInt64(FAMILYDATA idx, I64 i64Data, bool b1, bool b2)
{
	CHECKF(m_pData);
	m_pData->SetInt64(idx, i64Data);
	if(b1)
		m_pData->Update();
	if(b2)
		SyncAllMembers();
	return true;
}
bool CFamily::SetStr(FAMILYDATA idx, LPCTSTR pszStr, int nSize, bool bUpdate, bool bSync)
{
	CHECKF(pszStr);
	CHECKF(m_pData);
	m_pData->SetStr(idx, pszStr, nSize);
	if(bUpdate)
		m_pData->Update();
	if(bSync)
		SyncAllMembers();
	return true;
}
bool CFamily::IsNormalMember(OBJID idPlayer)
{
	MK_FAMILY_MEMBER info;
	memset(&info, 0, sizeof(info));
	if(QueryMember(idPlayer, &info))
		return info.nRank != FAMILY_MBRANK_MATE;
	return false;
}
bool CFamily::IsNormalMemberByName(LPCTSTR lpszName)
{
	CHECKF(lpszName && strlen(lpszName) > 0);
	MK_FAMILY_MEMBER info;
	memset(&info, 0, sizeof(info));
	if(QueryMemberByName(lpszName, &info) != ID_NONE)
		return info.nRank != FAMILY_MBRANK_MATE;
	return false;
}
bool CFamily::IsMateMemberByName(LPCTSTR lpszName)
{
	CHECKF(lpszName && strlen(lpszName) > 0);
	MK_FAMILY_MEMBER info;
	memset(&info, 0, sizeof(info));
	if(QueryMemberByName(lpszName, &info) != ID_NONE)
		return info.nRank == FAMILY_MBRANK_MATE;
	return false;
}
bool CFamily::IsMateMember(OBJID idPlayer)
{
	MK_FAMILY_MEMBER info;
	memset(&info, 0, sizeof(info));
	if(QueryMember(idPlayer, &info))
		return info.nRank == FAMILY_MBRANK_MATE;
	return false;
}
bool CFamily::AddMateMember(CUser* pMember, CUser* pMate)
{
	CHECKF(pMember);
	if(!pMember->IsMarried())
		return false;
	if(!QueryMember(pMember->GetID(), NULL))
		return false;
	if(IsMateMember(pMember->GetID()))
		return false;
	if(!pMate)
	{
		pMate = UserManager()->GetUser(pMember->GetMate());
		if(!pMate)
			return false;
	}
	if(pMate->QueryFamilyAttr() && pMate->QueryFamilyAttr()->QueryFamily())
		return false;
	CFamilyAttr* pAttr = pMate->QueryFamilyAttr();
	CHECKF(pAttr);
	bool bRet = pAttr->JoinFamilyAsMate(pMember->GetID(), this->GetID(), FAMILY_MBRANK_MATE, 0);
	if(bRet)
	{
		char szMsg[1024];
		sprintf(szMsg, "Welcome! %s's spouse %s has joined %s.", pMember->GetName(), pMember->GetMate(), this->GetStr(FAMILYDATA_family_name));
		BroadcastFamilyMsg(szMsg, NULL);
	}
	return bRet;
}
bool CFamily::KickOutMateMember(OBJID idMember, OBJID idMate, bool bKick)
{
	if(!QueryMember(idMember, NULL))
		return false;
	if(!IsMateMember(idMate))
		return false;
	if(IsMateMember(idMember))
		return false;
	MK_FAMILY_MEMBER infoMate;
	memset(&infoMate, 0, sizeof(infoMate));
	if(!QueryMember(idMate, &infoMate))
		return false;
	MK_FAMILY_MEMBER infoMember;
	memset(&infoMember, 0, sizeof(infoMember));
	if(!QueryMember(idMember, &infoMember))
		return false;

	bool bRet = false;
	CUser* pMate = UserManager()->GetUser(idMate);
	if(pMate)
	{
		CFamilyAttr* pAttr = pMate->QueryFamilyAttr();
		CHECKF(pAttr);
		bRet = pAttr->MateLeave(idMember, bKick);
	}
	else
		bRet = RemoveOfflineMember(idMate);
	if(bRet)
	{
		char szMsg[1024];
		if(bKick)
			sprintf(szMsg, "Family leader %s expelled %s from the Family %s.", this->GetStr(FAMILYDATA_LEADER_NAME), infoMate.szName, this->GetStr(FAMILYDATA_family_name));
		else
			sprintf(szMsg, "%s has left the Family %s.", infoMate.szName, this->GetStr(FAMILYDATA_family_name));
		BroadcastFamilyMsg(szMsg, NULL);
	}
	return bRet;
}
bool CFamily::MemberLeaveWithMate(OBJID idMember, LPCTSTR szMate, bool bKick)
{
	if(QueryMember(idMember, NULL) && IsMateMemberByName(szMate))
		return KickOutMateMember(idMember, QueryMemberByName(szMate, NULL), bKick);
	return false;
}
int CFamily::GetStarTower()
{
	return GetInt(FAMILYDATA_STAR_TOWER);
}
OBJID CFamily::GetMapID(int nIdx)
{
	CHECKF(m_pData);
	switch(nIdx)
	{
	case 0:
		return m_pData->GetInt(FAMILYDATA_FAMILY_MAP);
	case 1:
		return m_pData->GetInt(FAMILYDATA_CHALLENGE_MAP);
	}
	return ID_NONE;
}
void CFamily::SetMapID(OBJID idMap, int nIdx, bool bUpdate, bool bSync)
{
	if(nIdx != 0 && nIdx != 1)
		return;
	SetInt(nIdx ? FAMILYDATA_CHALLENGE_MAP : FAMILYDATA_FAMILY_MAP, idMap, bUpdate, false);
	if(bSync)
		SyncMapID(NULL);
}
void CFamily::SyncMapID(CUser* pUser)
{
	long lArray[3] = { 0, 0, 0 };
	lArray[0]	= this->GetID();
	lArray[1]	= GetInt(FAMILYDATA_FAMILY_MAP);
	lArray[2]	= GetInt(FAMILYDATA_CHALLENGE_MAP);
	CMsgDataArray	msg;
	IF_OK(msg.Create( _DATAARRAY_FAMILY_MAPID_SYNCHRO, 3, lArray ))
	{
		if(pUser)
			pUser->SendMsg(&msg);
		else
			BroadcastMsg(&msg, NULL);
	}
}
int CFamily::GetFightMapAttr()
{
	return MapGroup(m_idProcess)->GetFamilyFightMgr()->GetChallengerAmount(GetMapID(0));
}
