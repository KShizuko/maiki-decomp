#include "windows.h"
#include "define.h"
#include "FamilyMgr.h"
#include "Family.h"
#include "FamilyAttr.h"
#include "User.h"
#include "MapGroup.h"
#include "I_mydb.h"
#include "WorldKernel/StrChecker.h"
#undef	SAFE_RELEASEBYOWNER
#define	SAFE_RELEASEBYOWNER(ptr) { if(ptr){ try{ ptr->ReleaseByOwner(); }catch(...){ LOGERROR("CATCH: *** SAFE_RELEASE() crash! ***\n"); } ptr = 0; } }
CFamilyMgr::CFamilyMgr()
{
	m_pFamilySet	= CSingleMap<CFamily>::CreateNew(true);
}
CFamilyMgr::~CFamilyMgr()
{
	if(m_pFamilySet)
		m_pFamilySet->Release();
}
bool CFamilyMgr::Create()
{
	CHECKF(m_pFamilySet);

	char szSQL[1024];
	sprintf(szSQL, "SELECT * FROM %s AS f WHERE f.del_flag=0 ORDER BY amount DESC", "cq_family");
	IRecordset* pRes = Database()->CreateNewRecordset(szSQL, true);
	if(pRes)
	{
		for(UINT i = 0; i < pRes->RecordCount(); i++)
		{
			CFamily* pFamily = new CFamily;
			IF_OK(pFamily)
			{
				pFamily->SetProcessID(m_idProcess);
				if(pFamily->Create(pRes))
					m_pFamilySet->AddObj(pFamily);
				else
					pFamily->ReleaseByOwner();
			}
			pRes->MoveNext();
		}
		pRes->Release();
	}
	return true;
}
CFamily* CFamilyMgr::QueryFamily(OBJID idFamily)
{
	CHECKF(m_pFamilySet);
	if(idFamily == ID_NONE)
		return NULL;
	return m_pFamilySet->GetObj(idFamily);
}
CFamily* CFamilyMgr::QueryFamilyByName(LPCTSTR pszName)
{
	CHECKF(m_pFamilySet);
	CHECKF(pszName);

	CSingleMap<CFamily>::Iterator pFamily = m_pFamilySet->NewEnum();
	while(pFamily.Next())
	{
		if(pFamily && strcmp(pFamily->GetStr(FAMILYDATA_family_name), pszName) == 0)
			return pFamily;
	}
	return NULL;
}
bool CFamilyMgr::IsExistFamilyName(LPCTSTR szFamilyName)
{
	return QueryFamilyByName(szFamilyName) != NULL;
}
CFamily* CFamilyMgr::CreateFamily(CUser* pUser, LPCTSTR szFamilyName, int nMoney, UINT nLevel, UINT nCost)
{
	CHECKF(m_pFamilySet);
	CHECKF(pUser);
	CFamilyAttr* pAttr = pUser->QueryFamilyAttr();
	CHECKF(pAttr);
	if(pAttr->HaveFamily())
		return NULL;
	if(pUser->GetLev() < nLevel)
		return NULL;
	if(pUser->GetMoney() < nCost)
		return NULL;
	if(!StrChecker()->IsLegal(szFamilyName))
	{
		pUser->SendMessageBox("Error: the name you chose contains forbidden words. Please try another name!");
		return NULL;
	}
	CHECKF(!IsExistFamilyName(szFamilyName));

	CFamily* pFamily = new CFamily;
	IF_OK(pFamily)
	{
		pFamily->SetProcessID(m_idProcess);
		MK_FAMILY_INFO	info;
		info.id			= ID_NONE;
		info.nRank		= 0;
		info.idLeader	= pUser->GetID();
		info.nRepute	= 0;
		info.i64Money	= nMoney;
		info.nAmount	= 0;
		info.dwCreateDate	= ::TimeGet(TIME_DAY, 0);
		SafeCopy(info.szName, szFamilyName, 16);
		SafeCopy(info.szLeader, pUser->GetName(), 16);
		SafeCopy(info.szCreator, pUser->GetName(), 16);
		if(!pFamily->CreateRecord(&info))
		{
			SAFE_RELEASEBYOWNER(pFamily);
			return NULL;
		}
		m_pFamilySet->AddObj(pFamily);
		pUser->SpendMoney(nCost, true);
		pAttr->JoinFamily(pFamily->GetID(), FAMILY_MBRANK_LEADER, 0);

		char szMsg[1024];
		sprintf(szMsg, "%s founded the Family %s.", info.szLeader, info.szName);
		pUser->BroadcastMapMsg(szMsg, true);
		pFamily->AddMateMember(pUser, NULL);
	}
	return pFamily;
}
bool CFamilyMgr::DismissFamily(CUser* pUser)
{
	CHECKF(m_pFamilySet);
	CHECKF(pUser);

	CFamilyAttr* pAttr = pUser->QueryFamilyAttr();
	CHECKF(pAttr);
	if(pAttr->GetInt(FAMILYATTRDATA_rank) != FAMILY_MBRANK_LEADER)
		return false;
	if(pUser->GetStatusMask() & 6)
	{
		pUser->SendMessageBox("This account is protected and can't do this. Ask customer service to remove protection.");
		return false;
	}
	CFamily* pFamily = pAttr->QueryFamily();
	CHECKF(pFamily);

	char szMsg[1024];
	sprintf(szMsg, "The Family leader tearfully disbanded the Family %s", pFamily->GetStr(FAMILYDATA_family_name));
	pFamily->BroadcastFamilyMsg(szMsg, NULL);
	bool bRet = pFamily->Dismiss();
	m_pFamilySet->DelObj(pFamily->GetID());
	return bRet;
}
void CFamilyMgr::AddLeaveTimes(OBJID idUser)
{
	std::map<OBJID, int>::iterator iter = m_mapLeaveTimes.find(idUser);
	if(iter != m_mapLeaveTimes.end())
		iter->second++;
	else
		m_mapLeaveTimes[idUser] = 1;
}
int CFamilyMgr::GetLeaveTimes(OBJID idUser)
{
	std::map<OBJID, int>::iterator iter = m_mapLeaveTimes.find(idUser);
	if(iter != m_mapLeaveTimes.end())
		return iter->second;
	return 0;
}
void CFamilyMgr::ClearInvalidFamilyMap(std::map<OBJID, OBJID>* pSetMap, bool bSync)
{
	CHECK(m_pFamilySet);

	CSingleMap<CFamily>::Iterator pFamily = m_pFamilySet->NewEnum();
	while(pFamily.Next())
	{
		if(!pFamily || pFamily->GetMapID(0) == ID_NONE)
			continue;
		OBJID idOccupy = ID_NONE;
		std::map<OBJID, OBJID>::iterator iter = pSetMap->find(pFamily->GetMapID(0));
		if(iter != pSetMap->end())
		{
			idOccupy = iter->second;
			if(idOccupy == pFamily->GetID())
				continue;
		}
		OBJID idMap = pFamily->GetMapID(0);
		pFamily->SetMapID(ID_NONE, 0, true, bSync);
		LPCTSTR pszName = pFamily->GetStr(FAMILYDATA_family_name);
		::MyLogSave("syslog/FamilyMap", "map[id=%u], InvalidFamily[id=%u, name=%s], OccupyFamily[id=%u], time[%u], %s",
					idMap, pFamily->GetID(), pszName, idOccupy, ::TimeGet(TIME_MINUTE, 0), "CFamilyMgr::ClearInvalidFamilyMap()");
	}
}
void CFamilyMgr::SaveAll()
{
	if(!m_pFamilySet)
		return;
	CSingleMap<CFamily>::Iterator pFamily = m_pFamilySet->NewEnum();
	while(pFamily.Next())
	{
		if(pFamily)
			pFamily->SaveInfo();
	}
}
