#include "define.h"
#include "AllMsg.h"
#include "AutoLink.h"
#include "GameMap.h"
#include "Syndicate.h"
#include "SynManager.h"
#include "MapGroup.h"
#include "MsgSynInfo.h"
#include "TotemGroup.h"
#include "User.h"
#include "UserManager.h"
#include "AutoPtr.h"

const int	MINI_SYN_SIZE			= 0;

MYHEAP_IMPLEMENTATION(CSynManager,s_heap)
CSynManager::CSynManager(PROCESS_ID idProcess) : m_idProcess(idProcess)
{
	m_setSyn = CSynSet::CreateNew(true);
	m_obj.m_pOwner=this;
	m_idWhiteSyn	= ID_NONE;
	m_idBlackSyn	= ID_NONE;
}

CSynManager::~CSynManager()
{
	if(m_setSyn)
		m_setSyn->Release();
}

bool CSynManager::Create()
{
	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s WHERE del_flag=0 ORDER BY amount DESC", _TBL_SYNDICATE);
	IRecordset* pRes = Database()->CreateNewRecordset(szSQL, true);
	CAutoPtr<IRecordset>	pAutoRes(pRes);

	int i = 0;
	if(pRes)
	{
	for(i = 0; i < pRes->RecordCount(); i++)
	{
		CSynPtr pSyn = CSyndicate::CreateNew(m_idProcess);
		IF_OK(pSyn)
		{
			if(pSyn->Create(pRes))
				m_setSyn->AddObj(pSyn);
			else
				pSyn->ReleaseByOwner();
		}
		pRes->MoveNext();
	}
	}
	LOGMSG("Load %d syndicates.", i);
	return true;
}

bool CSynManager::CheckSynRelation()
{
	for(int i = 0; i < GetSynAmount(); i++)
	{
		CSyndicate* pSyn = GetSynByIndex(i);
		if(pSyn)
			pSyn->CheckSynRelation();
	}
	return true;
}

OBJID CSynManager::CreateSyndicate(const CreateSyndicateInfo* pInfo)
{
	CSynPtr pSyn = CSyndicate::CreateNew(m_idProcess);
	IF_OK(pSyn)
	{
		IF_OK(pSyn->Create(pInfo))
		{
			m_setSyn->AddObj(pSyn);
			return pSyn->GetID();
		}
		else
			pSyn->ReleaseByOwner();
	}

	return ID_NONE;
}

bool CSynManager::DestroySyndicate(OBJID idSyn, OBJID idTarget)
{
	CHECKF(idSyn);
	CSynPtr pSyn = QuerySyndicate(idSyn);
	if(!pSyn)
		return false;

	pSyn->DestroySyndicate();
	m_setSyn->DelObj(idSyn);
	return true;
}

bool CSynManager::CombineSyndicate(OBJID idSyn, OBJID idTarget)
{
	SynTreeInfo	TmpSynTreeInfo;
	int nCallDepth = 0;
	int nLoop = 0;
	IF_NOT(BuildSynTree(idSyn,TmpSynTreeInfo,nCallDepth,SYNINFO_LIST))
		return false;
	for(int i = TmpSynTreeInfo.idChildSynList.size() - 1; i >= 0; i--)
	{
		DEAD_LOOP_BREAK(nLoop, 1000)
		IF_NOT(CombineSyndicateInMemory(TmpSynTreeInfo.idChildSynList[i].idSyn,idTarget))
			return false;
	}

	return CombineSyndicateInMemory(idSyn, idTarget);
}

void CSynManager::SaveAll()
{
	for(int i = 0; i < GetSynAmount(); i++)
	{
		CSyndicate* pSyn = GetSynByIndex(i);
		if(pSyn)
			pSyn->SaveInfo();
	}
}

CSyndicate* CSynManager::QuerySynByName(LPCTSTR szSyn)
{
	CHECKF(szSyn);

	for(int i = 0; i < m_setSyn->GetAmount(); i++)
	{
		CSyndicate* pSyn = m_setSyn->GetObjByIndex(i);
		if(pSyn && strcmp(pSyn->GetStr(SYNDATA_NAME), szSyn) == 0)
			return pSyn;
	}

	return NULL;
}

bool CSynManager::BuildSynTree(OBJID idSyn, SynTreeInfo& info, int& nCallDepth, int nType)
{
	++nCallDepth;
	IF_NOT(nCallDepth > 0 && nCallDepth <= 3)
	{
		--nCallDepth;
		return false;
	}
	IF_NOT(idSyn!=ID_NONE)
	{
		--nCallDepth;
		return false;
	}
	SynTreeInfo	TmpSynTreeInfo;
	DEBUG_TRY
	int nLoop = 0;
	for(int i = 0; i < m_setSyn->GetAmount(); i++)
	{
		DEAD_LOOP_BREAK(nLoop, 100000)
		CSyndicate* pSyn = m_setSyn->GetObjByIndex(i);
		if(pSyn && pSyn->GetInt(SYNDATA_FEALTY) == idSyn)
		{
			TmpSynTreeInfo.idSyn	= pSyn->GetID();
			TmpSynTreeInfo.wLevel	= info.wLevel + 1;
			info.idChildSynList.push_back(TmpSynTreeInfo);
			switch(nType)
			{
			case SYNINFO_LIST:
				if(!BuildSynTree(pSyn->GetID(), info, nCallDepth, SYNINFO_LIST))
					return false;
				break;
			case SYNINFO_TREE:
				if(info.idChildSynList.size())
				{
					if(!BuildSynTree(TmpSynTreeInfo.idSyn, info.idChildSynList[info.idChildSynList.size()], nCallDepth, SYNINFO_TREE))
						return false;
				}
				break;
			default:
				return false;
			}
		}
	}
	--nCallDepth;
	return true;
	DEBUG_CATCH("CSynManager::BuildSynTree")
	--nCallDepth;
	return false;
}

bool CSynManager::CombineSyndicateInMemory(OBJID idSyn, OBJID idTarget)
{
	CHECKF(idSyn);
	DEBUG_TRY
	CSynPtr pSyn	= QuerySyndicate(idSyn);
	CSynPtr pTarget	= QuerySyndicate(idTarget);
	if(pSyn && pTarget)
	{
		if(pSyn->GetInt(SYNDATA_FEALTY) == ID_NONE)
		{
			SQLBUF	szSQL;
			sprintf(szSQL, "/rank9999 %s has been merged.", pSyn->GetStr(SYNDATA_NAME), pTarget->GetStr(SYNDATA_NAME));
			RoleManager()->BroadcastMapGroupMsg(szSQL);
		}

		CMsgAction	msg;
		IF_OK(msg.Create(idSyn, 0, 0, 0, actionCombineSubSyn, idTarget))
			RoleManager()->BroadcastMapGroupMsg(&msg);

		CUserManager::Iterator pUser = UserManager()->NewEnum();
		while(pUser.Next())
		{
			if(pUser && pUser->QuerySynAttr()->GetSynID() == idSyn)
			{
				int nRank = pUser->QuerySynAttr()->GetSynRank();
				if (nRank > 200)
					nRank = 200;
				pUser->QuerySynAttr()->SetIdRank(idTarget, nRank, SYNCHRO_FALSE);
			}
		}

		m_setSyn->DelObj(idSyn);
	}
	DEBUG_CATCH(" CSynManager::CombineSyndicateInMemory")
	return true;
}

void CSynManager::AddEudRegToday(OBJID idUser, OBJID idEudemon)
{
	MAP_COUNT::iterator it = m_mapEudRegToday.find(idEudemon);
	if(it != m_mapEudRegToday.end())
		it->second++;
	else
		m_mapEudRegToday[idEudemon] = 1;
}

int CSynManager::GetEudRegToday(OBJID idEudemon)
{
	MAP_COUNT::iterator it = m_mapEudRegToday.find(idEudemon);
	if(it != m_mapEudRegToday.end())
		return it->second;
	return 0;
}

int CSynManager::GetUserTotemCount(OBJID idUser)
{
	MAP_COUNT::iterator it = m_mapUserTotemCount.find(idUser);
	if(it != m_mapUserTotemCount.end())
		return it->second;
	return 0;
}

int CSynManager::IncUserTotemCount(OBJID idUser)
{
	MAP_COUNT::iterator it = m_mapUserTotemCount.find(idUser);
	if(it != m_mapUserTotemCount.end())
		it->second++;
	else
		m_mapUserTotemCount[idUser] = 1;
	return m_mapUserTotemCount[idUser];
}

int CSynManager::DecUserTotemCount(OBJID idUser)
{
	MAP_COUNT::iterator it = m_mapUserTotemCount.find(idUser);
	if(it == m_mapUserTotemCount.end())
		return 0;
	int nCount = it->second;
	if(nCount >= 1)
		nCount--;
	if(nCount == 0)
	{
		m_mapUserTotemCount.erase(it);
		return 0;
	}
	it->second = nCount;
	return nCount;
}

void CSynManager::OnTimer()
{
	if(!m_tm.IsActive())
	{
		m_tm.Startup(3600);
		return;
	}
	if(!m_tm.ToNextTime())
		return;

	if((::TimeGet(TIME_MINUTE)/100) % 100 != 0)
		return;

	int nLoop = 0;
	for(int i = 0; i < m_setSyn->GetAmount(); i++)
	{
		DEAD_LOOP_BREAK(nLoop, 100000)
		CSyndicate* pSyn = m_setSyn->GetObjByIndex(i);
		if(pSyn)
			pSyn->ExpireTotemAdds();
	}
	m_tm.Clear();
}

void CSynManager::Snoop(CUser* pSnooper, const SNOOP_INFO& stuSnoopInfo, int nArg)
{
	CHECK(pSnooper);
	CHECK(stuSnoopInfo.nSnoopType >= SNOOPT_SYN_BASE_INFO && stuSnoopInfo.nSnoopType < SNOOPT_MAX);

	CSyndicate* pSyn = NULL;
	if(stuSnoopInfo.nSnoopType == SNOOPT_SYN_BASE_INFO)
		pSyn = QuerySynByName(stuSnoopInfo.szName);
	else
		pSyn = QuerySyndicate(stuSnoopInfo.idSyn);
	if(!pSyn)
	{
		pSnooper->SendSysMsg("The target /rank9999 does not exist.");
		return;
	}

	if(pSyn->GetID() == pSnooper->GetSynID())
		return;

	if(!IsSnooped(pSnooper->GetID(), pSyn->GetID()))
	{
		if(pSnooper->GetEmoney() < SNOOP_SYN_COST)
			return;
		IF_NOT(pSnooper->AddAttrib(_USERATTRIB_EMONEY, -1*SNOOP_SYN_COST, SYNCHRO_TRUE))
			return;
		::EmoneyTraceLog(26, pSnooper->GetID(), pSyn->GetID(), SNOOP_SYN_COST);
		::EmoneyCostLog(20, pSnooper->GetID(), SNOOP_SYN_COST, pSyn->GetID(), 0, 0, 0, 0, 0, 0);
		SetSnoop(pSnooper->GetID(), pSyn->GetID());
	}

	switch(stuSnoopInfo.nSnoopType)
	{
	case SNOOPT_SYN_BASE_INFO:
		{
			CMsgSynInfo msg;
			IF_OK(msg.Create( pSyn, SYN_QUERY_SNOOP ))
				pSnooper->SendMsg(&msg);
		}
		break;
	case SNOOPT_SYN_PROFFER_SORT:
		pSyn->SendProfferSort(pSnooper, stuSnoopInfo.nType, stuSnoopInfo.nPage, true);
		break;
	case SNOOPT_SYN_TOTEM_BATTLE:
		{
			CTotemGroup* pTotem = pSyn->QueryTotemGroup();
			if(pTotem)
			{
				pTotem->SendBattleSynchro(pSnooper);
				pTotem->SendBattleList(pSnooper, stuSnoopInfo.nPage, nArg);
			}
		}
		break;
	case SNOOPT_SYN_TOTEM_MEMBER:
		{
			CTotemGroup* pTotem = pSyn->QueryTotemGroup();
			if(pTotem)
				pTotem->SendMemberList(pSnooper, stuSnoopInfo.nPage, stuSnoopInfo.nType);
		}
		break;
	}
}

bool CSynManager::IsSnooped(OBJID idUser, OBJID idSyn)
{
	std::map<OBJID, OBJID>::iterator it = m_mapSnoop.find(idUser);
	return it != m_mapSnoop.end() && it->second == idSyn;
}

bool CSynManager::SetSnoop(OBJID idUser, OBJID idSyn)
{
	CHECKF(idUser && idSyn);
	m_mapSnoop[idUser] = idSyn;
	return true;
}

bool CSynManager::ClearSnoop(OBJID idUser)
{
	CHECKF(idUser);
	std::map<OBJID, OBJID>::iterator it = m_mapSnoop.find(idUser);
	if(it == m_mapSnoop.end())
		return false;
	m_mapSnoop.erase(it);
	return true;
}
